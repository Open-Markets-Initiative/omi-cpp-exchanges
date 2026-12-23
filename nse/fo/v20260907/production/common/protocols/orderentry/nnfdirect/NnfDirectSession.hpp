#pragma once

#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include "external/orderentry-nnfdirect/v9.50/messages/application/BoxSignOffMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/SecureBoxRegistrationRequestInMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/session/SecureBoxRegistrationResponseOutMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/BoxSignOnRequestInMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/BoxSignOnRequestOutMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/SignOnRequestInMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/SignOnRequestOutMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/structs/MessageHeader.hpp"
#include "external/orderentry-nnfdirect/v9.50/structs/PacketHeader.hpp"
#include <cstring>
#include "Envelope.hpp"

namespace sim::orderentry::nnfdirect::nnfdirect {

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
    static constexpr code box_sign_off = static_cast<code>(20322);
    static constexpr code registration_request = static_cast<code>(23008);
    static constexpr code registration_accepted = static_cast<code>(23009);
    static constexpr code box_request = static_cast<code>(23000);
    static constexpr code box_accepted = static_cast<code>(23001);
    static constexpr code session_heartbeat_received = static_cast<code>(23506);
    static constexpr code session_heartbeat_sent = static_cast<code>(23506);
    static constexpr code login_request = static_cast<code>(2300);
    static constexpr code login_accepted = static_cast<code>(2301);
    static constexpr code session_logout_received = static_cast<code>(2320);
    static constexpr code session_logout_sent = static_cast<code>(2321);
};

// The outcome a refused request reports, as the model types it.
using status = std::remove_cvref_t<decltype(std::declval<const protocol::message_header&>().error_code.get().value())>;

// The states this connection rests in, as the chart names them.
enum class State { Unregistered, Registering, Registered, BoxSigningOn, NotSignedOn, Authenticating, SignedOn, Closed };

// The time a session's timers wait by, in nanoseconds: a steady clock, since a timer waits
// an interval and no interval should move when the wall clock does.
struct SessionClock {
    std::int64_t operator()() const {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }
};

// One connection's session, server side.
// Send:    callable(const char*, std::size_t) writing to the other end
// Clock:   callable() telling the time in nanoseconds, which its timers wait by
// Handler: answers what the session cannot decide itself, and receives what it does not interpret:
// ended()
// registration(box_id)
// box(box_id, broker_id, session_key)
// silent()
// login(username, password)
// message(packet)
// logout()
template <typename Send, typename Handler, typename Clock = SessionClock>
class Session {
public:
    Session(Send send, Handler& handler, Clock clock = {})
        : send_(send), handler_(handler), clock_(clock) {}

    bool signed_on() const { return state_ == State::SignedOn; }

    void end(std::uint64_t error_code) {
        if (state_ != State::NotSignedOn && state_ != State::Authenticating && state_ != State::SignedOn) return;
        now_ns_ = clock_();
        protocol::box_sign_off_message reply{};
        reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
        reply.header.error_code.set(static_cast<status>(error_code));
        seal(reinterpret_cast<const char*>(&reply), sizeof reply);
        handler_.ended();
        silence_due_ = 0;
        state_ = State::Closed;
    }
    void message(const char* message, std::size_t length) {
        if (state_ != State::SignedOn) return;
        now_ns_ = clock_();
        seal(message, length);
    }
    void logout() {
        if (state_ != State::SignedOn) return;
        now_ns_ = clock_();
        frame(Code::session_logout_sent, nullptr, 0);
        state_ = State::NotSignedOn;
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

    // Bytes read from the other end: each whole packet is handled as it completes.
    void on_bytes(const char* data, std::size_t length) {
        now_ns_ = clock_();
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

    // The time now: every timer due by it fires, the earliest first, and two due together in
    // the order the chart starts them. Called as often as the owner can; a timer fires late by
    // as long as the owner leaves between calls.
    void tick() {
        now_ns_ = clock_();
        for (;;) {
            std::int64_t* due = nullptr;
            for (std::int64_t* timer : {&silence_due_}) {
                if (*timer != 0 && *timer <= now_ns_ && (due == nullptr || *timer < *due)) due = timer;
            }
            if (due == nullptr) return;
            *due = 0;
            if (due == &silence_due_) fire_silence();
        }
    }


private:
    // A packet from the other end, answered by what the chart allows in this state.
    void on_packet(code value, const char* packet, std::size_t length) {
        const std::size_t body = sizeof(protocol::message_header);
        switch (state_) {
            case State::Unregistered:
                switch (value) {
                    case Code::registration_request:
                        if (length < sizeof(protocol::secure_box_registration_request_in_message)) break;
                        {
                            const auto& request = *protocol::secure_box_registration_request_in_message::parse(reinterpret_cast<const std::byte*>(packet));
                            box_id_ = request.fields.box_id.get().value();
                            registering(request);
                        }
                        break;
                    default:
                        break;   // the chart answers nothing else here
                }
                break;
            case State::Registering:
                break;   // nothing the chart answers here
            case State::Registered:
                switch (value) {
                    case Code::box_request:
                        if (length >= sizeof(protocol::box_sign_on_request_in_message)) box_signing_on(*protocol::box_sign_on_request_in_message::parse(reinterpret_cast<const std::byte*>(packet)));
                        break;
                    default:
                        break;   // the chart answers nothing else here
                }
                break;
            case State::BoxSigningOn:
                break;   // nothing the chart answers here
            case State::NotSignedOn:
                switch (value) {
                    case Code::login_request:
                        if (length < sizeof(protocol::sign_on_request_in_message)) break;
                        {
                            const auto& request = *protocol::sign_on_request_in_message::parse(reinterpret_cast<const std::byte*>(packet));
                            silence_due_ = due(silence_interval_ * 1'000'000'000);
                            authenticating(request);
                        }
                        break;
                    case Code::session_heartbeat_received:
                        silence_due_ = due(silence_interval_ * 1'000'000'000);
                        frame(Code::session_heartbeat_sent, nullptr, 0);
                        break;
                    default:
                        break;   // the chart answers nothing else here
                }
                break;
            case State::Authenticating:
                switch (value) {
                    case Code::session_heartbeat_received:
                        silence_due_ = due(silence_interval_ * 1'000'000'000);
                        frame(Code::session_heartbeat_sent, nullptr, 0);
                        break;
                    default:
                        break;   // the chart answers nothing else here
                }
                break;
            case State::SignedOn:
                switch (value) {
                    case Code::session_logout_received:
                        silence_due_ = due(silence_interval_ * 1'000'000'000);
                        handler_.logout();
                        state_ = State::NotSignedOn;
                        break;
                    case Code::session_heartbeat_received:
                        silence_due_ = due(silence_interval_ * 1'000'000'000);
                        frame(Code::session_heartbeat_sent, nullptr, 0);
                        break;
                    default:
                        if (length <= body) break;   // a packet with no payload of its own says nothing
                        silence_due_ = due(silence_interval_ * 1'000'000'000);
                        handler_.message(std::string_view(packet, length));
                        break;
                }
                break;
            case State::Closed:
                break;   // nothing the chart answers here
        }
    }

    // A message that failed its check: what the chart does about it in this state.
    void on_unverified() {
        switch (state_) {
            case State::Unregistered: {
                protocol::box_sign_off_message reply{};
                reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
                reply.header.error_code.set(static_cast<status>(19031));
                seal(reinterpret_cast<const char*>(&reply), sizeof reply);
                handler_.ended();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::Registering: {
                protocol::box_sign_off_message reply{};
                reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
                reply.header.error_code.set(static_cast<status>(19031));
                seal(reinterpret_cast<const char*>(&reply), sizeof reply);
                handler_.ended();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::Registered: {
                protocol::box_sign_off_message reply{};
                reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
                reply.header.error_code.set(static_cast<status>(19031));
                seal(reinterpret_cast<const char*>(&reply), sizeof reply);
                handler_.ended();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::BoxSigningOn: {
                protocol::box_sign_off_message reply{};
                reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
                reply.header.error_code.set(static_cast<status>(19031));
                seal(reinterpret_cast<const char*>(&reply), sizeof reply);
                handler_.ended();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::NotSignedOn: {
                protocol::box_sign_off_message reply{};
                reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
                reply.header.error_code.set(static_cast<status>(19031));
                seal(reinterpret_cast<const char*>(&reply), sizeof reply);
                handler_.ended();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::Authenticating: {
                protocol::box_sign_off_message reply{};
                reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
                reply.header.error_code.set(static_cast<status>(19031));
                seal(reinterpret_cast<const char*>(&reply), sizeof reply);
                handler_.ended();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::SignedOn: {
                protocol::box_sign_off_message reply{};
                reply.fields.box_id.set(static_cast<std::remove_cvref_t<decltype(reply.fields.box_id.get().value())>>(box_id_));
                reply.header.error_code.set(static_cast<status>(19031));
                seal(reinterpret_cast<const char*>(&reply), sizeof reply);
                handler_.ended();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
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

    void registering(const protocol::secure_box_registration_request_in_message& request) {
        const auto refused = handler_.registration(request.fields.box_id.get().value());
        if (!refused) {
            frame(Code::registration_accepted, nullptr, 0);
            state_ = State::Registered;
            return;
        }
        if (refused) {
            frame(Code::registration_accepted, nullptr, 0, static_cast<status>(*refused));
            state_ = State::Unregistered;
            return;
        }
    }

    void box_signing_on(const protocol::box_sign_on_request_in_message& request) {
        const auto refused = handler_.box(request.fields.box_id.get().value(), request.fields.broker_id.get_trimmed().value(), request.fields.session_key.get_trimmed().value());
        if (!refused) {
            box_id_ = request.fields.box_id.get().value();
            protocol::box_sign_on_request_out_message reply{};
            reply.header.error_code.set(status{});
            reply.fields.box_id.set(request.fields.box_id.get().value());
            seal(reinterpret_cast<const char*>(&reply), sizeof reply);
            silence_due_ = due(silence_interval_ * 1'000'000'000);
            state_ = State::NotSignedOn;
            return;
        }
        if (refused) {
            protocol::box_sign_on_request_out_message reply{};
            reply.fields.box_id.set(request.fields.box_id.get().value());
            reply.header.error_code.set(*refused);
            seal(reinterpret_cast<const char*>(&reply), sizeof reply);
            state_ = State::Registered;
            return;
        }
    }

    void authenticating(const protocol::sign_on_request_in_message& request) {
        const auto refused = handler_.login(request.fields.user_id.get().value(), request.fields.password.get_trimmed().value());
        if (!refused) {
            protocol::sign_on_request_out_message reply{};
            reply.header.error_code.set(status{});
            reply.fields.user_id.set(request.fields.user_id.get().value());
            seal(reinterpret_cast<const char*>(&reply), sizeof reply);
            state_ = State::SignedOn;
            return;
        }
        if (refused) {
            frame(Code::login_accepted, nullptr, 0, static_cast<status>(*refused));
            state_ = State::NotSignedOn;
            return;
        }
    }

    // Timer.Silence, in whichever state answers it; dropped in any other.
    void fire_silence() {
        switch (state_) {
            case State::NotSignedOn: {
                handler_.silent();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::Authenticating: {
                handler_.silent();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            case State::SignedOn: {
                handler_.silent();
                silence_due_ = 0;
                state_ = State::Closed;
                break;
            }
            default:
                break;
        }
    }

    std::int64_t due(const std::int64_t wait_ns) const { return wait_ns > 0 ? now_ns_ + wait_ns : 0; }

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

    std::uint64_t box_id_ = 0;
    std::int64_t silence_interval_ = 60;
    Send send_;
    Handler& handler_;
    Clock clock_;
    std::int64_t now_ns_ = 0;   // the time the session last read its clock at
    std::int64_t silence_due_ = 0;   // when the timer Silence is due; 0 when it is not running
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
    State state_ = State::Unregistered;
};

}
