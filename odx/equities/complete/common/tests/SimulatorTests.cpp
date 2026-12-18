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
#include "protocols/marketdata/itch/PacketPublisher.hpp"

namespace entry = ::odx::odxequities::pts::ouch::v2_0;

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
// Itch: the publisher frames a packet its own model reads back.
BOOST_AUTO_TEST_CASE(itch_publishes_a_packet_its_model_reads) {
    std::string packet;
    sim::itch::PacketPublisher publisher("ODXITCHS01", [&](const char* b, std::size_t n) { packet.assign(b, n); });

    const char message[] = { 'A', 'B', 'C', 'D' };
    publisher.publish_message(message, sizeof message);
    publisher.publish_message(message, sizeof message);
    publisher.flush();

    BOOST_REQUIRE_EQUAL(packet.size(), sizeof(odx::odxequities::pts::itch::v2_2::packet_header) + 2 * sizeof message);
    const auto* header = odx::odxequities::pts::itch::v2_2::packet_header::parse(reinterpret_cast<const std::byte*>(packet.data()));
    BOOST_CHECK_EQUAL(header->session.get_trimmed().value(), "ODXITCHS01");
    BOOST_CHECK_EQUAL(header->sequence_number.get().value(), 1u);
    BOOST_CHECK_EQUAL(header->message_count.get().value(), 2u);
    BOOST_CHECK_EQUAL(publisher.next_seq(), 3u);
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
    gateway.allow("MAKER1", "maker10000");

    const auto broken = gateway.connect([](const char*, std::size_t) {});
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    gateway.on_bytes(broken, unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(forwarded, 0u);

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet login{};
    login.fields.username.set("MAKER1");
    login.fields.password.set("maker10000");
    login.fields.requested_session.set("");
    login.fields.requested_sequence_number.set("0");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    BOOST_CHECK(!gateway.ended(client));
    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message order{};
    order.fields.order_token.set(7);
    order.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.buy_sell_indicator.get().value())>>('B'));
    order.fields.quantity.set(1000);
    order.fields.price.set(10000);
    order.fields.orderbook_id.set("9999");
    order.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(order.fields.time_in_force.get().value())>>(99999));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_CHECK_EQUAL(forwarded, 1u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

#include "protocols/orderentry/SoupBinClient.hpp"

namespace {
// A venue that admits every client, and what a client's owner is told, each counted.
struct admitting {
    template <typename... Presented> std::optional<sim::orderentry::soupbin::status> login(Presented&&...) { return std::nullopt; }
    template <typename... Asked> bool sent(Asked&&...) const { return true; }
    template <typename... Said> void silent(Said&&...) {}
    template <typename... Said> void logout(Said&&...) {}
    template <typename... Said> void message(Said&&...) {}
};
struct owner {
    int accepted_times = 0;
    template <typename... Said> void accepted(Said&&...) { ++accepted_times; }
    int rejected_times = 0;
    template <typename... Said> void rejected(Said&&...) { ++rejected_times; }
    int message_times = 0;
    template <typename... Said> void message(Said&&...) { ++message_times; }
    int ended_times = 0;
    template <typename... Said> void ended(Said&&...) { ++ended_times; }
    int silent_times = 0;
    template <typename... Said> void silent(Said&&...) { ++silent_times; }
};
}

// A frame the client cannot read, as it logs in: it is let go, and the venue's answer after it is heard.
BOOST_AUTO_TEST_CASE(VerifyClientHearsItsVenueAgainAfterAMalformedFrame) {
    std::deque<std::string> up, down;
    admitting venue;
    owner told;
    auto to_venue = [&](const char* b, std::size_t n) { up.emplace_back(b, n); };
    auto to_client = [&](const char* b, std::size_t n) { down.emplace_back(b, n); };
    sim::orderentry::soupbin::Client<decltype(to_venue), owner> reader(to_venue, told);

    reader.login();
    const std::string unread(64, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    reader.on_bytes(unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(told.accepted_times, 0);

    sim::orderentry::soupbin::Session<decltype(to_client), admitting> session("TEST", to_client, venue);
    for (int turn = 0; turn < 8; ++turn) {
        for (; !up.empty(); up.pop_front()) { session.on_bytes(up.front().data(), up.front().size()); }
        for (; !down.empty(); down.pop_front()) { reader.on_bytes(down.front().data(), down.front().size()); }
    }
    BOOST_CHECK_EQUAL(told.accepted_times, 1);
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
// A client logs in, enters an order, is filled by the engine and cancels what is left.
BOOST_AUTO_TEST_CASE(gateway_admits_fills_and_cancels_an_order) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("MAKER1", "maker10000");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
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
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet login{};
    login.fields.username.set("MAKER1");
    login.fields.password.set("maker10000");
    login.fields.requested_session.set("");
    login.fields.requested_sequence_number.set("0");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message order{};
    order.fields.order_token.set(7);
    order.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.buy_sell_indicator.get().value())>>('B'));
    order.fields.quantity.set(1000);
    order.fields.price.set(10000);
    order.fields.orderbook_id.set("9999");
    order.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(order.fields.time_in_force.get().value())>>(99999));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    const auto* accepted = entry::order_accepted_message::parse(answer(1));
    BOOST_CHECK_EQUAL(accepted->fields.order_token.get().value(), 7u);

    // The engine fills part of it against an order of its own
    engine.on_new_order(matching::Order{ 99, matching::Side::Sell, 10000, 400 });
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* filled = entry::order_executed_message::parse(answer(2));
    BOOST_CHECK_EQUAL(filled->fields.order_token.get().value(), 7u);
    BOOST_CHECK_EQUAL(filled->fields.executed_quantity.get().value(), 400u);

    // The client cancels, and is told what was left
    entry::cancel_order_message request{};
    request.fields.order_token.set(7);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::order_canceled_message::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_token.get().value(), 7u);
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
    auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(gatewaymakerbasic_emit)> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 3);
    gatewaymakerbasic.allow("MAKER1", "maker10000");
    gatewaymakerbasic.allow("TAKER1", "taker10000");
    gatewaymakerbasic.allow("REPLAY", "replay0000");
    gatewaymakerbasic.allow("TESTER", "tester0000");
    sim::IpcEventServer gatewaymakerbasic_events(
        [&](const sim::ipc_ns::trade_message& t) { resting = t.resting_order_id.get().value(); aggressor = t.aggressor_order_id.get().value(); gatewaymakerbasic.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakerbasic.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakerbasic.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {});

    // TakerBasic's gateway, gateway 2 of 3: it numbers 2, 5, 8 ...
    std::vector<std::string> takerbasic_sent;
    auto gatewaytakerbasic_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(gatewaytakerbasic_emit)> gatewaytakerbasic(gatewaytakerbasic_emit, 2, 3);
    gatewaytakerbasic.allow("MAKER1", "maker10000");
    gatewaytakerbasic.allow("TAKER1", "taker10000");
    gatewaytakerbasic.allow("REPLAY", "replay0000");
    gatewaytakerbasic.allow("TESTER", "tester0000");
    sim::IpcEventServer gatewaytakerbasic_events(
        [&](const sim::ipc_ns::trade_message& t) { gatewaytakerbasic.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakerbasic.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakerbasic.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {});

    // The engine's events, told to every gateway.
    auto event_emit = [&](const char* b, std::size_t n) {
        gatewaymakerbasic_events.on_message(std::string_view(b, n));
        gatewaytakerbasic_events.on_message(std::string_view(b, n));
    };
    matching::MatchingEngine engine(
        [&](const matching::Trade& t)  { sim::emit_trade(event_emit, t); },
        [&](const matching::Order& o) { sim::emit_rested(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_canceled(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_eliminated(event_emit, o); },
        [&](const matching::Order& o) { sim::emit_accepted(event_emit, o); });
    sim::IpcEngineServer ipc_server(engine);
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    const auto makerbasic_client = gatewaymakerbasic.connect([&](const char* b, std::size_t n) { makerbasic_sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto makerbasic_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(makerbasic_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet makerbasic_login{};
    makerbasic_login.fields.username.set("MAKER1");
    makerbasic_login.fields.password.set("maker10000");
    makerbasic_login.fields.requested_session.set("");
    makerbasic_login.fields.requested_sequence_number.set("0");
    gatewaymakerbasic.on_bytes(makerbasic_client, whole(makerbasic_login).data(), whole(makerbasic_login).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(makerbasic_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    const auto takerbasic_client = gatewaytakerbasic.connect([&](const char* b, std::size_t n) { takerbasic_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto takerbasic_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(takerbasic_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet takerbasic_login{};
    takerbasic_login.fields.username.set("TAKER1");
    takerbasic_login.fields.password.set("taker10000");
    takerbasic_login.fields.requested_session.set("");
    takerbasic_login.fields.requested_sequence_number.set("0");
    gatewaytakerbasic.on_bytes(takerbasic_client, whole(takerbasic_login).data(), whole(takerbasic_login).size());
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(takerbasic_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    // MakerBasic buys 1000, and only its own gateway answers.
    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message buy{};
    buy.fields.order_token.set(7);
    buy.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(buy.fields.buy_sell_indicator.get().value())>>('B'));
    buy.fields.quantity.set(1000);
    buy.fields.price.set(10000);
    buy.fields.orderbook_id.set("9999");
    buy.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(buy.fields.time_in_force.get().value())>>(99999));
    gatewaymakerbasic.on_bytes(makerbasic_client, whole(buy).data(), whole(buy).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 2u);
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 1u);
    BOOST_CHECK_EQUAL(gatewaymakerbasic.open_orders(), 1u);
    BOOST_CHECK_EQUAL(gatewaytakerbasic.open_orders(), 0u);

    // TakerBasic sells 400 into it, and each gateway tells its own trader of its side of the fill.
    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message sell{};
    sell.fields.order_token.set(8);
    sell.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(sell.fields.buy_sell_indicator.get().value())>>('S'));
    sell.fields.quantity.set(400);
    sell.fields.price.set(10000);
    sell.fields.orderbook_id.set("9999");
    sell.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(sell.fields.time_in_force.get().value())>>(99999));
    gatewaytakerbasic.on_bytes(takerbasic_client, whole(sell).data(), whole(sell).size());
    BOOST_REQUIRE_EQUAL(makerbasic_sent.size(), 3u);
    BOOST_REQUIRE_EQUAL(takerbasic_sent.size(), 3u);
    const auto* bought = entry::order_executed_message::parse(makerbasic_answer(2));
    BOOST_CHECK_EQUAL(bought->fields.order_token.get().value(), 7u);
    BOOST_CHECK_EQUAL(bought->fields.executed_quantity.get().value(), 400u);
    const auto* sold = entry::order_executed_message::parse(takerbasic_answer(2));
    BOOST_CHECK_EQUAL(sold->fields.order_token.get().value(), 8u);
    BOOST_CHECK_EQUAL(sold->fields.executed_quantity.get().value(), 400u);
    // MakerBasic's buy rests with 600 left; TakerBasic's sell is done.
    BOOST_CHECK_EQUAL(gatewaymakerbasic.open_orders(), 1u);
    BOOST_CHECK_EQUAL(gatewaytakerbasic.open_orders(), 0u);

    // Each order carries the number its own gateway gave it: each gateway's first.
    BOOST_CHECK_EQUAL(resting, 1u);
    BOOST_CHECK_EQUAL(aggressor, 2u);
}

// The day walked to its end refuses an order, and the client is told it is canceled.
BOOST_AUTO_TEST_CASE(VerifyRefusedOrderIsCanceledClosed) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("MAKER1", "maker10000");

    std::size_t traded = 0, rested = 0;
    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message&) { ++traded; },
        [&](const sim::ipc_ns::order_rested_message&) { ++rested; },
        [](const sim::ipc_ns::order_canceled_message&) {},
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with, in order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Start));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Halt));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Resume));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Close));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::End));

    const auto client = gateway.connect([&](const char* b, std::size_t n) { sent.emplace_back(b, n); });
    const auto whole = [](const auto& packet) {
        return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
    };
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::login_request_packet login{};
    login.fields.username.set("MAKER1");
    login.fields.password.set("maker10000");
    login.fields.requested_session.set("");
    login.fields.requested_sequence_number.set("0");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

    // An order the gateway admits, answered once the engine has it
    entry::enter_order_message order{};
    order.fields.order_token.set(7);
    order.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.buy_sell_indicator.get().value())>>('B'));
    order.fields.quantity.set(1000);
    order.fields.price.set(10000);
    order.fields.orderbook_id.set("9999");
    order.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(order.fields.time_in_force.get().value())>>(99999));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Refused by the day, and rejected, as the venue answers a refusal by its phase.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    const auto* refused = entry::order_rejected_message::parse(answer(1));
    BOOST_CHECK_EQUAL(refused->fields.order_token.get().value(), 7u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    // Nothing reached the book.
    BOOST_CHECK_EQUAL(traded, 0u);
    BOOST_CHECK_EQUAL(rested, 0u);
}

