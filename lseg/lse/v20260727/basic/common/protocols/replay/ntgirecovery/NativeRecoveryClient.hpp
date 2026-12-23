#pragma once

#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include "NativeRecoverySession.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/HeartbeatMessage.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/LogoutMessage.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/LogonMessage.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/LogonReplyMessage.hpp"

namespace sim::replay::ntgirecovery::nativerecovery {

// The states the client rests in, as its chart names them.
enum class ClientState { NotLoggedIn, LoggingIn, LoggedIn };

// The time a client's timers wait by, in nanoseconds: a steady clock, since a timer waits
// an interval and no interval should move when the wall clock does.
struct ClientClock {
    std::int64_t operator()() const {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }
};

// The client side of a session: log in, send requests, read the venue's answers.
// Send:    callable(const char*, std::size_t) writing to the venue
// Clock:   callable() telling the time in nanoseconds, which its timers wait by
// Handler: what the client tells the service:
// rejected(status)
// accepted(status)
// message(packet)
// ended()
template <typename Send, typename Handler, typename Clock = ClientClock>
class Client {
public:
    Client(Send send, Handler& handler, Clock clock = {}) : send_(send), handler_(handler), clock_(clock) {}

    bool not_logged_in() const { return state_ == ClientState::NotLoggedIn; }
    bool logging_in() const { return state_ == ClientState::LoggingIn; }
    bool logged_in() const { return state_ == ClientState::LoggedIn; }

    void unsequenced(const char* message, std::size_t length) {
        now_ns_ = clock_();
        const bool outer = busy_;
        busy_ = true;
        send_(message, length);
        if (!outer) drain();
    }
    void heartbeat() {
        now_ns_ = clock_();
        const bool outer = busy_;
        busy_ = true;
        frame(static_cast<code>('0'), nullptr, 0);
        if (!outer) drain();
    }
    void logout() {
        now_ns_ = clock_();
        const bool outer = busy_;
        busy_ = true;
        frame(static_cast<code>('5'), nullptr, 0);
        state_ = ClientState::NotLoggedIn;
        if (!outer) drain();
    }
    void login(std::string_view username = {}, std::string_view password = {}) {
        now_ns_ = clock_();
        const bool outer = busy_;
        busy_ = true;
        {
            protocol::logon_message out{};
            out.fields.user_name.set(username);
            out.fields.password.set(password);
            send_(reinterpret_cast<const char*>(&out), sizeof out);
        }
        state_ = ClientState::LoggingIn;
        if (!outer) drain();
    }

    // The time now: every timer due by it fires, the earliest first, and two due together in
    // the order the chart starts them. Called as often as the owner can; a timer fires late by
    // as long as the owner leaves between calls.
    void tick() {
        now_ns_ = clock_();
        const bool outer = busy_;
        busy_ = true;
        for (;;) {
            std::int64_t* due = nullptr;
            for (std::int64_t* timer : {&beat_due_, &silence_due_}) {
                if (*timer != 0 && *timer <= now_ns_ && (due == nullptr || *timer < *due)) due = timer;
            }
            if (due == nullptr) break;
            *due = 0;
            if (due == &beat_due_) fire_heartbeat();
            else if (due == &silence_due_) fire_silence();
        }
        if (!outer) drain();
    }

    // Bytes read from the venue. Each is handled once the client has finished the transition
    // it is in: a venue answering on the same thread - a replay read in process - answers before
    // the client has entered the state its answer belongs to, and a statechart takes one event
    // at a time.
    void on_bytes(const char* data, std::size_t length) {
        now_ns_ = clock_();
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
            while (buffer_.size() - at >= sizeof(protocol::message_header)) {
                const auto* header = protocol::message_header::parse(reinterpret_cast<const std::byte*>(buffer_.data() + at));
                const std::size_t whole = header->message_length.get().value() + 3;
                if (whole < sizeof(protocol::message_header)) {
                    // A frame shorter than its own header: nothing after it on this connection can be found.
                    buffer_.clear();
                    pending_.clear();
                    break;
                }
                if (buffer_.size() - at < whole) break;
                on_packet(static_cast<code>(header->message_type.get().value()), buffer_.data() + at, whole);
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
            case ClientState::NotLoggedIn:
                break;   // nothing the chart answers here
            case ClientState::LoggingIn:
                switch (value) {
                    case static_cast<code>('B'): {
                        if (length < sizeof(protocol::logon_reply_message)) break;
                        const auto& reply = *protocol::logon_reply_message::parse(reinterpret_cast<const std::byte*>(packet));
                        if (reply.fields.reject_code.get().value() != static_cast<std::remove_cvref_t<decltype(reply.fields.reject_code.get().value())>>(0)) {
                            handler_.rejected(reply.fields.reject_code.get().value());
                            state_ = ClientState::NotLoggedIn;
                            break;
                        }
                        {
                            handler_.accepted(reply.fields.reject_code.get().value());
                            beat_due_ = due(heartbeat_interval_ * 1'000'000'000);
                            silence_due_ = due(silence_interval_ * 1'000'000'000);
                            state_ = ClientState::LoggedIn;
                            break;
                        }
                    }
                    default: {
                        break;   // heartbeats and anything else the client need not answer
                    }
                }
                break;
            case ClientState::LoggedIn:
                switch (value) {
                    case static_cast<code>('5'): {
                        {
                            handler_.ended();
                            state_ = ClientState::NotLoggedIn;
                            break;
                        }
                    }
                    case static_cast<code>('0'): {
                        {
                            silence_due_ = due(silence_interval_ * 1'000'000'000);
                            break;
                        }
                    }
                    default: {
                        if (length <= sizeof(protocol::message_header)) break;   // a packet with no payload of its own says nothing
                        {
                            handler_.message(std::string_view(packet, length));
                            silence_due_ = due(silence_interval_ * 1'000'000'000);
                            break;
                        }
                    }
                }
                break;
        }
    }

    // Timer.Heartbeat, in whichever state answers it; dropped in any other.
    void fire_heartbeat() {
        switch (state_) {
            case ClientState::LoggedIn: {
                frame(static_cast<code>('0'), nullptr, 0);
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
            case ClientState::LoggedIn: {
                frame(static_cast<code>('5'), nullptr, 0);
                handler_.ended();
                state_ = ClientState::NotLoggedIn;
                break;
            }
            default:
                break;
        }
    }

    std::int64_t due(const std::int64_t wait_ns) const { return wait_ns > 0 ? now_ns_ + wait_ns : 0; }

    // One packet to the venue: its header, then its payload.
    void frame(code value, const char* payload, std::size_t length) {
        protocol::message_header header{};
        header.start_of_message.set(static_cast<std::remove_cvref_t<decltype(header.start_of_message.get().value())>>(2));
        header.message_length.set(static_cast<std::uint16_t>(sizeof(protocol::message_header) + length - 3));
        header.message_type.set(static_cast<std::remove_cvref_t<decltype(header.message_type.get().value())>>(value));
        std::string packet(reinterpret_cast<const char*>(&header), sizeof header);
        if (length > 0) packet.append(payload, length);
        send_(packet.data(), packet.size());
    }

    Send send_;
    Handler& handler_;
    Clock clock_;
    std::int64_t now_ns_ = 0;   // the time the client last read its clock at
    std::string buffer_;
    std::string pending_;
    bool busy_ = false;
    std::int64_t heartbeat_interval_ = 3;   // seconds
    std::int64_t silence_interval_ = 15;   // seconds
    std::int64_t beat_due_ = 0;   // when the timer Beat is due; 0 when it is not running
    std::int64_t silence_due_ = 0;   // when the timer Silence is due; 0 when it is not running
    ClientState state_ = ClientState::NotLoggedIn;
};

}
