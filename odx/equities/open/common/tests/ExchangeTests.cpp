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

// The exchange tests of Odx.OdxEquities.Equities.Open.Itch.Feed, as Odx.OdxEquities.Equities.Open.Itch.Feed.Exchange.Verification publishes them, run on Odx.OdxEquities.Equities.Open.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against Odx.OdxEquities.MatchingEngine.Ipc.v2026 (sha256:bb762e47), Odx.OdxEquities.Equities.Open.Exchange (sha256:0ba637ea), Odx.OdxEquities.Equities.Open.Inbound.Sequencer (sha256:382146cd), Odx.OdxEquities.Equities.Open.Ouch.Gateway (sha256:d174ddbc), Odx.OdxEquities.Equities.Open.Itch.Feed (sha256:09505f80), Odx.OdxEquities.Equities.Open.Glimpse.Recovery (sha256:866cbe85), Odx.OdxEquities.Equities.Open.ItchTcp.Recovery (sha256:23131a10), Odx.OdxEquities.Equities.Open.Participants (sha256:deafe642), OdxEquities.Ipc.Transforms (sha256:e777ce37), Odx.OdxEquities.Pts.Itch.v2.2 (sha256:1b5e0260).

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
        itch_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    auto send = [&](char kind, const auto& message) { sim::detail_ipc::emit_framed(to_engine, kind, message); };

    test(heard, send);
}

}

// transform itch_trading_state: DayStartsWithStartOfMessagesThenTheTradingStateSpin
// Says (transform itch_system_event): an orderbook's trading state is its Trading State, under the orderbook's group
BOOST_AUTO_TEST_CASE(VerifyItchTradingStateDayStartsWithStartOfMessagesThenTheTradingStateSpin) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
            send(sim::IpcType::PhaseRequest, m);
        }

        // Every System Event Message Itch published, in the order said.
        auto itch_system_event_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::system_event_message); });
        BOOST_REQUIRE_EQUAL(itch_system_event_message.size(), 1u);
        {
            const auto* m = itch_ns::system_event_message::parse(reinterpret_cast<std::byte*>(itch_system_event_message[0].data()));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.system_event.get().value()), 'O');
        }
        // Every Trading State Message Itch published, in the order said.
        auto itch_trading_state_message = said(heard.itch, 0, [](const std::string& m) { return m.size() > 2 && static_cast<unsigned char>(m[2]) == static_cast<unsigned char>(itch_ns::message_type::enum_type::trading_state_message); });
        BOOST_REQUIRE_EQUAL(itch_trading_state_message.size(), 1u);
        {
            const auto* m = itch_ns::trading_state_message::parse(reinterpret_cast<std::byte*>(itch_trading_state_message[0].data()));
            BOOST_CHECK_EQUAL(m->fields.orderbook_id.get_trimmed().value(), std::string_view("9999"));
            BOOST_CHECK_EQUAL(m->fields.group.get_trimmed().value(), std::string_view("DAY"));
            BOOST_CHECK_EQUAL(static_cast<char>(m->fields.trading_state.get().value()), 'T');
        }
    });
}

// transform itch_price_tick_size: TickSizesArePublishedRowByRow
// Says (transform itch_price_tick_size): the Price Tick Size Message, "used to communicate tick size information for a given price range", once per row of each table
BOOST_AUTO_TEST_CASE(VerifyItchPriceTickSizeTickSizesArePublishedRowByRow) {
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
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
    on_venue([&]([[maybe_unused]] Heard& heard, [[maybe_unused]] auto& send) {
        // Send Phase Request Message on Ipc: phase_change 'S'
        {
            sim::ipc_ns::phase_request_message m{};
            m.phase_change.set(static_cast<std::remove_cvref_t<decltype(m.phase_change.get().value())>>('S'));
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

