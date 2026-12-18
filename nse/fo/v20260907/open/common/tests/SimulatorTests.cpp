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
#include "protocols/marketdata/mtbt/PacketPublisher.hpp"

namespace entry = ::nseindia::nsefo::orderentry::nnf::v9_50;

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
// Mtbt: the publisher frames a packet its own model reads back.
BOOST_AUTO_TEST_CASE(mtbt_publishes_a_packet_its_model_reads) {
    std::string packet;
    sim::mtbt::PacketPublisher publisher("1", [&](const char* b, std::size_t n) { packet.assign(b, n); });

    const char message[] = { 'A', 'B', 'C', 'D' };
    publisher.publish_message(message, sizeof message);

    BOOST_REQUIRE_EQUAL(packet.size(), sizeof(nseindia::nsefo::mtbt::tbt::v7_1::stream_header) + sizeof message);
    const auto* header = nseindia::nsefo::mtbt::tbt::v7_1::stream_header::parse(reinterpret_cast<const std::byte*>(packet.data()));
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(header->stream_id.get().value()), 1u);
    BOOST_CHECK_EQUAL(header->sequence_number.get().value(), 1u);
    BOOST_CHECK_EQUAL(publisher.next_seq(), 2u);

    // Its heartbeat: numbered 0, stating the last number sent, and taking no number of the stream's.
    publisher.heartbeat();
    BOOST_REQUIRE_EQUAL(packet.size(), sizeof(nseindia::nsefo::mtbt::tbt::v7_1::stream_header) + sizeof(nseindia::nsefo::mtbt::tbt::v7_1::heartbeat_message));
    BOOST_CHECK_EQUAL(nseindia::nsefo::mtbt::tbt::v7_1::stream_header::parse(reinterpret_cast<const std::byte*>(packet.data()))->sequence_number.get().value(), 0u);
    const auto* alive = nseindia::nsefo::mtbt::tbt::v7_1::heartbeat_message::parse(reinterpret_cast<const std::byte*>(packet.data()) + sizeof(nseindia::nsefo::mtbt::tbt::v7_1::stream_header));
    const nseindia::nsefo::mtbt::tbt::v7_1::heartbeat_message expected{};
    BOOST_CHECK(std::memcmp(alive, &expected, offsetof(nseindia::nsefo::mtbt::tbt::v7_1::heartbeat_message, fields)) == 0);   // the code its type is selected by
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(alive->fields.last_sequence_no.get().value()), 1u);
    BOOST_CHECK_EQUAL(publisher.next_seq(), 2u);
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
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    const auto broken = gateway.connect([](const char*, std::size_t) {});
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    gateway.on_bytes(broken, unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(forwarded, 0u);

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_CHECK_EQUAL(forwarded, 1u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

#include "protocols/orderentry/NnfClient.hpp"

namespace {
// A venue that admits every client, and what a client's owner is told, each counted.
struct admitting {
    template <typename... Presented> std::optional<sim::orderentry::nnf::status> login(Presented&&...) { return std::nullopt; }
    template <typename... Said> void message(Said&&...) {}
    template <typename... Said> void logout(Said&&...) {}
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
    sim::orderentry::nnf::Client<decltype(to_venue), owner> reader(to_venue, told);

    reader.login();
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    reader.on_bytes(unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(told.accepted_times, 0);

    sim::orderentry::nnf::Session<decltype(to_client), admitting> session(to_client, venue);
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
    sim::orderentry::nnf::Client<decltype(to_venue), owner> reader(to_venue, told);
    for (int time = 1; time <= 2; ++time) {
        sim::orderentry::nnf::Session<decltype(to_client), admitting> session(to_client, venue);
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
// An order a byte short, and one a byte long: each returned as it came (nnf_wrong_length), and none reaches the engine.
BOOST_AUTO_TEST_CASE(VerifyRequestOfTheWrongLengthIsReturnedAsItCame) {
    std::vector<std::string> sent;
    std::size_t forwarded = 0;
    std::function<void(const char*, std::size_t)> to_engine = [&](const char*, std::size_t) { ++forwarded; };
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    {   // a byte short
        entry::order_entry_request_message shorter{};
        const auto size = static_cast<std::size_t>(shorter.header.message_length.get().value() - 1);
        shorter.header.message_length.set(static_cast<std::remove_cvref_t<decltype(shorter.header.message_length.get().value())>>(size));
        std::string bytes(reinterpret_cast<const char*>(&shorter), size);
        bytes.resize(size, 'x');   // the byte past it, where it is long
        gateway.on_bytes(client, bytes.data(), bytes.size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2322));
        const auto* returned = entry::invalid_message_length_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(returned->header.transaction_code.get().value()), std::int64_t{2322});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(returned->header.error_code.get().value_or(decltype(returned->header.error_code)::null_value)), std::int64_t{16573});
        BOOST_CHECK_EQUAL(static_cast<std::size_t>(returned->header.message_length.get().value()), size);
        BOOST_CHECK(std::memcmp(reinterpret_cast<const char*>(returned) + sizeof(returned->header), reinterpret_cast<const char*>(&shorter) + sizeof(returned->header), size - sizeof(returned->header)) == 0);
    }
    {   // a byte long
        entry::order_entry_request_message longer{};
        const auto size = static_cast<std::size_t>(longer.header.message_length.get().value() + 1);
        longer.header.message_length.set(static_cast<std::remove_cvref_t<decltype(longer.header.message_length.get().value())>>(size));
        std::string bytes(reinterpret_cast<const char*>(&longer), size - 1);
        bytes.resize(size, 'x');   // the byte past it, where it is long
        gateway.on_bytes(client, bytes.data(), bytes.size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2322));
        const auto* returned = entry::invalid_message_length_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(returned->header.transaction_code.get().value()), std::int64_t{2322});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(returned->header.error_code.get().value_or(decltype(returned->header.error_code)::null_value)), std::int64_t{16573});
        BOOST_CHECK_EQUAL(static_cast<std::size_t>(returned->header.message_length.get().value()), size);
        BOOST_CHECK(std::memcmp(reinterpret_cast<const char*>(returned) + sizeof(returned->header), reinterpret_cast<const char*>(&longer) + sizeof(returned->header), size - 1 - sizeof(returned->header)) == 0);
    }
    BOOST_CHECK_EQUAL(forwarded, 0u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_CHECK_EQUAL(forwarded, 1u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// Logins: a user holding the 1 session(s) a gateway allows one user is refused another there, with 16004;
// once a session ends the user is admitted again.
BOOST_AUTO_TEST_CASE(VerifyALogonPastItsUsersMostSessionsAtAGatewayIsRefused) {
    auto forward = [](const char*, std::size_t) {};   // what it hands the engine, which this test does not look at
    sim::orderentry::Gateway<decltype(forward)> gateway(forward);
    gateway.allow("10001", "maker001");

    // Session 1 of the 1 it allows: admitted.
    std::vector<std::string> sent;
    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // One more: refused with 16004.
    std::vector<std::string> past_sent;
    const auto past_client = gateway.connect([&](const char* b, std::size_t n) { past_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto past_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(past_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message past_login{};
    past_login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(past_login.fields.user_id.get().value())>>(10001));
    past_login.fields.password.set("maker001");
    gateway.on_bytes(past_client, whole(past_login).data(), whole(past_login).size());
    BOOST_REQUIRE_EQUAL(past_sent.size(), 1u);
    // The answer rides the packet a login is admitted in, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(past_answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was refused, and why.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(past_answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(past_answer(0))->error_code)::null_value)), static_cast<std::uint64_t>(16004));

    // Its first session here gone, the user is admitted here again.
    gateway.disconnect(client);
    std::vector<std::string> again_sent;
    const auto again_client = gateway.connect([&](const char* b, std::size_t n) { again_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto again_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(again_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message again_login{};
    again_login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(again_login.fields.user_id.get().value())>>(10001));
    again_login.fields.password.set("maker001");
    gateway.on_bytes(again_client, whole(again_login).data(), whole(again_login).size());
    BOOST_REQUIRE_EQUAL(again_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(again_answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(again_answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(again_answer(0))->error_code)::null_value)), 0u);

}

// A client logs in, enters an order, is filled by the engine and cancels what is left.
BOOST_AUTO_TEST_CASE(gateway_admits_fills_and_cancels_an_order) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::order_triggered_message&) {},
        [](const sim::ipc_ns::order_published_message&) {});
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
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    // This protocol's confirmation carries the number the exchange gave the order, not the client's, so there is nothing of the client's to check here.

    // The engine fills part of it against an order of its own
    engine.on_new_order(matching::Order{ 99, matching::Side::Sell, 6350880, 120 });
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* filled = entry::trade_confirmation_message::parse(answer(2));
    BOOST_CHECK_EQUAL(filled->fields.response_order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(filled->fields.fill_quantity.get().value(), 120u);

    // The client cancels, and is told what was left
    entry::order_cancellation_request_message request{};
    request.fields.order_entry_body.order_number.set(100000000000001);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// A cancel names an order by the number the venue gave it: one with no number, and one with a number the venue gave
// no order, are each refused and the order stands; the number its confirmation carried gives it up.
BOOST_AUTO_TEST_CASE(VerifyCancelIsAnsweredByTheNumberTheVenueGaveItsOrder) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::order_triggered_message&) {},
        [](const sim::ipc_ns::order_published_message&) {});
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
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // No number, as an entry carries it.
    entry::order_cancellation_request_message blank{};
    blank.fields.order_entry_body.order_number.set(0);
    gateway.on_bytes(client, whole(blank).data(), whole(blank).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* blank_refused = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(blank_refused->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(blank_refused->header.error_code.get().value_or(decltype(blank_refused->header.error_code)::null_value)), std::int64_t{16013});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A number the venue gave no order.
    entry::order_cancellation_request_message unknown{};
    unknown.fields.order_entry_body.order_number.set(100000000000999);
    gateway.on_bytes(client, whole(unknown).data(), whole(unknown).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* unknown_refused = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unknown_refused->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unknown_refused->header.error_code.get().value_or(decltype(unknown_refused->header.error_code)::null_value)), std::int64_t{16013});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // The number the order was confirmed with, read from the confirmation itself.
    const auto given = entry::order_confirmation_message::parse(answer(1))->fields.order_entry_body.order_number.get().value();

    entry::order_cancellation_request_message request{};
    request.fields.order_entry_body.order_number.set(given);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2075));
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(4));
    BOOST_CHECK(gone->fields.order_entry_body.order_number.get().value() == given);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// A client modifies its order: the modification is confirmed, the order stays open under its own reference,
// and a cancel naming it afterwards finds it.
BOOST_AUTO_TEST_CASE(VerifyModificationIsConfirmedAndItsOrderStaysOpen) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // Its price modified, one tick lower: confirmed once, as the modification stated it, with all of it still open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(100000000000001);
    change.fields.order_entry_body.volume.set(300);
    change.fields.order_entry_body.price.set(6350860);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* modified = entry::order_modification_confirmation_message::parse(answer(2));
    BOOST_CHECK_EQUAL(modified->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(modified->fields.order_entry_body.volume.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(modified->fields.order_entry_body.price.get().value()), std::int64_t{6350860});
    BOOST_CHECK_EQUAL(static_cast<char>(modified->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(modified->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(modified->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{300});
    // The order is the one order still, and open.
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A cancel naming it by the same reference finds it, and gives up all of it.
    entry::order_cancellation_request_message request{};
    request.fields.order_entry_body.order_number.set(100000000000001);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// A client changes its order's price alone: confirmed at that price with all of it still open, the order keeping its own
// reference; and refused, the order standing, where the price, the side or the order is not one it may be changed by.
BOOST_AUTO_TEST_CASE(VerifyPriceChangedAloneKeepsWhatItsOrderHasOpen) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };


    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);

    // One tick lower, stating a volume of 1, which is not read.
    entry::price_modification_message lower{};
    lower.fields.order_number.set(100000000000001);
    lower.fields.price.set(6350860);
    lower.fields.buy_sell.set(static_cast<std::remove_cvref_t<decltype(lower.fields.buy_sell.get().value())>>(1));
    lower.fields.token_no.set(sim::instrument_id);
    gateway.on_bytes(client, whole(lower).data(), whole(lower).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* lowered = entry::order_modification_confirmation_message::parse(answer(2));
    BOOST_CHECK_EQUAL(lowered->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<char>(lowered->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(lowered->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(lowered->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(lowered->fields.order_entry_body.price.get().value()), std::int64_t{6350860});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(lowered->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // Off its tick: refused by the engine.
    entry::price_modification_message uneven{};
    uneven.fields.order_number.set(100000000000001);
    uneven.fields.price.set(6350881);
    uneven.fields.buy_sell.set(static_cast<std::remove_cvref_t<decltype(uneven.fields.buy_sell.get().value())>>(1));
    uneven.fields.token_no.set(sim::instrument_id);
    gateway.on_bytes(client, whole(uneven).data(), whole(uneven).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* uneven_refused = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(uneven_refused->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(uneven_refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(uneven_refused->header.error_code.get().value_or(decltype(uneven_refused->header.error_code)::null_value)), std::int64_t{16283});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // Of the other side than its order's: refused here.
    entry::price_modification_message turned{};
    turned.fields.order_number.set(100000000000001);
    turned.fields.price.set(6350880);
    turned.fields.buy_sell.set(static_cast<std::remove_cvref_t<decltype(turned.fields.buy_sell.get().value())>>(2));
    turned.fields.token_no.set(sim::instrument_id);
    gateway.on_bytes(client, whole(turned).data(), whole(turned).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* turned_refused = entry::order_response_message::parse(answer(4));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(turned_refused->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(turned_refused->header.error_code.get().value_or(decltype(turned_refused->header.error_code)::null_value)), std::int64_t{16405});
    BOOST_CHECK_EQUAL(turned_refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // Of an order held aside by a trigger: no order it may act on, and it stands.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message held{};
    held.fields.order_entry_body.order_number.set(8);
    held.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(held.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    held.fields.order_entry_body.volume.set(300);
    held.fields.order_entry_body.price.set(6350900);
    held.fields.order_entry_body.token_no.set(sim::instrument_id);
    held.fields.order_entry_body.st_order_flags.set_ioc(false);
    held.fields.order_entry_body.trigger_price.set(6350900);
    gateway.on_bytes(client, whole(held).data(), whole(held).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 6u);
    entry::price_modification_message aside{};
    aside.fields.order_number.set(100000000000002);
    aside.fields.price.set(6350880);
    aside.fields.buy_sell.set(static_cast<std::remove_cvref_t<decltype(aside.fields.buy_sell.get().value())>>(1));
    aside.fields.token_no.set(sim::instrument_id);
    gateway.on_bytes(client, whole(aside).data(), whole(aside).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(6))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* aside_refused = entry::order_response_message::parse(answer(6));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(aside_refused->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(aside_refused->header.error_code.get().value_or(decltype(aside_refused->header.error_code)::null_value)), std::int64_t{16346});
    BOOST_CHECK_EQUAL(aside_refused->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);

    // Of an order disclosing 150 that a fill of 180 has left with 120: confirmed, and all 120 of it still open.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message part{};
    part.fields.order_entry_body.order_number.set(9);
    part.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(part.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    part.fields.order_entry_body.volume.set(300);
    part.fields.order_entry_body.price.set(6350880);
    part.fields.order_entry_body.token_no.set(sim::instrument_id);
    part.fields.order_entry_body.st_order_flags.set_ioc(false);
    part.fields.order_entry_body.disclosed_volume.set(150);
    gateway.on_bytes(client, whole(part).data(), whole(part).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 8u);
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message taker{};
    taker.fields.order_entry_body.order_number.set(10);
    taker.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(taker.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    taker.fields.order_entry_body.volume.set(180);
    taker.fields.order_entry_body.price.set(6350880);
    taker.fields.order_entry_body.token_no.set(sim::instrument_id);
    taker.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(taker).data(), whole(taker).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 11u);
    entry::price_modification_message shown{};
    shown.fields.order_number.set(100000000000003);
    shown.fields.price.set(6350860);
    shown.fields.buy_sell.set(static_cast<std::remove_cvref_t<decltype(shown.fields.buy_sell.get().value())>>(1));
    shown.fields.token_no.set(sim::instrument_id);
    gateway.on_bytes(client, whole(shown).data(), whole(shown).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 12u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(11))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* shown_lowered = entry::order_modification_confirmation_message::parse(answer(11));
    BOOST_CHECK_EQUAL(shown_lowered->fields.order_entry_body.order_number.get().value(), 100000000000003u);
    BOOST_CHECK_EQUAL(static_cast<char>(shown_lowered->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(shown_lowered->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(shown_lowered->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{120});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(shown_lowered->fields.order_entry_body.price.get().value()), std::int64_t{6350860});
}

// An order of more than the 600 the gateway holds a quantity to (nnf_freeze_rejection) is rejected as it arrives, and one of
// exactly 600 is taken.
BOOST_AUTO_TEST_CASE(VerifyQuantityOverItsLimitIsRejectedAndTheLimitTaken) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that takes an order, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // 601: rejected by the gateway, restating it, and no order is kept.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message over{};
    over.fields.order_entry_body.order_number.set(7);
    over.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(over.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    over.fields.order_entry_body.volume.set(601);
    over.fields.order_entry_body.price.set(6350880);
    over.fields.order_entry_body.token_no.set(sim::instrument_id);
    over.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(over).data(), whole(over).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* rejected = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16606});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{601});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // 600: taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message most{};
    most.fields.order_entry_body.order_number.set(8);
    most.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(most.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    most.fields.order_entry_body.volume.set(600);
    most.fields.order_entry_body.price.set(6350880);
    most.fields.order_entry_body.token_no.set(sim::instrument_id);
    most.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(most).data(), whole(most).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to 601 is rejected as a modification (nnf_modification_freeze_rejection), and the order stands.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(100000000000001);
    change.fields.order_entry_body.volume.set(601);
    change.fields.order_entry_body.price.set(6350880);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* held = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->header.error_code.get().value_or(decltype(held->header.error_code)::null_value)), std::int64_t{16606});
    BOOST_CHECK_EQUAL(held->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->fields.order_entry_body.volume.get().value()), std::int64_t{601});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// Each value the gateway takes of no order (Rejects), stated by an order breaking that rule alone: rejected under that rule's
// code; and the same of a modification, where the gateway holds one to the rule too, its order standing.
BOOST_AUTO_TEST_CASE(VerifyFieldOutsideWhatTheGatewayTakesIsRejectedUnderItsCode) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that takes an order, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    {   // nnf_book_rejection: book_type 2
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.book_type.get().value())>>(2));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16406});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_mit_rejection: mit 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.st_order_flags.set_mit(true);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16446});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_regular_lot_sl_rejection: book_type 1, sl 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.book_type.get().value())>>(1));
        order.fields.order_entry_body.st_order_flags.set_sl(true);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_regular_lot_trigger_rejection: book_type 1, trigger_price 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.book_type.get().value())>>(1));
        order.fields.order_entry_body.trigger_price.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.trigger_price.get().value())>>(1));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 5u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(4));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_stop_loss_sl_rejection: book_type 3, sl 0
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.book_type.get().value())>>(3));
        order.fields.order_entry_body.st_order_flags.set_sl(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 6u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(5));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_stop_loss_trigger_rejection: book_type 3, trigger_price 0, sl 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.book_type.get().value())>>(3));
        order.fields.order_entry_body.trigger_price.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.trigger_price.get().value())>>(0));
        order.fields.order_entry_body.st_order_flags.set_sl(true);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(6))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(6));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_gtc_rejection: gtc 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.st_order_flags.set_gtc(true);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 8u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(7))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(7));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16667});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_gtd_rejection: good_till_date 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.good_till_date.good_till_date_seconds.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value())>>(1));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 9u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(8))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(8));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16667});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_aon_rejection: aon 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.st_order_flags.set_aon(true);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 10u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(9))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(9));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16317});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_mf_rejection: mf 1
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.st_order_flags.set_mf(true);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 11u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(10))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(10));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16318});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_client_account_rejection: account_number the same as broker_id
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.pro_client_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.pro_client_indicator.get().value())>>(1));
        order.fields.order_entry_body.account_number.set("90001");
        order.fields.order_entry_body.broker_id.set("90001");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 12u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(11))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(11));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16585});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_broker_account_rejection: account_number stated
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.pro_client_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.pro_client_indicator.get().value())>>(2));
        order.fields.order_entry_body.account_number.set("90001");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 13u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(12))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(12));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16585});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    // An order breaking none is taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message taken{};
    taken.fields.order_entry_body.order_number.set(8);
    taken.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(taken.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    taken.fields.order_entry_body.volume.set(300);
    taken.fields.order_entry_body.price.set(6350880);
    taken.fields.order_entry_body.token_no.set(sim::instrument_id);
    taken.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(taken).data(), whole(taken).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 14u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(13))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    {   // nnf_modification_side: another side than its order's
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 15u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(14))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(14));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16405});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_book_rejection: book_type 2
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(2));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 16u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(15))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(15));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16406});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_mit_rejection: mit 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.st_order_flags.set_mit(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 17u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(16))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(16));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16446});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_regular_lot_sl_rejection: book_type 1, sl 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(1));
        change.fields.order_entry_body.st_order_flags.set_sl(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 18u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(17))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(17));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_regular_lot_trigger_rejection: book_type 1, trigger_price 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(1));
        change.fields.order_entry_body.trigger_price.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.trigger_price.get().value())>>(1));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 19u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(18))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(18));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_stop_loss_sl_rejection: book_type 3, sl 0
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(3));
        change.fields.order_entry_body.st_order_flags.set_sl(false);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 20u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(19))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(19));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_stop_loss_trigger_rejection: book_type 3, trigger_price 0, sl 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(3));
        change.fields.order_entry_body.trigger_price.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.trigger_price.get().value())>>(0));
        change.fields.order_entry_body.st_order_flags.set_sl(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 21u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(20))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(20));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_gtc_rejection: gtc 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.st_order_flags.set_gtc(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 22u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(21))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(21));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16667});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_gtd_rejection: good_till_date 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.good_till_date.good_till_date_seconds.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value())>>(1));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 23u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(22))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(22));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16667});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_aon_rejection: aon 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.st_order_flags.set_aon(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 24u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(23))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(23));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16317});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_mf_rejection: mf 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.st_order_flags.set_mf(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 25u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(24))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(24));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16318});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// The instrument is declared with a tick of 20: an order priced off its tick, 6350881, is refused, and one on its tick, 6350880, is taken.
BOOST_AUTO_TEST_CASE(VerifyPriceOffItsTickIsRefused) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // Priced off its tick: refused, told why as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message bad{};
    bad.fields.order_entry_body.order_number.set(7);
    bad.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(bad.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    bad.fields.order_entry_body.volume.set(300);
    bad.fields.order_entry_body.price.set(6350881);
    bad.fields.order_entry_body.token_no.set(sim::instrument_id);
    bad.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(bad).data(), whole(bad).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16283});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Priced on its tick: taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message good{};
    good.fields.order_entry_body.order_number.set(8);
    good.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    good.fields.order_entry_body.volume.set(300);
    good.fields.order_entry_body.price.set(6350880);
    good.fields.order_entry_body.token_no.set(sim::instrument_id);
    good.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(good).data(), whole(good).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to the price off its tick is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(100000000000002);
    change.fields.order_entry_body.volume.set(300);
    change.fields.order_entry_body.price.set(6350881);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{6350881});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16283});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// The instrument is declared with a daily limit of 10% either side of 6350880: an order priced one tick beyond the upper limit, 6985980, is refused, and one at the upper limit itself, 6985960, is taken.
BOOST_AUTO_TEST_CASE(VerifyPriceBeyondItsDailyLimitIsRefused) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // Priced one tick beyond the upper limit: refused, told why as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message bad{};
    bad.fields.order_entry_body.order_number.set(7);
    bad.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(bad.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    bad.fields.order_entry_body.volume.set(300);
    bad.fields.order_entry_body.price.set(6985980);
    bad.fields.order_entry_body.token_no.set(sim::instrument_id);
    bad.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(bad).data(), whole(bad).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16284});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Priced at the upper limit itself: taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message good{};
    good.fields.order_entry_body.order_number.set(8);
    good.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    good.fields.order_entry_body.volume.set(300);
    good.fields.order_entry_body.price.set(6985960);
    good.fields.order_entry_body.token_no.set(sim::instrument_id);
    good.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(good).data(), whole(good).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to the price one tick beyond the upper limit is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(100000000000002);
    change.fields.order_entry_body.volume.set(300);
    change.fields.order_entry_body.price.set(6985980);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{6985980});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16284});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// The instrument is declared with a lot of 30: an order of 301, off its lot, is refused, and one of 300 is taken.
BOOST_AUTO_TEST_CASE(VerifyQuantityOffItsLotIsRefused) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // Off its lot: refused, told why as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message bad{};
    bad.fields.order_entry_body.order_number.set(7);
    bad.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(bad.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    bad.fields.order_entry_body.volume.set(301);
    bad.fields.order_entry_body.price.set(6350880);
    bad.fields.order_entry_body.token_no.set(sim::instrument_id);
    bad.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(bad).data(), whole(bad).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16328});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Of whole lots: taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message good{};
    good.fields.order_entry_body.order_number.set(8);
    good.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    good.fields.order_entry_body.volume.set(300);
    good.fields.order_entry_body.price.set(6350880);
    good.fields.order_entry_body.token_no.set(sim::instrument_id);
    good.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(good).data(), whole(good).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to 301, off its lot, is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(100000000000002);
    change.fields.order_entry_body.volume.set(301);
    change.fields.order_entry_body.price.set(6350880);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{301});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{6350880});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16328});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// An order in the book modified to state a trigger price leaves it, and one modified to state none is in it again: each
// is confirmed, and the order stays open under its own reference.
BOOST_AUTO_TEST_CASE(VerifyRestingOrderModifiedToAStopTradesWithNothingUntilModifiedBack) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };


    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // A buy of 300 at 6350880 rests, and is modified to state a trigger price of 6350900, at 6350900.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    entry::order_modification_request_message stopped{};
    stopped.fields.order_entry_body.order_number.set(100000000000001);
    stopped.fields.order_entry_body.volume.set(300);
    stopped.fields.order_entry_body.price.set(6350900);
    stopped.fields.order_entry_body.trigger_price.set(6350900);
    stopped.fields.order_entry_body.token_no.set(sim::instrument_id);
    stopped.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(stopped.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    gateway.on_bytes(client, whole(stopped).data(), whole(stopped).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* held = entry::order_modification_confirmation_message::parse(answer(2));
    BOOST_CHECK_EQUAL(held->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->fields.order_entry_body.volume.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->fields.order_entry_body.price.get().value()), std::int64_t{6350900});
    BOOST_CHECK_EQUAL(static_cast<char>(held->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(held->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A sell of 300 at 6350880 trades with nothing, and rests.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message offer{};
    offer.fields.order_entry_body.order_number.set(8);
    offer.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(offer.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    offer.fields.order_entry_body.volume.set(300);
    offer.fields.order_entry_body.price.set(6350880);
    offer.fields.order_entry_body.token_no.set(sim::instrument_id);
    offer.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(offer).data(), whole(offer).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);

    // Modified to state no trigger price, it is confirmed, and trades with the sell: both are done.
    entry::order_modification_request_message given{};
    given.fields.order_entry_body.order_number.set(100000000000001);
    given.fields.order_entry_body.volume.set(300);
    given.fields.order_entry_body.price.set(6350900);
    given.fields.order_entry_body.token_no.set(sim::instrument_id);
    given.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(given.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    gateway.on_bytes(client, whole(given).data(), whole(given).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* back = entry::order_modification_confirmation_message::parse(answer(4));
    BOOST_CHECK_EQUAL(back->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(back->fields.order_entry_body.volume.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(back->fields.order_entry_body.price.get().value()), std::int64_t{6350900});
    BOOST_CHECK_EQUAL(static_cast<char>(back->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(back->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(back->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// One request (nnf_kill_switch) cancels each order it picks: none where it names an instrument no order is for, and every one where it
// names none, but one entered as the venue leaves out of it.
BOOST_AUTO_TEST_CASE(VerifyOneRequestCancelsEachOrderItPicks) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message first{};
    first.fields.order_entry_body.order_number.set(7);
    first.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(first.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    first.fields.order_entry_body.volume.set(300);
    first.fields.order_entry_body.price.set(6350880);
    first.fields.order_entry_body.token_no.set(sim::instrument_id);
    first.fields.order_entry_body.st_order_flags.set_ioc(false);
    first.fields.order_entry_body.st_order_flags.set_order_pre_open(false);
    gateway.on_bytes(client, whole(first).data(), whole(first).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message second{};
    second.fields.order_entry_body.order_number.set(8);
    second.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    second.fields.order_entry_body.volume.set(300);
    second.fields.order_entry_body.price.set(6350880);
    second.fields.order_entry_body.token_no.set(sim::instrument_id);
    second.fields.order_entry_body.st_order_flags.set_ioc(false);
    second.fields.order_entry_body.st_order_flags.set_order_pre_open(false);
    gateway.on_bytes(client, whole(second).data(), whole(second).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message kept{};
    kept.fields.order_entry_body.order_number.set(9);
    kept.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(kept.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    kept.fields.order_entry_body.volume.set(300);
    kept.fields.order_entry_body.price.set(6350880);
    kept.fields.order_entry_body.token_no.set(sim::instrument_id);
    kept.fields.order_entry_body.st_order_flags.set_ioc(false);
    kept.fields.order_entry_body.st_order_flags.set_order_pre_open(true);
    gateway.on_bytes(client, whole(kept).data(), whole(kept).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 3u);

    // Naming another instrument: nothing is cancelled.
    entry::kill_switch_request_message other{};
    other.fields.order_entry_body.token_no.set(1);
    gateway.on_bytes(client, whole(other).data(), whole(other).size());
    BOOST_CHECK_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 3u);
    // Naming none: each it picks is cancelled, and answered.
    entry::kill_switch_request_message all{};
    all.fields.order_entry_body.token_no.set(-1);
    gateway.on_bytes(client, whole(all).data(), whole(all).size());
    BOOST_CHECK_EQUAL(sent.size(), 6u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// As its session ends, a client declared with CancelOnLogout has each order nnf_cancel_all_on_logout picks cancelled, and no other.
BOOST_AUTO_TEST_CASE(VerifyEveryOrderOfAClientSetSoAreCancelledAsItsSessionEnds) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10002", "taker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10002));
    login.fields.password.set("taker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message picked{};
    picked.fields.order_entry_body.order_number.set(7);
    picked.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(picked.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    picked.fields.order_entry_body.volume.set(300);
    picked.fields.order_entry_body.price.set(6350880);
    picked.fields.order_entry_body.token_no.set(sim::instrument_id);
    picked.fields.order_entry_body.st_order_flags.set_ioc(false);
    picked.fields.order_entry_body.st_order_flags.set_order_pre_open(false);
    gateway.on_bytes(client, whole(picked).data(), whole(picked).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message left{};
    left.fields.order_entry_body.order_number.set(8);
    left.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(left.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    left.fields.order_entry_body.volume.set(300);
    left.fields.order_entry_body.price.set(6350880);
    left.fields.order_entry_body.token_no.set(sim::instrument_id);
    left.fields.order_entry_body.st_order_flags.set_ioc(false);
    left.fields.order_entry_body.st_order_flags.set_order_pre_open(true);
    gateway.on_bytes(client, whole(left).data(), whole(left).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 2u);
    gateway.disconnect(client);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// As its session ends, every client has each order nnf_cancel_marked_on_logout picks cancelled, and no other.
BOOST_AUTO_TEST_CASE(VerifyOrdersMarkedForItAreCancelledAsItsSessionEnds) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message picked{};
    picked.fields.order_entry_body.order_number.set(7);
    picked.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(picked.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    picked.fields.order_entry_body.volume.set(300);
    picked.fields.order_entry_body.price.set(6350880);
    picked.fields.order_entry_body.token_no.set(sim::instrument_id);
    picked.fields.order_entry_body.st_order_flags.set_ioc(false);
    picked.fields.order_entry_body.additional_order_flags.set_col(true);
    picked.fields.order_entry_body.st_order_flags.set_order_pre_open(false);
    gateway.on_bytes(client, whole(picked).data(), whole(picked).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message left{};
    left.fields.order_entry_body.order_number.set(8);
    left.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(left.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    left.fields.order_entry_body.volume.set(300);
    left.fields.order_entry_body.price.set(6350880);
    left.fields.order_entry_body.token_no.set(sim::instrument_id);
    left.fields.order_entry_body.st_order_flags.set_ioc(false);
    left.fields.order_entry_body.additional_order_flags.set_col(false);
    left.fields.order_entry_body.st_order_flags.set_order_pre_open(true);
    gateway.on_bytes(client, whole(left).data(), whole(left).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 2u);
    gateway.disconnect(client);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// Suspended (nnf_suspended_rejection): an order it refuses, entered by a client the venue declares with it, reaches no engine; entered by one
// declared with none, it is taken.
BOOST_AUTO_TEST_CASE(VerifySuspendedRefusesTheOrdersOfItsOwnClientAlone_nnf_suspended_rejection) {
    {   // declared with it
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10014", "suspend1");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10014));
        login.fields.password.set("suspend1");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16798});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // declared with none
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10001", "maker001");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// Closeout (nnf_closeout_rejection): an order it refuses, entered by a client the venue declares with it, reaches no engine; entered by one
// declared with none, it is taken.
BOOST_AUTO_TEST_CASE(VerifyCloseoutRefusesTheOrdersOfItsOwnClientAlone_nnf_closeout_rejection) {
    {   // declared with it
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10013", "close001");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10013));
        login.fields.password.set("close001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16686});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // declared with none
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10001", "maker001");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// UserOrderQuantityLimit (nnf_quantity_limit_rejection): an order it refuses, entered by a client the venue declares with it, reaches no engine; entered by one
// declared with none, it is taken.
BOOST_AUTO_TEST_CASE(VerifyUserOrderQuantityLimitRefusesTheOrdersOfItsOwnClientAlone_nnf_quantity_limit_rejection) {
    {   // declared with it
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10011", "limit001");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10011));
        login.fields.password.set("limit001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(180);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{17045});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // declared with none
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10001", "maker001");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(180);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// UserOrderValueLimit (nnf_value_limit_rejection): an order it refuses, entered by a client the venue declares with it, reaches no engine; entered by one
// declared with none, it is taken.
BOOST_AUTO_TEST_CASE(VerifyUserOrderValueLimitRefusesTheOrdersOfItsOwnClientAlone_nnf_value_limit_rejection) {
    {   // declared with it
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10012", "limit002");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10012));
        login.fields.password.set("limit002");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(90);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16443});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // declared with none
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10001", "maker001");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
        sim::IpcEngineServer ipc_server(engine.day());
        to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

        // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
        const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::sign_on_request_in_message login{};
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(90);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// A term an order was entered without and a modification of it states, where the venue takes no change of it: rejected, the order standing.
BOOST_AUTO_TEST_CASE(VerifyTermAnOrderKeepsIsNotChangedByAModification) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };


    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message login{};
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10001));
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.order_number.set(7);
    standing.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    standing.fields.order_entry_body.volume.set(300);
    standing.fields.order_entry_body.price.set(6350880);
    standing.fields.order_entry_body.token_no.set(sim::instrument_id);
    standing.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    {   // nnf_modification_col
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.additional_order_flags.set_col(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16346});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

