#define BOOST_TEST_MODULE sim_tests
#include <boost/test/included/unit_test.hpp>

#include <atomic>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include "MatchingEngine.hpp"
#include "engine/Engine.hpp"
#include "protocols/orderentry/Gateway.hpp"
#include <filesystem>
#include <unistd.h>
#include <functional>
#include "protocols/replay/ntgirecovery/RecoveryServer.hpp"
#include <array>
#include <stdexcept>
#include <string>
#include "config/SimulatorConfiguration.hpp"
#include "protocols/marketdata/gtp/PacketPublisher.hpp"

namespace entry = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;

// The engine crosses an aggressor against a resting order and numbers each fill.
BOOST_AUTO_TEST_CASE(engine_crosses_and_numbers_fills) {
    std::vector<matching::Trade> trades;
    std::vector<matching::Order> rested, canceled;
    matching::MatchingEngine engine(
        [&](const matching::Trade& t) { trades.push_back(t); },
        [&](const matching::Order& o) { rested.push_back(o); },
        [&](const matching::Order& o) { canceled.push_back(o); });

    engine.on_new_order(matching::Order{ 1, matching::Side::Buy, 10000, 100 });
    engine.on_new_order(matching::Order{ 2, matching::Side::Sell, 10000, 40 });

    BOOST_REQUIRE_EQUAL(trades.size(), 1u);
    BOOST_CHECK_EQUAL(trades[0].aggressor_id, 2u);
    BOOST_CHECK_EQUAL(trades[0].resting_id, 1u);
    BOOST_CHECK_EQUAL(trades[0].qty, 40u);
    BOOST_CHECK_EQUAL(trades[0].match_id, 1u);
    BOOST_CHECK_EQUAL(rested.size(), 1u);

    BOOST_CHECK(engine.on_cancel(1));
    BOOST_REQUIRE_EQUAL(canceled.size(), 1u);
    BOOST_CHECK_EQUAL(canceled[0].id, 1u);
}
// Gtp: the publisher frames a packet its own model reads back.
BOOST_AUTO_TEST_CASE(gtp_publishes_a_packet_its_model_reads) {
    std::string packet;
    sim::gtp::PacketPublisher publisher("A", [&](const char* b, std::size_t n) { packet.assign(b, n); });

    const char message[] = { 'A', 'B', 'C', 'D' };
    publisher.publish_message(message, sizeof message);
    publisher.publish_message(message, sizeof message);
    publisher.flush();

    BOOST_REQUIRE_EQUAL(packet.size(), sizeof(lseg::lse::level2incremental::gtp::v27_3::unit_header) + 2 * sizeof message);
    const auto* header = lseg::lse::level2incremental::gtp::v27_3::unit_header::parse(reinterpret_cast<const std::byte*>(packet.data()));
    BOOST_CHECK_EQUAL(static_cast<char>(header->market_data_group.get().value()), 'A');
    BOOST_CHECK_EQUAL(header->sequence_number.get().value(), 1u);
    BOOST_CHECK_EQUAL(header->message_count.get().value(), 2u);
    BOOST_CHECK_EQUAL(publisher.next_seq(), 3u);
}


// --- Sessions held on request ([clock] sessions): the day resolves without each and with it ---

// The day resolves without the session EarlyClose and with it, on the venue's own day and the compressed day, its clock
// started where each run starts it: each change the session asks is given its own time without it and the session's
// with it; every other change is made at the same time of day either way, and some change is made otherwise. A
// session no change is made for is refused by name.
BOOST_AUTO_TEST_CASE(requested_session_earlyclose_resolves_with_and_without_it) {
    const auto of_day = [](const std::string& time) { int h = 0, m = 0, s = 0; std::sscanf(time.c_str(), "%d:%d:%d", &h, &m, &s); return h * 3600 + m * 60 + s; };
    for (const std::string day : { "venue", "compressed" }) {
        std::array<std::string, 6> without{}, with{};
        std::string start_without, start_with;
        sim::choose_day(without, start_without, day, "");
        sim::choose_day(with, start_with, day, "EarlyClose");
        std::array<int, 6> at_without{}, at_with{};
        std::array<bool, 6> off_without{}, off_with{};
        BOOST_REQUIRE_NO_THROW(sim::resolve_day(sim::day_keys, without, at_without, off_without, start_without));
        BOOST_REQUIRE_NO_THROW(sim::resolve_day(sim::day_keys, with, at_with, off_with, start_with));
        // when each is made: on the venue's own day the time of day, its seconds after the clock's start; on the compressed day its seconds
        const auto when = [&](int at, const std::string& start) { return day == "venue" ? (of_day(start) + at) % 86400 : at; };
        int moved = 0;
        for (std::size_t at = 0; at < with.size(); ++at) {
            if (sim::day_requested[at] == "EarlyClose") {
                BOOST_CHECK_EQUAL(without[at], std::string(day == "venue" ? sim::day_venue[at] : sim::day_compressed[at]));
                BOOST_CHECK_EQUAL(with[at], std::string(day == "venue" ? sim::day_requested_venue[at] : sim::day_requested_compressed[at]));
                moved += off_with[at] != off_without[at] || (!off_with[at] && when(at_with[at], start_with) != when(at_without[at], start_without)) ? 1 : 0;
            } else {
                BOOST_CHECK_EQUAL(off_with[at], off_without[at]);
                if (!off_with[at]) {
                    BOOST_CHECK_EQUAL(when(at_with[at], start_with), when(at_without[at], start_without));
                }
            }
        }
        BOOST_CHECK(moved > 0);
    }
    std::array<std::string, 6> refused{};
    std::string start;
    BOOST_CHECK_THROW(sim::choose_day(refused, start, "venue", "EarlyClose, NotEarlyClose"), std::runtime_error);
}

// The calendar holds each session on its dates, on the venue's own day: not the trading days either side of them, nor on
// a compressed day, unless it is asked for.
BOOST_AUTO_TEST_CASE(sessions_held_by_the_calendar_are_held_on_their_dates) {
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2026, 12, 24)), "EarlyClose");   // 2026-12-24, a Thursday
    BOOST_CHECK_EQUAL(sim::calendar::held("", false, sim::calendar::on(2026, 12, 24)), "");
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2026, 12, 23)), "");   // 2026-12-23, a Wednesday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2026, 12, 25)), "");   // 2026-12-25, a Friday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2026, 12, 31)), "EarlyClose");   // 2026-12-31, a Thursday
    BOOST_CHECK_EQUAL(sim::calendar::held("", false, sim::calendar::on(2026, 12, 31)), "");
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2026, 12, 30)), "");   // 2026-12-30, a Wednesday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2027, 1, 1)), "");   // 2027-01-01, a Friday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2027, 12, 24)), "EarlyClose");   // 2027-12-24, a Friday
    BOOST_CHECK_EQUAL(sim::calendar::held("", false, sim::calendar::on(2027, 12, 24)), "");
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2027, 12, 23)), "");   // 2027-12-23, a Thursday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2027, 12, 27)), "");   // 2027-12-27, a Monday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2027, 12, 31)), "EarlyClose");   // 2027-12-31, a Friday
    BOOST_CHECK_EQUAL(sim::calendar::held("", false, sim::calendar::on(2027, 12, 31)), "");
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2027, 12, 30)), "");   // 2027-12-30, a Thursday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2028, 1, 3)), "");   // 2028-01-03, a Monday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2028, 12, 22)), "EarlyClose");   // 2028-12-22, a Friday
    BOOST_CHECK_EQUAL(sim::calendar::held("", false, sim::calendar::on(2028, 12, 22)), "");
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2028, 12, 21)), "");   // 2028-12-21, a Thursday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2028, 12, 25)), "");   // 2028-12-25, a Monday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2028, 12, 29)), "EarlyClose");   // 2028-12-29, a Friday
    BOOST_CHECK_EQUAL(sim::calendar::held("", false, sim::calendar::on(2028, 12, 29)), "");
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2028, 12, 28)), "");   // 2028-12-28, a Thursday
    BOOST_CHECK_EQUAL(sim::calendar::held("", true, sim::calendar::on(2029, 1, 1)), "");   // 2029-01-01, a Monday
}
// NtgiRecovery: a logon is refused until its user logs on at the order entry, and again once that session ends;
// a request is served the user's own messages of the partition it names, from and including the sequence number
// it names, and a partition the engine is not is answered as unknown.
BOOST_AUTO_TEST_CASE(VerifyNtgiRecoveryServesAUserWhatItWasTold) {
    sim::replay::ntgirecovery::Server<std::function<void(const char*, std::size_t)>> service;
    service.allow("MAKER1", "maker001");
    service.allow("TAKER1", "taker001");
    BOOST_CHECK_EQUAL(sim::replay::ntgirecovery::ask(service, "MAKER1", "maker001", 1, 1).refused, 100);   // no session at the order entry yet
    BOOST_CHECK_EQUAL(sim::replay::ntgirecovery::ask(service, "MAKER1", "wrong", 1, 1).refused, 1);   // credentials not admitted
    service.on_notice('L', "MAKER1", 0, 0, nullptr, 0);
    service.on_notice('L', "TAKER1", 0, 0, nullptr, 0);
    const entry::execution_report_message told{};
    const auto* bytes = reinterpret_cast<const char*>(&told);
    for (std::uint64_t sequence = 1; sequence <= 3; ++sequence) service.on_notice('R', "MAKER1", 1, sequence, bytes, sizeof told);
    service.on_notice('R', "TAKER1", 1, 4, bytes, sizeof told);
    BOOST_CHECK_EQUAL(service.kept(), 4u);

    const auto asked = sim::replay::ntgirecovery::ask(service, "MAKER1", "maker001", 1, 2);
    BOOST_CHECK_EQUAL(asked.refused, -1);
    BOOST_CHECK_EQUAL(asked.ack, 0);
    BOOST_CHECK_EQUAL(asked.served, 2u);   // its own, from and including 2: never the other user's
    BOOST_CHECK_EQUAL(asked.report, 0);

    const auto unknown = sim::replay::ntgirecovery::ask(service, "MAKER1", "maker001", 2, 1);
    BOOST_CHECK_EQUAL(unknown.ack, 2);
    BOOST_CHECK_EQUAL(unknown.served, 0u);

    service.on_notice('O', "MAKER1", 0, 0, nullptr, 0);
    BOOST_CHECK_EQUAL(sim::replay::ntgirecovery::ask(service, "MAKER1", "maker001", 1, 1).refused, 100);   // its session there ended
}

// NtgiRecovery: one request is served no more than 10000 messages, and a user's requests for the day are
// 50 limited; past either, the service says so.
BOOST_AUTO_TEST_CASE(VerifyNtgiRecoveryHoldsItsLimits) {
    sim::replay::ntgirecovery::Server<std::function<void(const char*, std::size_t)>> service;
    service.on_notice('L', "MAKER1", 0, 0, nullptr, 0);
    const entry::execution_report_message told{};
    const auto* bytes = reinterpret_cast<const char*>(&told);
    for (std::uint64_t sequence = 1; sequence <= 10001; ++sequence) service.on_notice('R', "MAKER1", 1, sequence, bytes, sizeof told);
    const auto full = sim::replay::ntgirecovery::ask(service, "MAKER1", "maker001", 1, 1);
    BOOST_CHECK_EQUAL(full.served, 10000u);
    BOOST_CHECK_EQUAL(full.report, 1);
    for (std::uint64_t asked = 1; asked < 50; ++asked)
        BOOST_CHECK_EQUAL(sim::replay::ntgirecovery::ask(service, "MAKER1", "maker001", 1, 10002).ack, 0);
    BOOST_CHECK_EQUAL(sim::replay::ntgirecovery::ask(service, "MAKER1", "maker001", 1, 10002).ack, 1);   // the day's requests are spent
}

// --- What cannot be read: a frame shorter than its own header, and a link that breaks in the middle of one ---

#include <deque>
#include <functional>
#include <optional>
#include <poll.h>
#include <unistd.h>
#include "run/SocketLink.hpp"

// A frame stating a length shorter than its own header, before any login: it is read past by nobody, and another
// client logs in and trades.
BOOST_AUTO_TEST_CASE(VerifyMalformedFrameLeavesOtherClientsServed) {
    std::vector<std::string> sent;
    std::size_t forwarded = 0;
    std::function<void(const char*, std::size_t)> to_engine = [&](const char*, std::size_t) { ++forwarded; };
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    const auto broken = gateway.connect([](const char*, std::size_t) {});
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    gateway.on_bytes(broken, unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(forwarded, 0u);

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    BOOST_CHECK(!gateway.ended(client));
    // An order the gateway admits, answered once the engine has it
    entry::new_order_message order{};
    order.fields.client_order_id.set("7");
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
    order.fields.order_qty.set(100);
    order.fields.limit_price.set(100000000000);
    order.fields.instrument_id.set(sim::instrument_id);
    order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
    order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
    order.fields.display_qty.set(order.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_CHECK_EQUAL(forwarded, 1u);
    BOOST_CHECK_EQUAL(cache.open_orders(), 1u);
}

#include "protocols/orderentry/NativeClient.hpp"

namespace {
// A venue that admits every client, and what a client's owner is told, each counted.
struct admitting {
    template <typename... Presented> std::optional<sim::orderentry::native::status> login(Presented&&...) { return std::nullopt; }
    template <typename... Said> void message(Said&&...) {}
    template <typename... Said> void logout(Said&&...) {}
    template <typename... Said> void silent(Said&&...) {}
};
struct owner {
    int rejected_times = 0;
    template <typename... Said> void rejected(Said&&...) { ++rejected_times; }
    int accepted_times = 0;
    template <typename... Said> void accepted(Said&&...) { ++accepted_times; }
    int message_times = 0;
    template <typename... Said> void message(Said&&...) { ++message_times; }
    int ended_times = 0;
    template <typename... Said> void ended(Said&&...) { ++ended_times; }
};
}

// A frame the client cannot read, as it logs in: it is let go, and the venue's answer after it is heard.
BOOST_AUTO_TEST_CASE(VerifyClientHearsItsVenueAgainAfterAMalformedFrame) {
    std::deque<std::string> up, down;
    admitting venue;
    owner told;
    auto to_venue = [&](const char* b, std::size_t n) { up.emplace_back(b, n); };
    auto to_client = [&](const char* b, std::size_t n) { down.emplace_back(b, n); };
    sim::orderentry::native::Client<decltype(to_venue), owner> reader(to_venue, told);

    reader.login();
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    reader.on_bytes(unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(told.accepted_times, 0);

    sim::orderentry::native::Session<decltype(to_client), admitting> session(to_client, venue);
    for (int turn = 0; turn < 8; ++turn) {
        for (; !up.empty(); up.pop_front()) { session.on_bytes(up.front().data(), up.front().size()); }
        for (; !down.empty(); down.pop_front()) { reader.on_bytes(down.front().data(), down.front().size()); }
    }
    BOOST_CHECK_EQUAL(told.accepted_times, 1);
}

// A client whose venue ends its session: told so, and logging in again it is admitted again.
BOOST_AUTO_TEST_CASE(VerifyClientLogsInAgainOnceItsVenueHasEndedItsSession) {
    std::deque<std::string> up, down;
    admitting venue;
    owner told;
    auto to_venue = [&](const char* b, std::size_t n) { up.emplace_back(b, n); };
    auto to_client = [&](const char* b, std::size_t n) { down.emplace_back(b, n); };
    sim::orderentry::native::Client<decltype(to_venue), owner> reader(to_venue, told);
    for (int time = 1; time <= 2; ++time) {
        sim::orderentry::native::Session<decltype(to_client), admitting> session(to_client, venue);
        auto exchanged = [&] {
            for (int turn = 0; turn < 8; ++turn) {
                for (; !up.empty(); up.pop_front()) { session.on_bytes(up.front().data(), up.front().size()); }
                for (; !down.empty(); down.pop_front()) { reader.on_bytes(down.front().data(), down.front().size()); }
            }
        };
        reader.login();
        exchanged();
        BOOST_REQUIRE_EQUAL(told.accepted_times, time);
        session.logout();
        exchanged();
        BOOST_REQUIRE_EQUAL(told.ended_times, time);
    }
}

// A connection that breaks with a frame half sent: the next one starts with that frame, whole, not with the rest of it.
BOOST_AUTO_TEST_CASE(VerifyLinkStartsItsNextConnectionOnAWholeFrame) {
    constexpr std::size_t slot = 60000;
    const int listener = ::socket(AF_INET, SOCK_STREAM, 0);
    int small = 4096;   // what a reader that reads nothing takes, so a frame is soon left half sent
    ::setsockopt(listener, SOL_SOCKET, SO_RCVBUF, &small, sizeof small);
    sockaddr_in where{};
    where.sin_family = AF_INET;
    where.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t length = sizeof where;
    BOOST_REQUIRE(::bind(listener, reinterpret_cast<sockaddr*>(&where), sizeof where) == 0);
    BOOST_REQUIRE(::listen(listener, 1) == 0);
    BOOST_REQUIRE(::getsockname(listener, reinterpret_cast<sockaddr*>(&where), &length) == 0);

    using Wire = sim::SocketLink<slot>;
    Wire link("probe", Wire::End::Writes, "127.0.0.1", ntohs(where.sin_port));
    const std::string message(slot, 'x');
    for (int at = 0; at < 200; ++at) { BOOST_REQUIRE(link.write(message.data(), message.size())); }
    BOOST_REQUIRE(!link.drained());   // more than the kernel takes

    const int first = ::accept(listener, nullptr, nullptr);
    BOOST_REQUIRE(first >= 0);
    linger at_once{ 1, 0 };
    ::setsockopt(first, SOL_SOCKET, SO_LINGER, &at_once, sizeof at_once);
    ::close(first);   // the connection breaks

    std::string got;
    int second = -1;
    for (int turn = 0; turn < 5000 && got.size() < 4; ++turn) {
        link.deliver();
        pollfd ready{ second < 0 ? listener : second, POLLIN, 0 };
        if (::poll(&ready, 1, 1) <= 0) { continue; }
        if (second < 0) { second = ::accept(listener, nullptr, nullptr); continue; }
        char bytes[4096];
        const auto read = ::recv(second, bytes, sizeof bytes, 0);
        if (read > 0) { got.append(bytes, static_cast<std::size_t>(read)); }
    }
    BOOST_REQUIRE(got.size() >= 4);
    std::uint32_t size = 0;
    std::memcpy(&size, got.data(), 4);
    BOOST_CHECK_EQUAL(size, 8 + slot);
    if (second >= 0) { ::close(second); }
    ::close(listener);
}
// Logins: a user holding the 1 session(s) a gateway allows one user is refused another there, with 9903;
// another gateway of the pool counts its own sessions alone; and once a session ends the user is admitted again.
BOOST_AUTO_TEST_CASE(VerifyALogonPastItsUsersMostSessionsAtAGatewayIsRefused) {
    auto forward = [](char, std::string_view, std::string_view) {};   // what it hands the order cache, which this test does not look at
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    gateway.allow("MAKER1", "maker001");
    sim::orderentry::Gateway<decltype(forward)> other(forward);
    other.allow("MAKER1", "maker001");

    // Session 1 of the 1 it allows: admitted.
    std::vector<std::string> sent;
    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // One more: refused with 9903.
    std::vector<std::string> past_sent;
    const auto past_client = gateway.connect([&](const char* b, std::size_t n) { past_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto past_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(past_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message past_login{};
    past_login.fields.user_name.set("MAKER1");
    past_login.fields.password.set("maker001");
    gateway.on_bytes(past_client, whole(past_login).data(), whole(past_login).size());
    BOOST_REQUIRE_EQUAL(past_sent.size(), 1u);
    // The answer rides the packet a login is admitted in, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(past_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was refused, and why.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(past_answer(0))->fields.reject_code.get().value()), static_cast<std::uint64_t>(9903));

    // At another gateway of the pool: admitted, its sessions being its own to count.
    std::vector<std::string> elsewhere_sent;
    const auto elsewhere_client = other.connect([&](const char* b, std::size_t n) { elsewhere_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto elsewhere_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(elsewhere_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message elsewhere_login{};
    elsewhere_login.fields.user_name.set("MAKER1");
    elsewhere_login.fields.password.set("maker001");
    other.on_bytes(elsewhere_client, whole(elsewhere_login).data(), whole(elsewhere_login).size());
    BOOST_REQUIRE_EQUAL(elsewhere_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(elsewhere_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(elsewhere_answer(0))->fields.reject_code.get().value()), 0u);

    // Its first session here gone, the user is admitted here again.
    gateway.disconnect(client);
    std::vector<std::string> again_sent;
    const auto again_client = gateway.connect([&](const char* b, std::size_t n) { again_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto again_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(again_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message again_login{};
    again_login.fields.user_name.set("MAKER1");
    again_login.fields.password.set("maker001");
    gateway.on_bytes(again_client, whole(again_login).data(), whole(again_login).size());
    BOOST_REQUIRE_EQUAL(again_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(again_answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(again_answer(0))->fields.reject_code.get().value()), 0u);

}

// The order cache keeps a journal of what it takes in: built again over it, as its venue is started again part way
// through its day, it holds the order entered before, tells its recovery channel again and nobody else, lets go
// the engine's events made again, and takes the cancel of that order from its client, logged on again.
BOOST_AUTO_TEST_CASE(order_cache_started_again_carries_its_day_on) {
    const std::string kept = (std::filesystem::temp_directory_path() / ("order_cache_started_again." + std::to_string(::getpid()))).string();
    std::filesystem::remove(kept);
    std::vector<std::string> told;     // what the recovery channel was told to keep, before the stop
    std::vector<std::string> made;     // the engine's events, before the stop

    {
        std::vector<std::string> sent, to_engine, to_sessions;
        bool quiet = false;
        auto emit = [&](const char* b, std::size_t n) { if (!quiet) to_engine.emplace_back(b, n); };
        std::function<void(std::string_view, const char*, std::size_t)> to_gateway = [](std::string_view, const char*, std::size_t) {};
        sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { if (quiet) return; to_sessions.emplace_back(b, n); to_gateway(owner, b, n); });
        cache.recovered([&](char kind, std::string_view, std::uint64_t, std::uint64_t, const char* b, std::size_t n) { if (kind == 'R') told.emplace_back(b, n); });
        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { cache.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { cache.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { cache.on_event(k); },
            [](const sim::ipc_ns::orderbook_price_message&) {});
        auto take = [&](std::string_view message) { events.on_message(message); };
        cache.journal(kept, quiet, take);
        auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
        sim::orderentry::Gateway<decltype(forward)> gateway(forward);
        to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
        gateway.allow("MAKER1", "maker001");

        // The venue's engine, its day walked to where it takes an order, each event of it taken by the cache and noted.
        auto event_emit = [&](const char* b, std::size_t n) { made.emplace_back(b, n); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));

        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::logon_message login{};
        login.fields.user_name.set("MAKER1");
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::new_order_message order{};
        order.fields.client_order_id.set("7");
        order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
        order.fields.order_qty.set(100);
        order.fields.limit_price.set(100000000000);
        order.fields.instrument_id.set(sim::instrument_id);
        order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
        order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
        order.fields.display_qty.set(order.fields.order_qty.get().value());
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(to_engine.size(), 1u);
        ipc_server.on_message(to_engine[0]);
        BOOST_REQUIRE(!made.empty());
        for (const auto& event : made) cache.take_event(event, take);
        BOOST_REQUIRE_EQUAL(cache.open_orders(), 1u);   // in the book, and the venue is stopped
        BOOST_CHECK_GT(sent.size(), 1u);   // its client was answered
    }

    // Started again: its journal taken in again before anything new.
    std::vector<std::string> told_again;
    std::vector<std::string> sent, to_engine, to_sessions;
    bool quiet = false;
    auto emit = [&](const char* b, std::size_t n) { if (!quiet) to_engine.emplace_back(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway = [](std::string_view, const char*, std::size_t) {};
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { if (quiet) return; to_sessions.emplace_back(b, n); to_gateway(owner, b, n); });
    cache.recovered([&](char kind, std::string_view, std::uint64_t, std::uint64_t, const char* b, std::size_t n) { if (kind == 'R') told_again.emplace_back(b, n); });
    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { cache.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { cache.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { cache.on_event(k); },
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto take = [&](std::string_view message) { events.on_message(message); };
    cache.journal(kept, quiet, take);
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");
    BOOST_CHECK_EQUAL(cache.open_orders(), 1u);
    BOOST_CHECK(to_engine.empty());   // the sequencer's journal holds it
    BOOST_CHECK(to_sessions.empty());
    BOOST_CHECK(told_again == told);

    // The engine makes its events again from the sequencer's journal: each was taken already.
    for (const auto& event : made) cache.take_event(event, take);
    BOOST_CHECK_EQUAL(cache.open_orders(), 1u);
    BOOST_CHECK(to_sessions.empty());
    BOOST_CHECK(told_again == told);

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // The client's order is canceled by the reference it was entered under before the stop.
    entry::order_cancel_request_message request{};
    request.fields.original_client_order_id.set("7");
    request.fields.client_order_id.set("7");   // its own reference, which its gateway requires stated
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_CHECK_EQUAL(to_engine.size(), 1u);   // an order it does not hold would be answered here instead
    BOOST_CHECK_EQUAL(sent.size(), 1u);
    std::filesystem::remove(kept);
}

// A client logs in, enters an order, is filled by the engine and cancels what is left.
BOOST_AUTO_TEST_CASE(gateway_admits_fills_and_cancels_an_order) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    matching::MatchingEngine engine(
        [&](const matching::Trade& t)  { sim::emit_trade(event_emit, t); },
        [&](const matching::Order& o) { sim::emit_rested(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_canceled(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_eliminated(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_accepted(event_emit, o); });
    sim::IpcEngineServer ipc_server(engine);
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::new_order_message order{};
    order.fields.client_order_id.set("7");
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
    order.fields.order_qty.set(100);
    order.fields.limit_price.set(100000000000);
    order.fields.instrument_id.set(sim::instrument_id);
    order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
    order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
    order.fields.display_qty.set(order.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(cache.open_orders(), 1u);
    const auto* accepted = entry::execution_report_message::parse(answer(1));
    BOOST_CHECK_EQUAL(std::string(accepted->fields.client_order_id.get_trimmed().value()), "7");

    // The engine fills part of it against an order of its own
    engine.on_new_order(matching::Order{ 99, matching::Side::Sell, 100000000000, 40 });
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* filled = entry::execution_report_message::parse(answer(2));
    BOOST_CHECK_EQUAL(std::string(filled->fields.client_order_id.get_trimmed().value()), "7");
    BOOST_CHECK_EQUAL(filled->fields.executed_qty.get().value(), 40u);

    // The client cancels, and is told what was left
    entry::order_cancel_request_message request{};
    request.fields.original_client_order_id.set("7");
    request.fields.client_order_id.set("7");   // its own reference, which its gateway requires stated
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::execution_report_message::parse(answer(3));
    BOOST_CHECK_EQUAL(cache.open_orders(), 0u);
}

// Every report the gateway sends has a number of its own: a buy rests, the client's own sell fills
// against it - a report to each side - and the client cancels what is left.
BOOST_AUTO_TEST_CASE(VerifyEachReportTheGatewaySendsHasItsOwnNumber) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    matching::MatchingEngine engine(
        [&](const matching::Trade& t)  { sim::emit_trade(event_emit, t); },
        [&](const matching::Order& o) { sim::emit_rested(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_canceled(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_eliminated(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_accepted(event_emit, o); });
    sim::IpcEngineServer ipc_server(engine);
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::new_order_message order{};
    order.fields.client_order_id.set("7");
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
    order.fields.order_qty.set(100);
    order.fields.limit_price.set(100000000000);
    order.fields.instrument_id.set(sim::instrument_id);
    order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
    order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
    order.fields.display_qty.set(order.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);

    // The client's own sell of forty, filled against its buy: a report to each side.
    // An order the gateway admits, answered once the engine has it
    entry::new_order_message sell{};
    sell.fields.client_order_id.set("8");
    sell.fields.side.set(static_cast<std::remove_cvref_t<decltype(sell.fields.side.get().value())>>(2));
    sell.fields.order_qty.set(40);
    sell.fields.limit_price.set(100000000000);
    sell.fields.instrument_id.set(sim::instrument_id);
    sell.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(sell.fields.order_type.get().value())>>(2));
    sell.fields.tif.set(static_cast<std::remove_cvref_t<decltype(sell.fields.tif.get().value())>>(0));
    sell.fields.display_qty.set(sell.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(sell).data(), whole(sell).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);

    // The client cancels what is left of its buy.
    entry::order_cancel_request_message request{};
    request.fields.original_client_order_id.set("7");
    request.fields.client_order_id.set("7");   // its own reference, which its gateway requires stated
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 6u);

    // Each report, read as what it is: the order it names, and the number it was sent under.
    std::vector<std::string> numbers;
    {
        const auto* report = entry::execution_report_message::parse(answer(1));
        BOOST_CHECK_EQUAL(std::string(report->fields.client_order_id.get_trimmed().value()), "7");
        numbers.push_back(std::string(report->fields.execution_id.get_trimmed().value()));
    }
    {
        const auto* report = entry::execution_report_message::parse(answer(2));
        BOOST_CHECK_EQUAL(std::string(report->fields.client_order_id.get_trimmed().value()), "8");
        numbers.push_back(std::string(report->fields.execution_id.get_trimmed().value()));
    }
    {
        const auto* report = entry::execution_report_message::parse(answer(3));
        BOOST_CHECK_EQUAL(std::string(report->fields.client_order_id.get_trimmed().value()), "7");
        numbers.push_back(std::string(report->fields.execution_id.get_trimmed().value()));
    }
    {
        const auto* report = entry::execution_report_message::parse(answer(4));
        BOOST_CHECK_EQUAL(std::string(report->fields.client_order_id.get_trimmed().value()), "8");
        numbers.push_back(std::string(report->fields.execution_id.get_trimmed().value()));
    }
    {
        const auto* report = entry::execution_report_message::parse(answer(5));
        numbers.push_back(std::string(report->fields.execution_id.get_trimmed().value()));
    }
    // And no two share one.
    for (std::size_t one = 0; one < numbers.size(); ++one)
        for (std::size_t other = one + 1; other < numbers.size(); ++other)
            BOOST_CHECK_NE(numbers[one], numbers[other]);
}

// The day walked to its end refuses an order, and the client is told it is canceled.
BOOST_AUTO_TEST_CASE(VerifyRefusedOrderIsCanceledClosed) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    std::size_t traded = 0, rested = 0;
    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message&) { ++traded; },
        [&](const sim::ipc_ns::order_rested_message&) { ++rested; },
        [](const sim::ipc_ns::order_canceled_message&) {},
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with, in order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::RegularTrading));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingCall));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingCrossing));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::End));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::new_order_message order{};
    order.fields.client_order_id.set("7");
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
    order.fields.order_qty.set(100);
    order.fields.limit_price.set(100000000000);
    order.fields.instrument_id.set(sim::instrument_id);
    order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
    order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
    order.fields.display_qty.set(order.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Refused by the day, and rejected, as the venue answers a refusal by its phase.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    const auto* refused = entry::execution_report_message::parse(answer(1));
    BOOST_CHECK_EQUAL(std::string(refused->fields.client_order_id.get_trimmed().value()), "7");
    BOOST_CHECK_EQUAL(cache.open_orders(), 0u);
    // Nothing reached the book.
    BOOST_CHECK_EQUAL(traded, 0u);
    BOOST_CHECK_EQUAL(rested, 0u);
}

// An order held for the Opening cross is filled in it, and the client is told the cross it filled in.
BOOST_AUTO_TEST_CASE(VerifyCrossFillIsFlaggedWithItsCross) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [](const sim::ipc_ns::order_canceled_message&) {},
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Each book's reference at the price the cross is made at, so that no tolerance from it holds the cross back.
    for (auto& book : engine.day().each()) book.reference(100000000000);
    // Every change the day is declared with up to the one that ends the Opening cross, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::new_order_message order{};
    order.fields.client_order_id.set("7");
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
    order.fields.order_qty.set(100);
    order.fields.limit_price.set(100000000000);
    order.fields.instrument_id.set(sim::instrument_id);
    order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
    order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
    order.fields.display_qty.set(order.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Accepted at the gateway, then held for the cross.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    // An order of the engine's own for it to cross against.
    engine.day().on_new_order(matching::Order{ 99, matching::Side::Sell, 100000000000, 40 });
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::RegularTrading));
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* filled = entry::execution_report_message::parse(answer(2));
    BOOST_CHECK_EQUAL(std::string(filled->fields.client_order_id.get_trimmed().value()), "7");
    BOOST_CHECK_EQUAL(filled->fields.executed_qty.get().value(), 40u);
    BOOST_CHECK_EQUAL(static_cast<char>(filled->fields.trade_liquidity_indicator.get().value()), 'C');
}

// The Opening auction collecting is asked what it would cross at, and says so.
BOOST_AUTO_TEST_CASE(VerifyCollectingAuctionIndicatesItsImbalance) {
    std::vector<sim::ipc_ns::imbalance_indicated_message> indicated;
    sim::IpcEventServer events(
        [](const sim::ipc_ns::trade_message&) {},
        [](const sim::ipc_ns::order_rested_message&) {},
        [](const sim::ipc_ns::order_canceled_message&) {},
        [](const sim::ipc_ns::order_accepted_message&) {},
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [&](const sim::ipc_ns::imbalance_indicated_message& i) { if (i.instrument_id.get().value() != 1) return; indicated.push_back(i); },
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    // The day's question, framed onto the Ipc and served by the engine.
    const auto ask = [&] {
        std::string frame;
        auto emit = [&](const char* b, std::size_t n) { frame.assign(b, n); };
        sim::emit_imbalance_request(emit);
        BOOST_REQUIRE(ipc_server.on_message(frame));
    };

    // Every change the day is declared with up to the one that starts collecting for the Opening auction, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));

    // Nothing in the book: not enough orders to say a price.
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 1u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[0].imbalance_direction.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[0].paired_quantity.get().value(), 0u);

    // A buy of 100 and a sell of 40 at one price: 40 pair there, and 60 buyers are left over.
    engine.day().on_new_order(matching::Order{ 1, matching::Side::Buy, 100000000000, 100 });
    engine.day().on_new_order(matching::Order{ 2, matching::Side::Sell, 100000000000, 40 });
    // The sell's pairing is told as it arrives, before the day is asked.
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[2].cross.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[2].price.get().value(), 100000000000);
    BOOST_CHECK_EQUAL(indicated[2].paired_quantity.get().value(), 40u);
    BOOST_CHECK_EQUAL(indicated[2].imbalance_quantity.get().value(), 60u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[2].imbalance_direction.get().value()), 'B');
}

// A modification the day refuses is answered with the modification's rejection, and its order stands: open,
// with the volume it had.
BOOST_AUTO_TEST_CASE(VerifyRefusedModificationIsRejectedAndItsOrderStands) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { cache.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { cache.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { cache.on_event(k); },
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that takes an order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::new_order_message order{};
    order.fields.client_order_id.set("7");
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
    order.fields.order_qty.set(100);
    order.fields.limit_price.set(100000000000);
    order.fields.instrument_id.set(sim::instrument_id);
    order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
    order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
    order.fields.display_qty.set(order.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);

    // Then every change up to the first phase that refuses a modification, whatever it asks.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::RegularTrading));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingCall));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingCrossing));
    // Half of it, one tick lower: rejected, the order as it stands.
    entry::order_cancel_replace_request_message change{};
    change.fields.original_client_order_id.set("7");
    change.fields.client_order_id.set("7");   // its own reference, which its gateway requires stated
    change.fields.order_qty.set(50);
    change.fields.limit_price.set(99999999999);
    change.fields.display_qty.set(change.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    // The modification's rejection (order_cancel_reject_message 9), not the one an order refused as it was entered is answered with (execution_report_message 8).
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->message_type.get().value()), static_cast<std::uint64_t>('9'));
    const auto* rejected = entry::order_cancel_reject_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.cancel_reject_reason.get().value()), std::int64_t{9008});
    // The order was not closed by the refusal.
    BOOST_CHECK_EQUAL(cache.open_orders(), 1u);
}

// Each value the gateway takes of no order (Rejects), stated by an order breaking that rule alone: rejected under that rule's
// code; and the same of a modification, where the gateway holds one to the rule too, its order standing.
BOOST_AUTO_TEST_CASE(VerifyFieldOutsideWhatTheGatewayTakesIsRejectedUnderItsCode) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { cache.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { cache.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { cache.on_event(k); },
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that takes an order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    {   // native_reject_order_type: order_type 0
        // An order the gateway admits, answered once the engine has it
        entry::new_order_message order{};
        order.fields.client_order_id.set("7");
        order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
        order.fields.order_qty.set(100);
        order.fields.limit_price.set(100000000000);
        order.fields.instrument_id.set(sim::instrument_id);
        order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
        order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
        order.fields.display_qty.set(order.fields.order_qty.get().value());
        order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(0));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->message_type.get().value()), static_cast<std::uint64_t>('3'));
        const auto* rejected = entry::reject_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.reject_code.get().value()), std::int64_t{9901});
        BOOST_CHECK_EQUAL(static_cast<char>(rejected->fields.rejected_message_type.get().value()), 'D');
        BOOST_CHECK_EQUAL(std::string(rejected->fields.client_order_id.get_trimmed().value()), "7");
        BOOST_CHECK_EQUAL(cache.open_orders(), 0u);
    }
    // native_reject_side: not asked for, a rule before it refusing every order it would.
    // native_reject_display_qty: not asked for, a rule before it refusing every order it would.
    // native_reject_stop_limit_price: not asked for, a rule before it refusing every order it would.
    // native_reject_order_sub_type: not asked for, a rule before it refusing every order it would.
    // native_reject_anonymity: not asked for, a rule before it refusing every order it would.
    // native_reject_instrument_id: not asked for, a rule before it refusing every order it would.
    // native_reject_auto_cancel: not asked for, a rule before it refusing every order it would.
    // native_reject_tif: not asked for, a rule before it refusing every order it would.
    // native_reject_passive_only_order: not asked for, a rule before it refusing every order it would.
}

// An order still resting as the day's End ends its session is eliminated, and its owner told so with all it had open.
BOOST_AUTO_TEST_CASE(VerifyOrdersStillRestingAreCancelledAsTheDayEnds) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { cache.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { cache.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { cache.on_event(k); },
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::RegularTrading));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::new_order_message order{};
    order.fields.client_order_id.set("7");
    order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
    order.fields.order_qty.set(100);
    order.fields.limit_price.set(100000000000);
    order.fields.instrument_id.set(sim::instrument_id);
    order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
    order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
    order.fields.display_qty.set(order.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Nothing is offered, so it rests.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(cache.open_orders(), 1u);

    // Then every change up to End, which takes it out of the book (native_expired).
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingCall));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingCrossing));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::End));
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* gone = entry::execution_report_message::parse(answer(2));
    BOOST_CHECK_EQUAL(std::string(gone->fields.client_order_id.get_trimmed().value()), "7");
    BOOST_CHECK_EQUAL(static_cast<char>(gone->fields.exec_type.get().value()), 'C');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->fields.execution_report_order_status.get().value()), std::int64_t{6});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->fields.leaves_qty.get().value()), std::int64_t{0});
    BOOST_CHECK_EQUAL(cache.open_orders(), 0u);
}

// native_reject_client_order_id: client_order_id as the gateway takes it of no such order, nothing of it reaching the engine.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_native_reject_client_order_id) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { cache.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { cache.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { cache.on_event(k); },
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::RegularTrading));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    {   // client_order_id ' '
        // An order the gateway admits, answered once the engine has it
        entry::new_order_message order{};
        order.fields.client_order_id.set("7");
        order.fields.side.set(static_cast<std::remove_cvref_t<decltype(order.fields.side.get().value())>>(1));
        order.fields.order_qty.set(100);
        order.fields.limit_price.set(100000000000);
        order.fields.instrument_id.set(sim::instrument_id);
        order.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_type.get().value())>>(2));
        order.fields.tif.set(static_cast<std::remove_cvref_t<decltype(order.fields.tif.get().value())>>(0));
        order.fields.display_qty.set(order.fields.order_qty.get().value());
        order.fields.client_order_id.set(" ");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->message_type.get().value()), static_cast<std::uint64_t>('3'));
        const auto* rejected = entry::reject_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.reject_code.get().value()), std::int64_t{9900});
        BOOST_CHECK_EQUAL(static_cast<char>(rejected->fields.rejected_message_type.get().value()), 'D');
        BOOST_CHECK_EQUAL(cache.open_orders(), 0u);
    }
}

// native_reject_replace_client_order_id: client_order_id as the gateway takes it of no such modification, the order standing.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_native_reject_replace_client_order_id) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    std::function<void(std::string_view, const char*, std::size_t)> to_gateway;
    sim::orderentry::OrderCache<decltype(emit)> cache(emit, [&](std::string_view owner, const char* b, std::size_t n) { to_gateway(owner, b, n); });
    auto forward = [&](char kind, std::string_view user, std::string_view bytes) { cache.on_message(sim::orderentry::addressed(kind, user, bytes)); };
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    to_gateway = [&](std::string_view owner, const char* b, std::size_t n) { gateway.deliver(owner, b, n); };
    gateway.allow("MAKER1", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { cache.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { cache.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { cache.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { cache.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { cache.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { cache.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { cache.on_event(k); },
        [](const sim::ipc_ns::orderbook_price_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OpeningCall));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::RegularTrading));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value() + 3);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::logon_message login{};
    login.fields.user_name.set("MAKER1");
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->message_type.get().value()), static_cast<std::uint64_t>('B'));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::logon_reply_message::parse(answer(0))->fields.reject_code.get().value()), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::new_order_message standing{};
    standing.fields.client_order_id.set("7");
    standing.fields.side.set(static_cast<std::remove_cvref_t<decltype(standing.fields.side.get().value())>>(1));
    standing.fields.order_qty.set(100);
    standing.fields.limit_price.set(100000000000);
    standing.fields.instrument_id.set(sim::instrument_id);
    standing.fields.order_type.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_type.get().value())>>(2));
    standing.fields.tif.set(static_cast<std::remove_cvref_t<decltype(standing.fields.tif.get().value())>>(0));
    standing.fields.display_qty.set(standing.fields.order_qty.get().value());
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(cache.open_orders(), 1u);
    {   // client_order_id ' '
        entry::order_cancel_replace_request_message change{};
        change.fields.original_client_order_id.set("7");
        change.fields.client_order_id.set("7");   // its own reference, which its gateway requires stated
        change.fields.order_qty.set(50);
        change.fields.limit_price.set(100000000000);
        change.fields.display_qty.set(change.fields.order_qty.get().value());
        change.fields.client_order_id.set(" ");
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->message_type.get().value()), static_cast<std::uint64_t>('3'));
        const auto* rejected = entry::reject_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.reject_code.get().value()), std::int64_t{9900});
        BOOST_CHECK_EQUAL(static_cast<char>(rejected->fields.rejected_message_type.get().value()), 'G');
        BOOST_CHECK_EQUAL(cache.open_orders(), 1u);
    }
}

