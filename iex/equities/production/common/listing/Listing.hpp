#pragma once

#include "protocols/ipc/IpcBus.hpp"
#include "run/Clock.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <optional>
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

// The market listing a security the venue trades and does not list: its primary listing market and the SIP. Each
// trading action - a halt, a volatility pause, a resumption - is one packet of the SIP's protocol
// (Nasdaq.Uqdf.Output.Utp.v4.1.a's Cross Sro Trading Action Message, 81 bytes), said when its time in the timeline comes or as an
// operator sends one on a port of its own (halt.sh). The venue's side reads each packet and asks the venue a Phase
// Request of the security, through its sequencer: halted or resumed, for the reason the venue gives. A packet that is
// no trading action, of a security it does not list, or of an action the venue takes as nothing is refused, saying
// which, and asks nothing. The timeline is the day's own, compressed as the venue's schedule compresses it; one
// operator at a time, a new one replacing the last; nothing here waits.
template <typename Emit>
class Listing {
public:
    explicit Listing(Emit emit) : emit_(std::move(emit)) {}

    ~Listing() {
        if (operator_ >= 0) ::close(operator_);
        if (listener_ >= 0) ::close(listener_);
    }

    Listing(const Listing&)            = delete;
    Listing& operator=(const Listing&) = delete;

    // Listen for an operator's trading actions on the port the venue's settings give; none where 0.
    void listen(int port) {
        if (port <= 0) return;
        listener_ = ::socket(AF_INET, SOCK_STREAM, 0);
        if (listener_ < 0) { std::printf("LISTING: no socket\n"); return; }
        int yes = 1;
        ::setsockopt(listener_, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
        sockaddr_in where{};
        where.sin_family      = AF_INET;
        where.sin_port        = htons(static_cast<std::uint16_t>(port));
        where.sin_addr.s_addr = htonl(INADDR_ANY);
        if (::bind(listener_, reinterpret_cast<sockaddr*>(&where), sizeof where) != 0 || ::listen(listener_, 1) != 0) {
            std::printf("LISTING: cannot listen on port %d\n", port);
            ::close(listener_);
            listener_ = -1;
            return;
        }
        ::fcntl(listener_, F_SETFL, ::fcntl(listener_, F_GETFL, 0) | O_NONBLOCK);
        std::printf("LISTING listening for trading actions on port %d\n", port);
    }

    // Say the timeline on the clock from now on. A component of its own starts the day's clock itself (starts_day);
    // beside the venue's schedule, which starts it, it does not.
    void serve(bool starts_day) {
        if (starts_day) sim::clock::start_day();
        serving_ = true;
    }

    // One pass: the next trading action of the timeline said where it is due, and what an operator sent taken.
    // False where nothing happened.
    bool step() {
        bool worked = false;
        if (serving_ && next_ < timeline.size() && sim::clock::day_ms() >= timeline[next_].due) {
            const Timed& due = timeline[next_++];
            take(frame(due.symbol, due.indicator, due.reason));
            worked = true;
        }
        return heard() || worked;
    }

    // How many trading actions it asked of the venue, and how many it refused.
    std::size_t asked() const { return asked_; }
    std::size_t refused() const { return refused_; }

private:
    static constexpr std::size_t packet_size = 81;

    // A trading action of the timeline: due so many milliseconds after the day starts, of a security, what, and the
    // listing market's reason.
    struct Timed {
        long long        due;
        std::string_view symbol;
        char             indicator;
        std::string_view reason;
    };
    static constexpr std::array<Timed, 8> timeline{
        Timed{ 30163, "ZJZZT", 'P', "LUDP" },   // 09:30:15.927226
        Timed{ 33240, "ZJZZT", 'T', "" },   // 09:35:15.927424
        Timed{ 33394, "ZJZZT", 'P', "LUDP" },   // 09:35:30.928285
        Timed{ 36471, "ZJZZT", 'T', "" },   // 09:40:30.928357
        Timed{ 36625, "ZJZZT", 'P', "LUDP" },   // 09:40:45.929254
        Timed{ 39702, "ZJZZT", 'T', "" },   // 09:45:45.929366
        Timed{ 39856, "ZJZZT", 'P', "LUDP" },   // 09:46:00.930260
        Timed{ 42933, "ZJZZT", 'T', "" }   // 09:51:00.930352
    };

    // What the venue makes of a trading action: the change it asks, and the reason it gives.
    struct Taken {
        sim::PhaseChange change;
        std::string_view reason;
    };
    static std::optional<Taken> taken(char indicator) {
        switch (indicator) {
            case 'H': return Taken{ sim::PhaseChange::Halt, "NA" };
            case 'P': return Taken{ sim::PhaseChange::Halt, "NA" };
            case 'T': return Taken{ sim::PhaseChange::Resume, "" };
            default: return std::nullopt;
        }
    }

    // The board the venue trades a security it lists on.
    static std::optional<sim::Board> board_of(std::string_view symbol) {
        if (symbol == "ZJZZT") return sim::Board::NonIexListed;
        return std::nullopt;
    }

    static void put_text(std::string& p, std::size_t at, std::size_t width, std::string_view text, char fill) {
        for (std::size_t i = 0; i < width; ++i) p[at + i] = i < text.size() ? text[i] : fill;
    }
    static void put_big(std::string& p, std::size_t at, std::size_t width, std::uint64_t value) {
        for (std::size_t i = 0; i < width; ++i) p[at + width - 1 - i] = static_cast<char>((value >> (8 * i)) & 0xff);
    }
    static void put_little(std::string& p, std::size_t at, std::size_t width, std::uint64_t value) {
        for (std::size_t i = 0; i < width; ++i) p[at + i] = static_cast<char>((value >> (8 * i)) & 0xff);
    }
    static std::uint64_t get_big(std::string_view p, std::size_t at, std::size_t width) {
        std::uint64_t value = 0;
        for (std::size_t i = 0; i < width; ++i) value = (value << 8) | static_cast<unsigned char>(p[at + i]);
        return value;
    }
    static std::uint64_t get_little(std::string_view p, std::size_t at, std::size_t width) {
        std::uint64_t value = 0;
        for (std::size_t i = 0; i < width; ++i) value |= static_cast<std::uint64_t>(static_cast<unsigned char>(p[at + i])) << (8 * i);
        return value;
    }
    static std::string padded(std::string_view text, std::size_t width, char fill) {
        std::string out(width, fill);
        for (std::size_t i = 0; i < width && i < text.size(); ++i) out[i] = text[i];
        return out;
    }
    static std::string_view trimmed(std::string_view text) {
        while (!text.empty() && (text.back() == ' ' || text.back() == '\0')) text.remove_suffix(1);
        return text;
    }

    // The listing market's side: a trading action, said as one packet of the SIP's protocol.
    std::string frame(std::string_view symbol, char indicator, std::string_view reason) {
        std::string p(packet_size, '\0');
        const auto now = sim::clock::now_nanos();
        ++sequence_;
        put_text(p, 0, 10, "", '\0');   // Session
        put_big(p, 10, 8, sequence_);   // Sequence Number
        put_big(p, 18, 2, std::uint64_t{1});   // Message Count
        put_big(p, 20, 2, std::uint64_t{59});   // Message Length
        put_text(p, 22, 1, "1", ' ');   // Version
        put_text(p, 23, 1, "A", ' ');   // Message Category
        put_text(p, 24, 1, "H", ' ');   // Administrative Message Type
        put_text(p, 25, 1, "Q", ' ');   // Market Center Originator
        put_text(p, 26, 1, "", ' ');   // Sub Market Center Id
        put_big(p, 27, 8, static_cast<std::uint64_t>(now));   // Sip Timestamp
        put_big(p, 35, 8, std::uint64_t{0});   // Timestamp 1
        put_big(p, 43, 8, std::uint64_t{0});   // Participant Token
        put_text(p, 51, 11, symbol, ' ');   // Symbol Long
        put_text(p, 62, 1, std::string_view(&indicator, 1), ' ');   // Trading Action State Indicator
        put_big(p, 63, 4, std::uint64_t{0});   // Trading Action Sequence Number
        put_big(p, 67, 8, static_cast<std::uint64_t>(now));   // Action Time
        put_text(p, 75, 6, reason, ' ');   // Reason For The Trading Action
        return p;
    }

    // The venue's side: a packet of the SIP's protocol read, and the venue asked what it makes of it.
    void take(std::string_view packet) {
        const bool trading_action = packet.size() == packet_size
            && get_big(packet, 18, 2) == 1U   // Message Count
            && get_big(packet, 20, 2) == 59U   // Message Length
            && packet.substr(22, 1) == padded("1", 1, ' ')   // Version
            && packet.substr(23, 1) == padded("A", 1, ' ')   // Message Category
            && packet.substr(24, 1) == padded("H", 1, ' ')   // Administrative Message Type
            && packet.substr(25, 1) == padded("Q", 1, ' ')   // Market Center Originator
            ;
        if (!trading_action) { refuse("a packet that is no trading action", ""); return; }
        const auto symbol = trimmed(packet.substr(51, 11));
        const char indicator = packet[62];
        const auto said = trimmed(packet.substr(75, 6));
        const auto board = board_of(symbol);
        if (!board) { refuse("a security it does not list", symbol); return; }
        const auto made = taken(indicator);
        if (!made) { refuse(indicator == 'Q' ? "a Quotation Resumption, which is not built" : "an action the venue takes as nothing", symbol); return; }
        sim::emit_phase_request(emit_, *board, made->change, made->reason, symbol);
        ++asked_;
        std::printf("LISTING: %c %.*s (%.*s) asked %s %.*s\n", indicator, static_cast<int>(symbol.size()), symbol.data(),
                    static_cast<int>(said.size()), said.data(), sim::phase_name(made->change), static_cast<int>(made->reason.size()), made->reason.data());
    }

    void refuse(const char* why, std::string_view symbol) {
        ++refused_;
        std::printf("LISTING: refused %s %.*s\n", why, static_cast<int>(symbol.size()), symbol.data());
    }

    // What an operator sent: a new one taken, its bytes read, and each whole packet taken. False where nothing came.
    bool heard() {
        if (listener_ < 0) return false;
        if (const int taken_now = ::accept(listener_, nullptr, nullptr); taken_now >= 0) {   // a new operator replaces the last
            if (operator_ >= 0) ::close(operator_);
            operator_ = taken_now;
            ::fcntl(operator_, F_SETFL, ::fcntl(operator_, F_GETFL, 0) | O_NONBLOCK);
            heard_.clear();
        }
        if (operator_ < 0) return false;
        char bytes[512];
        const auto got = ::recv(operator_, bytes, sizeof bytes, 0);
        if (got < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) return false;
        if (got <= 0) {   // gone
            ::close(operator_);
            operator_ = -1;
            return false;
        }
        heard_.append(bytes, static_cast<std::size_t>(got));
        while (heard_.size() >= packet_size) {
            take(std::string_view(heard_).substr(0, packet_size));
            heard_.erase(0, packet_size);
        }
        return true;
    }

    Emit          emit_;
    bool          serving_   = false;
    std::size_t   next_      = 0;    // the next trading action of the timeline
    std::uint64_t sequence_  = 0;    // the packets it has said
    int           listener_  = -1;   // the operator's port, where the settings give one
    int           operator_  = -1;   // the operator connected, or none
    std::string   heard_;            // what it sent of a packet not yet whole
    std::size_t   asked_     = 0;
    std::size_t   refused_   = 0;
};

}