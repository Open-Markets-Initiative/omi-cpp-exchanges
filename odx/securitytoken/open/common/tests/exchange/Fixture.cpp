#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include "engine/Engine.hpp"
#include "run/Components.hpp"

// The exchange tests of Odx.OdxSecurityToken.SecurityToken.Open.Itch.Feed, as Odx.OdxSecurityToken.SecurityToken.Open.Itch.Feed.Exchange.Verification publishes them, run on Odx.OdxSecurityToken.SecurityToken.Open.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 (sha256:97b82dab), Odx.OdxSecurityToken.SecurityToken.Open.Exchange (sha256:56ee8412), Odx.OdxSecurityToken.SecurityToken.Open.Inbound.Sequencer (sha256:08cb13c3), Odx.OdxSecurityToken.SecurityToken.Open.Fix.Gateway (sha256:f6d0cb67), Odx.OdxSecurityToken.SecurityToken.Open.Itch.Feed (sha256:37672cf4), Odx.OdxSecurityToken.SecurityToken.Open.ItchTcp.Recovery (sha256:6cbfdba6), Odx.OdxSecurityToken.SecurityToken.Open.Participants (sha256:8e22d458), OdxSecurityToken.Ipc.Transforms (sha256:95fafe08), Odx.OdxSecurityToken.Pts.Itch.v1.2 (sha256:6bfbbde2).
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

// The venue a test runs on, built afresh for each: the engine component behind its Ipc, run at the Ipc alone - its
// order entry, Fix, is not driven here - and each feed's transforms after it. Every event the engine
// says goes to each feed and to what the test heard. The test is handed what it heard and a way to send a message on
// the Ipc as the venue's components do; it tells the engine its instruments in Instrument Messages of its own.
void on_venue(const std::function<void(Heard&, const Sender&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // Itch: its transforms, as its component runs them, publishing into what the test heard.
    Published itch{ heard.itch };
    Replayed to_itchtcp;
    sim::ItchSeconds itch_seconds;   // the second its seconds message last said
    // Market data: each feed's events, translated by the transforms declared for it (OdxSecurityToken.Ipc.Transforms.xml).
    sim::IpcRouteEventServer itch_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // trade_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_executed_with_price = sim::to_itch_order_executed_with_price(t);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_executed_with_price), sizeof itch_order_executed_with_price);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_executed_with_price), sizeof itch_order_executed_with_price);
            itch.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // order_rested_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(o, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_added = sim::to_itch_order_added(o);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_added), sizeof itch_order_added);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_added), sizeof itch_order_added);
            itch.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // order_canceled_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(c, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_deleted = sim::to_itch_order_deleted(c);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_deleted), sizeof itch_order_deleted);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_deleted), sizeof itch_order_deleted);
            itch.flush();
        },
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // order_eliminated_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(e, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_order_expired = sim::to_itch_order_expired(e);
            itch.publish_message(reinterpret_cast<const char*>(&itch_order_expired), sizeof itch_order_expired);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_expired), sizeof itch_order_expired);
            itch.flush();
        },
        [&](const sim::ipc_ns::phase_announced_message& s) {
            // phase_announced_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if ((static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'C')) {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_system_event = sim::to_itch_system_event(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_system_event), sizeof itch_system_event);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_system_event), sizeof itch_system_event);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                // A message for each tick of the table the instrument is listed under.
                for (const auto& tick : sim::ticks_of_ticktable(s.orderbook.get_trimmed().value())) {
                    auto itch_price_tick_size = sim::to_itch_price_tick_size(s, tick);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_price_tick_size), sizeof itch_price_tick_size);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_price_tick_size), sizeof itch_price_tick_size);
                }
            }
            if (static_cast<char>(s.announcement.get().value()) == 'O') {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_orderbook_directory = sim::to_itch_orderbook_directory(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_orderbook_directory), sizeof itch_orderbook_directory);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_orderbook_directory), sizeof itch_orderbook_directory);
            }
            if ((static_cast<char>(s.announcement.get().value()) == 'V' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_trading_state = sim::to_itch_trading_state(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_trading_state), sizeof itch_trading_state);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_trading_state), sizeof itch_trading_state);
            }
            if ((static_cast<char>(s.announcement.get().value()) == '1' || static_cast<char>(s.announcement.get().value()) == '2' || static_cast<char>(s.announcement.get().value()) == '3' || static_cast<char>(s.announcement.get().value()) == '4' || static_cast<char>(s.announcement.get().value()) == '5' || static_cast<char>(s.announcement.get().value()) == '6' || static_cast<char>(s.announcement.get().value()) == '7' || static_cast<char>(s.announcement.get().value()) == '8')) {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_order_book_state = sim::to_itch_order_book_state(s);
                itch.publish_message(reinterpret_cast<const char*>(&itch_order_book_state), sizeof itch_order_book_state);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_book_state), sizeof itch_order_book_state);
            }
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

