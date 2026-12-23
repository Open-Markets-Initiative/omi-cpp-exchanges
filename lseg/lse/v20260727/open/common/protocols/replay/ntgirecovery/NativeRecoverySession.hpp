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
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/LogonMessage.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/LogonReplyMessage.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/structs/MessageHeader.hpp"

namespace sim::replay::ntgirecovery::nativerecovery {

namespace protocol = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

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
using code = typename wire_code<std::remove_cvref_t<decltype(std::declval<const protocol::message_header&>().message_type.get().value())>>::type;

// Packet type codes, as the branch rules of Lseg.Millennium.NativeTradingGatewayRecovery.Ntgi.v21.3 select them.
// One flat set, because the same struct is read from both ends: a client reading a
// code called "received" would be reading the server's word for what it sends.
struct Code {
    static constexpr code login_request = static_cast<code>('A');
    static constexpr code login_accepted = static_cast<code>('B');
    static constexpr code session_logout_received = static_cast<code>('5');
    static constexpr code session_heartbeat_received = static_cast<code>('0');
    static constexpr code session_heartbeat_sent = static_cast<code>('0');
    static constexpr code session_logout_sent = static_cast<code>('5');
};

// The outcome a refused request reports, as the model types it.
using status = std::remove_cvref_t<decltype(std::declval<const protocol::logon_reply_message&>().fields.reject_code.get().value())>;

// The states this connection rests in, as the chart names them.
enum class State { NotLoggedOn, Authenticating, LoggedOn };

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
// login(username, password)
// message(packet)
// logout()
// finished()
// silent()
template <typename Send, typename Handler, typename Clock = SessionClock>
class Session {
public:
    Session(Send send, Handler& handler, Clock clock = {})
        : send_(send), handler_(handler), clock_(clock) {}

    bool logged_on() const { return state_ == State::LoggedOn; }

    void message(const char* message, std::size_t length) {
        if (state_ != State::LoggedOn) return;
        now_ns_ = clock_();
        send_(message, length);
        beat_due_ = due(heartbeat_interval_ * 1'000'000'000);
        finish_due_ = due(finish_interval_ * 1'000'000'000);
    }
    void logout() {
        if (state_ != State::LoggedOn) return;
        now_ns_ = clock_();
        frame(Code::session_logout_sent, nullptr, 0);
        state_ = State::NotLoggedOn;
    }

    // Bytes read from the other end: each whole packet is handled as it completes.
    void on_bytes(const char* data, std::size_t length) {
        now_ns_ = clock_();
        buffer_.append(data, length);
        std::size_t at = 0;
        while (buffer_.size() - at >= sizeof(protocol::message_header)) {
            const auto* header = protocol::message_header::parse(reinterpret_cast<const std::byte*>(buffer_.data() + at));
            const std::size_t whole = header->message_length.get().value() + 3;
            if (whole < sizeof(protocol::message_header)) {
                // A frame shorter than its own header: nothing after it on this connection can be found.
                buffer_.clear();
                return;
            }
            if (buffer_.size() - at < whole) break;
            on_packet(static_cast<code>(header->message_type.get().value()), buffer_.data() + at, whole);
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
            for (std::int64_t* timer : {&beat_due_, &silence_due_, &finish_due_}) {
                if (*timer != 0 && *timer <= now_ns_ && (due == nullptr || *timer < *due)) due = timer;
            }
            if (due == nullptr) return;
            *due = 0;
            if (due == &beat_due_) fire_heartbeat();
            else if (due == &silence_due_) fire_silence();
            else if (due == &finish_due_) fire_finished();
        }
    }


private:
    // A packet from the other end, answered by what the chart allows in this state.
    void on_packet(code value, const char* packet, std::size_t length) {
        const std::size_t body = sizeof(protocol::message_header);
        switch (state_) {
            case State::NotLoggedOn:
                switch (value) {
                    case Code::login_request:
                        if (length >= sizeof(protocol::logon_message)) authenticating(*protocol::logon_message::parse(reinterpret_cast<const std::byte*>(packet)));
                        break;
                    default:
                        break;   // the chart answers nothing else here
                }
                break;
            case State::Authenticating:
                break;   // nothing the chart answers here
            case State::LoggedOn:
                switch (value) {
                    case Code::session_logout_received:
                        handler_.logout();
                        state_ = State::NotLoggedOn;
                        break;
                    case Code::session_heartbeat_received:
                        silence_due_ = due(silence_interval_ * 1'000'000'000);
                        break;
                    default:
                        if (length <= body) break;   // a packet with no payload of its own says nothing
                        handler_.message(std::string_view(packet, length));
                        silence_due_ = due(silence_interval_ * 1'000'000'000);
                        break;
                }
                break;
        }
    }

    void authenticating(const protocol::logon_message& request) {
        const auto refused = handler_.login(request.fields.user_name.get_trimmed().value(), request.fields.password.get_trimmed().value());
        if (!refused) {
            protocol::logon_reply_message reply{};
            reply.fields.reject_code.set(static_cast<status>(0));
            send_(reinterpret_cast<const char*>(&reply), sizeof reply);
            beat_due_ = due(heartbeat_interval_ * 1'000'000'000);
            silence_due_ = due(silence_interval_ * 1'000'000'000);
            state_ = State::LoggedOn;
            return;
        }
        if (refused) {
            protocol::logon_reply_message reply{};
            reply.fields.reject_code.set(*refused);
            send_(reinterpret_cast<const char*>(&reply), sizeof reply);
            state_ = State::NotLoggedOn;
            return;
        }
    }

    // Timer.Heartbeat, in whichever state answers it; dropped in any other.
    void fire_heartbeat() {
        switch (state_) {
            case State::LoggedOn: {
                frame(Code::session_heartbeat_sent, nullptr, 0);
                beat_due_ = due(heartbeat_interval_ * 1'000'000'000);
                break;
            }
            default:
                break;
        }
    }

    // Timer.Silence, in whichever state answers it; dropped in any other.
    void fire_silence() {
        switch (state_) {
            case State::LoggedOn: {
                frame(Code::session_logout_sent, nullptr, 0);
                handler_.silent();
                state_ = State::NotLoggedOn;
                break;
            }
            default:
                break;
        }
    }

    // Timer.Finished, in whichever state answers it; dropped in any other.
    void fire_finished() {
        switch (state_) {
            case State::LoggedOn: {
                handler_.finished();
                state_ = State::NotLoggedOn;
                break;
            }
            default:
                break;
        }
    }

    std::int64_t due(const std::int64_t wait_ns) const { return wait_ns > 0 ? now_ns_ + wait_ns : 0; }

    // One packet out: its header, then its payload.
    void frame(code value, const char* payload, std::size_t length) {
        protocol::message_header header{};
        header.start_of_message.set(static_cast<std::remove_cvref_t<decltype(header.start_of_message.get().value())>>(2));
        header.message_length.set(static_cast<std::uint16_t>(sizeof(protocol::message_header) + length - 3));
        header.message_type.set(static_cast<std::remove_cvref_t<decltype(header.message_type.get().value())>>(value));
        std::string packet(reinterpret_cast<const char*>(&header), sizeof header);
        if (length > 0) packet.append(payload, length);
        send_(packet.data(), packet.size());
    }

    std::int64_t heartbeat_interval_ = 3;
    std::int64_t silence_interval_ = 15;
    std::int64_t finish_interval_ = 15;
    Send send_;
    Handler& handler_;
    Clock clock_;
    std::int64_t now_ns_ = 0;   // the time the session last read its clock at
    std::int64_t beat_due_ = 0;   // when the timer Beat is due; 0 when it is not running
    std::int64_t silence_due_ = 0;   // when the timer Silence is due; 0 when it is not running
    std::int64_t finish_due_ = 0;   // when the timer Finish is due; 0 when it is not running
    std::string buffer_;
    State state_ = State::NotLoggedOn;
};

}
