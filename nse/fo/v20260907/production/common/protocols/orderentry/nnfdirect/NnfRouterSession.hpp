#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include "external/orderentry-nnfdirect/v9.50/messages/application/GatewayRouterRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/GatewayRouterResponseMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/structs/MessageHeader.hpp"
#include "external/orderentry-nnfdirect/v9.50/structs/NewEncryptionTail.hpp"
#include "external/orderentry-nnfdirect/v9.50/structs/PacketHeader.hpp"
#include <cstring>
#include "Envelope.hpp"

namespace sim::orderentry::nnfdirect::nnfrouter {

namespace protocol = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

// The type of a packet code, as the model types the field it is read from: a letter
// in SoupBin, a number in Nnf.
// 
// Taken down to what it is on the wire where the model types it as an enumeration. A
// dual-tree protocol has one enum per direction, and the codes below are one flat set
// read from both ends, so holding them in either direction's enum would mean a switch
// over values that are not in the type it switches on - complete, correct and warned
// about. The byte is the thing both ends agree on; the enums are each end's view of it.
template <typename Code, bool = std::is_enum_v<Code>> struct wire_code { using type = Code; };
template <typename Code> struct wire_code<Code, true> { using type = std::underlying_type_t<Code>; };
using code = typename wire_code<std::remove_cvref_t<decltype(std::declval<const protocol::message_header&>().transaction_code.get().value())>>::type;

// Packet type codes, as the branch rules of NseIndia.NseFo.OrderEntry.NnfDirect.v9.50 select them.
// One flat set, because the same struct is read from both ends: a client reading a
// code called "received" would be reading the server's word for what it sends.
struct Code {
    static constexpr code route_request = static_cast<code>(2400);
    static constexpr code route_accepted = static_cast<code>(2401);
};

// The outcome a refused request reports, as the model types it.
using status = std::remove_cvref_t<decltype(std::declval<const protocol::message_header&>().error_code.get().value())>;

// The states this connection rests in, as the chart names them.
enum class State { Waiting, Routing, Closed };

// What the handler answers routing with: a refusal, or the values the answer sends.
struct RoutingAnswer {
    std::optional<status> refused;
    std::string address{};
    std::int64_t port{};
    std::string session_key{};
    std::string cipher_key{};
    std::string cipher_vector{};
    std::int64_t cipher_counter{};
    std::string cipher_additional_data{};
};

// One connection's session, server side.
// Send:    callable(const char*, std::size_t) writing to the other end
// Handler: answers what the session cannot decide itself, and receives what it does not interpret:
// route(box_id, broker_id) -> RoutingAnswer
// logout()
template <typename Send, typename Handler>
class Session {
public:
    Session(Send send, Handler& handler)
        : send_(send), handler_(handler) {}



    // The keys this connection's box was handed for it, by the gateway router: the key, the fixed part
    // of each message's vector, the counter each direction steps from, and what every message
    // authenticates without encrypting. Until it is keyed the connection is read and written in
    // the clear, with an Md5 in front of each message.
    bool key(std::string_view key, std::string_view vector, std::int64_t counter, std::string_view additional) {
        keyed_ = sealing_.key(key, vector, additional) && opening_.key(key, vector, additional);
        counter_out_ = counter;
        counter_in_ = counter;
        return keyed_;
    }

    // Bytes read from the other end: each whole packet is handled as it completes.
    void on_bytes(const char* data, std::size_t length) {
        buffer_.append(data, length);
        std::size_t at = 0;
        while (buffer_.size() - at >= sizeof(protocol::packet_header)) {
            const auto* frame = protocol::packet_header::parse(reinterpret_cast<const std::byte*>(buffer_.data() + at));
            const std::size_t whole = frame->packet_length.get().value();
            if (whole < sizeof(protocol::packet_header) + 16 + sizeof(protocol::message_header)) {
                // A frame shorter than its own header: nothing after it on this connection can be found.
                buffer_.clear();
                on_unverified();
                return;
            }
            if (buffer_.size() - at < whole) break;
            sequence_ = frame->packet_sequence_number.get().value();
            open(buffer_.data() + at, whole);
            at += whole;
        }
        buffer_.erase(0, at);
    }


private:
    // A packet from the other end, answered by what the chart allows in this state.
    void on_packet(code value, const char* packet, std::size_t length) {
        const std::size_t body = sizeof(protocol::message_header);
        switch (state_) {
            case State::Waiting:
                switch (value) {
                    case Code::route_request:
                        if (length >= sizeof(protocol::gateway_router_request_message)) routing(*protocol::gateway_router_request_message::parse(reinterpret_cast<const std::byte*>(packet)));
                        break;
                    default:
                        break;   // the chart answers nothing else here
                }
                break;
            case State::Routing:
                break;   // nothing the chart answers here
            case State::Closed:
                break;   // nothing the chart answers here
        }
    }

    // A message that failed its check: what the chart does about it in this state.
    void on_unverified() {
        switch (state_) {
            default:
                break;   // the chart answers nothing here
        }
    }

    // One frame in: its message checked - the Md5 in front of it, or opened and its Gcm tag
    // verified once keyed and past the clear - and handed to the chart by its code.
    void open(const char* frame, std::size_t whole) {
        const char* check = frame + sizeof(protocol::packet_header);
        const char* message = check + 16;
        const std::size_t length = whole - sizeof(protocol::packet_header) - 16;
        if (past_clear_in_ && keyed_) {
            counter_in_ += 1;
            opened_.resize(length);
            if (!opening_.open(counter_in_, message, length, check, 16, opened_.data())) { on_unverified(); return; }
            message = opened_.data();
        } else if (!sim::envelope::digested(message, length, check)) {
            on_unverified();
            return;
        }
        const auto* opened = protocol::message_header::parse(reinterpret_cast<const std::byte*>(message));
        const auto value = static_cast<code>(opened->transaction_code.get().value());
        if (!past_clear_in_ && value == static_cast<code>(23008)) past_clear_in_ = true;
        on_packet(value, message, length);
    }

    // One message out: its packet header and check in front of it, sealed once keyed and past
    // the clear.
    void seal(const char* message, std::size_t length) {
        protocol::packet_header frame{};
        frame.packet_length.set(static_cast<std::remove_cvref_t<decltype(frame.packet_length.get().value())>>(sizeof frame + 16 + length));
        frame.packet_sequence_number.set(static_cast<std::remove_cvref_t<decltype(frame.packet_sequence_number.get().value())>>(sequence_));
        std::string packet(sizeof frame + 16 + length, '\0');
        std::memcpy(packet.data(), &frame, sizeof frame);
        char* check = packet.data() + sizeof frame;
        char* data = check + 16;
        const auto* sent = protocol::message_header::parse(reinterpret_cast<const std::byte*>(message));
        const auto value = static_cast<code>(sent->transaction_code.get().value());
        if (past_clear_out_ && keyed_) {
            counter_out_ += -1;
            if (!sealing_.seal(counter_out_, message, length, data, check, 16)) return;   // nothing goes out unsealed
        } else {
            std::memcpy(data, message, length);
            sim::envelope::digest(message, length, check);
        }
        if (!past_clear_out_ && value == static_cast<code>(23009)) past_clear_out_ = true;
        send_(packet.data(), packet.size());
    }

    void routing(const protocol::gateway_router_request_message& request) {
        const RoutingAnswer answer = handler_.route(request.fields.box_id.get().value(), request.fields.broker_id.get_trimmed().value());
        const auto& refused = answer.refused;
        if (!refused) {
            protocol::gateway_router_response_message reply{};
            reply.header.error_code.set(status{});
            protocol::new_encryption_tail tail{};
            reply.fields.box_id.set(request.fields.box_id.get().value());
            reply.fields.broker_id.set(request.fields.broker_id.get_trimmed().value());
            reply.fields.ip_address.set(static_cast<std::remove_cvref_t<decltype(reply.fields.ip_address.get().value())>>(answer.address));
            reply.fields.port.set(static_cast<std::remove_cvref_t<decltype(reply.fields.port.get().value())>>(answer.port));
            reply.fields.session_key.set(static_cast<std::remove_cvref_t<decltype(reply.fields.session_key.get().value())>>(answer.session_key));
            reply.fields.cryptographic_key.set(static_cast<std::remove_cvref_t<decltype(reply.fields.cryptographic_key.get().value())>>(answer.cipher_key));
            tail.static_cryptographic_iv.set(static_cast<std::remove_cvref_t<decltype(tail.static_cryptographic_iv.get().value())>>(answer.cipher_vector));
            tail.dynamic_cryptographic_iv.set(static_cast<std::remove_cvref_t<decltype(tail.dynamic_cryptographic_iv.get().value())>>(answer.cipher_counter));
            tail.cryptographic_additional_key.set(static_cast<std::remove_cvref_t<decltype(tail.cryptographic_additional_key.get().value())>>(answer.cipher_additional_data));
            static_assert(sizeof reply.header + sizeof reply.fields + sizeof tail == 136, "its message_length selects new_encryption_tail as 136");
            std::memcpy(reply.tail, &tail, sizeof tail);
            reply.header.message_length.set(static_cast<std::remove_cvref_t<decltype(reply.header.message_length.get().value())>>(136));
            seal(reinterpret_cast<const char*>(&reply), 136);
            handler_.logout();
            state_ = State::Closed;
            return;
        }
        if (refused) {
            protocol::gateway_router_response_message reply{};
            reply.fields.box_id.set(request.fields.box_id.get().value());
            reply.fields.broker_id.set(request.fields.broker_id.get_trimmed().value());
            reply.header.error_code.set(*refused);
            seal(reinterpret_cast<const char*>(&reply), sizeof reply);
            handler_.logout();
            state_ = State::Closed;
            return;
        }
    }

    // One packet out: its header, then its payload.
    void frame(code value, const char* payload, std::size_t length, status outcome = status{}) {
        protocol::message_header header{};
        header.message_length.set(static_cast<std::uint16_t>(sizeof(protocol::message_header) + length));
        header.transaction_code.set(static_cast<std::remove_cvref_t<decltype(header.transaction_code.get().value())>>(value));
        header.error_code.set(outcome);
        std::string packet(reinterpret_cast<const char*>(&header), sizeof header);
        if (length > 0) packet.append(payload, length);
        seal(packet.data(), packet.size());
    }

    Send send_;
    Handler& handler_;
    std::string buffer_;
    sim::envelope::cipher sealing_;    // what this side sends, once keyed and past the clear
    sim::envelope::cipher opening_;    // what the other side sends, the same
    std::string opened_;               // the message last opened, read in place
    std::int64_t counter_out_ = 0;     // each direction's counter, stepped before each message
    std::int64_t counter_in_ = 0;
    std::uint64_t sequence_ = 0;       // the packet number last received, or last sent
    bool keyed_ = false;
    bool past_clear_out_ = false;      // has the alternative read in the clear gone out yet?
    bool past_clear_in_ = false;       // and come in?
    State state_ = State::Waiting;
};

}
