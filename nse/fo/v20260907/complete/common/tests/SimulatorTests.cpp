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

// --- Replay services asked by a request: what each serves, as a client of its own reads it ---

#include <chrono>
#include <functional>
#include <map>
#include <thread>
#include <type_traits>
#include <utility>
#include "protocols/replay/recovery/ReplayServer.hpp"
#include "protocols/replay/recovery/MtbtRecoveryClient.hpp"
#include "protocols/replay/snapshot/ReplayServer.hpp"
#include "protocols/replay/snapshot/MtbtSnapshotClient.hpp"

namespace {
// A field written as its type holds it.
template <typename Field, typename Value>
void replay_put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }
}

// Recovery: a client asking for a run of what the Mtbt feed published is answered 'S', then served exactly
// that run, each message behind 'Stream Header' under its own number; a request outside it is answered 'E'.
BOOST_AUTO_TEST_CASE(VerifyRecoveryServesTheRunAskedFor) {
    sim::replay::recovery::Server<std::function<void(const char*, std::size_t)>> service("1");
    // Five messages as the feed published them, kept as they came: any bytes will do.
    std::vector<std::string> published;
    for (char n = 1; n <= 5; ++n) {
        published.emplace_back(30, n);
        service.on_message(published.back().data(), published.back().size());
    }
    BOOST_CHECK_EQUAL(service.seen(), 5u);

    struct watcher {
        int answer = -1;   // -1 unanswered, 1 accepted, 0 refused
        std::vector<std::uint64_t> sequences;
        std::vector<std::string> packets;
        void answered(bool accepted) { answer = accepted ? 1 : 0; }
        void message(std::uint64_t sequence, std::string_view packet) { sequences.push_back(sequence); packets.emplace_back(packet); }
    };
    // One request on a connection of its own, made another kind of request where `other` says; what the client was
    // told, and whether the session is over.
    auto ask = [&](std::uint64_t stream, std::uint64_t from, std::uint64_t to, bool other) {
        watcher watched;
        std::string sent;
        auto keep = [&](const char* b, std::size_t n) { sent.assign(b, n); };
        sim::replay::recovery::mtbtrecovery::Client<decltype(keep), watcher> reader(keep, watched);
        const auto session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
        reader.request(stream, from, to);
        if (other) sent[0] = 'Q';
        service.on_bytes(session, sent.data(), sent.size());
        service.pump();
        const bool over = service.ended(session);
        service.disconnect(session);
        return std::make_pair(watched, over);
    };

    // Messages 2 to 4: answered, then each under its own number, framed as the feed framed it.
    const auto served = ask(service.stream(), 2, 4, false);
    BOOST_CHECK_EQUAL(served.first.answer, 1);
    BOOST_REQUIRE_EQUAL(served.first.sequences.size(), 3u);
    for (std::size_t at = 0; at < 3; ++at) {
        const std::string& packet = served.first.packets[at];
        BOOST_CHECK_EQUAL(served.first.sequences[at], at + 2);
        BOOST_REQUIRE_EQUAL(packet.size(), sizeof(::nse::nsefo::recovery::tbt::v7_1::stream_header) + published[at + 1].size());
        BOOST_CHECK(packet.substr(sizeof(::nse::nsefo::recovery::tbt::v7_1::stream_header)) == published[at + 1]);
        const auto* framed = ::nse::nsefo::recovery::tbt::v7_1::stream_header::parse(reinterpret_cast<const std::byte*>(packet.data()));
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(framed->message_length.get().value()), packet.size());
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(framed->stream_id.get().value()), service.stream());
    }
    BOOST_CHECK(served.second);   // served, the session is over

    // One message, its start and end the same.
    const auto one = ask(service.stream(), 5, 5, false);
    BOOST_REQUIRE_EQUAL(one.first.sequences.size(), 1u);
    BOOST_CHECK_EQUAL(one.first.sequences[0], 5u);

    // Each refused, 'E', and nothing served.
    auto refused = [&](const std::pair<watcher, bool>& asked) {
        BOOST_CHECK_EQUAL(asked.first.answer, 0);
        BOOST_CHECK(asked.first.sequences.empty());
        BOOST_CHECK(asked.second == true);   // refused, the session is over
    };
    refused(ask(service.stream(), 4, 6, false));   // past the last message published
    refused(ask(service.stream(), 0, 2, false));   // from 0
    refused(ask(service.stream(), 4, 2, false));   // its start past its end
    refused(ask(service.stream() + 1, 2, 4, false));   // another stream
    refused(ask(service.stream(), 2, 4, true));   // a request of another kind

    // A connection that asks nothing is let go once 1 second(s) have passed, answered nothing.
    const auto silent = service.connect([](const char*, std::size_t) {});
    service.tick();
    BOOST_CHECK(!service.ended(silent));
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    service.tick();
    BOOST_CHECK(service.ended(silent));
    service.disconnect(silent);
}

// Snapshot: the book as the Mtbt feed left it - three orders rested, one restated, one cancelled, one traded against - served as of
// the last message the feed published.
BOOST_AUTO_TEST_CASE(VerifySnapshotServesTheBookAsTheFeedLeftIt) {
    sim::replay::snapshot::Server<std::function<void(const char*, std::size_t)>> service("1");
    auto publish = [&](const auto& message) { service.on_message(reinterpret_cast<const char*>(&message), sizeof message); };
    auto rest = [&](std::uint64_t reference, std::uint64_t quantity) {
        ::nse::nsefo::mtbt::tbt::v7_1::new_order_message m{};
        replay_put(m.fields.order_id, reference);
        replay_put(m.fields.quantity, quantity);
        replay_put(m.fields.price, 10000);
        publish(m);
    };
    rest(1, 100);
    rest(2, 50);
    rest(3, 70);
    // Order 1 restated, 60 at 10010, under its own reference.
    {
        ::nse::nsefo::mtbt::tbt::v7_1::order_modification_message m{};
        replay_put(m.fields.order_id, 1);
        replay_put(m.fields.quantity, 60);
        replay_put(m.fields.price, 10010);
        publish(m);
    }
    // Order 2 cancelled.
    {
        ::nse::nsefo::mtbt::tbt::v7_1::order_cancellation_message m{};
        replay_put(m.fields.order_id, 2);
        publish(m);
    }
    // 20 executed between order 3 and order 1: the trade names both, and both rest.
    {
        ::nse::nsefo::mtbt::tbt::v7_1::trade_message m{};
        replay_put(m.fields.buy_order_id, 3);
        replay_put(m.fields.sell_order_id, 1);
        replay_put(m.fields.trade_quantity, 20);
        publish(m);
    }

    struct watcher {
        int answer = -1;   // -1 unanswered, 1 accepted, 0 refused
        std::uint64_t as_of = 0, records = 0;
        std::map<std::uint64_t, std::pair<std::uint64_t, long long>> orders;   // quantity and price, by reference
        void answered(bool accepted) { answer = accepted ? 1 : 0; }
        void snapshot(std::uint64_t last, std::uint64_t count) { as_of = last; records = count; }
        void message(std::string_view record) {
            const auto& r = *::nse::nsefo::snapshot::tbt::v7_1::new_order_message::parse(reinterpret_cast<const std::byte*>(record.data()));
            orders[static_cast<std::uint64_t>(r.fields.order_id.get().value())] = { static_cast<std::uint64_t>(r.fields.quantity.get().value()), static_cast<long long>(r.fields.price.get().value()) };
        }
    };
    auto ask = [&](std::uint64_t stream) {
        watcher watched;
        std::size_t session = 0;
        auto to_service = [&](const char* b, std::size_t n) { service.on_bytes(session, b, n); };
        sim::replay::snapshot::mtbtsnapshot::Client<decltype(to_service), watcher> reader(to_service, watched);
        session = service.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
        reader.request(stream);
        service.pump();
        service.disconnect(session);
        return watched;
    };

    auto served = ask(service.stream());
    BOOST_CHECK_EQUAL(served.answer, 1);
    BOOST_CHECK_EQUAL(served.as_of, 6u);
    BOOST_CHECK_EQUAL(served.records, 2u);
    BOOST_REQUIRE_EQUAL(served.orders.size(), 2u);
    BOOST_CHECK_EQUAL(served.orders[1].first, 40u);
    BOOST_CHECK_EQUAL(served.orders[3].first, 50u);
    BOOST_CHECK_EQUAL(served.orders[1].second, 10010);
    BOOST_CHECK_EQUAL(served.orders[3].second, 10000);

    // Another stream: refused, 'E', and nothing served.
    const auto other = ask(service.stream() + 1);
    BOOST_CHECK_EQUAL(other.answer, 0);
    BOOST_CHECK(other.orders.empty());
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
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

// The day walked to its end refuses an order, and the client is told it is canceled.
BOOST_AUTO_TEST_CASE(VerifyRefusedOrderIsCanceledClosed) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "alice001");

    std::size_t traded = 0, rested = 0;
    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message&) { ++traded; },
        [&](const sim::ipc_ns::order_rested_message&) { ++rested; },
        [](const sim::ipc_ns::order_canceled_message&) {},
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::order_triggered_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with, in order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Close));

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
    // Refused by the day, and rejected, as the venue answers a refusal by its phase.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    // Nothing reached the book.
    BOOST_CHECK_EQUAL(traded, 0u);
    BOOST_CHECK_EQUAL(rested, 0u);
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
        [&](const sim::ipc_ns::imbalance_indicated_message& i) { indicated.push_back(i); },
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::order_triggered_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    // The day's question, framed onto the Ipc and served by the engine.
    const auto ask = [&] {
        std::string frame;
        auto emit = [&](const char* b, std::size_t n) { frame.assign(b, n); };
        sim::emit_imbalance_request(emit);
        BOOST_REQUIRE(ipc_server.on_message(frame));
    };

    // Every change the day is declared with up to the one that starts collecting for the Opening auction, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

    // Nothing in the book: not enough orders to say a price.
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 1u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[0].imbalance_direction.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[0].paired_quantity.get().value(), 0u);

    // A buy of 100 and a sell of 40 at one price: 40 pair there, and 60 buyers are left over.
    engine.day().on_new_order(matching::Order{ 1, matching::Side::Buy, 10000, 100 });
    engine.day().on_new_order(matching::Order{ 2, matching::Side::Sell, 10000, 40 });
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[1].cross.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[1].price.get().value(), 10000);
    BOOST_CHECK_EQUAL(indicated[1].paired_quantity.get().value(), 40u);
    BOOST_CHECK_EQUAL(indicated[1].imbalance_quantity.get().value(), 60u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[1].imbalance_direction.get().value()), 'B');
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));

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

// A modification the day refuses is answered with the modification's rejection, and its order stands: open,
// with the volume it had.
BOOST_AUTO_TEST_CASE(VerifyRefusedModificationIsRejectedAndItsOrderStands) {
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that takes an order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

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

    // Then every change up to the first phase that refuses a modification, whatever it asks.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    // Half of it, one tick lower: rejected, the order as it stands.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(7);
    change.fields.order_entry_body.volume.set(50);
    change.fields.order_entry_body.price.set(9995);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    // The modification's rejection (order_response_message 2042), not the one an order refused as it was entered is answered with (order_response_message 2231).
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{50});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{9995});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16346});
    // The order was not closed by the refusal.
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// An order the engine replaces unasked - what the auction leaves of a market order, carried on as a limit order
// at the reference price - is answered as the exchange's own, whether or not its owner modified it before.
BOOST_AUTO_TEST_CASE(VerifyOrderTheEngineReplacesUnaskedIsAnsweredAsTheExchangesOwn) {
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that holds a market order for its auction, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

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

    // Two market sells, stating no price: nothing is bid, so the auction matches neither.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message first{};
    first.fields.order_entry_body.order_number.set(7);
    first.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(first.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    first.fields.order_entry_body.volume.set(100);
    first.fields.order_entry_body.price.set(0);
    first.fields.order_entry_body.token_no.set(sim::instrument_id);
    first.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(first).data(), whole(first).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message second{};
    second.fields.order_entry_body.order_number.set(8);
    second.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    second.fields.order_entry_body.volume.set(40);
    second.fields.order_entry_body.price.set(0);
    second.fields.order_entry_body.token_no.set(sim::instrument_id);
    second.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(second).data(), whole(second).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);

    // Its owner lowers the first to 60: confirmed as the modification it asked for.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(7);
    change.fields.order_entry_body.volume.set(60);
    change.fields.order_entry_body.price.set(0);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* asked = entry::order_modification_confirmation_message::parse(answer(3));
    BOOST_CHECK_EQUAL(asked->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(asked->fields.order_entry_body.volume.get().value()), std::int64_t{60});
    BOOST_CHECK_EQUAL(static_cast<char>(asked->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(asked->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(asked->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{60});

    // The auction: each is carried on at the reference price, and told so as the exchange's own modification,
    // the first as it stands after its owner's and the second as it was entered.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE_EQUAL(sent.size(), 6u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* carried = entry::order_modification_confirmation_message::parse(answer(4));
    BOOST_CHECK_EQUAL(carried->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<char>(carried->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(carried->fields.order_entry_body.modified_cancelled_by)::null_value)), 'C');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(carried->fields.order_entry_body.price.get().value()), std::int64_t{10000});
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* beside = entry::order_modification_confirmation_message::parse(answer(5));
    BOOST_CHECK_EQUAL(beside->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(static_cast<char>(beside->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(beside->fields.order_entry_body.modified_cancelled_by)::null_value)), 'C');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(beside->fields.order_entry_body.price.get().value()), std::int64_t{10000});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that takes an order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));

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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));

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

// An immediate order is refused while orders collect, and once they cross as they arrive one that trades nothing is
// taken and then eliminated.
BOOST_AUTO_TEST_CASE(VerifyImmediateOrderIsRefusedWhileOrdersCollectAndEliminatedOnceTheyCross) {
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that refuses an immediate order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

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

    // Refused for how long it lives, told as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message early{};
    early.fields.order_entry_body.order_number.set(7);
    early.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    early.fields.order_entry_body.volume.set(100);
    early.fields.order_entry_body.price.set(10000);
    early.fields.order_entry_body.token_no.set(sim::instrument_id);
    early.fields.order_entry_body.st_order_flags.set_ioc(true);
    gateway.on_bytes(client, whole(early).data(), whole(early).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16419});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Then every change up to the phase that crosses an order as it arrives.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    // Nothing is offered, so it trades nothing: taken, then eliminated with all of it (nnf_eliminated), and never rests.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message late{};
    late.fields.order_entry_body.order_number.set(8);
    late.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(late.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    late.fields.order_entry_body.volume.set(100);
    late.fields.order_entry_body.price.set(10000);
    late.fields.order_entry_body.token_no.set(sim::instrument_id);
    late.fields.order_entry_body.st_order_flags.set_ioc(true);
    gateway.on_bytes(client, whole(late).data(), whole(late).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->header.error_code.get().value_or(decltype(gone->header.error_code)::null_value)), std::int64_t{16388});
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// An order still resting as the day's Close ends its session is eliminated, and its owner told so with all it had open.
BOOST_AUTO_TEST_CASE(VerifyOrdersStillRestingAreCancelledAsTheDayEnds) {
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));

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
    // Nothing is offered, so it rests.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // Then every change up to Close, which takes it out of the book (nnf_eliminated).
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Close));
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->header.error_code.get().value_or(decltype(gone->header.error_code)::null_value)), std::int64_t{16388});
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the phase that crosses an order as it arrives, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));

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

// An order disclosing a part of itself is refused while orders collect, and one disclosing more than itself once they
// cross; one disclosing a part is then taken, and trades all of itself through the parts it shows, in one fill.
BOOST_AUTO_TEST_CASE(VerifyDisclosedQuantityIsRefusedWhileOrdersCollectAndShownInPartsOnceTheyCross) {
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that refuses an order disclosing a part of itself, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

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

    // 100 disclosing 10: refused, told why as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message early{};
    early.fields.order_entry_body.order_number.set(7);
    early.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    early.fields.order_entry_body.volume.set(100);
    early.fields.order_entry_body.price.set(10000);
    early.fields.order_entry_body.token_no.set(sim::instrument_id);
    early.fields.order_entry_body.st_order_flags.set_ioc(false);
    early.fields.order_entry_body.disclosed_volume.set(10);
    gateway.on_bytes(client, whole(early).data(), whole(early).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16441});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Then every change up to the phase that crosses an order as it arrives.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    // 100 disclosing 101, more than itself: refused, told why under the code of that reason.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message over{};
    over.fields.order_entry_body.order_number.set(8);
    over.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(over.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    over.fields.order_entry_body.volume.set(100);
    over.fields.order_entry_body.price.set(10000);
    over.fields.order_entry_body.token_no.set(sim::instrument_id);
    over.fields.order_entry_body.st_order_flags.set_ioc(false);
    over.fields.order_entry_body.disclosed_volume.set(101);
    gateway.on_bytes(client, whole(over).data(), whole(over).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* excessive = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(excessive->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(excessive->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(excessive->header.error_code.get().value_or(decltype(excessive->header.error_code)::null_value)), std::int64_t{16324});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // 100 disclosing 10: taken, and rests showing 10.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message part{};
    part.fields.order_entry_body.order_number.set(9);
    part.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(part.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    part.fields.order_entry_body.volume.set(100);
    part.fields.order_entry_body.price.set(10000);
    part.fields.order_entry_body.token_no.set(sim::instrument_id);
    part.fields.order_entry_body.st_order_flags.set_ioc(false);
    part.fields.order_entry_body.disclosed_volume.set(10);
    gateway.on_bytes(client, whole(part).data(), whole(part).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it disclosing 101 is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.order_number.set(9);
    change.fields.order_entry_body.volume.set(100);
    change.fields.order_entry_body.price.set(10000);
    change.fields.order_entry_body.disclosed_volume.set(101);
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(4));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 9u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{10000});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16324});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A sell of 100 at its price is taken and trades all 100 of it - ten parts of 10, each shown as the one before is
    // spent, nothing else at the price between them - in one fill, told to each side once: both orders are done.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message taker{};
    taker.fields.order_entry_body.order_number.set(10);
    taker.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(taker.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    taker.fields.order_entry_body.volume.set(100);
    taker.fields.order_entry_body.price.set(10000);
    taker.fields.order_entry_body.token_no.set(sim::instrument_id);
    taker.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(taker).data(), whole(taker).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 8u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// An order stating a trigger price is refused while orders collect, and one whose trigger is beyond its limit once they
// cross; one triggered at its limit is held aside until a trade there, then told triggered and given to the book.
BOOST_AUTO_TEST_CASE(VerifyStopIsRefusedWhileOrdersCollectAndHeldAsideUntilATradeReachesItsTrigger) {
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with up to the first phase that refuses an order stating a trigger price, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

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

    // Stating a trigger price: refused, told why as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message early{};
    early.fields.order_entry_body.order_number.set(7);
    early.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    early.fields.order_entry_body.volume.set(100);
    early.fields.order_entry_body.price.set(10000);
    early.fields.order_entry_body.token_no.set(sim::instrument_id);
    early.fields.order_entry_body.st_order_flags.set_ioc(false);
    early.fields.order_entry_body.trigger_price.set(10000);
    gateway.on_bytes(client, whole(early).data(), whole(early).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 7u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16419});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Then every change up to the phase that crosses an order as it arrives.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    // A buy at 10000 triggered at 10005, beyond its limit: refused, told why under the code of that reason.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message beyond{};
    beyond.fields.order_entry_body.order_number.set(8);
    beyond.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(beyond.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    beyond.fields.order_entry_body.volume.set(100);
    beyond.fields.order_entry_body.price.set(10000);
    beyond.fields.order_entry_body.token_no.set(sim::instrument_id);
    beyond.fields.order_entry_body.st_order_flags.set_ioc(false);
    beyond.fields.order_entry_body.trigger_price.set(10005);
    gateway.on_bytes(client, whole(beyond).data(), whole(beyond).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* worse = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(worse->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(worse->fields.order_entry_body.order_number.get().value(), 8u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(worse->header.error_code.get().value_or(decltype(worse->header.error_code)::null_value)), std::int64_t{16315});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // A buy at 10005 triggered at 10001, no multiple of its tick of 5: refused under the code of that reason.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message uneven{};
    uneven.fields.order_entry_body.order_number.set(9);
    uneven.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(uneven.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    uneven.fields.order_entry_body.volume.set(100);
    uneven.fields.order_entry_body.price.set(10005);
    uneven.fields.order_entry_body.token_no.set(sim::instrument_id);
    uneven.fields.order_entry_body.st_order_flags.set_ioc(false);
    uneven.fields.order_entry_body.trigger_price.set(10001);
    gateway.on_bytes(client, whole(uneven).data(), whole(uneven).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* offtick = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(offtick->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(offtick->fields.order_entry_body.order_number.get().value(), 9u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(offtick->header.error_code.get().value_or(decltype(offtick->header.error_code)::null_value)), std::int64_t{16316});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // A buy of 100 at 10005 triggered at 10005: taken, and held aside.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message stop{};
    stop.fields.order_entry_body.order_number.set(10);
    stop.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(stop.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    stop.fields.order_entry_body.volume.set(100);
    stop.fields.order_entry_body.price.set(10005);
    stop.fields.order_entry_body.token_no.set(sim::instrument_id);
    stop.fields.order_entry_body.st_order_flags.set_ioc(false);
    stop.fields.order_entry_body.trigger_price.set(10005);
    gateway.on_bytes(client, whole(stop).data(), whole(stop).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A sell of 50 at 10005 is taken and rests: the stop, held aside, does not trade with it.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message offer{};
    offer.fields.order_entry_body.order_number.set(11);
    offer.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(offer.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    offer.fields.order_entry_body.volume.set(50);
    offer.fields.order_entry_body.price.set(10005);
    offer.fields.order_entry_body.token_no.set(sim::instrument_id);
    offer.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(offer).data(), whole(offer).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 6u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);

    // A buy of 50 at 10005 is taken and trades with it, each side told: the last trade is at the stop's trigger, so the
    // stop is released, and its owner told so (nnf_stop_triggered) after the fills that reached it. It stays open, in the book.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message lift{};
    lift.fields.order_entry_body.order_number.set(12);
    lift.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(lift.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    lift.fields.order_entry_body.volume.set(50);
    lift.fields.order_entry_body.price.set(10005);
    lift.fields.order_entry_body.token_no.set(sim::instrument_id);
    lift.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(lift).data(), whole(lift).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 10u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(6))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(9))->transaction_code.get().value()), static_cast<std::uint64_t>(2212));
    const auto* notified = entry::trade_confirmation_message::parse(answer(9));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(notified->header.transaction_code.get().value()), std::int64_t{2212});
    BOOST_CHECK_EQUAL(notified->fields.response_order_number.get().value(), 10u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(notified->fields.remaining_volume.get().value()), std::int64_t{100});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A sell of 100 at 10005 is taken and trades with the stop, now in the book: both are done.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message hit{};
    hit.fields.order_entry_body.order_number.set(13);
    hit.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(hit.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    hit.fields.order_entry_body.volume.set(100);
    hit.fields.order_entry_body.price.set(10005);
    hit.fields.order_entry_body.token_no.set(sim::instrument_id);
    hit.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(hit).data(), whole(hit).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 13u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(10))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

