#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <string_view>
#include <vector>
#include "engine/Engine.hpp"
#include "protocols/orderentry/Gateway.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "protocols/orderentry/messages/EnterOrderMessage.hpp"
#include "protocols/orderentry/messages/OrderAcceptedMessage.hpp"
#include "protocols/orderentry/messages/OrderRejectedMessage.hpp"
#include "protocols/orderentry/messages/OrderExecutedMessage.hpp"
#include "protocols/orderentry/messages/SystemEventMessage.hpp"
#include "protocols/orderentry/messages/OrderCanceledMessage.hpp"
#include "protocols/orderentry/messages/ReplaceOrderMessage.hpp"
#include "protocols/orderentry/messages/OrderReplacedMessage.hpp"
#include "protocols/orderentry/messages/CancelOrderMessage.hpp"
#include "protocols/orderentry/messages/UnsequencedDataPacket.hpp"
#include "protocols/orderentry/messages/SequencedDataPacket.hpp"
#include "protocols/marketdata/itch/messages/SystemEventMessage.hpp"
#include "protocols/marketdata/itch/messages/TradingStateMessage.hpp"
#include "protocols/marketdata/itch/messages/PriceTickSizeMessage.hpp"
#include "protocols/marketdata/itch/messages/OrderbookDirectoryMessage.hpp"
#include "protocols/marketdata/itch/messages/OrderAddedMessage.hpp"
#include "protocols/marketdata/itch/messages/OrderExecutedMessage.hpp"
#include "protocols/marketdata/itch/messages/OrderDeletedMessage.hpp"
#include "protocols/marketdata/itch/messages/OrderReplacedMessage.hpp"

namespace entry = ::odx::odxequities::pts::ouch::v2_0;
namespace itch_ns = ::odx::odxequities::pts::itch::v2_2;

// The exchange tests of Odx.OdxEquities.Equities.MatchingEngine, as Odx.OdxEquities.Equities.MatchingEngine.Exchange.Verification publishes them, run on Odx.OdxEquities.Equities.Session.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against Odx.OdxEquities.Equities.MatchingEngine (sha256:58063a84), Odx.OdxEquities.MatchingEngine.Ipc.v2026 (sha256:bb762e47), Odx.OdxEquities.Equities.Session.Exchange (sha256:77009f37), Odx.OdxEquities.Equities.Session.Inbound.Sequencer (sha256:bfcb1dd4), Odx.OdxEquities.Equities.Session.Ouch.Gateway (sha256:b07f44d2), Odx.OdxEquities.Equities.Session.Itch.Feed (sha256:10903b73), Odx.OdxEquities.Equities.Session.Glimpse.Recovery (sha256:20686e5b), Odx.OdxEquities.Equities.Session.ItchTcp.Recovery (sha256:23131a10), Odx.OdxEquities.Equities.Session.Participants (sha256:a1fcea13), OdxEquities.Ipc.Transforms (sha256:e777ce37), Odx.OdxEquities.Pts.Ouch.v2.0 (sha256:3c73d0bc).
// Then the tests of Odx.OdxEquities.Equities.Session.Itch.Feed, as Odx.OdxEquities.Equities.Session.Itch.Feed.Exchange.Verification publishes them, compiled against Odx.OdxEquities.MatchingEngine.Ipc.v2026 (sha256:bb762e47), Odx.OdxEquities.Equities.Session.Exchange (sha256:77009f37), Odx.OdxEquities.Equities.Session.Inbound.Sequencer (sha256:bfcb1dd4), Odx.OdxEquities.Equities.Session.Ouch.Gateway (sha256:b07f44d2), Odx.OdxEquities.Equities.Session.Itch.Feed (sha256:10903b73), Odx.OdxEquities.Equities.Session.Glimpse.Recovery (sha256:20686e5b), Odx.OdxEquities.Equities.Session.ItchTcp.Recovery (sha256:23131a10), Odx.OdxEquities.Equities.Session.Participants (sha256:a1fcea13), OdxEquities.Ipc.Transforms (sha256:e777ce37), Odx.OdxEquities.Pts.Itch.v2.2 (sha256:1b5e0260).

namespace {

// What the venue said on each channel a test listens to, in the order it said it, each message whole: each Ipc
// event the engine framed, and each message a feed's transforms published. An account's session keeps its own.
struct Heard {
    std::vector<std::string> ipc;
    std::vector<std::string> itch;
};

// The messages said on a channel from a place on, of the kind a test looks at, in the order they were said.
template <typename Kind>
std::vector<std::string> said(const std::vector<std::string>& channel, std::size_t from, Kind is) {
    std::vector<std::string> kept;
    for (std::size_t at = from; at < channel.size(); ++at) {
        if (is(channel[at])) { kept.push_back(channel[at]); }
    }
    return kept;
}

// A feed's publisher, as its transforms publish through it: each message kept whole, as the feed's model lays it
// out, rather than framed into packets - the packets are the publisher's own suite's (simulator_tests).
struct Published {
    std::vector<std::string>& kept;
    void publish_message(const char* bytes, std::size_t length) { kept.emplace_back(bytes, length); }
    void flush() {}
    void end_session() {}
};

// A service replaying a feed, as the feed hands it each message: the tests read the feed itself, so what a replay
// is handed is let go.
struct Replayed {
    bool write(const char*, std::size_t) { return true; }
};

// One framed message, handed to the engine as its link hands it one.
struct Handed {
    std::string_view message;
    template <typename Take>
    bool read(Take&& take) { take(message); return true; }
};

// The venue a test runs on, built afresh for each: the engine component behind its Ipc, a Ouch gateway in
// front of it for each account the tests speak as, and each feed's transforms after it. Every event the engine says
// goes to each gateway, to each feed and to what the test heard. The test is handed what it heard, a way to send a
// message on the Ipc as the venue's components do, and the gateways.
template <typename Test>
void on_venue(Test&& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // MAKER1's gateway, 1 of 2: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    auto ouch_maker1_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(ouch_maker1_emit)> ouch_maker1(ouch_maker1_emit, 1, 2);
    ouch_maker1.allow("MAKER1", "maker10000");
    auto tell_ouch_maker1 = [&](const auto& event) { if constexpr (requires { ouch_maker1.on_event(event); }) { ouch_maker1.on_event(event); } };
    sim::IpcEventServer ouch_maker1_events(tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1);

    // TAKER1's gateway, 2 of 2: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    auto ouch_taker1_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<decltype(ouch_taker1_emit)> ouch_taker1(ouch_taker1_emit, 2, 2);
    ouch_taker1.allow("TAKER1", "taker10000");
    auto tell_ouch_taker1 = [&](const auto& event) { if constexpr (requires { ouch_taker1.on_event(event); }) { ouch_taker1.on_event(event); } };
    sim::IpcEventServer ouch_taker1_events(tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1);

    // Itch: its transforms, as its component runs them, publishing into what the test heard.
    Published itch{ heard.itch };
    Replayed to_glimpse;
    Replayed to_itchtcp;
    sim::ItchSeconds itch_seconds;   // the second its seconds message last said
    // Market data: each feed's events, translated by the transforms declared for it (OdxEquities.Ipc.Transforms.xml).
    sim::IpcEventServer itch_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // trade_message -> the feeds its transforms declare (OdxEquities.Ipc.Transforms.xml).
            if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_executed = sim::to_itch_order_executed(t);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_executed), sizeof itch_order_executed);
            sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_order_executed), sizeof itch_order_executed);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_executed), sizeof itch_order_executed);
            itch.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // order_rested_message -> the feeds its transforms declare (OdxEquities.Ipc.Transforms.xml).
            if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(o, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_added = sim::to_itch_order_added(o);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_added), sizeof itch_order_added);
            sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_order_added), sizeof itch_order_added);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_added), sizeof itch_order_added);
            itch.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // order_canceled_message -> the feeds its transforms declare (OdxEquities.Ipc.Transforms.xml).
            if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(c, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_deleted = sim::to_itch_order_deleted(c);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_deleted), sizeof itch_order_deleted);
            sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_order_deleted), sizeof itch_order_deleted);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_deleted), sizeof itch_order_deleted);
            itch.flush();
        },
        [](const sim::ipc_ns::order_accepted_message&) {},
        [](const sim::ipc_ns::order_eliminated_message&) {},
        [](const sim::ipc_ns::order_refused_message&) {},
        [&](const sim::ipc_ns::phase_announced_message& s) {
            // phase_announced_message -> the feeds its transforms declare (OdxEquities.Ipc.Transforms.xml).
            if ((static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C')) {
                if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_system_event = sim::to_itch_system_event(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_system_event), sizeof itch_system_event);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_system_event), sizeof itch_system_event);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_system_event), sizeof itch_system_event);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                // A message for each tick of the table the instrument is listed under.
                for (const auto& tick : sim::ticks_of_ticktable(s.orderbook.get_trimmed().value())) {
                    auto itch_price_tick_size = sim::to_itch_price_tick_size(s, tick);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_price_tick_size), sizeof itch_price_tick_size);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_price_tick_size), sizeof itch_price_tick_size);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_price_tick_size), sizeof itch_price_tick_size);
                }
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_orderbook_directory = sim::to_itch_orderbook_directory(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_orderbook_directory), sizeof itch_orderbook_directory);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_orderbook_directory), sizeof itch_orderbook_directory);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_orderbook_directory), sizeof itch_orderbook_directory);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_reference_price = sim::to_itch_reference_price(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_reference_price), sizeof itch_reference_price);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_reference_price), sizeof itch_reference_price);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_reference_price), sizeof itch_reference_price);
            }
            if ((static_cast<char>(s.announcement.get().value()) == 'V' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_trading_state = sim::to_itch_trading_state(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_trading_state), sizeof itch_trading_state);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_trading_state), sizeof itch_trading_state);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_trading_state), sizeof itch_trading_state);
            }
            itch.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // order_replaced_message -> the feeds its transforms declare (OdxEquities.Ipc.Transforms.xml).
            if (odx::odxequities::pts::itch::v2_2::seconds_message itch_second{}; itch_seconds.due(w, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_replaced = sim::to_itch_order_replaced(w);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_replaced), sizeof itch_order_replaced);
            sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&itch_order_replaced), sizeof itch_order_replaced);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_replaced), sizeof itch_order_replaced);
            itch.flush();
        });

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        ouch_maker1_events.on_message(std::string_view(b, n));
        ouch_taker1_events.on_message(std::string_view(b, n));
        itch_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    auto send = [&](char kind, const auto& message) { sim::detail_ipc::emit_framed(to_engine, kind, message); };

    test(heard, send, ouch_maker1, ouch_taker1);
}

}

// transform ouch_rejected: OrderOutsideTheDayAndAfterMarketHoursIsRefused
// Says (transform ouch_rejected): R, "Order not allowed at this time", for one the phase of the day does not take.
// Says (transform ouch_rejected): Outside trading hours - before the start of market hours and after their end, which the session chart runs - an order is rejected R
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedOrderOutsideTheDayAndAfterMarketHoursIsRefused) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 4, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(4));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'E'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 5, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(5));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Refused Message the engine said, in the order said.
        auto ipc_order_refused_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRefused; });
        BOOST_REQUIRE_EQUAL(ipc_order_refused_message.size(), 4u);
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[2].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        {
            const auto* m = sim::ipc_ns::order_refused_message::parse(reinterpret_cast<std::byte*>(ipc_order_refused_message[3].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->refusal_reason.get().value()), 'R');
        }
        // Every Order Accepted Message the engine said, in the order said.
        auto ipc_order_accepted_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderAccepted; });
        BOOST_REQUIRE_EQUAL(ipc_order_accepted_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_accepted_message::parse(reinterpret_cast<std::byte*>(ipc_order_accepted_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->order_id.get().value()), static_cast<std::int64_t>(3LL));
        }
    });
}

// transform ouch_rejected: OrderBeforeMarketHoursThatWouldNotTradeRests
// Judgement (transform ouch_rejected): One that would not trade is taken, and rests.
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedOrderBeforeMarketHoursThatWouldNotTradeRests) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_3_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_price.get().value()), static_cast<std::int64_t>(10000LL));
        }
        // No Order Rejected Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); }).size(), 0u);
    });
}

// transform ouch_rejected: OrderBeforeMarketHoursThatWouldTradeIsRejectedNotAllowedAtThisTime
// Judgement (transform ouch_rejected): an order that would trade as it arrives is rejected R too
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedOrderBeforeMarketHoursThatWouldTradeIsRejectedNotAllowedAtThisTime) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_4_maker1 = maker1_sent.size();
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_rejected_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(taker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(taker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'R');
        }
        // No Order Executed Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); }).size(), 0u);
    });
}

// transform ouch_rejected: ImmediateOrderBeforeMarketHoursIsRejectedNotAllowedAtThisTime
// Judgement (transform ouch_rejected): and so is an Immediate one
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedImmediateOrderBeforeMarketHoursIsRejectedNotAllowedAtThisTime) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_3_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000, time_in_force 0
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'R');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_3_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected: SuspendedOrderbookRejectsAnOrderForTheTradingHalt
// Says (transform ouch_rejected): An orderbook suspended is rejected H, OUCH 2.0's own reason for it: "There is currently a trading halt so no orders can be accepted on this orderbook at this time"
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedSuspendedOrderbookRejectsAnOrderForTheTradingHalt) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_5_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'H');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_5_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_executed_resting: ResumedOrderbookTradesTheBookItKept
// Says (transform ouch_executed_resting): ODX PTS continues to match limit orders based on price priority and time priority
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedRestingResumedOrderbookTradesTheBookItKept) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'R'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_indicator.get().value()), 'A');
        }
        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_indicator.get().value()), 'R');
        }
    });
}

// transform ouch_start_of_day: StartAndEndOfDayAreToldToEveryClient
// Says (transform ouch_start_of_day): OUCH 2.0's System Event "signals a ODX PTS system wide event"
// Judgement (transform ouch_start_of_day): Its day is taken as ITCH 2.2's system hours: Start of Day at S, Start of System Hours, "ready to start accepting orders", and End of Day at E
BOOST_AUTO_TEST_CASE(VerifyOuchStartOfDayStartAndEndOfDayAreToldToEveryClient) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10010
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 9990
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(9990));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'E'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every System Event Message MAKER1 was told on Ouch, in the order said.
        auto maker1_system_event_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('S'); });
        BOOST_REQUIRE_EQUAL(maker1_system_event_message.size(), 2u);
        {
            const auto* m = entry::system_event_message::parse(reinterpret_cast<std::byte*>(maker1_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'S');
        }
        {
            const auto* m = entry::system_event_message::parse(reinterpret_cast<std::byte*>(maker1_system_event_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'E');
        }
        // Every System Event Message TAKER1 was told on Ouch, in the order said.
        auto taker1_system_event_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('S'); });
        BOOST_REQUIRE_EQUAL(taker1_system_event_message.size(), 2u);
        {
            const auto* m = entry::system_event_message::parse(reinterpret_cast<std::byte*>(taker1_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'S');
        }
        {
            const auto* m = entry::system_event_message::parse(reinterpret_cast<std::byte*>(taker1_system_event_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'E');
        }
    });
}

// transform ouch_order_accepted: AcceptedOrderEchoesItsEntryAndIsLive
// Says (transform ouch_order_accepted): The data fields from the Enter Order Message are echoed back in this message
// Says (transform ouch_order_accepted): Minimum Quantity is "The accepted minimum acceptable quantity to execute", echoed as entered, the engine keeping it.
BOOST_AUTO_TEST_CASE(VerifyOuchOrderAcceptedAcceptedOrderEchoesItsEntryAndIsLive) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.time_in_force.get().value()), static_cast<std::int64_t>(99999LL));
            BOOST_CHECK(m->fields.order_number.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.minimum_quantity.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
        }
    });
}

// transform ouch_rejected: UnsupportedTimeInForceIsRejectedOther
// Says (transform ouch_rejected): O (Other) for a time in force ODX does not support - "Other values are not supported (order will be rejected)"
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedUnsupportedTimeInForceIsRejectedOther) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000, time_in_force 5
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(5));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'O');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_eliminated: ImmediateOrderRemainderIsCanceled
// Says (transform ouch_eliminated): An order with 'Immediate' Time In Force was executed and with no further matches available on the book the remaining quantity was canceled
BOOST_AUTO_TEST_CASE(VerifyOuchEliminatedImmediateOrderRemainderIsCanceled) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 200, orderbook_id '9999', group 'DAY', price 10000, time_in_force 0
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(200));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_indicator.get().value()), 'R');
        }
        // Every Order Canceled Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_canceled_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(taker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(taker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'I');
        }
    });
}

// transform ouch_order_accepted_dead: ImmediateOrderThatTradesNothingIsAcceptedDead
// Says (transform ouch_order_accepted_dead): An Immediate order that traded nothing: accepted with state D, Dead, "the order was accepted and automatically canceled" (OUCH 2.0, 7.2).
// Says (transform ouch_order_accepted_dead): "No additional messages will be sent for that order"
BOOST_AUTO_TEST_CASE(VerifyOuchOrderAcceptedDeadImmediateOrderThatTradesNothingIsAcceptedDead) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_taker1 = taker1_sent.size();
        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000, time_in_force 0
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_accepted_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(taker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.time_in_force.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'D');
        }
        // No Order Canceled Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_4_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); }).size(), 0u);
    });
}

// transform ouch_order_accepted: ImmediateOrderThatTradesIsAcceptedLive
// Says (transform ouch_order_accepted): An Immediate order that traded is Live, its fills and the cancel 'I' of what it left following.
BOOST_AUTO_TEST_CASE(VerifyOuchOrderAcceptedImmediateOrderThatTradesIsAcceptedLive) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 200, orderbook_id '9999', group 'DAY', price 10000, time_in_force 0
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(200));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_accepted_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(taker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
        }
        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_indicator.get().value()), 'R');
        }
        // Every Order Canceled Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_canceled_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(taker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(taker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'I');
        }
    });
}

// transform ouch_order_replaced_dead: ImmediateReplacementThatTradesNothingIsReplacedDead
// Says (transform ouch_order_replaced_dead): replaced with state D, Dead, and nothing more told of it (OUCH 2.0, 7.3, "In the same manner as Order Accepted Messages").
BOOST_AUTO_TEST_CASE(VerifyOuchOrderReplacedDeadImmediateReplacementThatTradesNothingIsReplacedDead) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_5_maker1 = maker1_sent.size();
        // Send Replace Order Message as MAKER1 on Ouch: existing_order_token 1, replacement_order_token 2, quantity 100, price 10010, time_in_force 0
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Replaced Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_replaced_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); });
        BOOST_REQUIRE_EQUAL(maker1_order_replaced_message.size(), 1u);
        {
            const auto* m = entry::order_replaced_message::parse(reinterpret_cast<std::byte*>(maker1_order_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.replacement_order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.time_in_force.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'D');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_order_token.get().value()), static_cast<std::int64_t>(1LL));
        }
        // No Order Canceled Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_5_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); }).size(), 0u);
    });
}

// transform ouch_rejected: OrderOffItsTickIsRejectedInvalidPrice
// Says (transform ouch_rejected): The engine also rejects an order priced off its orderbook's tick X, "Invalid price"
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedOrderOffItsTickIsRejectedInvalidPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 30003
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(30003));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'X');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected: OrderOutsideThePriceLimitsIsRejectedInvalidPrice
// Says (transform ouch_rejected): 「当社マッチングエンジンは、制限値幅を逸脱する注文を受け付けない設定とする。」
// Says (transform ouch_rejected): so a price on one is taken
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedOrderOutsideThePriceLimitsIsRejectedInvalidPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 13001
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(13001));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 6999
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(6999));
            m.fields.order_token.set(2);   // the client's own reference, its second order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 13000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(13000));
            m.fields.order_token.set(3);   // the client's own reference, its third order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 7000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(7000));
            m.fields.order_token.set(4);   // the client's own reference, its 4th order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 2u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'X');
        }
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'X');
        }
        // Every Order Accepted Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_accepted_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(maker1_order_accepted_message.size(), 2u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
        }
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(maker1_order_accepted_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(4LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
        }
    });
}

// transform ouch_replace_order: ReplaceOutsideThePriceLimitsCancelsTheOrder
// Says (transform ouch_replace_order): cancels the order: its replace details are invalid (6.2), canceled X, "Invalid price"
BOOST_AUTO_TEST_CASE(VerifyOuchReplaceOrderReplaceOutsideThePriceLimitsCancelsTheOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_5_maker1 = maker1_sent.size();
        // Send Replace Order Message as MAKER1 on Ouch: existing_order_token 1, replacement_order_token 2, quantity 100, price 13001, time_in_force 99999
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(13001));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_8_maker1 = maker1_sent.size();
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'X');
        }
        // No Order Replaced Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_5_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
        // No Order Executed Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_8_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); }).size(), 0u);
    });
}

// transform ouch_rejected: OddLotIsRejectedInvalidQuantity
// Says (transform ouch_rejected): one whose quantity is no multiple of its orderbook's round lot Z, "Invalid quantity" (Table 3)
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedOddLotIsRejectedInvalidQuantity) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 150, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(150));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'Z');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_quantity: OrderForNoSharesIsRejectedInvalidQuantity
// Says (transform ouch_rejected_quantity): An order for no shares is rejected Z, "Invalid quantity" (OUCH 2.0, 7.7 Table 3)
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedQuantityOrderForNoSharesIsRejectedInvalidQuantity) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 0, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'Z');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_price: OrderPricedAtNothingIsRejectedInvalidPrice
// Says (transform ouch_rejected_price): An order priced at nothing, or beyond what a price can state, is rejected X, "Invalid price" (OUCH 2.0, 7.7 Table 3)
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedPriceOrderPricedAtNothingIsRejectedInvalidPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 0
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(0));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'X');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_rejected_orderbook: OrderForAnUnlistedOrderbookIsRejectedInvalidOrderbook
// Says (transform ouch_rejected_orderbook): An order for an orderbook the venue does not list is rejected S, "Invalid orderbook identifier" (OUCH 2.0, 7.7 Table 3)
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedOrderbookOrderForAnUnlistedOrderbookIsRejectedInvalidOrderbook) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '1234', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"1234"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'S');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_enter_order: ImmediateOrderTradesOnlyWhereItsMinimumRests
// Says (transform ouch_enter_order): Minimum Quantity is carried: "Specifies the minimum acceptable quantity to execute" (6.1), the engine model's MinimumQuantity, so an Immediate order executes as it arrives only where at least that many shares rest within its price, and otherwise trades nothing.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderImmediateOrderTradesOnlyWhereItsMinimumRests) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 300, orderbook_id '9999', group 'DAY', price 10000, time_in_force 0, minimum_quantity 200
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(300));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            m.fields.minimum_quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.minimum_quantity.get().value())>>(200));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000, time_in_force 0, minimum_quantity 100
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            m.fields.minimum_quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.minimum_quantity.get().value())>>(100));
            m.fields.order_token.set(2);   // the client's own reference, its second order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_accepted_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(taker1_order_accepted_message.size(), 2u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.minimum_quantity.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'D');
        }
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.minimum_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
        }
        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform ouch_enter_order: FillOrKillIsAnImmediateOrderWhoseMinimumIsItsQuantity
// Says (transform ouch_enter_order): Fill or Kill, which the Market Guide lists among ODX's Order Execution Conditions and OUCH 2.0 gives no Time in Force of, is an Immediate order whose Minimum Quantity is its Quantity (INFERRED: the one way OUCH 2.0 can say it).
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderFillOrKillIsAnImmediateOrderWhoseMinimumIsItsQuantity) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_5_taker1 = taker1_sent.size();
        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 200, orderbook_id '9999', group 'DAY', price 10000, time_in_force 0, minimum_quantity 200
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(200));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(0));
            m.fields.minimum_quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.minimum_quantity.get().value())>>(200));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_accepted_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(taker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'D');
        }
        // No Order Executed Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_5_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); }).size(), 0u);
    });
}

// transform ouch_rejected_minimum: DayOrderNamingAMinimumIsRejectedInvalidMinimumQuantity
// Says (transform ouch_rejected_minimum): "Non zero values are only supported for immediate orders" (6.1)
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedMinimumDayOrderNamingAMinimumIsRejectedInvalidMinimumQuantity) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_4_maker1 = maker1_sent.size();
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000, minimum_quantity 100
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.minimum_quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.minimum_quantity.get().value())>>(100));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_rejected_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(maker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(maker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'N');
        }
        // No Order Accepted Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_4_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); }).size(), 0u);
    });
}

// transform ouch_enter_order: ShortSellIsASellToTheEngine
// Says (transform ouch_enter_order): Short sell (T) and short sell exempt (E) are sells to the engine.
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderShortSellIsASellToTheEngine) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'T', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('T'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rested Message the engine said, in the order said.
        auto ipc_order_rested_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::OrderRested; });
        BOOST_REQUIRE_EQUAL(ipc_order_rested_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::order_rested_message::parse(reinterpret_cast<std::byte*>(ipc_order_rested_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<char>(m->side.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_indicator.get().value()), 'A');
        }
    });
}

// transform ouch_rejected: PostOnlyOrderThatWouldTradeIsRejectedInvalidDisplayType
// Says (transform ouch_rejected): A post-only order that would trade as it arrives is rejected D, "Invalid display type"
// Judgement (transform ouch_rejected): that it is told as a rejection is a JUDGEMENT
BOOST_AUTO_TEST_CASE(VerifyOuchRejectedPostOnlyOrderThatWouldTradeIsRejectedInvalidDisplayType) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_5_taker1 = taker1_sent.size();
        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000, display 'P'
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('P'));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Rejected Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_rejected_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); });
        BOOST_REQUIRE_EQUAL(taker1_order_rejected_message.size(), 1u);
        {
            const auto* m = entry::order_rejected_message::parse(reinterpret_cast<std::byte*>(taker1_order_rejected_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_rejected_reason.get().value()), 'D');
        }
        // No Order Executed Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_5_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); }).size(), 0u);
    });
}

// transform ouch_enter_order: PostOnlyOrderThatWouldNotTradeRests
// Says (transform ouch_enter_order): a post-only order rests where nothing rests against it
BOOST_AUTO_TEST_CASE(VerifyOuchEnterOrderPostOnlyOrderThatWouldNotTradeRests) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10010
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        const std::size_t before_5_taker1 = taker1_sent.size();
        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000, display 'P'
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('P'));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Accepted Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_accepted_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A'); });
        BOOST_REQUIRE_EQUAL(taker1_order_accepted_message.size(), 1u);
        {
            const auto* m = entry::order_accepted_message::parse(reinterpret_cast<std::byte*>(taker1_order_accepted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
        }
        // No Order Executed Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_5_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); }).size(), 0u);
        // No Order Rejected Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_5_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J'); }).size(), 0u);
    });
}

// transform ouch_canceled: PostOnlyReplacementThatWouldTradeCancelsTheOrder
// Says (transform ouch_canceled): The order a post-only replace is for, which the replacement would have traded as it arrived, is canceled D, "Invalid display type"
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledPostOnlyReplacementThatWouldTradeCancelsTheOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 9990
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(9990));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        const std::size_t before_6_taker1 = taker1_sent.size();
        // Send Replace Order Message as TAKER1 on Ouch: existing_order_token 1, replacement_order_token 2, quantity 100, price 10000, time_in_force 99999, display 'P'
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));
            m.fields.display.set(static_cast<std::remove_cvref_t<decltype(m.fields.display.get().value())>>('P'));
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_canceled_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(taker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(taker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'D');
        }
        // No Order Executed Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_6_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); }).size(), 0u);
        // No Order Replaced Message TAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(taker1_sent, std::max<std::size_t>(before_6_taker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
    });
}

// transform ouch_executed_resting: EquallyPricedOrdersTradeInTimeOrder
// Says (transform ouch_executed_resting): ODX PTS continues to match limit orders based on price priority and time priority
// Says (transform ouch_executed_resting): Where the two limit prices match, "the trade is executed using that limit price"
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedRestingEquallyPricedOrdersTradeInTimeOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'S', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook '9999', side 'B', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 2u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[1].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform ouch_executed_resting: BetterPricedOrderTradesFirstAtItsOwnPrice
// Says (transform ouch_executed_resting): ODX PTS continues to match limit orders based on price priority and time priority
// Judgement (transform ouch_executed_resting): where an order's limit goes through the price of the order it meets, the trade is at the resting order's price
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedRestingBetterPricedOrderTradesFirstAtItsOwnPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10010, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10010));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook '9999', side 'B', price 10010, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10010));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Trade Message the engine said, in the order said.
        auto ipc_trade_message = said(heard.ipc, 0, [](const std::string& m) { return m.size() > 2 && m[2] == sim::IpcType::Trade; });
        BOOST_REQUIRE_EQUAL(ipc_trade_message.size(), 1u);
        {
            const auto* m = sim::ipc_ns::trade_message::parse(reinterpret_cast<std::byte*>(ipc_trade_message[0].data()) + 3);
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->aggressor_order_id.get().value()), static_cast<std::int64_t>(3LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->resting_order_id.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform ouch_executed_resting: FillIsAddedForTheRestingOrderAndRemovedForTheAggressor
// Says (transform ouch_executed_resting): "A = Added (for the passive firm)", the aggressor removed it, "R = Removed (for the aggressor)"
BOOST_AUTO_TEST_CASE(VerifyOuchExecutedRestingFillIsAddedForTheRestingOrderAndRemovedForTheAggressor) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 200, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(200));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_indicator.get().value()), 'A');
            BOOST_CHECK(m->fields.match_number.get().has_value());
        }
        // Every Order Executed Message TAKER1 was told on Ouch, in the order said.
        auto taker1_order_executed_message = said(taker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(taker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(taker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_price.get().value()), static_cast<std::int64_t>(10000LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.liquidity_indicator.get().value()), 'R');
            BOOST_CHECK(m->fields.match_number.get().has_value());
        }
    });
}

// transform ouch_canceled: CancelGivesUpWhatIsLeftOfTheOrder
// Says (transform ouch_canceled): "U, User requested the order to be canceled. Sent in response to a Cancel Order Message"
// Says (transform ouch_canceled): Its Decrement Quantity is the "Number of shares decremented from the order"
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledCancelGivesUpWhatIsLeftOfTheOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 300, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(300));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'U');
        }
    });
}

// transform ouch_canceled: SecondCancelIsSilentlyIgnored
// Says (transform ouch_canceled): superfluous Cancel Order Messages are silently ignored
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledSecondCancelIsSilentlyIgnored) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_order_canceled_message.size(), 1u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform ouch_canceled: CancelIsTakenInAHaltAndAfterTheClose
// Judgement (transform ouch_canceled): A cancel is taken in every phase of the day, outside market hours and while the orderbook is suspended among them: the order leaves the book
BOOST_AUTO_TEST_CASE(VerifyOuchCanceledCancelIsTakenInAHaltAndAfterTheClose) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10010
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.order_token.set(2);   // the client's own reference, its second order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 1, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(1));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'R'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Cancel Order Message as MAKER1 on Ouch: order_token 2, quantity 0
        {
            entry::cancel_order_message m{};
            m.fields.order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(0));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Canceled Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_canceled_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C'); });
        BOOST_REQUIRE_EQUAL(maker1_order_canceled_message.size(), 2u);
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'U');
        }
        {
            const auto* m = entry::order_canceled_message::parse(reinterpret_cast<std::byte*>(maker1_order_canceled_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.decrement_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_canceled_reason.get().value()), 'U');
        }
    });
}

// transform ouch_order_replaced: ReplaceQuantityCountsTheWholeOrderChain
// Says (transform ouch_order_replaced): Its Quantity is the "Total number of shares outstanding", what the replace leaves open.
// Says (transform ouch_replace_order): Its Quantity is the "Total number of shares for the entire order chain", so what it leaves open is that less what the chain has executed.
BOOST_AUTO_TEST_CASE(VerifyOuchOrderReplacedReplaceQuantityCountsTheWholeOrderChain) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 400, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(400));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }
        // Send Replace Order Message as MAKER1 on Ouch: existing_order_token 1, replacement_order_token 2, quantity 400, price 10010, time_in_force 99999
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(400));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Replaced Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_replaced_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); });
        BOOST_REQUIRE_EQUAL(maker1_order_replaced_message.size(), 1u);
        {
            const auto* m = entry::order_replaced_message::parse(reinterpret_cast<std::byte*>(maker1_order_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.replacement_order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'S');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(300LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10010LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.order_state.get().value()), 'L');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.previous_order_token.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform ouch_replace_order: ReplacedOrderRestsBehindTheOrdersAtItsPrice
// Judgement (transform ouch_replace_order): A replacement trades what crosses and rests behind the orders already at its price, as a new order would
BOOST_AUTO_TEST_CASE(VerifyOuchReplaceOrderReplacedOrderRestsBehindTheOrdersAtItsPrice) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(2);   // the client's own reference, its second order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Replace Order Message as MAKER1 on Ouch: existing_order_token 1, replacement_order_token 3, quantity 100, price 10000, time_in_force 99999
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(3));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform ouch_replace_order: ReplaceInAHaltIsRefusedAndTheOrderStands
// Judgement (transform ouch_replace_order): while the orderbook is suspended, a replace is refused and the order stands as it was
BOOST_AUTO_TEST_CASE(VerifyOuchReplaceOrderReplaceInAHaltIsRefusedAndTheOrderStands) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // MAKER1 logs in.
        std::vector<std::string> maker1_sent;
        const auto maker1_client = ouch_maker1.connect([&](const char* b, std::size_t n) { maker1_sent.emplace_back(b, n); });
        const auto whole = [](const auto& packet) {
            return std::string(reinterpret_cast<const char*>(&packet), packet.header.packet_length.get().value() + 2);
        };
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto maker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(maker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet maker1_login{};
        maker1_login.fields.username.set("MAKER1");
        maker1_login.fields.password.set("maker10000");
        maker1_login.fields.requested_session.set("");
        maker1_login.fields.requested_sequence_number.set("0");
        ouch_maker1.on_bytes(maker1_client, whole(maker1_login).data(), whole(maker1_login).size());
        BOOST_REQUIRE_EQUAL(maker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(maker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as MAKER1 on Ouch: buy_sell_indicator 'S', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('S'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        const std::size_t before_6_maker1 = maker1_sent.size();
        // Send Replace Order Message as MAKER1 on Ouch: existing_order_token 1, replacement_order_token 2, quantity 100, price 10010, time_in_force 99999
        {
            entry::replace_order_message m{};
            m.fields.existing_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.existing_order_token.get().value())>>(1));
            m.fields.replacement_order_token.set(static_cast<std::remove_cvref_t<decltype(m.fields.replacement_order_token.get().value())>>(2));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10010));
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));
            ouch_maker1.on_bytes(maker1_client, whole(m).data(), whole(m).size());
        }
        // Send Phase Request Message on Ipc: phase_change 'R'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // TAKER1 logs in.
        std::vector<std::string> taker1_sent;
        const auto taker1_client = ouch_taker1.connect([&](const char* b, std::size_t n) { taker1_sent.emplace_back(b, n); });
        // Each answer is a whole packet: its server header, then the message the model lays out.
        const auto taker1_answer = [&](std::size_t at) { return reinterpret_cast<const std::byte*>(taker1_sent.at(at).data()); };

        // Login, presenting what this protocol's own login carries.
        entry::login_request_packet taker1_login{};
        taker1_login.fields.username.set("TAKER1");
        taker1_login.fields.password.set("taker10000");
        taker1_login.fields.requested_session.set("");
        taker1_login.fields.requested_sequence_number.set("0");
        ouch_taker1.on_bytes(taker1_client, whole(taker1_login).data(), whole(taker1_login).size());
        BOOST_REQUIRE_EQUAL(taker1_sent.size(), 1u);
        // The first answer is the login admitted, read by the code the model selects it on.
        BOOST_CHECK_EQUAL(static_cast<std::uint64_t>(entry::server_packet_header::parse(taker1_answer(0))->server_packet_type.get().value()), static_cast<std::uint64_t>('A'));

        // Send Enter Order Message as TAKER1 on Ouch: buy_sell_indicator 'B', quantity 100, orderbook_id '9999', group 'DAY', price 10000
        {
            entry::enter_order_message m{};
            m.fields.buy_sell_indicator.set(static_cast<std::remove_cvref_t<decltype(m.fields.buy_sell_indicator.get().value())>>('B'));
            m.fields.quantity.set(static_cast<std::remove_cvref_t<decltype(m.fields.quantity.get().value())>>(100));
            m.fields.orderbook_id.set(std::string_view{"9999"});
            m.fields.group.set(std::string_view{"DAY"});
            m.fields.price.set(static_cast<std::remove_cvref_t<decltype(m.fields.price.get().value())>>(10000));
            m.fields.order_token.set(1);   // the client's own reference, its first order
            m.fields.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.fields.time_in_force.get().value())>>(99999));   // unstated: session
            ouch_taker1.on_bytes(taker1_client, whole(m).data(), whole(m).size());
        }

        // Every Order Executed Message MAKER1 was told on Ouch, in the order said.
        auto maker1_order_executed_message = said(maker1_sent, 1, [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E'); });
        BOOST_REQUIRE_EQUAL(maker1_order_executed_message.size(), 1u);
        {
            const auto* m = entry::order_executed_message::parse(reinterpret_cast<std::byte*>(maker1_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_token.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.execution_price.get().value()), static_cast<std::int64_t>(10000LL));
        }
        // No Order Replaced Message MAKER1 was told on Ouch from the last message sent before this was written.
        BOOST_CHECK_EQUAL(said(maker1_sent, std::max<std::size_t>(before_6_maker1, 1), [](const std::string& m) { return static_cast<std::uint64_t>(entry::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(m.data()))->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U'); }).size(), 0u);
    });
}

// transform itch_system_event: EventsOfTheDayAreSystemEvents
// Says (transform itch_system_event): An event of the day is a System Event, whose Group is "Blank if system wide event"
BOOST_AUTO_TEST_CASE(VerifyItchSystemEventEventsOfTheDayAreSystemEvents) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'C'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('C'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'E'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('E'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every System Event Message Itch published, in the order said.
        auto itch_system_event_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::system_event_message); });
        BOOST_REQUIRE_EQUAL(itch_system_event_message.size(), 6u);
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'O');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'S');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'Q');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'M');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'E');
        }
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'C');
        }
    });
}

// transform itch_trading_state: SuspensionIsATradingStateOfTheOrderbook
// Says (transform itch_system_event): an orderbook's trading state is its Trading State, under the orderbook's group
BOOST_AUTO_TEST_CASE(VerifyItchTradingStateSuspensionIsATradingStateOfTheOrderbook) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'H'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('H'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'R'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('R'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Trading State Message Itch published, in the order said.
        auto itch_trading_state_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::trading_state_message); });
        BOOST_REQUIRE_EQUAL(itch_trading_state_message.size(), 3u);
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'T');
        }
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[1].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'V');
        }
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[2].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'T');
        }
    });
}

// transform itch_price_tick_size: TickSizesArePublishedRowByRow
// Says (transform itch_price_tick_size): the Price Tick Size Message, "used to communicate tick size information for a given price range", once per row of each table
BOOST_AUTO_TEST_CASE(VerifyItchPriceTickSizeTickSizesArePublishedRowByRow) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Price Tick Size Message Itch published, in the order said.
        auto itch_price_tick_size_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::price_tick_size_message); });
        BOOST_REQUIRE_EQUAL(itch_price_tick_size_message.size(), 10u);
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(5LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(30000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[2].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(50000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[3].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(10LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(100000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[4].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(50LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(300000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[5].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(500000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[6].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(1000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[7].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(500LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(3000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[8].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(1000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(5000000LL));
        }
        {
            const auto* m = itch_ns::price_tick_size_message::parse(reinterpret_cast<std::byte*>(itch_price_tick_size_message[9].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size.get().value()), static_cast<std::int64_t>(1000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_start.get().value()), static_cast<std::int64_t>(10000000LL));
        }
    });
}

// transform itch_orderbook_directory: OrderbookDirectoryListsTheOrderbook
// Says (transform itch_price_tick_size): the Orderbook Directory Message, "used to disseminate orderbook information for all active orderbooks"
BOOST_AUTO_TEST_CASE(VerifyItchOrderbookDirectoryOrderbookDirectoryListsTheOrderbook) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Orderbook Directory Message Itch published, in the order said.
        auto itch_orderbook_directory_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::orderbook_directory_message); });
        BOOST_REQUIRE_EQUAL(itch_orderbook_directory_message.size(), 1u);
        {
            const auto* m = itch_ns::orderbook_directory_message::parse(reinterpret_cast<std::byte*>(itch_orderbook_directory_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.orderbook_code.get_trimmed().value(), std::string_view("JP3999900008"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.round_lot_size.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_tick_size_table_id.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price_decimals.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.upper_price_limit.get().value()), static_cast<std::int64_t>(13000LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.lower_price_limit.get().value()), static_cast<std::int64_t>(7000LL));
        }
    });
}

// transform itch_reference_price: ReferencePriceIsAnOrderAddedOfOrderNumberZero
// Says (transform itch_reference_price): Initial reference prices are sent after the Orderbook Directory Messages
BOOST_AUTO_TEST_CASE(VerifyItchReferencePriceReferencePriceIsAnOrderAddedOfOrderNumberZero) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every Orderbook Directory Message Itch published, in the order said.
        auto itch_orderbook_directory_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::orderbook_directory_message); });
        BOOST_REQUIRE_EQUAL(itch_orderbook_directory_message.size(), 1u);
        {
            const auto* m = itch_ns::orderbook_directory_message::parse(reinterpret_cast<std::byte*>(itch_orderbook_directory_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
        }
        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 1u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(0LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_REQUIRE(m->fields.price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10000LL));
        }
    });
}

// transform itch_order_added: RestingOrderIsAnOrderAdded
// Says (transform itch_order_added): A resting order is an Order Added: "generated each time a new order is accepted by the ODX PTS execution system" and rests on the book.
BOOST_AUTO_TEST_CASE(VerifyItchOrderAddedRestingOrderIsAnOrderAdded) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 2u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.buy_sell_indicator.get().value()), 'B');
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_REQUIRE(m->fields.price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10000LL));
        }
    });
}

// transform itch_order_executed: FillIsAnOrderExecutedOfTheRestingOrder
// Says (transform itch_order_executed): A fill executes the resting order it matched against: "sent whenever an order on the book is executed in whole or in part".
BOOST_AUTO_TEST_CASE(VerifyItchOrderExecutedFillIsAnOrderExecutedOfTheRestingOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'B', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 2u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(200LL));
        }
        // Every Order Executed Message Itch published, in the order said.
        auto itch_order_executed_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_message.size(), 1u);
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
            BOOST_CHECK(m->fields.match_number.get().has_value());
        }
    });
}

// transform itch_order_executed: EquallyPricedOrdersAreExecutedInTimeOrder
// Says (transform itch_order_executed): sent whenever an order on the book is executed in whole or in part
// Says (transform ouch_executed_resting): ODX PTS continues to match limit orders based on price priority and time priority
BOOST_AUTO_TEST_CASE(VerifyItchOrderExecutedEquallyPricedOrdersAreExecutedInTimeOrder) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'S', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 3, orderbook '9999', side 'B', price 10000, quantity 200
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(3));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Executed Message Itch published, in the order said.
        auto itch_order_executed_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_message.size(), 2u);
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform itch_order_added: ImmediateRemainderIsNeverAdded
// Says (transform itch_order_added): and rests on the book
BOOST_AUTO_TEST_CASE(VerifyItchOrderAddedImmediateRemainderIsNeverAdded) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send New Order Message on Ipc: order_id 2, orderbook '9999', side 'B', price 10000, quantity 200, time_in_force 0
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('B'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(0));
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }

        // Every Order Added Message Itch published, in the order said.
        auto itch_order_added_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_added_message); });
        BOOST_REQUIRE_EQUAL(itch_order_added_message.size(), 2u);
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(0LL));
        }
        {
            const auto* m = itch_ns::order_added_message::parse(reinterpret_cast<std::byte*>(itch_order_added_message[1].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
        }
        // Every Order Executed Message Itch published, in the order said.
        auto itch_order_executed_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_executed_message); });
        BOOST_REQUIRE_EQUAL(itch_order_executed_message.size(), 1u);
        {
            const auto* m = itch_ns::order_executed_message::parse(reinterpret_cast<std::byte*>(itch_order_executed_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.executed_quantity.get().value()), static_cast<std::int64_t>(100LL));
        }
    });
}

// transform itch_order_deleted: CanceledOrderIsAnOrderDeleted
// Says (transform itch_order_deleted): A canceled resting order leaves the book: "sent whenever an order on the book is cancelled".
BOOST_AUTO_TEST_CASE(VerifyItchOrderDeletedCanceledOrderIsAnOrderDeleted) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Cancel Order Message on Ipc: order_id 1
        {
            sim::ipc_ns::cancel_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            send(sim::IpcType::CancelOrder, m);
        }

        // Every Order Deleted Message Itch published, in the order said.
        auto itch_order_deleted_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_deleted_message); });
        BOOST_REQUIRE_EQUAL(itch_order_deleted_message.size(), 1u);
        {
            const auto* m = itch_ns::order_deleted_message::parse(reinterpret_cast<std::byte*>(itch_order_deleted_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.order_number.get().value()), static_cast<std::int64_t>(1LL));
        }
    });
}

// transform itch_order_replaced: ReplacedOrderIsAnOrderReplaced
// Says (transform itch_order_replaced): A replaced order is an Order Replaced: the Order Number it was known by, the one it is known by now, and what of it rests at what price.
BOOST_AUTO_TEST_CASE(VerifyItchOrderReplacedReplacedOrderIsAnOrderReplaced) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send, [[maybe_unused]] auto& ouch_maker1, [[maybe_unused]] auto& ouch_taker1) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'P'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('P'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send Phase Request Message on Ipc: phase_change 'O'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('O'));
            send(sim::IpcType::PhaseRequest, m);
        }
        // Send New Order Message on Ipc: order_id 1, orderbook '9999', side 'S', price 10000, quantity 100
        {
            sim::ipc_ns::new_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10000));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(100));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::NewOrder, m);
        }
        // Send Replace Order Message on Ipc: order_id 1, replacement_id 2, orderbook '9999', side 'S', price 10010, quantity 200
        {
            sim::ipc_ns::replace_order_message m{};
            m.order_id.set(static_cast<std::remove_cvref_t<decltype(m.order_id.get().value())>>(1));
            m.replacement_id.set(static_cast<std::remove_cvref_t<decltype(m.replacement_id.get().value())>>(2));
            m.orderbook.set(std::string_view{"9999"});
            m.side.set(static_cast<std::remove_cvref_t<decltype(m.side.get().value())>>('S'));
            m.price.set(static_cast<std::remove_cvref_t<decltype(m.price.get().value())>>(10010));
            m.quantity.set(static_cast<std::remove_cvref_t<decltype(m.quantity.get().value())>>(200));
            m.time_in_force.set(static_cast<std::remove_cvref_t<decltype(m.time_in_force.get().value())>>(99999));   // unstated: an order asking for nothing more
            m.posting.set(static_cast<std::remove_cvref_t<decltype(m.posting.get().value())>>('N'));   // unstated: an order asking for nothing more
            send(sim::IpcType::ReplaceOrder, m);
        }

        // Every Order Replaced Message Itch published, in the order said.
        auto itch_order_replaced_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::order_replaced_message); });
        BOOST_REQUIRE_EQUAL(itch_order_replaced_message.size(), 1u);
        {
            const auto* m = itch_ns::order_replaced_message::parse(reinterpret_cast<std::byte*>(itch_order_replaced_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.original_order_number.get().value()), static_cast<std::int64_t>(1LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.new_order_number.get().value()), static_cast<std::int64_t>(2LL));
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.quantity.get().value()), static_cast<std::int64_t>(200LL));
            BOOST_REQUIRE(m->fields.price.get().has_value());
            BOOST_CHECK_EQUAL(static_cast<std::int64_t>(m->fields.price.get().value()), static_cast<std::int64_t>(10010LL));
        }
    });
}

