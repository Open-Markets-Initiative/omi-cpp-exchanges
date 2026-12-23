#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include "NnfRouterSession.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/GatewayRouterRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/GatewayRouterResponseMessage.hpp"

namespace sim::orderentry::nnfdirect::nnfrouter {

// The states the client rests in, as its chart names them.
enum class ClientState { Idle, Routing, Closed };

// The client side of a session: log in, send requests, read the venue's answers.
// Send:    callable(const char*, std::size_t) writing to the venue
// Handler: what the client tells the service:
// rejected(status)
// routed(address, port, session_key, cipher_key, cipher_vector, cipher_counter, cipher_additional_data)
template <typename Send, typename Handler>
class Client {
public:
    Client(Send send, Handler& handler) : send_(send), handler_(handler) {}

    bool idle() const { return state_ == ClientState::Idle; }
    bool routing() const { return state_ == ClientState::Routing; }
    bool closed() const { return state_ == ClientState::Closed; }

    void route(std::uint64_t box_id = 0, std::string_view broker_id = {}) {
        if (state_ != ClientState::Idle) return;
        const bool outer = busy_;
        busy_ = true;
        {
            protocol::gateway_router_request_message out{};
            out.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.box_id.get().value())>>(box_id));
            out.fields.broker_id.set(broker_id);
            seal(reinterpret_cast<const char*>(&out), sizeof out);
        }
        state_ = ClientState::Routing;
        if (!outer) drain();
    }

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

    // Bytes read from the venue. Each is handled once the client has finished the transition
    // it is in: a venue answering on the same thread - a replay read in process - answers before
    // the client has entered the state its answer belongs to, and a statechart takes one event
    // at a time.
    void on_bytes(const char* data, std::size_t length) {
        pending_.append(data, length);
        if (!busy_) drain();
    }

private:
    // Every whole packet waiting, in the order it came, and any that came while they were read.
    void drain() {
        busy_ = true;
        while (!pending_.empty()) {
            buffer_.append(pending_);
            pending_.clear();
            std::size_t at = 0;
            while (buffer_.size() - at >= sizeof(protocol::packet_header)) {
                const auto* frame = protocol::packet_header::parse(reinterpret_cast<const std::byte*>(buffer_.data() + at));
                const std::size_t whole = frame->packet_length.get().value();
                if (whole < sizeof(protocol::packet_header) + 16 + sizeof(protocol::message_header)) {
                    // A frame shorter than its own header: nothing after it on this connection can be found.
                    buffer_.clear();
                    pending_.clear();
                    on_unverified();
                    break;
                }
                if (buffer_.size() - at < whole) break;
                sequence_ = frame->packet_sequence_number.get().value();
                open(buffer_.data() + at, whole);
                at += whole;
            }
            buffer_.erase(0, at);
        }
        busy_ = false;
    }

private:
    void on_packet(code value, const char* packet, std::size_t length) {
        (void)packet;
        (void)length;
        switch (state_) {
            case ClientState::Idle:
                break;   // nothing the chart answers here
            case ClientState::Routing:
                switch (value) {
                    case static_cast<code>(2401): {
                        if (length < sizeof(protocol::message_header)) break;   // its header, which a refusal is alone
                        const auto& reply = *protocol::gateway_router_response_message::parse(reinterpret_cast<const std::byte*>(packet));
                        if (reply.header.error_code.get().value_or(decltype(reply.header.error_code)::null_value) != static_cast<std::remove_cvref_t<decltype(reply.header.error_code.get().value_or(decltype(reply.header.error_code)::null_value))>>(0)) {
                            handler_.rejected(reply.header.error_code.get().value_or(decltype(reply.header.error_code)::null_value));
                            state_ = ClientState::Closed;
                            break;
                        }
                        {
                            if (length != 136) break;   // its message_length selects new_encryption_tail only as 136
                            const auto& tail = *protocol::new_encryption_tail::parse(reply.tail);
                            handler_.routed(reply.fields.ip_address.get_trimmed().value(), reply.fields.port.get().value(), reply.fields.session_key.get_trimmed().value(), reply.fields.cryptographic_key.get_trimmed().value(), tail.static_cryptographic_iv.get_trimmed().value(), tail.dynamic_cryptographic_iv.get().value(), tail.cryptographic_additional_key.get_trimmed().value());
                            state_ = ClientState::Closed;
                            break;
                        }
                    }
                    default: {
                        break;   // heartbeats and anything else the client need not answer
                    }
                }
                break;
            case ClientState::Closed:
                break;   // nothing the chart answers here
        }
    }

    // A message from the venue that failed its check: what the chart does about it in this state.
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
            counter_in_ += -1;
            opened_.resize(length);
            if (!opening_.open(counter_in_, message, length, check, 16, opened_.data())) { on_unverified(); return; }
            message = opened_.data();
        } else if (!sim::envelope::digested(message, length, check)) {
            on_unverified();
            return;
        }
        const auto* opened = protocol::message_header::parse(reinterpret_cast<const std::byte*>(message));
        const auto value = static_cast<code>(opened->transaction_code.get().value());
        if (!past_clear_in_ && value == static_cast<code>(23009)) past_clear_in_ = true;
        on_packet(value, message, length);
    }

    // One message out: its packet header and check in front of it, sealed once keyed and past
    // the clear.
    void seal(const char* message, std::size_t length) {
        protocol::packet_header frame{};
        frame.packet_length.set(static_cast<std::remove_cvref_t<decltype(frame.packet_length.get().value())>>(sizeof frame + 16 + length));
        ++sequence_;
        frame.packet_sequence_number.set(static_cast<std::remove_cvref_t<decltype(frame.packet_sequence_number.get().value())>>(sequence_));
        std::string packet(sizeof frame + 16 + length, '\0');
        std::memcpy(packet.data(), &frame, sizeof frame);
        char* check = packet.data() + sizeof frame;
        char* data = check + 16;
        const auto* sent = protocol::message_header::parse(reinterpret_cast<const std::byte*>(message));
        const auto value = static_cast<code>(sent->transaction_code.get().value());
        if (past_clear_out_ && keyed_) {
            counter_out_ += 1;
            if (!sealing_.seal(counter_out_, message, length, data, check, 16)) return;   // nothing goes out unsealed
        } else {
            std::memcpy(data, message, length);
            sim::envelope::digest(message, length, check);
        }
        if (!past_clear_out_ && value == static_cast<code>(23008)) past_clear_out_ = true;
        send_(packet.data(), packet.size());
    }

    Send send_;
    Handler& handler_;
    std::string buffer_;
    std::string pending_;
    bool busy_ = false;
    sim::envelope::cipher sealing_;    // what this side sends, once keyed and past the clear
    sim::envelope::cipher opening_;    // what the other side sends, the same
    std::string opened_;               // the message last opened, read in place
    std::int64_t counter_out_ = 0;     // each direction's counter, stepped before each message
    std::int64_t counter_in_ = 0;
    std::uint64_t sequence_ = 0;       // the packet number last received, or last sent
    bool keyed_ = false;
    bool past_clear_out_ = false;      // has the alternative read in the clear gone out yet?
    bool past_clear_in_ = false;       // and come in?
    ClientState state_ = ClientState::Idle;
};

}
