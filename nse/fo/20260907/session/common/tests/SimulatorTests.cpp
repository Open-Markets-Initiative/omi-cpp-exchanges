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
        [](const sim::ipc_ns::cancel_refused_message&) {});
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
        [](const sim::ipc_ns::cancel_refused_message&) {});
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
        [](const sim::ipc_ns::cancel_refused_message&) {});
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

