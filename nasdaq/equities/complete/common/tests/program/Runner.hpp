#pragma once

#include <algorithm>
#include <cerrno>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <set>
#include <string>
#include <string_view>
#include <thread>
#include <vector>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#include "SimulatorConfiguration.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnterOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/DisableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/AccountQueryMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderAcceptedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/DisableOrderEntryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnableOrderEntryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/AccountQueryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/session/SequencedDataPacket.hpp"
#include "protocols/orderentry/SoupBinClient.hpp"
#include "protocols/replay/totalviewtcp/SoupBinClient.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/AddOrderNoMpidAttributionMessage.hpp"

#include "Settings.hpp"

namespace entry = ::nasdaq::nsmequities::orders::ouch::v5_0;
namespace totalview_ns = ::nasdaq::nsmequities::totalview::itch::v5_0_2026;

// The flow client of Nasdaq.NsmEquities.Equities.Complete.Exchange: each path of its published flows from edge to edge, taken against the
// venue running - its System or Distributed kind, or Production in Docker - from outside it. It logs in as its own
// client, TESTER, at the gateway its client names, and hears the feed through its replay; for each path it sends what
// the path enters with, hears that the venue answers and publishes what the path says it does at its edge, and that
// it says none of what the path never says; every order it rests it cancels before it goes, so a run leaves the book
// as it found it. What it enters is an order asking for nothing more: a buy of a round lot of the venue's first
// instrument at its reference less 10% on its tick (JUDGEMENT), 9000 as the wire holds it, which nothing crosses.

namespace program {

// A connection to the venue, made here rather than generated: the venue's own code dials only its links, which frame
// what they carry. Nagle is off, as on every socket of the venue's (TCP_NODELAY).
struct Connection {
    int fd = -1;

    bool dial(const std::string& host, unsigned short port) {
        addrinfo wanted{};
        wanted.ai_family = AF_INET;
        wanted.ai_socktype = SOCK_STREAM;
        addrinfo* found = nullptr;
        if (::getaddrinfo(host.c_str(), std::to_string(port).c_str(), &wanted, &found) != 0 || found == nullptr) { return false; }
        fd = ::socket(AF_INET, SOCK_STREAM, 0);
        const bool joined = fd >= 0 && ::connect(fd, found->ai_addr, found->ai_addrlen) == 0;
        ::freeaddrinfo(found);
        if (!joined) { if (fd >= 0) { ::close(fd); } fd = -1; return false; }
        int yes = 1;
        ::setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof yes);
        ::fcntl(fd, F_SETFL, ::fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
        return true;
    }

    void write(const char* bytes, std::size_t length) {
        while (length > 0 && fd >= 0) {
            const auto sent = ::send(fd, bytes, length, MSG_NOSIGNAL);
            if (sent < 0) {
                if (errno == EAGAIN || errno == EWOULDBLOCK) { pollfd out{ fd, POLLOUT, 0 }; ::poll(&out, 1, 100); continue; }
                ::close(fd); fd = -1; return;
            }
            bytes += sent;
            length -= static_cast<std::size_t>(sent);
        }
    }

    // What arrived, handed on as it came.
    template <typename Take>
    void read(Take&& take) {
        char buffer[65536];
        for (;;) {
            const auto got = fd < 0 ? -1 : ::recv(fd, buffer, sizeof buffer, 0);
            if (got > 0) { take(buffer, static_cast<std::size_t>(got)); continue; }
            return;
        }
    }

    ~Connection() { if (fd >= 0) { ::close(fd); } }
};

// What a session's client was told: each message whole, header and all, as its handler is handed it.
struct Heard {
    std::vector<std::string> messages;
    bool admitted = false;
    bool refused = false;
    void accepted(auto, auto) { admitted = true; }
    void rejected(auto) { refused = true; }
    void ended() {}
    void silent() {}
    void message(std::string_view packet) { messages.emplace_back(packet); }
};

// The messages heard from a place on, of a kind and the client's own.
template <typename Kind, typename Ours>
std::vector<std::string> said(const std::vector<std::string>& heard, std::size_t from, Kind is, Ours ours) {
    std::vector<std::string> kept;
    for (std::size_t at = from; at < heard.size(); ++at) {
        if (is(heard[at]) && ours(heard[at])) { kept.push_back(heard[at]); }
    }
    return kept;
}

inline int failed = 0;
inline int passed = 0;

inline void say(const char* path, bool held, const std::string& why) {
    if (held) { ++passed; std::printf("PASS  %s\n", path); }
    else { ++failed; std::printf("FAIL  %s - %s\n", path, why.c_str()); }
}

}
namespace program {

// The client's run, from its options.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;
        const auto wait = [](int milliseconds) { return std::chrono::steady_clock::now() + std::chrono::milliseconds(milliseconds); };

        // TESTER's session at its gateway, gatewayrequests.
        Connection entry_link;
        if (!entry_link.dial(cfg.order_entry.host, cfg.gatewayrequests_port)) { std::printf("FAIL  no connection to gatewayrequests\n"); return 2; }
        Heard entry_heard;
        auto entry_send = [&](const char* b, std::size_t n) { entry_link.write(b, n); };
        sim::orderentry::soupbin::Client<decltype(entry_send), Heard> entry_session(entry_send, entry_heard);
        entry_session.login("TESTER", "tester0000");
        // TotalView, live, through its replay TotalViewTcp.
        Connection feed_link;
        if (!feed_link.dial(cfg.totalviewtcp_replay_host, cfg.totalviewtcp_replay_port)) { std::printf("FAIL  no connection to TotalViewTcp\n"); return 2; }
        Heard feed_heard;
        auto feed_send = [&](const char* b, std::size_t n) { feed_link.write(b, n); };
        sim::replay::totalviewtcp::soupbin::Client<decltype(feed_send), Heard> feed_session(feed_send, feed_heard);
        feed_session.login("TESTER", "tester0000", {}, 1);   // from the day's first message
        // Everything either session was sent, read until the moment given or until what is waited for holds.
        const auto pump = [&](std::chrono::steady_clock::time_point until, const std::function<bool()>& done) {
            while (std::chrono::steady_clock::now() < until && !done()) {
                entry_link.read([&](const char* b, std::size_t n) { entry_session.on_bytes(b, n); });
                entry_session.tick();
                feed_link.read([&](const char* b, std::size_t n) { feed_session.on_bytes(b, n); });
                feed_session.tick();
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        };
        pump(wait(10000), [&] { return entry_heard.admitted && feed_heard.admitted; });
        if (!entry_heard.admitted) { std::printf("FAIL  TESTER was not let in at gatewayrequests\n"); return 2; }
        if (!feed_heard.admitted) { std::printf("FAIL  TESTER was not let in at TotalViewTcp\n"); return 2; }

        // The references the client numbers its orders by start high: a gateway numbers every session's together, and an
        // order whose reference is not above the last it heard is taken for a retransmission (JUDGEMENT: a million).
        std::uint64_t next_reference = 1000000;
        std::set<std::uint64_t> resting;
        std::set<std::uint64_t> mine;   // every reference the client numbered an order or a request by
        std::set<std::uint64_t> feed_ours;   // what the feed numbers the client's orders by, as it said them
        const std::int64_t passive = 9000;   // JUDGEMENT: the instrument's reference less 10%, on its tick
        const auto send_body = [&](const auto& m) {
            const auto* bytes = reinterpret_cast<const char*>(&m) + sizeof(entry::client_packet_header);
            entry_session.unsequenced(bytes, m.header.packet_length.get().value() + 2 - sizeof(entry::client_packet_header));
        };
        const auto enter = [&]() {
            const std::uint64_t reference = next_reference++;
            entry::enter_order_message m{};
            m.fields.user_ref_num.set(reference);
            m.fields.symbol.set(std::string_view{"ZVZZT"});
            m.fields.side.set(static_cast<std::remove_cvref_t<decltype(m.fields.side.get().value())>>('B'));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(passive));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>('0'));   // session
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('Y'));   // displayed
            m.fields.cross_type.set(static_cast<std::remove_cvref_t<decltype(m.fields.cross_type.get().value())>>('N'));   // continuous
            send_body(m);
            resting.insert(reference);
            mine.insert(reference);
            return reference;
        };

        // The feed's messages, each as TotalView lays it out: what its replay's session was told, less its session's header,
        // with the 2 byte(s) before its kind the session's packet says instead put back as zero.
        std::vector<std::string> feed_messages;
        const auto feed_read = [&] {
            const std::size_t header = sizeof(sim::replay::totalviewtcp::soupbin::protocol::server_packet_header);
            for (std::size_t at = feed_messages.size(); at < feed_heard.messages.size(); ++at) {
                feed_messages.push_back(feed_heard.messages[at].size() > header ? std::string(2, '\0') + feed_heard.messages[at].substr(header) : std::string{});
                const std::string& m = feed_messages.back();
                (void)m;
                if (([](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::add_order_no_mpid_attribution_message); })(m) && static_cast<std::int64_t>(totalview_ns::add_order_no_mpid_attribution_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.price.get().value()) == passive) {
                    feed_ours.insert(static_cast<std::uint64_t>(totalview_ns::add_order_no_mpid_attribution_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.order_reference_number.get().value()));
                }
            }
        };

        // Nasdaq.NsmEquities.Equities.Complete.OuchEnterOrder.Flow: OuchEnterOrder/Admitted/Accepted/Rested/Live/Added.
        {
            const char* name = "OuchEnterOrder/Admitted/Accepted/Rested/Live/Added";
            std::string why;
            const std::size_t entry_from = entry_heard.messages.size();
            feed_read();
            const std::size_t feed_from = feed_messages.size();
            const std::uint64_t reference = enter();
            const auto heard_all = [&] { feed_read(); return said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }, [&](const std::string& m) { return mine.count(static_cast<std::uint64_t>(entry::order_accepted_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.user_ref_num.get().value())) > 0; }).size() >= 1u && said(feed_messages, feed_from, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::add_order_no_mpid_attribution_message); }, [&](const std::string& m) { return static_cast<std::int64_t>(totalview_ns::add_order_no_mpid_attribution_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.price.get().value()) == passive; }).size() >= 1u; };
            pump(wait(5000), heard_all);
            pump(wait(300), [] { return false; });   // a moment more, for what it should never say
            feed_read();
            if (said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }, [&](const std::string& m) { return mine.count(static_cast<std::uint64_t>(entry::order_accepted_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.user_ref_num.get().value())) > 0; }).size() < 1u) { why += "no Order Accepted Message heard; "; }
            if (said(feed_messages, feed_from, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(totalview_ns::message_type::enum_type::add_order_no_mpid_attribution_message); }, [&](const std::string& m) { return static_cast<std::int64_t>(totalview_ns::add_order_no_mpid_attribution_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.price.get().value()) == passive; }).size() < 1u) { why += "no Add Order No MPID Attribution Message heard; "; }
            (void)reference;
            say(name, why.empty(), why);
        }

        // Nasdaq.NsmEquities.Equities.Complete.OuchDisableOrderEntry.Flow: OuchDisableOrderEntry.
        {
            const char* name = "OuchDisableOrderEntry";
            std::string why;
            const std::size_t entry_from = entry_heard.messages.size();
            feed_read();
            const std::size_t feed_from = feed_messages.size();
            const std::uint64_t reference = next_reference++;
            mine.insert(reference);
            {
                entry::disable_order_entry_request_message e{};
                e.fields.user_ref_num.set(reference);
                send_body(e);
            }
            const auto heard_all = [&] { feed_read(); return said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('G'); }, [&](const std::string& m) { return mine.count(static_cast<std::uint64_t>(entry::disable_order_entry_response_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.user_ref_num.get().value())) > 0; }).size() >= 1u; };
            pump(wait(5000), heard_all);
            pump(wait(300), [] { return false; });   // a moment more, for what it should never say
            feed_read();
            if (said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('G'); }, [&](const std::string& m) { return mine.count(static_cast<std::uint64_t>(entry::disable_order_entry_response_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.user_ref_num.get().value())) > 0; }).size() < 1u) { why += "no Disable Order Entry Response Message heard; "; }
            (void)reference;
            say(name, why.empty(), why);
        }

        // Nasdaq.NsmEquities.Equities.Complete.OuchEnableOrderEntry.Flow: OuchEnableOrderEntry.
        {
            const char* name = "OuchEnableOrderEntry";
            std::string why;
            const std::size_t entry_from = entry_heard.messages.size();
            feed_read();
            const std::size_t feed_from = feed_messages.size();
            const std::uint64_t reference = next_reference++;
            mine.insert(reference);
            {
                entry::enable_order_entry_request_message e{};
                e.fields.user_ref_num.set(reference);
                send_body(e);
            }
            const auto heard_all = [&] { feed_read(); return said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('K'); }, [&](const std::string& m) { return mine.count(static_cast<std::uint64_t>(entry::enable_order_entry_response_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.user_ref_num.get().value())) > 0; }).size() >= 1u; };
            pump(wait(5000), heard_all);
            pump(wait(300), [] { return false; });   // a moment more, for what it should never say
            feed_read();
            if (said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('K'); }, [&](const std::string& m) { return mine.count(static_cast<std::uint64_t>(entry::enable_order_entry_response_message::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.user_ref_num.get().value())) > 0; }).size() < 1u) { why += "no Enable Order Entry Response Message heard; "; }
            (void)reference;
            say(name, why.empty(), why);
        }

        // Nasdaq.NsmEquities.Equities.Complete.OuchAccountQuery.Flow: OuchAccountQuery.
        {
            const char* name = "OuchAccountQuery";
            std::string why;
            const std::size_t entry_from = entry_heard.messages.size();
            feed_read();
            const std::size_t feed_from = feed_messages.size();
            const std::uint64_t reference = next_reference++;
            mine.insert(reference);
            {
                entry::account_query_message e{};
                send_body(e);
            }
            const auto heard_all = [&] { feed_read(); return said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('Q'); }, [](const std::string&) { return true; }).size() >= 1u; };
            pump(wait(5000), heard_all);
            pump(wait(300), [] { return false; });   // a moment more, for what it should never say
            feed_read();
            if (said(entry_heard.messages, entry_from, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('Q'); }, [](const std::string&) { return true; }).size() < 1u) { why += "no Account Query Response Message heard; "; }
            (void)reference;
            say(name, why.empty(), why);
        }

        // Every order the client rested, canceled, so the venue's book is left as the client found it.
        if (!resting.empty()) { std::printf("LEFT  %zu order(s) resting: no path of the flows cancels one\n", resting.size()); }
        entry_session.logout();
        pump(wait(200), [] { return false; });
        std::printf("flow client: %d passed, %d failed\n", passed, failed);
        return failed == 0 ? 0 : 1;
    }
};

}  // namespace program
// Not taken: OuchEnterOrder/Invalid, Admit:Invalid is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchEnterOrder/Risk, Admit:Risk is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchEnterOrder/Disabled, Admit:Disabled is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchEnterOrder/Busy, Admit:Busy is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Other, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Peg, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Pegging, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Type, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Cross, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Unreferenced, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Aggressive, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/FatFinger, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/LimitProtection, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Tick, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Midpoint, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Halted, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Floor, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Closed, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Phase/Slid, Match:Refused/Phase is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Other, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Peg, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Pegging, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Type, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Cross, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Unreferenced, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Aggressive, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/FatFinger, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/LimitProtection, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Tick, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Midpoint, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Halted, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Floor, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Closed, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Peg/Slid, Match:Refused/Peg is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Other, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Peg, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Pegging, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Type, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Cross, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Unreferenced, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Aggressive, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/FatFinger, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/LimitProtection, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Tick, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Midpoint, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Halted, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Floor, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Closed, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Pegging/Slid, Match:Refused/Pegging is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Other, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Peg, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Pegging, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Type, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Cross, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Unreferenced, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Aggressive, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/FatFinger, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/LimitProtection, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Tick, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Midpoint, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Halted, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Floor, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Closed, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Type/Slid, Match:Refused/Type is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Other, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Peg, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Pegging, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Type, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Cross, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Unreferenced, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Aggressive, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/FatFinger, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/LimitProtection, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Tick, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Midpoint, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Halted, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Floor, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Closed, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Lifetime/Slid, Match:Refused/Lifetime is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Other, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Peg, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Pegging, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Type, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Cross, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Unreferenced, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Aggressive, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/FatFinger, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/LimitProtection, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Tick, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Midpoint, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Halted, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Floor, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Closed, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Cross/Slid, Match:Refused/Cross is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Other, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Peg, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Pegging, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Type, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Cross, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Unreferenced, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Aggressive, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/FatFinger, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/LimitProtection, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Tick, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Midpoint, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Halted, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Floor, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Closed, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Slid/Slid, Match:Refused/Slid is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Other, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Peg, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Pegging, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Type, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Cross, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Unreferenced, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Aggressive, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/FatFinger, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/LimitProtection, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Tick, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Midpoint, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Halted, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Floor, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Closed, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Unreferenced/Slid, Match:Refused/Unreferenced is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Other, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Peg, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Pegging, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Type, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Cross, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Unreferenced, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Aggressive, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/FatFinger, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/LimitProtection, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Tick, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Midpoint, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Halted, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Floor, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Closed, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Aggressive/Slid, Match:Refused/Aggressive is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Other, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Peg, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Pegging, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Type, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Cross, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Unreferenced, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Aggressive, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/FatFinger, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/LimitProtection, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Tick, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Midpoint, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Halted, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Floor, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Closed, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/FatFinger/Slid, Match:Refused/FatFinger is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Other, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Peg, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Pegging, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Type, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Cross, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Unreferenced, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Aggressive, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/FatFinger, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/LimitProtection, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Tick, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Midpoint, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Halted, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Floor, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Closed, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/LimitProtection/Slid, Match:Refused/LimitProtection is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Other, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Peg, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Pegging, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Type, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Cross, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Unreferenced, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Aggressive, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/FatFinger, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/LimitProtection, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Tick, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Midpoint, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Halted, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Floor, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Closed, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Tick/Slid, Match:Refused/Tick is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Other, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Peg, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Pegging, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Type, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Cross, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Unreferenced, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Aggressive, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/FatFinger, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/LimitProtection, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Tick, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Midpoint, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Halted, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Floor, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Closed, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Midpoint/Slid, Match:Refused/Midpoint is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Other, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Peg, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Pegging, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Type, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Cross, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Unreferenced, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Aggressive, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/FatFinger, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/LimitProtection, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Tick, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Midpoint, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Halted, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Floor, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Closed, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Halt/Slid, Match:Refused/Halt is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Other, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Peg, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Pegging, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Type, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Cross, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Unreferenced, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Aggressive, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/FatFinger, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/LimitProtection, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Tick, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Midpoint, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Halted, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Floor, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Closed, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Refused/Floor/Slid, Match:Refused/Floor is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/Rested/Live/Attributed, PublishRested:Attributed is taken where Field:Display == A, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Rested/Live/Unshown, PublishRested:Unshown is taken where Field:Display == N, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Rested/Dead/Added, AnswerAccepted:Dead is taken where Field:Order State == D, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Rested/Dead/Attributed, AnswerAccepted:Dead is taken where Field:Order State == D, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Rested/Dead/Unshown, AnswerAccepted:Dead is taken where Field:Order State == D, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Queued/Live, Match:Accepted/Queued is taken where Field:Order.Cross != Continuous, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Queued/Dead, Match:Accepted/Queued is taken where Field:Order.Cross != Continuous, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/Executed/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/Executed/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/Executed/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/Hidden/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/Hidden/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/Hidden/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/DiscretionTaken/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/DiscretionTaken/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/DiscretionTaken/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/ExtendedClose/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/ExtendedClose/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Live/ExtendedClose/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/Executed/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/Executed/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/Executed/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/Hidden/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/Hidden/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/Hidden/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/DiscretionTaken/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/DiscretionTaken/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/DiscretionTaken/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/ExtendedClose/Added, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/ExtendedClose/Attributed, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Rested/Dead/ExtendedClose/Unshown, Match:Accepted/Traded/Rested is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Live/Executed, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Live/Hidden, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Live/DiscretionTaken, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Live/ExtendedClose, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Dead/Executed, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Dead/Hidden, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Dead/DiscretionTaken, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Filled/Dead/ExtendedClose, Match:Accepted/Traded/Filled is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Executed/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/Hidden/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/DiscretionTaken/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Live/ExtendedClose/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Executed/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/Hidden/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/DiscretionTaken/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/Restated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/Restated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/Restated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/Restated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/PriorityUpdated/Added, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/PriorityUpdated/Attributed, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/PriorityUpdated/Repriced, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Refreshed/Dead/ExtendedClose/PriorityUpdated/Unshown, Match:Accepted/Traded/Refreshed is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Executed/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Executed/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Executed/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Executed/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Hidden/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Hidden/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Hidden/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/Hidden/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/DiscretionTaken/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/DiscretionTaken/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/DiscretionTaken/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/DiscretionTaken/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/ExtendedClose/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/ExtendedClose/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/ExtendedClose/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Live/ExtendedClose/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Executed/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Executed/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Executed/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Executed/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Hidden/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Hidden/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Hidden/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/Hidden/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/DiscretionTaken/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/DiscretionTaken/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/DiscretionTaken/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/DiscretionTaken/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/ExtendedClose/Immediate/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/ExtendedClose/Immediate/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/ExtendedClose/Market/Deleted, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Traded/Eliminated/Dead/ExtendedClose/Market/Unshown, Match:Accepted/Traded/Eliminated is taken where State:Crosses == true, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Live/Immediate/Deleted, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Live/Immediate/Unshown, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Live/Market/Deleted, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Live/Market/Unshown, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Dead/Immediate/Deleted, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Dead/Immediate/Unshown, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Dead/Market/Deleted, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/SweptShortSale/Dead/Market/Unshown, Match:Accepted/SweptShortSale is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/RepricedToBand/Live/Added, Match:Accepted/RepricedToBand is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/RepricedToBand/Live/Attributed, Match:Accepted/RepricedToBand is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/RepricedToBand/Live/Unshown, Match:Accepted/RepricedToBand is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/RepricedToBand/Dead/Added, Match:Accepted/RepricedToBand is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/RepricedToBand/Dead/Attributed, Match:Accepted/RepricedToBand is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/RepricedToBand/Dead/Unshown, Match:Accepted/RepricedToBand is taken for a reason, which the order the client enters does not give.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Live/Immediate/Deleted, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Live/Immediate/Unshown, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Live/Market/Deleted, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Live/Market/Unshown, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Dead/Immediate/Deleted, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Dead/Immediate/Unshown, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Dead/Market/Deleted, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/PeggedBeyondBand/Dead/Market/Unshown, Match:Accepted/PeggedBeyondBand is taken where 'a pegged order priced beyond a price band', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Deleted/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Deleted/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Unshown/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Unshown/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Deleted/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Deleted/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Unshown/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Unshown/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is its owner's, of its AIQ Group ID', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/Restated/Added, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/Restated/Attributed, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/Restated/Repriced, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/Restated/Unshown, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/PriorityUpdated/Added, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/PriorityUpdated/Attributed, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/PriorityUpdated/Repriced, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Live/PriorityUpdated/Unshown, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/Restated/Added, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/Restated/Attributed, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/Restated/Repriced, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/Restated/Unshown, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/PriorityUpdated/Added, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/PriorityUpdated/Attributed, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/PriorityUpdated/Repriced, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Repriced/Dead/PriorityUpdated/Unshown, Match:Accepted/Repriced is taken where 'the best price this order leaves moves a pegged order, or a short sale the test repriced, resting in the book', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Live/Immediate/Deleted, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Live/Immediate/Unshown, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Live/Market/Deleted, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Live/Market/Unshown, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Dead/Immediate/Deleted, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Dead/Immediate/Unshown, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Dead/Market/Deleted, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: OuchEnterOrder/Admitted/Accepted/Unfilled/Dead/Market/Unshown, Match:Accepted/Unfilled is taken where Field:Order.TimeInForce == Immediate, which the order the client enters does not meet.
// Not taken: FixNewOrder/Invalid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Risk, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Busy, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Phase/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Peg/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Pegging/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Type/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Lifetime/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Cross/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Slid/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Unreferenced/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Aggressive/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/FatFinger/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/LimitProtection/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Tick/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Midpoint/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Halt/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Refused/Floor/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Rested/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Rested/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Rested/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Rested/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Rested/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Rested/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Queued, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Executed/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Executed/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Executed/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Executed/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Executed/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Executed/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Hidden/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Hidden/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Hidden/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Hidden/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Hidden/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/Hidden/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/DiscretionTaken/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/DiscretionTaken/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/DiscretionTaken/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/DiscretionTaken/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/DiscretionTaken/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/DiscretionTaken/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/ExtendedClose/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/ExtendedClose/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/ExtendedClose/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/ExtendedClose/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/ExtendedClose/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Partial/ExtendedClose/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Executed/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Executed/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Executed/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Executed/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Executed/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Executed/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Hidden/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Hidden/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Hidden/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Hidden/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Hidden/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/Hidden/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/DiscretionTaken/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/DiscretionTaken/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/DiscretionTaken/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/DiscretionTaken/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/DiscretionTaken/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/DiscretionTaken/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/ExtendedClose/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/ExtendedClose/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/ExtendedClose/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/ExtendedClose/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/ExtendedClose/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Rested/Filled/ExtendedClose/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Filled/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/Executed/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/Hidden/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/DiscretionTaken/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/ExtendedClose/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/Executed/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/Hidden/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/DiscretionTaken/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/ExtendedClose/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Traded/Eliminated/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/SweptShortSale/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/SweptShortSale/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/ShortSalesRepriced/Added/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/ShortSalesRepriced/Added/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/ShortSalesRepriced/Attributed/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/ShortSalesRepriced/Attributed/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/ShortSalesRepriced/Unshown/Followed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/ShortSalesRepriced/Unshown/First, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Unfilled/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Accepted/Unfilled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: OuchCancelOrder/Cancel/Canceled/Deleted, AnswerCanceled:Canceled is taken where Field:Elimination Reason == N, which the order the client enters does not decide.
// Not taken: OuchCancelOrder/Cancel/Canceled/Unshown, AnswerCanceled:Canceled is taken where Field:Elimination Reason == N, which the order the client enters does not decide.
// Not taken: OuchCancelOrder/Cancel/Pending, Match:Pending is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchCancelOrder/Reduce/Reduced/Canceled, AnswerReduced:Canceled is taken where Field:Order.Pending == X, which the order the client enters does not meet.
// Not taken: OuchCancelOrder/Reduce/Reduced/Unshown, AnswerReduced:Canceled is taken where Field:Order.Pending == X, which the order the client enters does not meet.
// Not taken: OuchCancelOrder/Reduce/Canceled/Deleted, MatchReduce:Canceled is taken where Field:Order.Remaining == 0, which the order the client enters does not meet.
// Not taken: OuchCancelOrder/Reduce/Canceled/Unshown, MatchReduce:Canceled is taken where Field:Order.Remaining == 0, which the order the client enters does not meet.
// Not taken: OuchCancelOrder/Reduce/Refused, MatchReduce:Refused is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchModifyOrder/Side, Admit:Side is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchModifyOrder/Risk, Admit:Risk is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchModifyOrder/Admitted/Reduced/Canceled, it enters with Modify Order Message, whose fields.quantity no term of the path sets, so the client cannot say how many shares.
// Not taken: OuchModifyOrder/Admitted/Reduced/Unshown, PublishReduced:Unshown is taken where Field:Display != Y, which the order the client enters does not meet.
// Not taken: OuchModifyOrder/Admitted/Canceled/Restricted/Deleted, Match:Canceled is taken where Field:Order.Remaining == 0, which the order the client enters does not meet.
// Not taken: OuchModifyOrder/Admitted/Canceled/Restricted/Unshown, Match:Canceled is taken where Field:Order.Remaining == 0, which the order the client enters does not meet.
// Not taken: OuchModifyOrder/Admitted/Canceled/Modified/Deleted, Match:Canceled is taken where Field:Order.Remaining == 0, which the order the client enters does not meet.
// Not taken: OuchModifyOrder/Admitted/Canceled/Modified/Unshown, Match:Canceled is taken where Field:Order.Remaining == 0, which the order the client enters does not meet.
// Not taken: OuchModifyOrder/Admitted/Restricted/Restricted/Deleted, Match:Restricted is taken for a reason, which the order the client enters does not give.
// Not taken: OuchModifyOrder/Admitted/Restricted/Restricted/Unshown, Match:Restricted is taken for a reason, which the order the client enters does not give.
// Not taken: OuchModifyOrder/Admitted/Restricted/Modified/Deleted, Match:Restricted is taken for a reason, which the order the client enters does not give.
// Not taken: OuchModifyOrder/Admitted/Restricted/Modified/Unshown, Match:Restricted is taken for a reason, which the order the client enters does not give.
// Not taken: OuchModifyOrder/Admitted/Refused, Match:Refused is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchMassCancel/Canceled/Deleted, AnswerCanceled:Canceled is taken where Field:Elimination Reason == N, which the order the client enters does not decide.
// Not taken: OuchMassCancel/Canceled/Unshown, AnswerCanceled:Canceled is taken where Field:Elimination Reason == N, which the order the client enters does not decide.
// Not taken: OuchMassCancel/Pending, Match:Pending is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: FixCancel/Unknown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixCancel/TooLate, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixCancel/Admitted/Canceled/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixCancel/Admitted/Canceled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixCancel/Admitted/Pending, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: OuchReplaceOrder/Invalid, it enters with Replace Order Message, whose fields.quantity no term of the path sets, so the client cannot say how many shares.
// Not taken: OuchReplaceOrder/Risk, Admit:Risk is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Busy, Admit:Busy is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Refused/Phase, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Refused/Cross, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Refused/FatFinger, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Refused/LimitProtection, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Refused/Tick, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/Replaced, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/Away, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/Moved, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/Added, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/Unshown, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Replaced, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Away, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Moved, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Added, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Unshown, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Replaced/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Replaced/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Replaced/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Replaced/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Replaced/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Away/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Away/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Away/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Away/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Away/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Moved/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Moved/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Moved/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Moved/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Moved/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Unshown/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Unshown/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Unshown/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Unshown/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Unshown/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Replaced/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Replaced/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Replaced/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Replaced/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Replaced/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Away/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Away/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Away/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Away/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Away/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Moved/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Moved/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Moved/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Moved/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Moved/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: FixReplace/Unknown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/TooLate, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Risk, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Busy, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Lowered/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Lowered/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Canceled/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Canceled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Refused, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Refused/Phase, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Refused/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Refused/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Refused/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Refused/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Rested/Replaced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Rested/Away, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Rested/Moved, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Rested/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Rested/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Replaced/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Away/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Moved/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Added/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Replaced/Traded/Unshown/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: PhaseChange/Started/StartOfDay/Started, it enters on an event of the venue's, not at its edge.
// Not taken: PhaseChange/Started/StartOfDay/Hours, it enters on an event of the venue's, not at its edge.
// Not taken: PhaseChange/Started/Unsaid/Started, it enters on an event of the venue's, not at its edge.
// Not taken: PhaseChange/Started/Unsaid/Hours, it enters on an event of the venue's, not at its edge.
// Not taken: PhaseChange/Unchanged, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Crossed/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Partial/Unshown/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Crossed/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/CrossOnly/Filled/Unshown/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Crossed/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Partial/Unshown/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Crossed/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/LeftOver/ImbalanceOnly/Filled/Unshown/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Offset/Partial/Crossed, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Offset/Partial/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Offset/Filled/Crossed, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Offset/Filled/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Partial/Crossed, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Partial/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Filled/Crossed, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Filled/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Whole/Partial/Crossed, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Whole/Partial/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Whole/Filled/Crossed, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/Whole/Filled/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Empty/LeftOver/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Protected/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Protected/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Halted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Halted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Immediate/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Immediate/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Market/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Market/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Day/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Halted/Day/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Trading/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Trading/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Ipo/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Ipo/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Paused/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Paused/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Operational/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/Operational/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/CircuitBreaker/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/CanceledBack/CircuitBreaker/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/NoneCanceled/Trading, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/NoneCanceled/Ipo, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/NoneCanceled/Paused, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/NoneCanceled/Operational, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Halted/NoneCanceled/CircuitBreaker, it enters on an event of the venue's, not at its edge.
// Not taken: Halt/Untaken, it enters on an event of the venue's, not at its edge.
// Not taken: Quote/Quoting/Collared, it enters on an event of the venue's, not at its edge.
// Not taken: Quote/Quoting/Ipo, it enters on an event of the venue's, not at its edge.
// Not taken: Quote/Untaken, it enters on an event of the venue's, not at its edge.
// Not taken: Postpone/Postponed, it enters on an event of the venue's, not at its edge.
// Not taken: Postpone/Untaken, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Crossed/Printed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Crossed/Printed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Crossed/Unprinted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Crossed/Unprinted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Unshown/Printed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Unshown/Printed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Unshown/Unprinted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Partial/Unshown/Unprinted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Crossed/Printed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Crossed/Printed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Crossed/Unprinted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Crossed/Unprinted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Unshown/Printed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Unshown/Printed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Unshown/Unprinted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Immediate/Filled/Unshown/Unprinted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Partial/Crossed/Printed, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Partial/Crossed/Unprinted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Partial/Unshown/Printed, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Partial/Unshown/Unprinted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Filled/Crossed/Printed, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Filled/Crossed/Unprinted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Filled/Unshown/Printed, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Crossed/Whole/Filled/Unshown/Unprinted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Uncrossed/Printed, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Uncrossed/Unprinted, it enters on an event of the venue's, not at its edge.
// Not taken: Resume/Untaken, it enters on an event of the venue's, not at its edge.
// Not taken: Indicate/Indicated/Indicated, it enters on an event of the venue's, not at its edge.
// Not taken: Indicate/Indicated/Insufficient, it enters on an event of the venue's, not at its edge.
// Not taken: Indicate/Uncollected, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/Expired/Timed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/Expired/Timed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/Expired/Restricted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/Expired/Restricted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/BandMovedPast/Timed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/BandMovedPast/Timed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/BandMovedPast/Restricted/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/BandMovedPast/Restricted/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: Expire/Unexpired, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/SystemHoursEnded/Extended/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/SystemHoursEnded/Extended/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/SystemHoursEnded/Timed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/SystemHoursEnded/Timed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/MessagesEnded/Extended/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/MessagesEnded/Extended/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/MessagesEnded/Timed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/EndOfDay/MessagesEnded/Timed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/SystemHoursEnded/Extended/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/SystemHoursEnded/Extended/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/SystemHoursEnded/Timed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/SystemHoursEnded/Timed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/MessagesEnded/Extended/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/MessagesEnded/Extended/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/MessagesEnded/Timed/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Ended/Unsaid/MessagesEnded/Timed/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: EndOfDay/Unchanged, it enters on an event of the venue's, not at its edge.
// Not taken: Book, it enters on an event of the venue's, not at its edge.
// Not taken: OuchCancelOnDisconnect/Canceling/Canceled/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: OuchCancelOnDisconnect/Canceling/Canceled/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: OuchCancelOnDisconnect/Canceling/Pending, it enters on an event of the venue's, not at its edge.
// Not taken: OuchCancelOnDisconnect/Kept, it enters on an event of the venue's, not at its edge.
// Not taken: FixCancelOnDisconnect/Canceling/Canceled/Deleted, it enters on an event of the venue's, not at its edge.
// Not taken: FixCancelOnDisconnect/Canceling/Canceled/Unshown, it enters on an event of the venue's, not at its edge.
// Not taken: FixCancelOnDisconnect/Canceling/Pending, it enters on an event of the venue's, not at its edge.
// Not taken: FixCancelOnDisconnect/Kept, it enters on an event of the venue's, not at its edge.
// Not taken: OuchRiskBreach/KillSwitch/Canceled/Deleted, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/KillSwitch/Canceled/Unshown, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/KillSwitch/Pending, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureCanceling/Canceled/Deleted, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureCanceling/Canceled/Unshown, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureCanceling/Pending, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureStopping, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/Within, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/KillSwitch/Canceled/Deleted, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/KillSwitch/Canceled/Unshown, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/KillSwitch/Pending, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/GrossExposureCanceling/Canceled/Deleted, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/GrossExposureCanceling/Canceled/Unshown, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/GrossExposureCanceling/Pending, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/GrossExposureStopping, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: FixRiskBreach/Within, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerFixGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: BreakTrade/Asked/Asked/Broken/Filled, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: BreakTrade/Asked/Asked/Broken/Partial, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: BreakTrade/Asked/Asked/Unmatched, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: BreakTrade/Asked/Unnumbered, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: BreakTrade/Refused/UnknownRequest, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: BreakTrade/Refused/UnknownReason, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: BreakTrade/Refused/Malformed, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: SupervisoryCancel/Asked/Withdrawn/Deleted, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: SupervisoryCancel/Asked/Withdrawn/Unshown, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: SupervisoryCancel/Asked/Unheld, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: SupervisoryCancel/Refused, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OperatorChange/Asked, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OperatorChange/Refused/UnknownChange, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OperatorChange/Refused/Malformed, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: AdjustSchedule/Asked/Moved, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: AdjustSchedule/Asked/Held, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: AdjustSchedule/Asked/Made, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: AdjustSchedule/Refused/UnknownChange, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: AdjustSchedule/Refused/Malformed, it enters on Nasdaq.NsmEquities.Supervisor.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: ListInstrument, it enters on an event of the venue's, not at its edge.

