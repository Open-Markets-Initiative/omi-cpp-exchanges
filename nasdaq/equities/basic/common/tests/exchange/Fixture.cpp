#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include "engine/Engine.hpp"
#include "run/Components.hpp"

// The exchange tests of Nasdaq.NsmEquities.Equities.Basic.Ouch.Gateway, as Nasdaq.NsmEquities.Equities.Basic.Ouch.Gateway.Exchange.Verification publishes them, run on Nasdaq.NsmEquities.Equities.Basic.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against Nasdaq.NsmEquities.BasicMatchingEngine.Ipc.v2026 (sha256:cab6c705), Nasdaq.NsmEquities.Equities.Basic.Exchange (sha256:a12ce1e2), Nasdaq.NsmEquities.Equities.Basic.Matching.Engine (sha256:50892626), Nasdaq.NsmEquities.Equities.Basic.Inbound.Sequencer (sha256:10258c4a), Nasdaq.NsmEquities.Equities.Basic.Ouch.Gateway (sha256:3dabf89d), Nasdaq.NsmEquities.Equities.Basic.TotalView.Feed (sha256:ce5649fb), Nasdaq.NsmEquities.Equities.Basic.Participants (sha256:dd984c86), Nasdaq.NsmEquities.Equities.Basic (sha256:4a9a3fa1), NsmEquities.Basic.Ipc.Transforms (sha256:aa99d2b2), Nasdaq.NsmEquities.Orders.Ouch.v5.0 (sha256:0ee9eedd), Nasdaq.NsmEquities (sha256:bbfeabad).
// Each is written in the file of its family (OuchGateway1.cpp, OuchGateway2.cpp), compiled apart from the venue.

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
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // MAKER1's gateway, 1 of 2: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    std::function<void(const char*, std::size_t)> ouch_maker1_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> ouch_maker1(ouch_maker1_emit, 1, 2);
    ouch_maker1.allow("MAKER1", "maker10000");
    auto tell_ouch_maker1 = [&](const auto& event) { if constexpr (requires { ouch_maker1.on_event(event); }) { ouch_maker1.on_event(event); } };
    sim::IpcEventServer ouch_maker1_events(tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1);

    // TAKER1's gateway, 2 of 2: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    std::function<void(const char*, std::size_t)> ouch_taker1_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> ouch_taker1(ouch_taker1_emit, 2, 2);
    ouch_taker1.allow("TAKER1", "taker10000");
    auto tell_ouch_taker1 = [&](const auto& event) { if constexpr (requires { ouch_taker1.on_event(event); }) { ouch_taker1.on_event(event); } };
    sim::IpcEventServer ouch_taker1_events(tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1);

    // TotalView: its transforms, as its component runs them, publishing into what the test heard.
    Published totalview{ heard.totalview };
    // Market data: each feed's events, translated by the transforms declared for it (NsmEquities.Basic.Ipc.Transforms.xml).
    sim::IpcRouteEventServer totalview_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // trade_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
            if (t.replaced_order_id.get().value() != 0) {
                auto totalview_replaced_traded = sim::to_totalview_replaced_traded(t);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
            }
            auto totalview_order_executed = sim::to_totalview_order_executed(t);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // order_rested_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
            auto totalview_add_order = sim::to_totalview_add_order(o);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // order_canceled_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
            auto totalview_order_delete = sim::to_totalview_order_delete(c);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // order_replaced_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
            if (w.quantity.get().value() != 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replace = sim::to_totalview_order_replace(w);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
            }
            if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_away = sim::to_totalview_order_replaced_away(w);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
            }
            totalview.flush();
        });

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        ouch_maker1_events.on_message(std::string_view(b, n));
        ouch_taker1_events.on_message(std::string_view(b, n));
        totalview_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit)> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    const Sender send{ to_engine };

    test(heard, send, ouch_maker1, ouch_taker1);
}

