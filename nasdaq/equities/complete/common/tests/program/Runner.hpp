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
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Deleted/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Deleted/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Unshown/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Live/Unshown/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Deleted/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Deleted/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Unshown/Canceled, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
// Not taken: OuchEnterOrder/Admitted/Accepted/Prevented/Dead/Unshown/Unshown, Match:Accepted/Prevented is taken where 'State:Crosses == true and the order it would trade with is of its AIQ Group ID and its owner's at the level either names - its port's MPID, organization or affiliate - or at any level where both name Match Any', which is not read as terms.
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
// Not taken: FixNewOrder/Admitted/Invalid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Risk, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Disabled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Busy, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Phase/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Peg/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Pegging/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Type/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Lifetime/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Cross/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Slid/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Unreferenced/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Aggressive/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/FatFinger/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/LimitProtection/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Tick/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Midpoint/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Halt/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Other, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Peg, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Pegging, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Type, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Unreferenced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Aggressive, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Midpoint, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Halted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Floor, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Closed/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Closed/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Closed/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Closed/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Slid/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Slid/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Slid/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Refused/Floor/Slid/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/New/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/New/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/New/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Unfilled/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Unfilled/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Unfilled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Slid/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Slid/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Slid/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Closed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Closed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Live/Closed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/New/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/New/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/New/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Unfilled/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Unfilled/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Unfilled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Slid/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Slid/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Slid/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Closed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Closed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Rested/Dead/Closed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Live/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Live/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Live/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Live/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Dead/New, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Dead/Unfilled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Dead/Slid, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Queued/Dead/Closed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/New/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Unfilled/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Slid/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Live/Closed/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/New/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Unfilled/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Slid/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Partial/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/Executed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/Executed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/Executed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/Hidden/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/Hidden/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/Hidden/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/DiscretionTaken/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/DiscretionTaken/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/DiscretionTaken/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/ExtendedClose/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/ExtendedClose/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Rested/Dead/Closed/Filled/ExtendedClose/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/New/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Unfilled/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Slid/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Live/Closed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/New/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Unfilled/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Slid/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Filled/Dead/Closed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/New/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Unfilled/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Slid/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Live/Closed/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/New/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Unfilled/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Slid/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Partial/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Executed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/Hidden/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/DiscretionTaken/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Refreshed/Dead/Closed/Filled/ExtendedClose/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/New/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Unfilled/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Slid/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Live/Closed/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/New/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Unfilled/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Slid/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Partial/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Executed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Executed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Executed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Executed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Hidden/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Hidden/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Hidden/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/Hidden/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/DiscretionTaken/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/DiscretionTaken/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/DiscretionTaken/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/DiscretionTaken/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/ExtendedClose/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/ExtendedClose/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/ExtendedClose/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Traded/Eliminated/Dead/Closed/Filled/ExtendedClose/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/New/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/New/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/New/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/New/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Unfilled/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Unfilled/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Unfilled/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Unfilled/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Slid/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Slid/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Slid/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Slid/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Closed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Closed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Closed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Live/Closed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/New/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/New/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/New/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/New/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Unfilled/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Unfilled/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Unfilled/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Unfilled/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Slid/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Slid/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Slid/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Slid/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Closed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Closed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Closed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/SweptShortSale/Dead/Closed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/New/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/New/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/New/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Unfilled/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Unfilled/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Unfilled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Slid/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Slid/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Slid/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Closed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Closed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Live/Closed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/New/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/New/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/New/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Unfilled/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Unfilled/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Unfilled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Slid/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Slid/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Slid/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Closed/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Closed/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/RepricedToBand/Dead/Closed/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/New/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/New/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/New/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/New/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Unfilled/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Unfilled/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Unfilled/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Unfilled/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Slid/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Slid/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Slid/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Slid/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Closed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Closed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Closed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Live/Closed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/New/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/New/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/New/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/New/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Unfilled/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Unfilled/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Unfilled/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Unfilled/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Slid/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Slid/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Slid/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Slid/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Closed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Closed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Closed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/PeggedBeyondBand/Dead/Closed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/New/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Unfilled/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Slid/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Live/Closed/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/New/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Unfilled/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Slid/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Prevented/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Prevented/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Prevented/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Prevented/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Restated/Deleted/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Restated/Deleted/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Restated/Unshown/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Prevented/Dead/Closed/Restated/Unshown/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/New/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Unfilled/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Slid/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Live/Closed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/New/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Unfilled/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Slid/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/Restated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/Restated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/Restated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/Restated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/PriorityUpdated/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/PriorityUpdated/Attributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/PriorityUpdated/Repriced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Repriced/Dead/Closed/PriorityUpdated/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/New/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/New/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/New/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/New/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Unfilled/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Unfilled/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Unfilled/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Unfilled/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Slid/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Slid/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Slid/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Slid/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Closed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Closed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Closed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Live/Closed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/New/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/New/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/New/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/New/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Unfilled/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Unfilled/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Unfilled/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Unfilled/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Slid/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Slid/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Slid/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Slid/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Closed/Immediate/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Closed/Immediate/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Closed/Market/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixNewOrder/Admitted/Admitted/Accepted/Unfilled/Dead/Closed/Market/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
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
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/MovedAttributed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/Added, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/AddedAttributed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Live/Unshown, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Replaced, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Away, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Moved, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/MovedAttributed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/Added, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Rested/Dead/AddedAttributed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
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
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/MovedAttributed/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/MovedAttributed/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/MovedAttributed/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/MovedAttributed/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/MovedAttributed/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/Added/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/AddedAttributed/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/AddedAttributed/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/AddedAttributed/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/AddedAttributed/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Live/AddedAttributed/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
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
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/MovedAttributed/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/MovedAttributed/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/MovedAttributed/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/MovedAttributed/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/MovedAttributed/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Added/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/AddedAttributed/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/AddedAttributed/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/AddedAttributed/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/AddedAttributed/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/AddedAttributed/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/Executed, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/Hidden, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/DiscretionTaken, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/ExtendedClose, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: OuchReplaceOrder/Admitted/Replaced/Traded/Dead/Unshown/ReplacedTraded, Admit:Admitted is one of the hop's outcomes stating no condition, and not the one the order the client enters takes.
// Not taken: FixReplace/Unknown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/TooLate, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Reduced/Replaced/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Reduced/Replaced/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Reduced/Canceled/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Reduced/Canceled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Canceled/Replaced/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Canceled/Replaced/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Canceled/Canceled/Deleted, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Canceled/Canceled/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Lowered/Refused, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Invalid/Canceled, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Invalid/Eliminated, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Risk, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Busy, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Refused/Phase, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Refused/Cross, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Refused/FatFinger, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Refused/LimitProtection, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Refused/Tick, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Replaced/Replaced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Replaced/Away, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Replaced/Moved, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Replaced/MovedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Replaced/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Replaced/AddedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Replaced/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Dead/Replaced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Dead/Away, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Dead/Moved, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Dead/MovedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Dead/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Dead/AddedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Live/Dead/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Replaced/Replaced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Replaced/Away, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Replaced/Moved, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Replaced/MovedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Replaced/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Replaced/AddedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Replaced/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Dead/Replaced, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Dead/Away, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Dead/Moved, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Dead/MovedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Dead/Added, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Dead/AddedAttributed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Rested/Dead/Dead/Unshown, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Replaced/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Away/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Moved/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/MovedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Added/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/AddedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Replaced/Unshown/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Replaced/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Away/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Moved/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/MovedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Added/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/AddedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Live/Dead/Unshown/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Replaced/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Away/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Moved/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/MovedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Added/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/AddedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Replaced/Unshown/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Replaced/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Away/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Moved/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/MovedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Added/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/AddedAttributed/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Partial/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Partial/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Partial/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Partial/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Partial/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Filled/Executed, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Filled/Hidden, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Filled/DiscretionTaken, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Filled/ExtendedClose, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
// Not taken: FixReplace/Admitted/Admitted/Replaced/Traded/Dead/Dead/Unshown/Filled/ReplacedTraded, it enters on Nasdaq.NsmEquities.OrderEntry.Fix.v4.2, which is not the venue's first order entry, Ouch.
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
// Not taken: Uncross/Crossed/PriceTested/Partial/Crossed/Restricted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Partial/Crossed/Continued, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Partial/Unshown/Restricted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Partial/Unshown/Continued, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Filled/Crossed/Restricted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Filled/Crossed/Continued, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Filled/Unshown/Restricted, it enters on an event of the venue's, not at its edge.
// Not taken: Uncross/Crossed/PriceTested/Filled/Unshown/Continued, it enters on an event of the venue's, not at its edge.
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
// Not taken: OuchRiskBreach/KillSwitch/Canceled/Deleted, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/KillSwitch/Canceled/Unshown, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/KillSwitch/Pending, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureCanceling/Canceled/Deleted, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureCanceling/Canceled/Unshown, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureCanceling/Pending, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/GrossExposureStopping, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
// Not taken: OuchRiskBreach/Within, it enters on Nasdaq.NsmEquities.CompleteOutboundSequencerOuchGateway.Ipc.v2026, which is not the venue's first order entry, Ouch.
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
// Not taken: KeepRestriction, it enters on an event of the venue's, not at its edge.
// Not taken: ContinueRestriction, it enters on an event of the venue's, not at its edge.

