#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include "engine/Engine.hpp"
#include "run/Components.hpp"

// The exchange tests of Odx.OdxEquities.Equities.Open.Itch.Feed, as Odx.OdxEquities.Equities.Open.Itch.Feed.Exchange.Verification publishes them, run on Odx.OdxEquities.Equities.Open.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against Odx.OdxEquities.MatchingEngine.Ipc.v2026 (sha256:52d72f5f), Odx.OdxEquities.Equities.Open.Exchange (sha256:5e1b2f8f), Odx.OdxEquities.Equities.Open.Inbound.Sequencer (sha256:d38bfd65), Odx.OdxEquities.Equities.Open.Ouch.Gateway (sha256:ff55ec1f), Odx.OdxEquities.Equities.Open.Itch.Feed (sha256:edab94e4), Odx.OdxEquities.Equities.Open.Glimpse.Recovery (sha256:4f9d9fd6), Odx.OdxEquities.Equities.Open.ItchTcp.Recovery (sha256:93392d50), Odx.OdxEquities.Equities.Open.Participants (sha256:b4ca9240), OdxEquities.Ipc.Transforms (sha256:e777ce37), Odx.OdxEquities.Pts.Itch.v2.2 (sha256:9a345902).
// Each is written in the file of its family (ItchFeed.cpp), compiled apart from the venue.

namespace {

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

}

// The venue a test runs on, built afresh for each: the engine component behind its Ipc, a Ouch gateway in
// front of it for each account the tests speak as, and each feed's transforms after it. Every event the engine says
// goes to each gateway, to each feed and to what the test heard. The test is handed what it heard, a way to send a
// message on the Ipc as the venue's components do, and the gateways.
void on_venue(const std::function<void(Heard&, const Sender&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // Itch: its transforms, as its component runs them, publishing into what the test heard.
    Published itch{ heard.itch };
    Replayed to_glimpse;
    Replayed to_itchtcp;
    sim::ItchSeconds itch_seconds;   // the second its seconds message last said
    // Market data: each feed's events, translated by the transforms declared for it (OdxEquities.Ipc.Transforms.xml).
    sim::IpcRouteEventServer itch_events(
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
    const Sender send{ to_engine };

    test(heard, send);
}

