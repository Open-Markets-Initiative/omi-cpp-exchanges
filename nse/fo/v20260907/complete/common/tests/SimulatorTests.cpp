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

// The last activity a client was told of an order, by the order's number: 0 where it was told of none. An answer saying
// none, as a refusal does, leaves the one before it.
inline std::uint64_t last_activity(const std::vector<std::string>& sent, std::uint64_t number) {
    std::uint64_t last = 0;
    for (const auto& answer : sent) {
        const auto* bytes = reinterpret_cast<const std::byte*>(answer.data());
        auto selector = entry::message_header::parse(bytes)->transaction_code.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(2073): {
                const auto& said = *entry::order_confirmation_message::parse(bytes);
                const auto activity = static_cast<std::uint64_t>(said.fields.order_entry_body.last_activity_reference.get().value());
                if (activity != 0 && static_cast<std::uint64_t>(said.fields.order_entry_body.order_number.get().value()) == number) { last = activity; }
                break;
            }
            case static_cast<decltype(selector)>(2042): {
                const auto& said = *entry::order_response_message::parse(bytes);
                const auto activity = static_cast<std::uint64_t>(said.fields.order_entry_body.last_activity_reference.get().value());
                if (activity != 0 && static_cast<std::uint64_t>(said.fields.order_entry_body.order_number.get().value()) == number) { last = activity; }
                break;
            }
            case static_cast<decltype(selector)>(2072): {
                const auto& said = *entry::order_response_message::parse(bytes);
                const auto activity = static_cast<std::uint64_t>(said.fields.order_entry_body.last_activity_reference.get().value());
                if (activity != 0 && static_cast<std::uint64_t>(said.fields.order_entry_body.order_number.get().value()) == number) { last = activity; }
                break;
            }
            case static_cast<decltype(selector)>(2074): {
                const auto& said = *entry::order_modification_confirmation_message::parse(bytes);
                const auto activity = static_cast<std::uint64_t>(said.fields.order_entry_body.last_activity_reference.get().value());
                if (activity != 0 && static_cast<std::uint64_t>(said.fields.order_entry_body.order_number.get().value()) == number) { last = activity; }
                break;
            }
            case static_cast<decltype(selector)>(2212): {
                const auto& said = *entry::trade_confirmation_message::parse(bytes);
                const auto activity = static_cast<std::uint64_t>(said.fields.last_activity_reference.get().value());
                if (activity != 0 && static_cast<std::uint64_t>(said.fields.response_order_number.get().value()) == number) { last = activity; }
                break;
            }
            case static_cast<decltype(selector)>(2222): {
                const auto& said = *entry::trade_confirmation_message::parse(bytes);
                const auto activity = static_cast<std::uint64_t>(said.fields.last_activity_reference.get().value());
                if (activity != 0 && static_cast<std::uint64_t>(said.fields.response_order_number.get().value()) == number) { last = activity; }
                break;
            }
            default: break;
        }
    }
    return last;
}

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

// --- Replay services asked by a request: what each serves, as a client of its own reads it ---

#include <chrono>
#include <functional>
#include <map>
#include <thread>
#include <type_traits>
#include <utility>
#include <unistd.h>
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
        std::this_thread::sleep_for(std::chrono::milliseconds(11));   // past the least time between two connections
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
        BOOST_REQUIRE_EQUAL(packet.size(), sizeof(::nseindia::nsefo::recovery::tbt::v7_1::stream_header) + published[at + 1].size());
        BOOST_CHECK(packet.substr(sizeof(::nseindia::nsefo::recovery::tbt::v7_1::stream_header)) == published[at + 1]);
        const auto* framed = ::nseindia::nsefo::recovery::tbt::v7_1::stream_header::parse(reinterpret_cast<const std::byte*>(packet.data()));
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
    std::this_thread::sleep_for(std::chrono::milliseconds(11));   // past the least time between two connections
    const auto silent = service.connect([](const char*, std::size_t) {});
    service.tick();
    BOOST_CHECK(!service.ended(silent));
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    service.tick();
    BOOST_CHECK(service.ended(silent));
    service.disconnect(silent);
}

// Recovery: its client accepted, then sent a frame shorter than its own header.
BOOST_AUTO_TEST_CASE(VerifyRecoveryClientTellsNothingOfAMalformedFrame) {
    struct watcher {
        int answer = -1, told = 0;
        void answered(bool accepted) { answer = accepted ? 1 : 0; }
        void message(std::uint64_t, std::string_view) { ++told; }
    };
    watcher watched;
    auto keep = [](const char*, std::size_t) {};
    sim::replay::recovery::mtbtrecovery::Client<decltype(keep), watcher> reader(keep, watched);
    reader.request(1, 1, 5);
    std::string answer(sizeof(::nseindia::nsefo::recovery::tbt::v7_1::stream_header) + sizeof(::nseindia::nsefo::recovery::tbt::v7_1::tick_data_recovery_response_message), '\0');
    replay_put(::nseindia::nsefo::recovery::tbt::v7_1::stream_header::parse(reinterpret_cast<std::byte*>(answer.data()))->message_length, answer.size());
    replay_put(::nseindia::nsefo::recovery::tbt::v7_1::tick_data_recovery_response_message::parse(reinterpret_cast<std::byte*>(answer.data() + sizeof(::nseindia::nsefo::recovery::tbt::v7_1::stream_header)))->fields.request_status, 'S');
    reader.on_bytes(answer.data(), answer.size());
    BOOST_REQUIRE_EQUAL(watched.answer, 1);

    const std::string unread(256, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    reader.on_bytes(unread.data(), unread.size());
    reader.on_bytes(unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(watched.told, 0);
}

// Recovery: a connection past the service's limits is let go, answered nothing.
BOOST_AUTO_TEST_CASE(VerifyRecoveryLetsGoAConnectionPastItsLimits) {
    sim::replay::recovery::Server<std::function<void(const char*, std::size_t)>> service("1");
    std::vector<std::size_t> open;
    // Two connections opened less than 10 ms apart: the second is let go.
    open.push_back(service.connect([](const char*, std::size_t) {}));
    const auto soon = service.connect([](const char*, std::size_t) {});
    BOOST_CHECK(!service.ended(open.back()));
    BOOST_CHECK(service.ended(soon));
    service.disconnect(soon);
    // 13 open at once are taken; one more is let go, and taken once one of them has gone.
    while (open.size() < 13) {
        std::this_thread::sleep_for(std::chrono::milliseconds(11));
        open.push_back(service.connect([](const char*, std::size_t) {}));
        BOOST_CHECK(!service.ended(open.back()));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(11));
    const auto past = service.connect([](const char*, std::size_t) {});
    BOOST_CHECK(service.ended(past));
    service.disconnect(past);
    service.disconnect(open.back());
    open.pop_back();
    std::this_thread::sleep_for(std::chrono::milliseconds(11));
    const auto again = service.connect([](const char*, std::size_t) {});
    BOOST_CHECK(!service.ended(again));
    open.push_back(again);
    for (const auto client : open) service.disconnect(client);
}

// Snapshot: the book as the Mtbt feed left it - three orders rested, one restated, one cancelled, one traded against - served as of
// the last message the feed published.
BOOST_AUTO_TEST_CASE(VerifySnapshotServesTheBookAsTheFeedLeftIt) {
    sim::replay::snapshot::Server<std::function<void(const char*, std::size_t)>> service("1");
    auto publish = [&](const auto& message) { service.on_message(reinterpret_cast<const char*>(&message), sizeof message); };
    auto rest = [&](std::uint64_t reference, std::uint64_t quantity) {
        ::nseindia::nsefo::mtbt::tbt::v7_1::new_order_message m{};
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
        ::nseindia::nsefo::mtbt::tbt::v7_1::order_modification_message m{};
        replay_put(m.fields.order_id, 1);
        replay_put(m.fields.quantity, 60);
        replay_put(m.fields.price, 10010);
        publish(m);
    }
    // Order 2 cancelled.
    {
        ::nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message m{};
        replay_put(m.fields.order_id, 2);
        publish(m);
    }
    // 20 executed between order 3 and order 1: the trade names both, and both rest.
    {
        ::nseindia::nsefo::mtbt::tbt::v7_1::trade_message m{};
        replay_put(m.fields.sell_order_id, 3);
        replay_put(m.fields.buy_order_id, 1);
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
            const auto& r = *::nseindia::nsefo::snapshot::tbt::v7_1::new_order_message::parse(reinterpret_cast<const std::byte*>(record.data()));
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

    // An order rested after the picture was taken: asked again within 30 seconds, the service serves the picture it took.
    rest(9, 10);
    const auto again = ask(service.stream());
    BOOST_CHECK_EQUAL(again.as_of, 6u);
    BOOST_CHECK_EQUAL(again.records, 2u);
    BOOST_CHECK(again.orders.count(9) == 0);

    // Another stream: refused, 'E', and nothing served.
    const auto other = ask(service.stream() + 1);
    BOOST_CHECK_EQUAL(other.answer, 0);
    BOOST_CHECK(other.orders.empty());
}

// Snapshot: its client accepted, then sent a frame shorter than its own header.
BOOST_AUTO_TEST_CASE(VerifySnapshotClientTellsNothingOfAMalformedFrame) {
    struct watcher {
        int answer = -1, told = 0;
        void answered(bool accepted) { answer = accepted ? 1 : 0; }
        void message(std::string_view) { ++told; }
        void snapshot(std::uint64_t, std::uint64_t) { ++told; }
    };
    watcher watched;
    auto keep = [](const char*, std::size_t) {};
    sim::replay::snapshot::mtbtsnapshot::Client<decltype(keep), watcher> reader(keep, watched);
    reader.request(1);
    std::string answer(sizeof(::nseindia::nsefo::snapshot::tbt::v7_1::stream_header) + sizeof(::nseindia::nsefo::snapshot::tbt::v7_1::order_book_snapshot_recovery_response_message), '\0');
    replay_put(::nseindia::nsefo::snapshot::tbt::v7_1::stream_header::parse(reinterpret_cast<std::byte*>(answer.data()))->message_length, answer.size());
    replay_put(::nseindia::nsefo::snapshot::tbt::v7_1::order_book_snapshot_recovery_response_message::parse(reinterpret_cast<std::byte*>(answer.data() + sizeof(::nseindia::nsefo::snapshot::tbt::v7_1::stream_header)))->fields.request_status, 'S');
    reader.on_bytes(answer.data(), answer.size());
    BOOST_REQUIRE_EQUAL(watched.answer, 1);

    const std::string unread(256, '\0');
    ::alarm(10);   // a read loop that cannot step past it would never return
    reader.on_bytes(unread.data(), unread.size());
    reader.on_bytes(unread.data(), unread.size());
    ::alarm(0);
    BOOST_CHECK_EQUAL(watched.told, 0);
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
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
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
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    request.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(request.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
        [](const sim::ipc_ns::phase_announced_message&) {},
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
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
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    blank.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(blank.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(0))));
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
    unknown.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(unknown.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000999))));
    gateway.on_bytes(client, whole(unknown).data(), whole(unknown).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* unknown_refused = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unknown_refused->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unknown_refused->header.error_code.get().value_or(decltype(unknown_refused->header.error_code)::null_value)), std::int64_t{16013});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // The number the order was confirmed with, read from the confirmation itself.
    const auto given = entry::order_confirmation_message::parse(answer(1))->fields.order_entry_body.order_number.get().value();

    // The order's number and an activity of it that is not its last: refused, and the order stands.
    entry::order_cancellation_request_message stale{};
    stale.fields.order_entry_body.order_number.set(given);
    stale.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(stale.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(given)) - 1));
    gateway.on_bytes(client, whole(stale).data(), whole(stale).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* stale_refused = entry::order_response_message::parse(answer(4));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(stale_refused->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(stale_refused->header.error_code.get().value_or(decltype(stale_refused->header.error_code)::null_value)), std::int64_t{16343});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    entry::order_cancellation_request_message request{};
    request.fields.order_entry_body.order_number.set(given);
    request.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(request.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(given))));
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 6u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2075));
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(5));
    BOOST_CHECK(gone->fields.order_entry_body.order_number.get().value() == given);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// 10021's control ActsFor lists 10023: 10023's order, named by its number, is refused to 10001, which
// acts for no one, as another user's order is, and is cancelled for 10021, its owner told and 10021 told nothing more.
BOOST_AUTO_TEST_CASE(VerifyAUserActsOnTheOrdersOfTheUsersItActsForAlone) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10023", "dealer01");
    gateway.allow("10021", "corpmgr1");
    gateway.allow("10001", "maker001");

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
        [](const sim::ipc_ns::trade_broken_message&) {},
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
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10023));
    login.fields.password.set("dealer01");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    std::vector<std::string> other_sent;
    const auto other_client = gateway.connect([&](const char* b, std::size_t n) { other_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto other_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(other_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message other_login{};
    other_login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(other_login.fields.user_id.get().value())>>(10001));
    other_login.fields.password.set("maker001");
    gateway.on_bytes(other_client, whole(other_login).data(), whole(other_login).size());
    BOOST_REQUIRE_EQUAL(other_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(other_answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(other_answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(other_answer(0))->error_code)::null_value)), 0u);

    std::vector<std::string> acting_sent;
    const auto acting_client = gateway.connect([&](const char* b, std::size_t n) { acting_sent.emplace_back(b, n); });
    // Each answer is a whole packet: its server header, then the message the model lays out.
    const auto acting_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(acting_sent.at(at).data()); };

    // Login, presenting what this protocol's own login carries.
    entry::sign_on_request_in_message acting_login{};
    acting_login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(acting_login.fields.user_id.get().value())>>(10021));
    acting_login.fields.password.set("corpmgr1");
    gateway.on_bytes(acting_client, whole(acting_login).data(), whole(acting_login).size());
    BOOST_REQUIRE_EQUAL(acting_sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(acting_answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(acting_answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(acting_answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0012Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    // The number the order was confirmed with, read from the confirmation itself.
    const auto given = entry::order_confirmation_message::parse(answer(1))->fields.order_entry_body.order_number.get().value();

    // 10001, acting for no one: refused, 10023 hears nothing, and its order stands.
    entry::order_cancellation_request_message guessed{};
    guessed.fields.order_entry_body.order_number.set(given);
    guessed.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(guessed.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(given))));
    gateway.on_bytes(other_client, whole(guessed).data(), whole(guessed).size());
    BOOST_REQUIRE_EQUAL(other_sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(other_answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* guess_refused = entry::order_response_message::parse(other_answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(guess_refused->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(guess_refused->header.error_code.get().value_or(decltype(guess_refused->header.error_code)::null_value)), std::int64_t{16014});
    BOOST_CHECK_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // 10021, acting for 10023: the order is cancelled, 10023 is told, and 10021 is told nothing more.
    entry::order_cancellation_request_message acted{};
    acted.fields.order_entry_body.order_number.set(given);
    acted.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(acted.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(given))));
    gateway.on_bytes(acting_client, whole(acted).data(), whole(acted).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2075));
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(2));
    BOOST_CHECK_EQUAL(acting_sent.size(), 1u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// The day walked to its end refuses an order, and the client is told it is canceled.
BOOST_AUTO_TEST_CASE(VerifyRefusedOrderIsCanceledClosed) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10001", "maker001");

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
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::order_triggered_message&) {},
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

    // Every change the day is declared with, in order, each one made.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingRangeHalfHour));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingRangeWindow));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LastHalfHour));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingRange));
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Refused by the day, and rejected, as the venue answers a refusal by its phase.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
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
        [&](const sim::ipc_ns::imbalance_indicated_message& i) { if (i.token.get().value() != 78753) return; indicated.push_back(i); },
        [](const sim::ipc_ns::order_replaced_message&) {},
        [](const sim::ipc_ns::cancel_refused_message&) {},
        [](const sim::ipc_ns::trade_broken_message&) {},
        [](const sim::ipc_ns::order_triggered_message&) {},
        [](const sim::ipc_ns::order_published_message&) {});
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
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::PreOpen));

    // Nothing in the book: not enough orders to say a price.
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 1u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[0].imbalance_direction.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[0].paired_quantity.get().value(), 0u);

    // A buy of 300 and a sell of 120 at one price: 120 pair there, and 180 buyers are left over.
    engine.day().on_new_order(matching::Order{ 1, matching::Side::Buy, 6350880, 300 });
    engine.day().on_new_order(matching::Order{ 2, matching::Side::Sell, 6350880, 120 });
    ask();
    BOOST_REQUIRE_EQUAL(indicated.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[1].cross.get().value()), 'O');
    BOOST_CHECK_EQUAL(indicated[1].price.get().value(), 6350880);
    BOOST_CHECK_EQUAL(indicated[1].paired_quantity.get().value(), 120u);
    BOOST_CHECK_EQUAL(indicated[1].imbalance_quantity.get().value(), 180u);
    BOOST_CHECK_EQUAL(static_cast<char>(indicated[1].imbalance_direction.get().value()), 'B');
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    change.fields.order_entry_body.pan.set("TESTU0001Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000001);
    change.fields.order_entry_body.volume.set(300);
    change.fields.order_entry_body.price.set(6350860);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
    request.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(request.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(request).data(), whole(request).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// A modification the day refuses is answered with the modification's rejection, and its order stands: open,
// with the volume it had.
BOOST_AUTO_TEST_CASE(VerifyRefusedModificationIsRejectedAndItsOrderStands) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);

    // Then every change up to the first phase that refuses a modification, whatever it asks.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    // Half of it, one tick lower: rejected, the order as it stands.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.pan.set("TESTU0001Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000001);
    change.fields.order_entry_body.volume.set(150);
    change.fields.order_entry_body.price.set(6350860);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    // The modification's rejection (order_response_message 2042), not the one an order refused as it was entered is answered with (order_response_message 2231).
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{6350860});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16278});
    // The order was not closed by the refusal.
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// An order, a modification and a cancel in a phase that takes none, each answered with its own rejection and the
// code of the reason the day gives.
BOOST_AUTO_TEST_CASE(VerifyPhaseTakingNothingAnswersEachRequestWithItsReason) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);

    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.pan.set("TESTU0001Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000001);
    change.fields.order_entry_body.volume.set(150);
    change.fields.order_entry_body.price.set(6350860);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16278});
    entry::order_cancellation_request_message leave{};
    leave.fields.order_entry_body.order_number.set(100000000000001);
    leave.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(leave.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(leave).data(), whole(leave).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* kept = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(kept->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(kept->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(kept->header.error_code.get().value_or(decltype(kept->header.error_code)::null_value)), std::int64_t{16278});
    // The order stands through both.
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message late{};
    late.fields.order_entry_body.pan.set("TESTU0001Z");
    late.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(late.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    late.fields.order_entry_body.order_number.set(8);
    late.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(late.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    late.fields.order_entry_body.volume.set(300);
    late.fields.order_entry_body.price.set(6350880);
    late.fields.order_entry_body.token_no.set(sim::instrument_id);
    late.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(late).data(), whole(late).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(4));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16278});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// A market order locked in: its modification, to a limit order or as a market order, and its cancel are each
// answered with the code of the reason the day gives, and it stands.
BOOST_AUTO_TEST_CASE(VerifyLockedMarketOrderAnswersItsModificationAndItsCancelWithTheReason) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(0);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);

    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    entry::order_modification_request_message priced{};
    priced.fields.order_entry_body.pan.set("TESTU0001Z");
    priced.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(priced.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    priced.fields.order_entry_body.order_number.set(100000000000001);
    priced.fields.order_entry_body.volume.set(300);
    priced.fields.order_entry_body.price.set(6350880);
    priced.fields.order_entry_body.token_no.set(sim::instrument_id);
    priced.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(priced.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    priced.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(priced.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(priced).data(), whole(priced).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* unpriced = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unpriced->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(unpriced->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unpriced->header.error_code.get().value_or(decltype(unpriced->header.error_code)::null_value)), std::int64_t{16749});
    entry::order_modification_request_message lowered{};
    lowered.fields.order_entry_body.pan.set("TESTU0001Z");
    lowered.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(lowered.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    lowered.fields.order_entry_body.order_number.set(100000000000001);
    lowered.fields.order_entry_body.volume.set(150);
    lowered.fields.order_entry_body.price.set(0);
    lowered.fields.order_entry_body.token_no.set(sim::instrument_id);
    lowered.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(lowered.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    lowered.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(lowered.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(lowered).data(), whole(lowered).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* unlowered = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unlowered->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(unlowered->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(unlowered->header.error_code.get().value_or(decltype(unlowered->header.error_code)::null_value)), std::int64_t{16749});
    entry::order_cancellation_request_message leave{};
    leave.fields.order_entry_body.order_number.set(100000000000001);
    leave.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(leave.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(leave).data(), whole(leave).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2072));
    const auto* kept = entry::order_response_message::parse(answer(4));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(kept->header.transaction_code.get().value()), std::int64_t{2072});
    BOOST_CHECK_EQUAL(kept->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(kept->header.error_code.get().value_or(decltype(kept->header.error_code)::null_value)), std::int64_t{16749});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    lower.fields.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(lower.fields.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
    uneven.fields.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(uneven.fields.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
    turned.fields.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(turned.fields.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
    held.fields.order_entry_body.pan.set("TESTU0001Z");
    held.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(held.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    aside.fields.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(aside.fields.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000002))));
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
    part.fields.order_entry_body.pan.set("TESTU0001Z");
    part.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(part.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    taker.fields.order_entry_body.pan.set("TESTU0002Z");
    taker.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(taker.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    shown.fields.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(shown.fields.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000003))));
    gateway.on_bytes(client, whole(shown).data(), whole(shown).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 12u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(11))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* shown_lowered = entry::order_modification_confirmation_message::parse(answer(11));
    BOOST_CHECK_EQUAL(shown_lowered->fields.order_entry_body.order_number.get().value(), 100000000000003u);
    BOOST_CHECK_EQUAL(static_cast<char>(shown_lowered->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(shown_lowered->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(shown_lowered->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{120});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(shown_lowered->fields.order_entry_body.price.get().value()), std::int64_t{6350860});
}

// An order the engine replaces unasked - what the auction leaves of a market order, carried on as a limit order
// at the reference price - is answered as the exchange's own, whether or not its owner modified it before.
BOOST_AUTO_TEST_CASE(VerifyOrderTheEngineReplacesUnaskedIsAnsweredAsTheExchangesOwn) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // Two market sells, stating no price: nothing is bid, so the auction matches neither.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message first{};
    first.fields.order_entry_body.pan.set("TESTU0002Z");
    first.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(first.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    first.fields.order_entry_body.order_number.set(7);
    first.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(first.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    first.fields.order_entry_body.volume.set(300);
    first.fields.order_entry_body.price.set(0);
    first.fields.order_entry_body.token_no.set(sim::instrument_id);
    first.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(first).data(), whole(first).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message second{};
    second.fields.order_entry_body.pan.set("TESTU0002Z");
    second.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    second.fields.order_entry_body.order_number.set(8);
    second.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    second.fields.order_entry_body.volume.set(120);
    second.fields.order_entry_body.price.set(0);
    second.fields.order_entry_body.token_no.set(sim::instrument_id);
    second.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(second).data(), whole(second).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);

    // Its owner lowers the first to 180: confirmed as the modification it asked for.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.pan.set("TESTU0002Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000001);
    change.fields.order_entry_body.volume.set(180);
    change.fields.order_entry_body.price.set(0);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* asked = entry::order_modification_confirmation_message::parse(answer(3));
    BOOST_CHECK_EQUAL(asked->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(asked->fields.order_entry_body.volume.get().value()), std::int64_t{180});
    BOOST_CHECK_EQUAL(static_cast<char>(asked->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(asked->fields.order_entry_body.modified_cancelled_by)::null_value)), 'T');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(asked->fields.order_entry_body.disclosed_volume_remaining.get().value()), std::int64_t{180});

    // The auction: each is carried on at the reference price, and told so as the exchange's own modification,
    // the first as it stands after its owner's and the second as it was entered.
    // Lowered, the first lost its place to the second, which is carried on before it.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE_EQUAL(sent.size(), 6u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* carried = entry::order_modification_confirmation_message::parse(answer(5));
    BOOST_CHECK_EQUAL(carried->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<char>(carried->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(carried->fields.order_entry_body.modified_cancelled_by)::null_value)), 'C');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(carried->fields.order_entry_body.price.get().value()), std::int64_t{6350880});
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2074));
    const auto* beside = entry::order_modification_confirmation_message::parse(answer(4));
    BOOST_CHECK_EQUAL(beside->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(static_cast<char>(beside->fields.order_entry_body.modified_cancelled_by.get().value_or(decltype(beside->fields.order_entry_body.modified_cancelled_by)::null_value)), 'C');
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(beside->fields.order_entry_body.price.get().value()), std::int64_t{6350880});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    over.fields.order_entry_body.pan.set("TESTU0001Z");
    over.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(over.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    most.fields.order_entry_body.pan.set("TESTU0001Z");
    most.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(most.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    change.fields.order_entry_body.pan.set("TESTU0001Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000001);
    change.fields.order_entry_body.volume.set(601);
    change.fields.order_entry_body.price.set(6350880);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    taken.fields.order_entry_body.pan.set("TESTU0001Z");
    taken.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(taken.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
    {   // nnf_modification_contract: another token than its order's
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.token_no.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.token_no.get().value())>>(sim::instruments[1]));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 16u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(15))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(15));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16346});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_book_rejection: book_type 2
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(2));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 17u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(16))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(16));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16406});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_mit_rejection: mit 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.st_order_flags.set_mit(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 18u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(17))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(17));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16446});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_regular_lot_sl_rejection: book_type 1, sl 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(1));
        change.fields.order_entry_body.st_order_flags.set_sl(true);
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
    {   // nnf_modification_regular_lot_trigger_rejection: book_type 1, trigger_price 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(1));
        change.fields.order_entry_body.trigger_price.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.trigger_price.get().value())>>(1));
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
    {   // nnf_modification_stop_loss_sl_rejection: book_type 3, sl 0
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(3));
        change.fields.order_entry_body.st_order_flags.set_sl(false);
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
    {   // nnf_modification_stop_loss_trigger_rejection: book_type 3, trigger_price 0, sl 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.book_type.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.book_type.get().value())>>(3));
        change.fields.order_entry_body.trigger_price.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.trigger_price.get().value())>>(0));
        change.fields.order_entry_body.st_order_flags.set_sl(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 22u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(21))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(21));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16415});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_gtc_rejection: gtc 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.st_order_flags.set_gtc(true);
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
    {   // nnf_modification_gtd_rejection: good_till_date 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.good_till_date.good_till_date_seconds.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value())>>(1));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 24u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(23))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(23));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16667});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_aon_rejection: aon 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.st_order_flags.set_aon(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 25u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(24))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(24));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16317});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{150});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_modification_mf_rejection: mf 1
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.st_order_flags.set_mf(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 26u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(25))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(25));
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    bad.fields.order_entry_body.pan.set("TESTU0001Z");
    bad.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(bad.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    good.fields.order_entry_body.pan.set("TESTU0001Z");
    good.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    change.fields.order_entry_body.pan.set("TESTU0001Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000002);
    change.fields.order_entry_body.volume.set(300);
    change.fields.order_entry_body.price.set(6350881);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000002))));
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    bad.fields.order_entry_body.pan.set("TESTU0002Z");
    bad.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(bad.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    bad.fields.order_entry_body.order_number.set(7);
    bad.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(bad.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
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
    good.fields.order_entry_body.pan.set("TESTU0002Z");
    good.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    good.fields.order_entry_body.order_number.set(8);
    good.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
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
    change.fields.order_entry_body.pan.set("TESTU0002Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000002);
    change.fields.order_entry_body.volume.set(300);
    change.fields.order_entry_body.price.set(6985980);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000002))));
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

// An immediate order is refused while orders collect, and once they cross as they arrive one that trades nothing is
// taken and then eliminated.
BOOST_AUTO_TEST_CASE(VerifyImmediateOrderIsRefusedWhileOrdersCollectAndEliminatedOnceTheyCross) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // Refused for how long it lives, told as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message early{};
    early.fields.order_entry_body.pan.set("TESTU0001Z");
    early.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    early.fields.order_entry_body.order_number.set(7);
    early.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    early.fields.order_entry_body.volume.set(300);
    early.fields.order_entry_body.price.set(6350880);
    early.fields.order_entry_body.token_no.set(sim::instrument_id);
    early.fields.order_entry_body.st_order_flags.set_ioc(true);
    gateway.on_bytes(client, whole(early).data(), whole(early).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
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
    late.fields.order_entry_body.pan.set("TESTU0001Z");
    late.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(late.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    late.fields.order_entry_body.order_number.set(8);
    late.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(late.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    late.fields.order_entry_body.volume.set(300);
    late.fields.order_entry_body.price.set(6350880);
    late.fields.order_entry_body.token_no.set(sim::instrument_id);
    late.fields.order_entry_body.st_order_flags.set_ioc(true);
    gateway.on_bytes(client, whole(late).data(), whole(late).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    const auto* gone = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
}

// An order still resting as the day's Close ends its session is eliminated, and its owner told so with all it had open.
BOOST_AUTO_TEST_CASE(VerifyOrdersStillRestingAreCancelledAsTheDayEnds) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    // Nothing is offered, so it rests.
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // Then every change up to Close, which takes it out of the book (nnf_batch_cancel).
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingRangeHalfHour));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingRangeWindow));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LastHalfHour));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::ClosingRange));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Close));
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    const auto* gone = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(gone->header.transaction_code.get().value()), std::int64_t{9002});
    BOOST_CHECK_EQUAL(gone->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    bad.fields.order_entry_body.pan.set("TESTU0001Z");
    bad.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(bad.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    good.fields.order_entry_body.pan.set("TESTU0001Z");
    good.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(good.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    change.fields.order_entry_body.pan.set("TESTU0001Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000002);
    change.fields.order_entry_body.volume.set(301);
    change.fields.order_entry_body.price.set(6350880);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000002))));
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

// An order disclosing a part of itself is refused while orders collect, and one disclosing more than itself once they
// cross; one disclosing a part is then taken, and trades all of itself through the parts it shows, in one fill.
BOOST_AUTO_TEST_CASE(VerifyDisclosedQuantityIsRefusedWhileOrdersCollectAndShownInPartsOnceTheyCross) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // 300 disclosing 30: refused, told why as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message early{};
    early.fields.order_entry_body.pan.set("TESTU0001Z");
    early.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    early.fields.order_entry_body.order_number.set(7);
    early.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    early.fields.order_entry_body.volume.set(300);
    early.fields.order_entry_body.price.set(6350880);
    early.fields.order_entry_body.token_no.set(sim::instrument_id);
    early.fields.order_entry_body.st_order_flags.set_ioc(false);
    early.fields.order_entry_body.disclosed_volume.set(30);
    gateway.on_bytes(client, whole(early).data(), whole(early).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16441});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Then every change up to the phase that crosses an order as it arrives.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    // 300 disclosing 301, more than itself: refused, told why under the code of that reason.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message over{};
    over.fields.order_entry_body.pan.set("TESTU0001Z");
    over.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(over.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    over.fields.order_entry_body.order_number.set(8);
    over.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(over.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    over.fields.order_entry_body.volume.set(300);
    over.fields.order_entry_body.price.set(6350880);
    over.fields.order_entry_body.token_no.set(sim::instrument_id);
    over.fields.order_entry_body.st_order_flags.set_ioc(false);
    over.fields.order_entry_body.disclosed_volume.set(301);
    gateway.on_bytes(client, whole(over).data(), whole(over).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* excessive = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(excessive->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(excessive->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(excessive->header.error_code.get().value_or(decltype(excessive->header.error_code)::null_value)), std::int64_t{16324});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // 300 disclosing 30: taken, and rests showing 30.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message part{};
    part.fields.order_entry_body.pan.set("TESTU0001Z");
    part.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(part.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    part.fields.order_entry_body.order_number.set(9);
    part.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(part.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    part.fields.order_entry_body.volume.set(300);
    part.fields.order_entry_body.price.set(6350880);
    part.fields.order_entry_body.token_no.set(sim::instrument_id);
    part.fields.order_entry_body.st_order_flags.set_ioc(false);
    part.fields.order_entry_body.disclosed_volume.set(30);
    gateway.on_bytes(client, whole(part).data(), whole(part).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A modification of it disclosing 301 is answered with the modification's rejection (nnf_modification_rejection), under the
    // same reason, and the order stands with all of it open.
    entry::order_modification_request_message change{};
    change.fields.order_entry_body.pan.set("TESTU0001Z");
    change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    change.fields.order_entry_body.order_number.set(100000000000003);
    change.fields.order_entry_body.volume.set(300);
    change.fields.order_entry_body.price.set(6350880);
    change.fields.order_entry_body.disclosed_volume.set(301);
    change.fields.order_entry_body.token_no.set(sim::instrument_id);
    change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000003))));
    gateway.on_bytes(client, whole(change).data(), whole(change).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(4));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000003u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.volume.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.total_volume_remaining.get().value()), std::int64_t{300});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->fields.order_entry_body.price.get().value()), std::int64_t{6350880});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16324});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A sell of 300 at its price is taken and trades all 300 of it - ten parts of 30, each shown as the one before is
    // spent, nothing else at the price between them - in one fill, told to each side once: both orders are done.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message taker{};
    taker.fields.order_entry_body.pan.set("TESTU0002Z");
    taker.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(taker.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    taker.fields.order_entry_body.order_number.set(10);
    taker.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(taker.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    taker.fields.order_entry_body.volume.set(300);
    taker.fields.order_entry_body.price.set(6350880);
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
    gateway.allow("10001", "maker001");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // Stating a trigger price: refused, told why as the venue's refusal (nnf_order_error) codes the reason, and closed.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message early{};
    early.fields.order_entry_body.pan.set("TESTU0001Z");
    early.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    early.fields.order_entry_body.order_number.set(7);
    early.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(early.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    early.fields.order_entry_body.volume.set(300);
    early.fields.order_entry_body.price.set(6350880);
    early.fields.order_entry_body.token_no.set(sim::instrument_id);
    early.fields.order_entry_body.st_order_flags.set_ioc(false);
    early.fields.order_entry_body.trigger_price.set(6350880);
    gateway.on_bytes(client, whole(early).data(), whole(early).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* refused = entry::order_response_message::parse(answer(1));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(refused->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(refused->header.error_code.get().value_or(decltype(refused->header.error_code)::null_value)), std::int64_t{16419});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // Then every change up to the phase that crosses an order as it arrives.
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::LimitOnly));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::EntryClose));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::OrderMatching));
    BOOST_REQUIRE(sim::change_phase(engine.day(), sim::PhaseChange::Open));
    // A buy at 6350880 triggered at 6350900, beyond its limit: refused, told why under the code of that reason.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message beyond{};
    beyond.fields.order_entry_body.pan.set("TESTU0001Z");
    beyond.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(beyond.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    beyond.fields.order_entry_body.order_number.set(8);
    beyond.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(beyond.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    beyond.fields.order_entry_body.volume.set(300);
    beyond.fields.order_entry_body.price.set(6350880);
    beyond.fields.order_entry_body.token_no.set(sim::instrument_id);
    beyond.fields.order_entry_body.st_order_flags.set_ioc(false);
    beyond.fields.order_entry_body.trigger_price.set(6350900);
    gateway.on_bytes(client, whole(beyond).data(), whole(beyond).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* worse = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(worse->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(worse->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(worse->header.error_code.get().value_or(decltype(worse->header.error_code)::null_value)), std::int64_t{16315});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // A buy at 6350900 triggered at 6350881, no multiple of its tick of 20: refused under the code of that reason.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message uneven{};
    uneven.fields.order_entry_body.pan.set("TESTU0001Z");
    uneven.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(uneven.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    uneven.fields.order_entry_body.order_number.set(9);
    uneven.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(uneven.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    uneven.fields.order_entry_body.volume.set(300);
    uneven.fields.order_entry_body.price.set(6350900);
    uneven.fields.order_entry_body.token_no.set(sim::instrument_id);
    uneven.fields.order_entry_body.st_order_flags.set_ioc(false);
    uneven.fields.order_entry_body.trigger_price.set(6350881);
    gateway.on_bytes(client, whole(uneven).data(), whole(uneven).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* offtick = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(offtick->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(offtick->fields.order_entry_body.order_number.get().value(), 100000000000003u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(offtick->header.error_code.get().value_or(decltype(offtick->header.error_code)::null_value)), std::int64_t{16316});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);

    // A buy of 300 at 6350900 triggered at 6350900: taken, and held aside.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message stop{};
    stop.fields.order_entry_body.pan.set("TESTU0001Z");
    stop.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(stop.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    stop.fields.order_entry_body.order_number.set(10);
    stop.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(stop.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    stop.fields.order_entry_body.volume.set(300);
    stop.fields.order_entry_body.price.set(6350900);
    stop.fields.order_entry_body.token_no.set(sim::instrument_id);
    stop.fields.order_entry_body.st_order_flags.set_ioc(false);
    stop.fields.order_entry_body.trigger_price.set(6350900);
    gateway.on_bytes(client, whole(stop).data(), whole(stop).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 5u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A sell of 150 at 6350900 is taken and rests: the stop, held aside, does not trade with it.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message offer{};
    offer.fields.order_entry_body.pan.set("TESTU0002Z");
    offer.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(offer.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    offer.fields.order_entry_body.order_number.set(11);
    offer.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(offer.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    offer.fields.order_entry_body.volume.set(150);
    offer.fields.order_entry_body.price.set(6350900);
    offer.fields.order_entry_body.token_no.set(sim::instrument_id);
    offer.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(offer).data(), whole(offer).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 6u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);

    // A buy of 150 at 6350900 is taken and trades with it, each side told: the last trade is at the stop's trigger, so the
    // stop is released, and its owner told so (nnf_stop_triggered) after the fills that reached it. It stays open, in the book.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message lift{};
    lift.fields.order_entry_body.pan.set("TESTU0001Z");
    lift.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(lift.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    lift.fields.order_entry_body.order_number.set(12);
    lift.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(lift.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    lift.fields.order_entry_body.volume.set(150);
    lift.fields.order_entry_body.price.set(6350900);
    lift.fields.order_entry_body.token_no.set(sim::instrument_id);
    lift.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(lift).data(), whole(lift).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 10u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(6))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(9))->transaction_code.get().value()), static_cast<std::uint64_t>(2212));
    const auto* notified = entry::trade_confirmation_message::parse(answer(9));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(notified->header.transaction_code.get().value()), std::int64_t{2212});
    BOOST_CHECK_EQUAL(notified->fields.response_order_number.get().value(), 100000000000004u);
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(notified->fields.remaining_volume.get().value()), std::int64_t{300});
    BOOST_CHECK_GT(static_cast<std::int64_t>(notified->header.log_time.get().value_or(decltype(notified->header.log_time)::null_value)), std::int64_t{0});
    BOOST_CHECK_GT(static_cast<std::int64_t>(notified->fields.activity_time.get().value()), std::int64_t{0});
    BOOST_CHECK_GT(static_cast<std::int64_t>(notified->fields.last_activity_reference.get().value()), std::int64_t{0});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);

    // A sell of 300 at 6350900 is taken and trades with the stop, now in the book: both are done.
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message hit{};
    hit.fields.order_entry_body.pan.set("TESTU0002Z");
    hit.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(hit.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    hit.fields.order_entry_body.order_number.set(13);
    hit.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(hit.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    hit.fields.order_entry_body.volume.set(300);
    hit.fields.order_entry_body.price.set(6350900);
    hit.fields.order_entry_body.token_no.set(sim::instrument_id);
    hit.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(hit).data(), whole(hit).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 13u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(10))->transaction_code.get().value()), static_cast<std::uint64_t>(2073));
    BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    entry::order_modification_request_message stopped{};
    stopped.fields.order_entry_body.pan.set("TESTU0001Z");
    stopped.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(stopped.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    stopped.fields.order_entry_body.order_number.set(100000000000001);
    stopped.fields.order_entry_body.volume.set(300);
    stopped.fields.order_entry_body.price.set(6350900);
    stopped.fields.order_entry_body.trigger_price.set(6350900);
    stopped.fields.order_entry_body.token_no.set(sim::instrument_id);
    stopped.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(stopped.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    stopped.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(stopped.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
    offer.fields.order_entry_body.pan.set("TESTU0002Z");
    offer.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(offer.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    given.fields.order_entry_body.pan.set("TESTU0001Z");
    given.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(given.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    given.fields.order_entry_body.order_number.set(100000000000001);
    given.fields.order_entry_body.volume.set(300);
    given.fields.order_entry_body.price.set(6350900);
    given.fields.order_entry_body.token_no.set(sim::instrument_id);
    given.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(given.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    given.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(given.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message first{};
    first.fields.order_entry_body.pan.set("TESTU0001Z");
    first.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(first.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    second.fields.order_entry_body.pan.set("TESTU0001Z");
    second.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    kept.fields.order_entry_body.pan.set("TESTU0001Z");
    kept.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(kept.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    picked.fields.order_entry_body.pan.set("TESTU0002Z");
    picked.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(picked.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    left.fields.order_entry_body.pan.set("TESTU0002Z");
    left.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(left.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message picked{};
    picked.fields.order_entry_body.pan.set("TESTU0001Z");
    picked.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(picked.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
    left.fields.order_entry_body.pan.set("TESTU0001Z");
    left.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(left.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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

// RegisteredClients (nnf_registered_rejection): an order it refuses, entered by a client the venue declares with it, reaches no engine; entered by one
// declared with none, it is taken.
BOOST_AUTO_TEST_CASE(VerifyRegisteredClientsRefusesTheOrdersOfItsOwnClientAlone_nnf_registered_rejection) {
    {   // declared with it
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10015", "client01");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10015));
        login.fields.password.set("client01");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0008Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.account_number.set("90001");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{17177});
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.account_number.set("90001");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// DebarredAccounts (nnf_debarred_rejection): an order it refuses, entered by a client the venue declares with it, reaches no engine; entered by one
// declared with none, it is taken.
BOOST_AUTO_TEST_CASE(VerifyDebarredAccountsRefusesTheOrdersOfItsOwnClientAlone_nnf_debarred_rejection) {
    {   // declared with it
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10016", "debar001");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10016));
        login.fields.password.set("debar001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0009Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.account_number.set("DEBARRED01");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16807});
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.account_number.set("DEBARRED01");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        order.fields.order_entry_body.pan.set("TESTU0007Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        order.fields.order_entry_body.pan.set("TESTU0006Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        order.fields.order_entry_body.pan.set("TESTU0004Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        order.fields.order_entry_body.pan.set("TESTU0005Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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

// UserOpenValueLimit (nnf_user_buy_value_limit): a buy of 30 at 6350880 is taken under 10031's limit; a second like it would leave more
// open than the limit, and is refused by nnf_user_buy_value_rejection, reaching no engine. Entered by a client declared with no control, both are taken.
BOOST_AUTO_TEST_CASE(VerifyAClientPastItsOpenValueLimitIsRefusedTheOrderAlone) {
    {   // declared with it
        std::vector<std::string> sent;
        std::function<void(const char*, std::size_t)> to_engine;
        auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
        sim::orderentry::Gateway<decltype(emit)> gateway(emit);
        gateway.allow("10031", "openval1");

        sim::IpcEventServer events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10031));
        login.fields.password.set("openval1");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0014Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(30);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message second{};
        second.fields.order_entry_body.pan.set("TESTU0014Z");
        second.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        second.fields.order_entry_body.order_number.set(8);
        second.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        second.fields.order_entry_body.volume.set(30);
        second.fields.order_entry_body.price.set(6350880);
        second.fields.order_entry_body.token_no.set(sim::instrument_id);
        second.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(second).data(), whole(second).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16444});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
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
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
            [](const sim::ipc_ns::order_published_message&) {});
        auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
        std::atomic<std::uint64_t> trades{0};
        sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
        login.fields.password.set("maker001");
        gateway.on_bytes(client, whole(login).data(), whole(login).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
        // Accepted and refused ride the same packet here, so the status is what says it was admitted.
        BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(30);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message second{};
        second.fields.order_entry_body.pan.set("TESTU0001Z");
        second.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        second.fields.order_entry_body.order_number.set(8);
        second.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        second.fields.order_entry_body.volume.set(30);
        second.fields.order_entry_body.price.set(6350880);
        second.fields.order_entry_body.token_no.set(sim::instrument_id);
        second.fields.order_entry_body.st_order_flags.set_ioc(false);
        gateway.on_bytes(client, whole(second).data(), whole(second).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);
    }
}

// BranchOpenValueLimit (nnf_branch_buy_value_limit): a buy of 30 at 6350880 entered in branch 1 is taken under the branch's limit; a second
// like it in the same branch is refused by nnf_branch_buy_value_rejection, reaching no engine; entered in branch 2, declared without it, it is taken.
BOOST_AUTO_TEST_CASE(VerifyABranchPastItsOpenValueLimitIsRefusedTheOrderAlone) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(30);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    order.fields.order_entry_body.branch_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.branch_id.get().value())>>(1));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message second{};
    second.fields.order_entry_body.pan.set("TESTU0001Z");
    second.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    second.fields.order_entry_body.order_number.set(8);
    second.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    second.fields.order_entry_body.volume.set(30);
    second.fields.order_entry_body.price.set(6350880);
    second.fields.order_entry_body.token_no.set(sim::instrument_id);
    second.fields.order_entry_body.st_order_flags.set_ioc(false);
    second.fields.order_entry_body.branch_id.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.branch_id.get().value())>>(1));
    gateway.on_bytes(client, whole(second).data(), whole(second).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
    const auto* rejected = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16333});
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message third{};
    third.fields.order_entry_body.pan.set("TESTU0001Z");
    third.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(third.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    third.fields.order_entry_body.order_number.set(9);
    third.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(third.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    third.fields.order_entry_body.volume.set(30);
    third.fields.order_entry_body.price.set(6350880);
    third.fields.order_entry_body.token_no.set(sim::instrument_id);
    third.fields.order_entry_body.st_order_flags.set_ioc(false);
    third.fields.order_entry_body.branch_id.set(static_cast<std::remove_cvref_t<decltype(third.fields.order_entry_body.branch_id.get().value())>>(2));
    gateway.on_bytes(client, whole(third).data(), whole(third).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);
}

// UserOpenValueLimit (nnf_price_modification_user_buy_value_rejection): a buy of 30 at 6350880 and one at 6299120 are taken under 10031's limit; the second's price
// raised to 6350880 would leave more open than the limit, and is refused by nnf_price_modification_user_buy_value_rejection, reaching no engine, both orders standing.
BOOST_AUTO_TEST_CASE(VerifyAPriceRaisedPastItsOpenValueLimitIsRefusedTheChangeAlone) {
    std::vector<std::string> sent;
    std::function<void(const char*, std::size_t)> to_engine;
    auto emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(emit)> gateway(emit);
    gateway.allow("10031", "openval1");

    sim::IpcEventServer events(
        [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
        [](const sim::ipc_ns::order_rested_message&) {},
        [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
        [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
        [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
        [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.user_id.set(static_cast<std::remove_cvref_t<decltype(login.fields.user_id.get().value())>>(10031));
    login.fields.password.set("openval1");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0014Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(30);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 2u);
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message second{};
    second.fields.order_entry_body.pan.set("TESTU0014Z");
    second.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    second.fields.order_entry_body.order_number.set(8);
    second.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(second.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    second.fields.order_entry_body.volume.set(30);
    second.fields.order_entry_body.price.set(6299120);
    second.fields.order_entry_body.token_no.set(sim::instrument_id);
    second.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(second).data(), whole(second).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);
    entry::price_modification_message raised{};
    raised.fields.order_number.set(100000000000002);
    raised.fields.price.set(6350880);
    raised.fields.buy_sell.set(static_cast<std::remove_cvref_t<decltype(raised.fields.buy_sell.get().value())>>(1));
    raised.fields.token_no.set(sim::instrument_id);
    raised.fields.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(raised.fields.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000002))));
    gateway.on_bytes(client, whole(raised).data(), whole(raised).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16444});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000002u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 2u);
}

// nnf_trade_canceled_resting, nnf_trade_canceled_aggressor: a trade broken is told to each side, and what is left of the order it filled in part stays open.
BOOST_AUTO_TEST_CASE(VerifyTradeBrokenIsToldToEachSideAndFillsNothingMore) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message resting{};
    resting.fields.order_entry_body.pan.set("TESTU0001Z");
    resting.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(resting.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    resting.fields.order_entry_body.order_number.set(7);
    resting.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(resting.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    resting.fields.order_entry_body.volume.set(600);
    resting.fields.order_entry_body.price.set(6350880);
    resting.fields.order_entry_body.token_no.set(sim::instrument_id);
    resting.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(resting).data(), whole(resting).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message arriving{};
    arriving.fields.order_entry_body.pan.set("TESTU0002Z");
    arriving.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(arriving.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    arriving.fields.order_entry_body.order_number.set(8);
    arriving.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(arriving.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    arriving.fields.order_entry_body.volume.set(300);
    arriving.fields.order_entry_body.price.set(6350880);
    arriving.fields.order_entry_body.token_no.set(sim::instrument_id);
    arriving.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(arriving).data(), whole(arriving).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    const auto before = sent.size();
    // The engine says the trade broken, as market operations asks it to: the day's first, its two orders by the numbers the venue gave them.
    matching::Trade made{ 100000000000002, 100000000000001, 6350880, 300u, 1 };
    made.aggressor_side = matching::Side::Sell;
    sim::emit_trade_broken(event_emit, made.match_id, made.aggressor_id, made.resting_id, sim::break_reasons.front(), made);
    BOOST_REQUIRE_EQUAL(sent.size(), before + 2);
    {
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(before + 0))->transaction_code.get().value()), static_cast<std::uint64_t>(2282));
    }
    {
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(before + 1))->transaction_code.get().value()), static_cast<std::uint64_t>(2282));
    }
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// nnf_algorithm_market_rejection: price as the gateway takes it of no such order, nothing of it reaching the engine.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_algorithm_market_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    {   // nnf_field '111111111111011', price '0', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111011LL));
        order.fields.order_entry_body.price.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.price.get().value())>>(0LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16732});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111211', price '0', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111211LL));
        order.fields.order_entry_body.price.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.price.get().value())>>(0LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16732});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111411', price '0', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111411LL));
        order.fields.order_entry_body.price.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.price.get().value())>>(0LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16732});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
}

// nnf_algorithm_market_rejection: the same order is taken before the gateway hears that of the day.
BOOST_AUTO_TEST_CASE(VerifyOrderIsTakenBeforeItsDayRefusesIt_nnf_algorithm_market_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message order{};
    order.fields.order_entry_body.pan.set("TESTU0001Z");
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    order.fields.order_entry_body.order_number.set(7);
    order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    order.fields.order_entry_body.volume.set(300);
    order.fields.order_entry_body.price.set(6350880);
    order.fields.order_entry_body.token_no.set(sim::instrument_id);
    order.fields.order_entry_body.st_order_flags.set_ioc(false);
    order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111011LL));
    order.fields.order_entry_body.price.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.price.get().value())>>(0LL));
    order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
    gateway.on_bytes(client, whole(order).data(), whole(order).size());
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// nnf_algorithm_unnamed_rejection: algo_id as the gateway takes it of no such order, nothing of it reaching the engine.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_algorithm_unnamed_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    {   // nnf_field '111111111111011', algo_id '0'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111011LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(0LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16730});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111211', algo_id '0'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111211LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(0LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16730});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111411', algo_id '0'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111411LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(0LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16730});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
}

// nnf_algorithm_named_rejection: algo_id as the gateway takes it of no such order, nothing of it reaching the engine.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_algorithm_named_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    {   // nnf_field '111111111111111', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111111LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111311', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111311LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111511', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111511LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111611', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111611LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 5u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(4));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111711', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111711LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 6u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(5));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
    {   // nnf_field '111111111111811', algo_id '1'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111811LL));
        order.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(6))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(6));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
}

// nnf_nnf_field_rejection: nnf_field as the gateway takes it of no such order, nothing of it reaching the engine.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_nnf_field_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    {   // nnf_field '111111111111911'
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111911LL));
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16733});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
}

// nnf_pan_rejection: pan as the gateway takes it of no such order, nothing of it reaching the engine.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_pan_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    {   // pan ' '
        // An order the gateway admits, answered once the engine has it
        entry::order_entry_request_message order{};
        order.fields.order_entry_body.pan.set("TESTU0001Z");
        order.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        order.fields.order_entry_body.order_number.set(7);
        order.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(order.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        order.fields.order_entry_body.volume.set(300);
        order.fields.order_entry_body.price.set(6350880);
        order.fields.order_entry_body.token_no.set(sim::instrument_id);
        order.fields.order_entry_body.st_order_flags.set_ioc(false);
        order.fields.order_entry_body.pan.set(" ");
        gateway.on_bytes(client, whole(order).data(), whole(order).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 2u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(1))->transaction_code.get().value()), static_cast<std::uint64_t>(2231));
        const auto* rejected = entry::order_response_message::parse(answer(1));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2231});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{17177});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 0u);
    }
}

// nnf_self_trade: two orders of one owner do not trade. The one resting is canceled, the arriving one saying nothing else, and told why.
BOOST_AUTO_TEST_CASE(VerifyTwoOrdersOfOneOwnerDoNotTradeAndTheOneCanceledIsToldWhy) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message resting{};
    resting.fields.order_entry_body.pan.set("TESTU0001Z");
    resting.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(resting.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    resting.fields.order_entry_body.order_number.set(7);
    resting.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(resting.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    resting.fields.order_entry_body.volume.set(300);
    resting.fields.order_entry_body.price.set(6350880);
    resting.fields.order_entry_body.token_no.set(sim::instrument_id);
    resting.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(resting).data(), whole(resting).size());
    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message arriving{};
    arriving.fields.order_entry_body.pan.set("TESTU0002Z");
    arriving.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(arriving.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    arriving.fields.order_entry_body.order_number.set(8);
    arriving.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(arriving.fields.order_entry_body.buy_sell_indicator.get().value())>>(2));
    arriving.fields.order_entry_body.volume.set(300);
    arriving.fields.order_entry_body.price.set(6350880);
    arriving.fields.order_entry_body.token_no.set(sim::instrument_id);
    arriving.fields.order_entry_body.st_order_flags.set_ioc(false);
    arriving.fields.order_entry_body.pan.set("TESTU0001Z");
    gateway.on_bytes(client, whole(arriving).data(), whole(arriving).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 4u);   // each accepted, then one canceled, and no trade
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2075));
    const auto* canceled = entry::order_cancellation_confirmation_order_entry_body::parse(answer(3));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(canceled->header.error_code.get().value_or(decltype(canceled->header.error_code)::null_value)), std::int64_t{17071});
    BOOST_CHECK_EQUAL(canceled->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.pan.set("TESTU0001Z");
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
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
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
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
    {   // nnf_modification_stpc
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.additional_order_flags.set_stpc(true);
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16346});
        BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// nnf_price_modification_algorithm_market: a price changed alone to one the gateway takes of no order entered so, the order standing.
BOOST_AUTO_TEST_CASE(VerifyPriceChangeIsHeldToWhoEnteredItsOrder_nnf_price_modification_algorithm_market) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    sim::IpcEngineServer ipc_server(engine.day());
    to_engine = [&](const char* b, std::size_t n) { ipc_server.on_message(std::string_view(b, n)); };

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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.pan.set("TESTU0001Z");
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    standing.fields.order_entry_body.order_number.set(7);
    standing.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    standing.fields.order_entry_body.volume.set(300);
    standing.fields.order_entry_body.price.set(6350880);
    standing.fields.order_entry_body.token_no.set(sim::instrument_id);
    standing.fields.order_entry_body.st_order_flags.set_ioc(false);
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111011LL));
    standing.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.algo_id.get().value())>>(1LL));
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    entry::price_modification_message repriced{};
    repriced.fields.order_number.set(100000000000001);
    repriced.fields.price.set(0);
    repriced.fields.buy_sell.set(static_cast<std::remove_cvref_t<decltype(repriced.fields.buy_sell.get().value())>>(1));
    repriced.fields.token_no.set(sim::instrument_id);
    repriced.fields.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(repriced.fields.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
    gateway.on_bytes(client, whole(repriced).data(), whole(repriced).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 3u);
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
    const auto* rejected = entry::order_response_message::parse(answer(2));
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
    BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16732});
    BOOST_CHECK_EQUAL(rejected->fields.order_entry_body.order_number.get().value(), 100000000000001u);
    BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
}

// nnf_modification_algorithm_market_rejection: price as the gateway takes it of no such modification, the order standing.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_modification_algorithm_market_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.pan.set("TESTU0001Z");
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    standing.fields.order_entry_body.order_number.set(7);
    standing.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    standing.fields.order_entry_body.volume.set(300);
    standing.fields.order_entry_body.price.set(6350880);
    standing.fields.order_entry_body.token_no.set(sim::instrument_id);
    standing.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    {   // nnf_field '111111111111011', price '0', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111011LL));
        change.fields.order_entry_body.price.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.price.get().value())>>(0LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16732});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111211', price '0', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111211LL));
        change.fields.order_entry_body.price.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.price.get().value())>>(0LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16732});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111411', price '0', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111411LL));
        change.fields.order_entry_body.price.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.price.get().value())>>(0LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 5u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(4));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16732});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// nnf_modification_algorithm_unnamed_rejection: algo_id as the gateway takes it of no such modification, the order standing.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_modification_algorithm_unnamed_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.pan.set("TESTU0001Z");
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    standing.fields.order_entry_body.order_number.set(7);
    standing.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    standing.fields.order_entry_body.volume.set(300);
    standing.fields.order_entry_body.price.set(6350880);
    standing.fields.order_entry_body.token_no.set(sim::instrument_id);
    standing.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    {   // nnf_field '111111111111011', algo_id '0'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111011LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(0LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16730});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111211', algo_id '0'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111211LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(0LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16730});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111411', algo_id '0'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111411LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(0LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 5u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(4));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16730});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// nnf_modification_algorithm_named_rejection: algo_id as the gateway takes it of no such modification, the order standing.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_modification_algorithm_named_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.pan.set("TESTU0001Z");
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    standing.fields.order_entry_body.order_number.set(7);
    standing.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    standing.fields.order_entry_body.volume.set(300);
    standing.fields.order_entry_body.price.set(6350880);
    standing.fields.order_entry_body.token_no.set(sim::instrument_id);
    standing.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    {   // nnf_field '111111111111111', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111111LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111311', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111311LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 4u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(3))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(3));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111511', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111511LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 5u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(4))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(4));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111611', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111611LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 6u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(5))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(5));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111711', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111711LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 7u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(6))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(6));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
    {   // nnf_field '111111111111811', algo_id '1'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111811LL));
        change.fields.order_entry_body.algo_id.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.algo_id.get().value())>>(1LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 8u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(7))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(7));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16731});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// nnf_modification_nnf_field_rejection: nnf_field as the gateway takes it of no such modification, the order standing.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_modification_nnf_field_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.pan.set("TESTU0001Z");
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    standing.fields.order_entry_body.order_number.set(7);
    standing.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    standing.fields.order_entry_body.volume.set(300);
    standing.fields.order_entry_body.price.set(6350880);
    standing.fields.order_entry_body.token_no.set(sim::instrument_id);
    standing.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    {   // nnf_field '111111111111911'
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111911LL));
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{16733});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

// nnf_modification_pan_rejection: pan as the gateway takes it of no such modification, the order standing.
BOOST_AUTO_TEST_CASE(VerifyIdentityIsHeldByItsGateway_nnf_modification_pan_rejection) {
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
        [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
        [](const sim::ipc_ns::cross_completed_message&) {},
        [](const sim::ipc_ns::imbalance_indicated_message&) {},
        [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
        [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
        [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
        [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); },
        [](const sim::ipc_ns::order_published_message&) {});
    auto event_emit = [&](const char* b, std::size_t n) { events.on_message(std::string_view(b, n)); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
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
    login.fields.password.set("maker001");
    gateway.on_bytes(client, whole(login).data(), whole(login).size());
    BOOST_REQUIRE_EQUAL(sent.size(), 1u);
    // The first answer is the login admitted, read by the code the model selects it on.
    BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->transaction_code.get().value()), static_cast<std::uint64_t>(2301));
    // Accepted and refused ride the same packet here, so the status is what says it was admitted.
    BOOST_REQUIRE_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(0))->error_code.get().value_or(decltype(entry::message_header::parse(answer(0))->error_code)::null_value)), 0u);

    // An order the gateway admits, answered once the engine has it
    entry::order_entry_request_message standing{};
    standing.fields.order_entry_body.pan.set("TESTU0001Z");
    standing.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
    standing.fields.order_entry_body.order_number.set(7);
    standing.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(standing.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
    standing.fields.order_entry_body.volume.set(300);
    standing.fields.order_entry_body.price.set(6350880);
    standing.fields.order_entry_body.token_no.set(sim::instrument_id);
    standing.fields.order_entry_body.st_order_flags.set_ioc(false);
    gateway.on_bytes(client, whole(standing).data(), whole(standing).size());
    BOOST_REQUIRE_EQUAL(gateway.open_orders(), 1u);
    {   // pan ' '
        entry::order_modification_request_message change{};
        change.fields.order_entry_body.pan.set("TESTU0001Z");
        change.fields.order_entry_body.nnf_field.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.nnf_field.get().value())>>(111111111111100LL));
        change.fields.order_entry_body.order_number.set(100000000000001);
        change.fields.order_entry_body.volume.set(150);
        change.fields.order_entry_body.price.set(6350880);
        change.fields.order_entry_body.token_no.set(sim::instrument_id);
        change.fields.order_entry_body.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.buy_sell_indicator.get().value())>>(1));
        change.fields.order_entry_body.last_activity_reference.set(static_cast<std::remove_cvref_t<decltype(change.fields.order_entry_body.last_activity_reference.get().value())>>(last_activity(sent, static_cast<std::uint64_t>(100000000000001))));
        change.fields.order_entry_body.pan.set(" ");
        gateway.on_bytes(client, whole(change).data(), whole(change).size());
        BOOST_REQUIRE_EQUAL(sent.size(), 3u);
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::message_header::parse(answer(2))->transaction_code.get().value()), static_cast<std::uint64_t>(2042));
        const auto* rejected = entry::order_response_message::parse(answer(2));
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.transaction_code.get().value()), std::int64_t{2042});
        BOOST_CHECK_EQUAL(static_cast<std::int64_t>(rejected->header.error_code.get().value_or(decltype(rejected->header.error_code)::null_value)), std::int64_t{17177});
        BOOST_CHECK_EQUAL(gateway.open_orders(), 1u);
    }
}

