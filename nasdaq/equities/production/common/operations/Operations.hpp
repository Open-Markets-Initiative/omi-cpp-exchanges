#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>

namespace sim::components {

// The venue's market operations as a component: what its supervisor asks - a person, speaking the supervisor's
// protocol (Nasdaq.NsmEquities.Supervisor.Ipc.v2026) on a port of its own - put in order with the orders bound for the
// engines, as the venue's own Break Trade, and the supervisor answered. Market control runs apart from matching, as
// real venues run it: an operator's action reaches the engines through their sequencers, as an order does.
//
// Each request is framed as the venue's Ipc frames a message: a two-byte little-endian length of the bytes after it,
// then a one-character type. A Break Trade ('B') names a match - its number as the venue told its
// fills - and a reason, one of break_reasons; it is asked of the venue and answered Asked ('A'), naming the match.
// An Adjust Schedule ('S') moves a change of the venue's schedule not yet made, or holds it, and is
// answered Asked naming no match; a change the schedule does not make is refused ('C').
// A Make Change ('C') makes a change of phase now, of one security's day or of every day, for a reason, and is
// answered Asked naming no match; a change the venue's Ipc codes none of is refused ('C').
// A Withdraw Orders ('w') withdraws resting orders - one order, an orderbook's or a firm's - and each is answered Asked naming no match.
// A Switch Over ('W') switches the hot standby of the engine at the place it names in, and is
// answered Asked naming that place.
// Anything else is answered Refused ('R'), naming the match where it could be read and why: a type no
// request ('U'), a reason the venue breaks for none of ('R'), a length not its type's ('M'). The engine says the
// Trade Broken, or refuses a number it gave no match. One supervisor at a time, a new one replacing the last; nothing
// here waits. It listens on every interface, as a link does: on a container network the supervisor is elsewhere.
template <typename Emit>
class Operations {
public:
    explicit Operations(Emit emit) : emit_(std::move(emit)) {}

    ~Operations() {
        if (supervisor_ >= 0) ::close(supervisor_);
        if (listener_ >= 0) ::close(listener_);
    }

    Operations(const Operations&)            = delete;
    Operations& operator=(const Operations&) = delete;

    // Listen for the supervisor on the port the venue's settings give; none where 0.
    void supervise(int port) {
        if (port <= 0) return;
        listener_ = ::socket(AF_INET, SOCK_STREAM, 0);
        if (listener_ < 0) { std::printf("OPERATIONS: no socket\n"); return; }
        int yes = 1;
        ::setsockopt(listener_, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
        sockaddr_in where{};
        where.sin_family      = AF_INET;
        where.sin_port        = htons(static_cast<std::uint16_t>(port));
        where.sin_addr.s_addr = htonl(INADDR_ANY);
        if (::bind(listener_, reinterpret_cast<sockaddr*>(&where), sizeof where) != 0 || ::listen(listener_, 1) != 0) {
            std::printf("OPERATIONS: cannot listen on port %d\n", port);
            ::close(listener_);
            listener_ = -1;
            return;
        }
        ::fcntl(listener_, F_SETFL, ::fcntl(listener_, F_GETFL, 0) | O_NONBLOCK);
        std::printf("OPERATIONS listening for the supervisor on port %d\n", port);
    }

    // One pass: a supervisor newly connected taken, what it sent read, and each whole request it holds answered.
    // False where nothing came.
    bool step() {
        if (listener_ < 0) return false;
        if (const int taken = ::accept(listener_, nullptr, nullptr); taken >= 0) {   // a new supervisor replaces the last
            if (supervisor_ >= 0) ::close(supervisor_);
            supervisor_ = taken;
            ::fcntl(supervisor_, F_SETFL, ::fcntl(supervisor_, F_GETFL, 0) | O_NONBLOCK);
            heard_.clear();
        }
        if (supervisor_ < 0) return false;
        char bytes[512];
        const auto got = ::recv(supervisor_, bytes, sizeof bytes, 0);
        if (got < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) return false;
        if (got <= 0) {   // gone
            ::close(supervisor_);
            supervisor_ = -1;
            return false;
        }
        heard_.append(bytes, static_cast<std::size_t>(got));
        while (heard_.size() >= header) {
            const std::size_t length = static_cast<unsigned char>(heard_[0]) | (static_cast<std::size_t>(static_cast<unsigned char>(heard_[1])) << 8);
            if (length == 0 || length > longest) {   // no request is so long, or holds no type: nothing after it can be framed
                refuse(0, malformed);
                heard_.clear();
                break;
            }
            if (heard_.size() < 2 + length) break;
            request(heard_[2], std::string_view(heard_).substr(header, length - 1));
            heard_.erase(0, 2 + length);
        }
        return true;
    }

    // How many requests it asked of the venue, and how many it refused.
    std::size_t asked() const { return asked_; }
    std::size_t refused() const { return refused_; }

private:
    static constexpr std::size_t header  = 3;     // the length's two bytes and the type
    static constexpr std::size_t longest = 4096;  // no request is longer

    static constexpr char break_trade = 'B';
    static constexpr char asked_type  = 'A';
    static constexpr char refused_type = 'R';
    static constexpr std::size_t break_trade_size = 9;   // after its type: the match's number, then the reason

    static constexpr char unknown_request = 'U';
    static constexpr char unknown_reason  = 'R';
    static constexpr char malformed       = 'M';
    static constexpr char adjust_schedule = 'S';
    static constexpr std::size_t adjust_schedule_size = 13;   // after its type: the change's code, then when it is due, then the security
    static constexpr char unknown_change = 'C';

    // The changes the venue's schedule makes, by their codes in its Ipc: the only ones an adjustment may name.
    static constexpr std::string_view scheduled = "PHIKJOWRQLXFCAE";

    // An operator's adjustment of the schedule: the change named, moved to `due` seconds after the day starts or held,
    // in the day of the security it names, or in every day where it names none,
    // asked of each engine's sequencer, which holds the schedule, and answered Asked naming no match. A change the
    // schedule does not make is refused; the sequencer says, and makes nothing of, one it has already made.
    void adjust(std::string_view body) {
        if (body.size() != adjust_schedule_size) { refuse(0, malformed); return; }
        const char change = body[0];
        std::uint32_t due = 0;
        for (std::size_t at = 0; at < 4; ++at) due |= static_cast<std::uint32_t>(static_cast<unsigned char>(body[1 + at])) << (8 * at);
        if (scheduled.find(change) == std::string_view::npos) { refuse(0, unknown_change); return; }
        sim::emit_adjust_schedule(emit_, change, due, stated(body.substr(5, 8)));
        ++asked_;
        answer(asked_type, 0, nullptr);
    }
    static constexpr char make_change = 'C';
    static constexpr std::size_t make_change_size = 13;   // after its type: the change's code, the reason, then the security

    // An operator's change of phase made now: the change the venue's Ipc codes body[0], for the reason after it - none
    // where blank - in the day of the one security it names, or in every day where it names none; asked of each engine's
    // sequencer, whose schedule makes it as it makes its own changes, and answered Asked naming no match. A change the
    // venue's Ipc codes none of is refused; what a day makes of a change its phase does not take is the day's.
    void make(std::string_view body) {
        if (body.size() != make_change_size) { refuse(0, malformed); return; }
        const char change = body[0];
        if (!sim::phase_change(change)) { refuse(0, unknown_change); return; }
        sim::emit_make_change(emit_, change, stated(body.substr(1, 4)), stated(body.substr(5, 8)));
        ++asked_;
        answer(asked_type, 0, nullptr);
    }
    // Text a request holds - a security's symbol, a reason - without the spaces it is padded with; none where blank.
    static std::string_view stated(std::string_view text) {
        while (!text.empty() && (text.back() == ' ' || text.back() == '\0')) text.remove_suffix(1);
        return text;
    }
    static constexpr char withdraw_orders = 'w';
    static constexpr std::size_t withdraw_orders_size = 16;   // after its type: the order, the orderbook

    // An exchange's own withdrawal of resting orders: the order, the orderbook and the firm it names - each none where 0
    // or blank - asked of the venue, and answered Asked naming no match. The engine says each order it withdraws.
    void withdraw(std::string_view body) {
        if (body.size() != withdraw_orders_size) { refuse(0, malformed); return; }
        std::uint64_t order = 0;
        for (std::size_t at = 0; at < 8; ++at) order |= static_cast<std::uint64_t>(static_cast<unsigned char>(body[at])) << (8 * at);
        const std::string_view instrument = trimmed(body.substr(8, 8));
        sim::emit_withdraw_orders(emit_, order, instrument);
        ++asked_;
        answer(asked_type, 0, nullptr);
    }

    // A firm as a request writes it, without the spaces it is padded with.
    static std::string_view trimmed(std::string_view text) {
        while (!text.empty() && (text.back() == ' ' || text.back() == '\0')) text.remove_suffix(1);
        return text;
    }
    static constexpr char switch_over = 'W';
    static constexpr std::size_t switch_over_size = 1;   // after its type: the engine's place

    // An operator's switch of an engine's hot standby in: the engine named by its place among the venue's engines,
    // counted from 1, asked of the outbound sequencer, which from the next output of that engine it has not passed on
    // passes on its standby's. Answered Asked naming the engine's place where a Break Trade's names its match
    // (JUDGEMENT: the supervisor's answers hold a match's number, and a switch names none). A place the venue composes
    // no engine at is refused as a request it does not take.
    void switch_over_to(std::string_view body) {
        if (body.size() != switch_over_size) { refuse(0, malformed); return; }
        const auto engine = static_cast<std::size_t>(static_cast<unsigned char>(body[0]));
        if (engine == 0 || engine > sim::engines) { refuse(engine, unknown_request); return; }
        sim::emit_switch_over(emit_, static_cast<std::uint8_t>(engine));
        ++asked_;
        answer(asked_type, engine, nullptr);
    }

    // One request the supervisor sent, by its type and the bytes after it: asked of the venue, or refused.
    void request(char type, std::string_view body) {
        if (type == adjust_schedule) { adjust(body); return; }
        if (type == make_change) { make(body); return; }
        if (type == withdraw_orders) { withdraw(body); return; }
        if (type == switch_over) { switch_over_to(body); return; }
        if (type != break_trade) { refuse(0, unknown_request); return; }
        if (body.size() != break_trade_size) { refuse(0, malformed); return; }
        std::uint64_t match = 0;
        for (std::size_t at = 0; at < 8; ++at) match |= static_cast<std::uint64_t>(static_cast<unsigned char>(body[at])) << (8 * at);
        const char reason = body[8];
        if (sim::break_reasons.find(reason) == std::string_view::npos) { refuse(match, unknown_reason); return; }
        sim::emit_break_trade(emit_, match, reason);
        ++asked_;
        answer(asked_type, match, nullptr);
    }

    void refuse(std::uint64_t match, char why) {
        ++refused_;
        answer(refused_type, match, &why);
    }

    // An answer, framed as a request is: Asked naming the match, or Refused naming it and why.
    void answer(char type, std::uint64_t match, const char* why) const {
        char frame[header + 9];
        const std::size_t length = 1 + 8 + (why ? 1 : 0);
        frame[0] = static_cast<char>(length & 0xff);
        frame[1] = static_cast<char>(length >> 8);
        frame[2] = type;
        for (std::size_t at = 0; at < 8; ++at) frame[header + at] = static_cast<char>((match >> (8 * at)) & 0xff);
        if (why) frame[header + 8] = *why;
        (void)::send(supervisor_, frame, 2 + length, MSG_NOSIGNAL);
    }

    Emit        emit_;
    int         listener_   = -1;   // the supervisor's port, where the settings give one
    int         supervisor_ = -1;   // the supervisor connected, or none
    std::string heard_;             // what it sent of a request not yet whole
    std::size_t asked_   = 0;
    std::size_t refused_ = 0;
};

}