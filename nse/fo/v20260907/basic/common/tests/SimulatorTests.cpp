#define BOOST_TEST_MODULE sim_tests
#include <boost/test/included/unit_test.hpp>

#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include "MatchingEngine.hpp"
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
    order.fields.order_entry_body.volume.set(100);
    order.fields.order_entry_body.price.set(10000);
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
    order.fields.order_entry_body.volume.set(100);
    order.fields.order_entry_body.price.set(10000);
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
        [](const sim::ipc_ns::order_replaced_message&) {});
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
    order.fields.order_entry_body.volume.set(100);
    order.fields.order_entry_body.price.set(10000);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    // This protocol's confirmation carries the number the exchange gave the order, not the client's, so there is nothing of the client's to check here.

    // The engine fills part of it against an order of its own
    engine.on_new_order(matching::Order{ 99, matching::Side::Sell, 10000, 40 });
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* filled = entry::trade_confirmation_message::parse(answer(2));
    BOOST_CHECK_EQUAL(filled->fields.response_order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(filled->fields.fill_quantity.get().value(), 40u);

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
        [](const sim::ipc_ns::order_replaced_message&) {});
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
    order.fields.order_entry_body.volume.set(100);
    order.fields.order_entry_body.price.set(10000);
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

// MakerBasic buys through its own gateway and TakerBasic sells into it through another: the engine
// tells both gateways of every event, and each answers only the orders it numbered.
BOOST_AUTO_TEST_CASE(VerifyEachTradersGatewayAnswersOnlyItsOwnOrders) {
    std::function<void(const char*, std::size_t)> to_engine;
    // The two orders' numbers, as the trade the engine makes carries them.
    std::uint64_t resting = 0, aggressor = 0;

    // MakerBasic's gateway, gateway 1 of 3: it numbers 1, 4, 7 ...
    std::vector<std::string> makerbasic_sent;
    auto gateway10001_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(gateway10001_emit)> gateway10001(gateway10001_emit, 1, 3);
    gateway10001.allow("10001", "maker001");
    gateway10001.allow("10002", "taker001");
    gateway10001.allow("10003", "tester01");
    sim::IpcEventServer gateway10001_events(
        [&](const sim::ipc_ns::trade_message& t) { resting = t.resting_order_id.get().value(); aggressor = t.aggressor_order_id.get().value(); gateway10001.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway10001.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway10001.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {});

    // TakerBasic's gateway, gateway 2 of 3: it numbers 2, 5, 8 ...
    std::vector<std::string> takerbasic_sent;
    auto gateway10002_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(gateway10002_emit)> gateway10002(gateway10002_emit, 2, 3);
    gateway10002.allow("10001", "maker001");
    gateway10002.allow("10002", "taker001");
    gateway10002.allow("10003", "tester01");
    sim::IpcEventServer gateway10002_events(
        [&](const sim::ipc_ns::trade_message& t) { gateway10002.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway10002.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway10002.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {});

    // The engine's events, told to every gateway.
    auto event_emit = [&](const char* b, std::size_t n) {
        gateway10001_events.on_message(std::string_view(b, n));
        gateway10002_events.on_message(std::string_view(b, n));
    };
    matching::MatchingEngine engine(
        [&](const matching::Trade& t)  { sim::emit_trade(event_emit, t); },
        [&](const matching::Order& o) { sim::emit_rested(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_canceled(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_eliminated(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_accepted(event_emit, o); });
    sim::IpcEngineServer ipc_server(engine);
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    const auto makerbasic_client = gateway10001.connect([&](const char* b, std::size_t n) { makerbasic_sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.message_length.get().value());
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto makerbasic_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(makerbasic_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message makerbasic_login{};
    makerbasic_login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(makerbasic_login.fields.user_id.get().value())>>(10001));
    makerbasic_login.fields.password.set("maker001");
    gateway10001.on_bytes(makerbasic_client, whole(makerbasic_login).data(), whole(makerbasic_login).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(makerbasic_answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(makerbasic_answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(makerbasic_answer(0))->error_code)::null_value)), 0u);

    const auto takerbasic_client = gateway10002.connect([&](const char* b, std::size_t n) { takerbasic_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto takerbasic_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(takerbasic_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message takerbasic_login{};
    takerbasic_login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(takerbasic_login.fields.user_id.get().value())>>(10002));
    takerbasic_login.fields.password.set("taker001");
    gateway10002.on_bytes(takerbasic_client, whole(takerbasic_login).data(), whole(takerbasic_login).size());
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(takerbasic_answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(takerbasic_answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(takerbasic_answer(0))->error_code)::null_value)), 0u);

    // MakerBasic buys a hundred, and only its own gateway answers.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message buy{};
    buy.fields.order_entry_body.order_number.set(7);
    buy.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(buy.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    buy.fields.order_entry_body.volume.set(100);
    buy.fields.order_entry_body.price.set(10000);
    buy.fields.order_entry_body.token_no.set(sim::instrument_id);
    buy.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway10001.on_bytes(makerbasic_client, whole(buy).data(), whole(buy).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 2u);
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 1u);
    BOOST_CHECK_EQUAL(gateway10001.open_orders(), 1u);
    BOOST_CHECK_EQUAL(gateway10002.open_orders(), 0u);

    // TakerBasic sells forty into it, and each gateway tells its own trader of its side of the fill.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message sell{};
    sell.fields.order_entry_body.order_number.set(8);
    sell.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(sell.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    sell.fields.order_entry_body.volume.set(40);
    sell.fields.order_entry_body.price.set(10000);
    sell.fields.order_entry_body.token_no.set(sim::instrument_id);
    sell.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway10002.on_bytes(takerbasic_client, whole(sell).data(), whole(sell).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 3u);
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 3u);
    const auto* bought = entry::trade_confirmation_message::parse(makerbasic_answer(2));
    BOOST_CHECK_EQUAL(bought->fields.response_order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(bought->fields.fill_quantity.get().value(), 40u);
    const auto* sold = entry::trade_confirmation_message::parse(takerbasic_answer(2));
    BOOST_CHECK_EQUAL(sold->fields.response_order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(sold->fields.fill_quantity.get().value(), 40u);
    // MakerBasic's buy rests with sixty left; TakerBasic's sell is done.
    BOOST_CHECK_EQUAL(gateway10001.open_orders(), 1u);
    BOOST_CHECK_EQUAL(gateway10002.open_orders(), 0u);

    // Each order carries the number its own gateway gave it: each gateway's first.
    BOOST_CHECK_EQUAL(resting, 100000000000001u);
    BOOST_CHECK_EQUAL(aggressor, 100000000000002u);

    // TakerBasic cancels by the number of MakerBasic's order: refused, MakerBasic hears nothing, and its order stands.
    entry::order_cancellation_request_message guessed{};
    guessed.fields.order_entry_body.order_number.set(100000000000001);
    gateway10002.on_bytes(takerbasic_client, whole(guessed).data(), whole(guessed).size());
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(takerbasic_answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* guess_refused = entry::order_response_message::parse(takerbasic_answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(guess_refused->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(guess_refused->header.error_code.get().value_or(decltype(guess_refused->header.error_code)::null_value)), std::int64_t{16014});
    BOOST_CHECK_EQUAL(makerbasic_sent.size(), 3u);
    BOOST_CHECK_EQUAL(gateway10001.open_orders(), 1u);

    // The number MakerBasic's next order would be given, which none has yet: a number the venue gave no order.
    entry::order_cancellation_request_message early{};
    early.fields.order_entry_body.order_number.set(100000000000004);
    gateway10002.on_bytes(takerbasic_client, whole(early).data(), whole(early).size());
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(takerbasic_answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* early_refused = entry::order_response_message::parse(takerbasic_answer(4));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(early_refused->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(early_refused->header.error_code.get().value_or(decltype(early_refused->header.error_code)::null_value)), std::int64_t{16013});
    BOOST_CHECK_EQUAL(makerbasic_sent.size(), 3u);
    BOOST_CHECK_EQUAL(gateway10001.open_orders(), 1u);
}

