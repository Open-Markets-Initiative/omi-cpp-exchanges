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
    gateway.allow("10001", "alice001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::order_triggered_message&) {});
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
    login.fields.password.set("alice001");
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
    BOOST_CHECK_EQUAL(filled->fields.response_order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(filled->fields.fill_quantity.get().value(), 40u);

    // The client cancels, and is told what was left
    entry::order_cancellation_request_message request{};
    request.fields.order_entry_body.order_number.set(7);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// A client modifies its order: the modification is confirmed, the order stays open under its own reference,
// and a cancel naming it afterwards finds it.
BOOST_AUTO_TEST_CASE(VerifyModificationIsConfirmedAndItsOrderStaysOpen) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "alice001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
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
    login.fields.password.set("alice001");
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

    // Its price modified, one tick lower: confirmed once, as the modification stated it, with all of it still open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(7);
    change.fields.order_entry_body.volume.set(100);
    change.fields.order_entry_body.price.set(9995);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* modified = entry::order_modification_confirmation_message::parse(answer(2));
    BOOST_CHECK_EQUAL(modified->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(modified->fields.order_entry_body.volume.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(modified->fields.order_entry_body.price.get().value()), std::int64_t{9995});
    BOOST_CHECK_EQUAL(static_cast<char>(modified->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(modified->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(modified->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{100});
    // The order is the one order still, and open.
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A cancel naming it by the same reference finds it, and gives up all of it.
    entry::order_cancellation_request_message request{};
    request.fields.order_entry_body.order_number.set(7);
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// An order of more than the 600 the gateway holds a quantity to (nnf_freeze_rejection) is rejected as it arrives, and one of
// exactly 600 is taken.
BOOST_AUTO_TEST_CASE(VerifyQuantityOverItsLimitIsRejectedAndTheLimitTaken) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "alice001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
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
    login.fields.password.set("alice001");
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
    over.fields.order_entry_body.price.set(10000);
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
    most.fields.order_entry_body.price.set(10000);
    most.fields.order_entry_body.token_no.set(sim::instrument_id);
    most.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(most).data(), whole(most).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to 601 is rejected as a modification (nnf_modification_freeze_rejection), and the order stands.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(8);
    change.fields.order_entry_body.volume.set(601);
    change.fields.order_entry_body.price.set(10000);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* held = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->header.error_code.get().value_or(decltype(held->header.error_code)::null_value)), std::int64_t{16606});
    BOOST_CHECK_EQUAL(held->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(held->fields.order_entry_body.volume.get().value()), std::int64_t{601});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// The instrument is declared with a tick of 5: an order priced off its tick, 10001, is refused, and one on its tick, 10000, is taken.
BOOST_AUTO_TEST_CASE(VerifyPriceOffItsTickIsRefused) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "alice001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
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
    login.fields.password.set("alice001");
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
    bad.fields.order_entry_body.volume.set(100);
    bad.fields.order_entry_body.price.set(10001);
    bad.fields.order_entry_body.token_no.set(sim::instrument_id);
    bad.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(bad).data(), whole(bad).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16283});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Priced on its tick: taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message good{};
    good.fields.order_entry_body.order_number.set(8);
    good.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    good.fields.order_entry_body.volume.set(100);
    good.fields.order_entry_body.price.set(10000);
    good.fields.order_entry_body.token_no.set(sim::instrument_id);
    good.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(good).data(), whole(good).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to the price off its tick is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(8);
    change.fields.order_entry_body.volume.set(100);
    change.fields.order_entry_body.price.set(10001);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{10001});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16283});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// The instrument is declared with a daily limit of 10% either side of 10000: an order priced one tick beyond the upper limit, 11005, is refused, and one at the upper limit itself, 11000, is taken.
BOOST_AUTO_TEST_CASE(VerifyPriceBeyondItsDailyLimitIsRefused) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "alice001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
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
    login.fields.password.set("alice001");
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
    bad.fields.order_entry_body.volume.set(100);
    bad.fields.order_entry_body.price.set(11005);
    bad.fields.order_entry_body.token_no.set(sim::instrument_id);
    bad.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(bad).data(), whole(bad).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16284});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Priced at the upper limit itself: taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message good{};
    good.fields.order_entry_body.order_number.set(8);
    good.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    good.fields.order_entry_body.volume.set(100);
    good.fields.order_entry_body.price.set(11000);
    good.fields.order_entry_body.token_no.set(sim::instrument_id);
    good.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(good).data(), whole(good).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to the price one tick beyond the upper limit is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(8);
    change.fields.order_entry_body.volume.set(100);
    change.fields.order_entry_body.price.set(11005);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{11005});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16284});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// The instrument is declared with a lot of 10: an order of 101, off its lot, is refused, and one of 100 is taken.
BOOST_AUTO_TEST_CASE(VerifyQuantityOffItsLotIsRefused) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "alice001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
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
    login.fields.password.set("alice001");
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
    bad.fields.order_entry_body.volume.set(101);
    bad.fields.order_entry_body.price.set(10000);
    bad.fields.order_entry_body.token_no.set(sim::instrument_id);
    bad.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(bad).data(), whole(bad).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16328});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Of whole lots: taken.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message good{};
    good.fields.order_entry_body.order_number.set(8);
    good.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    good.fields.order_entry_body.volume.set(100);
    good.fields.order_entry_body.price.set(10000);
    good.fields.order_entry_body.token_no.set(sim::instrument_id);
    good.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(good).data(), whole(good).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it to 101, off its lot, is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(8);
    change.fields.order_entry_body.volume.set(101);
    change.fields.order_entry_body.price.set(10000);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{101});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{10000});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16328});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

