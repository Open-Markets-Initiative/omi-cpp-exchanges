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

namespace entry = ::nse::nsefo::orderentry::nnf::v9_50;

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

    BOOST_REQUIRE_EQUAL(packet.size(), sizeof(nse::nsefo::mtbt::tbt::v7_1::stream_header) + sizeof message);
    const auto* header = nse::nsefo::mtbt::tbt::v7_1::stream_header::parse(reinterpret_cast<const std::byte*>(packet.data()));
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(header->stream_id.get().value()), 1u);
    BOOST_CHECK_EQUAL(header->sequence_number.get().value(), 1u);
    BOOST_CHECK_EQUAL(publisher.next_seq(), 2u);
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
    BOOST_CHECK_EQUAL(filled->fields.response_order_number.get().value(), 1u);
    BOOST_CHECK_EQUAL(filled->fields.fill_quantity.get().value(), 40u);

    // The client cancels, and is told what was left
    entry::order_cancellation_request_message request{};
    request.fields.order_entry_body.order_number.set(1);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 1u);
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
    BOOST_CHECK_EQUAL(bought->fields.response_order_number.get().value(), 1u);
    BOOST_CHECK_EQUAL(bought->fields.fill_quantity.get().value(), 40u);
    const auto* sold = entry::trade_confirmation_message::parse(takerbasic_answer(2));
    BOOST_CHECK_EQUAL(sold->fields.response_order_number.get().value(), 2u);
    BOOST_CHECK_EQUAL(sold->fields.fill_quantity.get().value(), 40u);
    // MakerBasic's buy rests with sixty left; TakerBasic's sell is done.
    BOOST_CHECK_EQUAL(gateway10001.open_orders(), 1u);
    BOOST_CHECK_EQUAL(gateway10002.open_orders(), 0u);

    // Each order carries the number its own gateway gave it: each gateway's first.
    BOOST_CHECK_EQUAL(resting, 1u);
    BOOST_CHECK_EQUAL(aggressor, 2u);
}

