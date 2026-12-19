#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include "engine/Engine.hpp"
#include "run/Components.hpp"

// The exchange tests of Odx.OdxSecurityToken.SecurityToken.MatchingEngine, as Odx.OdxSecurityToken.SecurityToken.MatchingEngine.Exchange.Verification publishes them, run on Odx.OdxSecurityToken.SecurityToken.Complete.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against Odx.OdxSecurityToken.SecurityToken.MatchingEngine (sha256:354d0e61), Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 (sha256:49372fe8), Odx.OdxSecurityToken.SecurityToken.Complete.Exchange (sha256:876ba7f5), Odx.OdxSecurityToken.SecurityToken.Complete.Inbound.Sequencer (sha256:5629082d), Odx.OdxSecurityToken.SecurityToken.Complete.Fix.Gateway (sha256:418954c6), Odx.OdxSecurityToken.SecurityToken.Complete.Itch.Feed (sha256:0f637afc), Odx.OdxSecurityToken.SecurityToken.Complete.ItchTcp.Recovery (sha256:89581b18), Odx.OdxSecurityToken.SecurityToken.Complete.Participants (sha256:cb9a057d), OdxSecurityToken.Ipc.Transforms (sha256:95fafe08).
// Then the tests of Odx.OdxSecurityToken.SecurityToken.Complete.Fix.Gateway, as Odx.OdxSecurityToken.SecurityToken.Complete.Fix.Gateway.Exchange.Verification publishes them, compiled against Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 (sha256:49372fe8), Odx.OdxSecurityToken.SecurityToken.Complete.Exchange (sha256:876ba7f5), Odx.OdxSecurityToken.SecurityToken.Complete.Inbound.Sequencer (sha256:5629082d), Odx.OdxSecurityToken.SecurityToken.Complete.Fix.Gateway (sha256:418954c6), Odx.OdxSecurityToken.SecurityToken.Complete.Itch.Feed (sha256:0f637afc), Odx.OdxSecurityToken.SecurityToken.Complete.ItchTcp.Recovery (sha256:89581b18), Odx.OdxSecurityToken.SecurityToken.Complete.Participants (sha256:cb9a057d), OdxSecurityToken.Ipc.Transforms (sha256:95fafe08), Odx.OdxSecurityToken.OrderEntry.Fix.v1.1 (sha256:df410278).
// Then the tests of Odx.OdxSecurityToken.SecurityToken.Complete.Itch.Feed, as Odx.OdxSecurityToken.SecurityToken.Complete.Itch.Feed.Exchange.Verification publishes them, compiled against Odx.OdxSecurityToken.MatchingEngine.Ipc.v2026 (sha256:49372fe8), Odx.OdxSecurityToken.SecurityToken.Complete.Exchange (sha256:876ba7f5), Odx.OdxSecurityToken.SecurityToken.Complete.Inbound.Sequencer (sha256:5629082d), Odx.OdxSecurityToken.SecurityToken.Complete.Fix.Gateway (sha256:418954c6), Odx.OdxSecurityToken.SecurityToken.Complete.Itch.Feed (sha256:0f637afc), Odx.OdxSecurityToken.SecurityToken.Complete.ItchTcp.Recovery (sha256:89581b18), Odx.OdxSecurityToken.SecurityToken.Complete.Participants (sha256:cb9a057d), OdxSecurityToken.Ipc.Transforms (sha256:95fafe08), Odx.OdxSecurityToken.Pts.Itch.v1.2 (sha256:0e4f69e1).
// Each is written in the file of its family (SecurityTokenMatchingEngine1.cpp, SecurityTokenMatchingEngine2.cpp, FixGateway.cpp, ItchFeed.cpp), compiled apart from the venue.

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
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // gatewaymakerbasic: the venue's Fix gateway, as its deployments make it, each client naming it allowed on it.
    auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 2);
    gatewaymakerbasic.allow("MAKER1", "maker10000");
    gatewaymakerbasic.allow("TESTER", "tester0000");
    auto tell_gatewaymakerbasic = [&](const auto& event) { if constexpr (requires { gatewaymakerbasic.on_event(event); }) { gatewaymakerbasic.on_event(event); } };
    sim::IpcEventServer gatewaymakerbasic_events(tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic, tell_gatewaymakerbasic);

    // Itch: its transforms, as its component runs them, publishing into what the test heard.
    Published itch{ heard.itch };
    Replayed to_itchtcp;
    sim::ItchSeconds itch_seconds;   // the second its seconds message last said
    // Market data: each feed's events, translated by the transforms declared for it (OdxSecurityToken.Ipc.Transforms.xml).
    sim::IpcRouteEventServer itch_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // trade_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if (static_cast<char>(t.auction.get().value()) == 'N') {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_order_executed_with_price = sim::to_itch_order_executed_with_price(t);
                itch.publish_message(reinterpret_cast<const char*>(&itch_order_executed_with_price), sizeof itch_order_executed_with_price);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_executed_with_price), sizeof itch_order_executed_with_price);
            }
            if (static_cast<char>(t.auction.get().value()) != 'N') {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_crossed_sell = sim::to_itch_crossed_sell(t);
                itch.publish_message(reinterpret_cast<const char*>(&itch_crossed_sell), sizeof itch_crossed_sell);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_crossed_sell), sizeof itch_crossed_sell);
            }
            if (static_cast<char>(t.auction.get().value()) != 'N') {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_crossed_buy = sim::to_itch_crossed_buy(t);
                itch.publish_message(reinterpret_cast<const char*>(&itch_crossed_buy), sizeof itch_crossed_buy);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_crossed_buy), sizeof itch_crossed_buy);
            }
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
        },
        [&](const sim::ipc_ns::cross_completed_message& q) {
            // cross_completed_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(q, itch_second)) {
                itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
            }
            auto itch_equilibrium_crossed = sim::to_itch_equilibrium_crossed(q);
            itch.publish_message(reinterpret_cast<const char*>(&itch_equilibrium_crossed), sizeof itch_equilibrium_crossed);
            sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_equilibrium_crossed), sizeof itch_equilibrium_crossed);
            itch.flush();
        },
        [&](const sim::ipc_ns::imbalance_indicated_message& i) {
            // imbalance_indicated_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
            if (static_cast<char>(i.imbalance_direction.get().value()) != 'O') {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(i, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_equilibrium_price = sim::to_itch_equilibrium_price(i);
                itch.publish_message(reinterpret_cast<const char*>(&itch_equilibrium_price), sizeof itch_equilibrium_price);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_equilibrium_price), sizeof itch_equilibrium_price);
            }
            if (static_cast<char>(i.imbalance_direction.get().value()) == 'O') {
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(i, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_equilibrium_none = sim::to_itch_equilibrium_none(i);
                itch.publish_message(reinterpret_cast<const char*>(&itch_equilibrium_none), sizeof itch_equilibrium_none);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_equilibrium_none), sizeof itch_equilibrium_none);
            }
            itch.flush();
        });

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        gatewaymakerbasic_events.on_message(std::string_view(b, n));
        itch_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    const Sender send{ to_engine };

    test(heard, send, gatewaymakerbasic);
}

