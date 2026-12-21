#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include "engine/Engine.hpp"
#include "run/Components.hpp"

// The exchange tests of NseIndia.NseFo.FuturesAndOptions.MatchingEngine, as NseIndia.NseFo.FuturesAndOptions.MatchingEngine.Exchange.Verification publishes them, run on NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Exchange: each
// a series of messages that set the venue's state and check what it says, written from the evidence it quotes.
// Compiled against NseIndia.NseFo.FuturesAndOptions.MatchingEngine (sha256:48eef45c), NseIndia.NseFo.MatchingEngine.Ipc.v2026.Session (sha256:c04103b7), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Exchange (sha256:f8374353), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Matching.Engine (sha256:f712c55e), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Inbound.Sequencer (sha256:1ca6e42a), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Market.Operations (sha256:5f577a11), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Nnf.Gateway (sha256:98c0b06d), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.NnfDirect.Gateway (sha256:edc574e4), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Mtbt.Feed (sha256:6e378db3), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Recovery.Recovery (sha256:338ba22f), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Snapshot.Recovery (sha256:ada9899d), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907.Participants (sha256:8b00e775), NseIndia.NseFo.FuturesAndOptions.Complete.v20260907 (sha256:43cb8ff9), NseIndia.NseFo (sha256:2c9aac4e).
// Each is written in the file of its family (FuturesAndOptionsMatchingEngine1.cpp, FuturesAndOptionsMatchingEngine2.cpp, FuturesAndOptionsMatchingEngine3.cpp, FuturesAndOptionsMatchingEngine4.cpp, FuturesAndOptionsMatchingEngine5.cpp), compiled apart from the venue.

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

// The venue a test runs on, built afresh for each: the engine component behind its Ipc, a Nnf gateway in
// front of it for each account the tests speak as, and each feed's transforms after it. Every event the engine says
// goes to each gateway, to each feed and to what the test heard. The test is handed what it heard, a way to send a
// message on the Ipc as the venue's components do, and the gateways.
void on_venue(const std::function<void(Heard&, const Sender&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // Mtbt: its transforms, as its component runs them, publishing into what the test heard.
    Published mtbt{ heard.mtbt };
    Replayed to_recovery;
    Replayed to_snapshot;
    // Market data: each feed's events, translated by the transforms declared for it (NseFo.Complete.v20260907.Ipc.Transforms.xml).
    sim::IpcRouteEventServer mtbt_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // trade_message -> the feeds its transforms declare (NseFo.Complete.v20260907.Ipc.Transforms.xml).
            if (static_cast<char>(t.aggressor_side.get().value()) == 'B' && static_cast<char>(t.auction.get().value()) != 'O') {
                auto mtbt_trade_buy_aggressor = sim::to_mtbt_trade_buy_aggressor(t);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
            }
            if (static_cast<char>(t.aggressor_side.get().value()) == 'S' && static_cast<char>(t.auction.get().value()) != 'O') {
                auto mtbt_trade_sell_aggressor = sim::to_mtbt_trade_sell_aggressor(t);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
            }
            if (static_cast<char>(t.auction.get().value()) == 'O') {
                auto mtbt_trade_pre_open = sim::to_mtbt_trade_pre_open(t);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
            }
            mtbt.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // order_canceled_message -> the feeds its transforms declare (NseFo.Complete.v20260907.Ipc.Transforms.xml).
            if (static_cast<char>(c.display.get().value()) == 'Y' && c.price.get().has_value()) {
                auto mtbt_order_cancellation = sim::to_mtbt_order_cancellation(c);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
            }
            if (!c.price.get().has_value() && static_cast<char>(c.display.get().value()) != 'N') {
                auto mtbt_order_cancellation_market = sim::to_mtbt_order_cancellation_market(c);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
            }
            mtbt.flush();
        },
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // order_eliminated_message -> the feeds its transforms declare (NseFo.Complete.v20260907.Ipc.Transforms.xml).
            if (static_cast<char>(e.display.get().value()) == 'Y' && e.price.get().has_value()) {
                auto mtbt_order_elimination = sim::to_mtbt_order_elimination(e);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
            }
            if (!e.price.get().has_value() && static_cast<char>(e.display.get().value()) != 'N') {
                auto mtbt_order_elimination_market = sim::to_mtbt_order_elimination_market(e);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
            }
            mtbt.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // order_replaced_message -> the feeds its transforms declare (NseFo.Complete.v20260907.Ipc.Transforms.xml).
            if (static_cast<char>(w.display.get().value()) == 'Y' && w.price.get().has_value()) {
                auto mtbt_order_modification = sim::to_mtbt_order_modification(w);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
            }
            if (!w.price.get().has_value() && static_cast<char>(w.display.get().value()) != 'N') {
                auto mtbt_order_modification_market = sim::to_mtbt_order_modification_market(w);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
            }
            if (w.trigger_price.get().value() != 0) {
                auto mtbt_order_withheld = sim::to_mtbt_order_withheld(w);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
            }
            mtbt.flush();
        },
        [&](const sim::ipc_ns::trade_broken_message& x) {
            // trade_broken_message -> the feeds its transforms declare (NseFo.Complete.v20260907.Ipc.Transforms.xml).
            if (static_cast<char>(x.aggressor_side.get().value()) == 'B' && static_cast<char>(x.auction.get().value()) != 'O') {
                auto mtbt_trade_cancel_buy_aggressor = sim::to_mtbt_trade_cancel_buy_aggressor(x);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
            }
            if (static_cast<char>(x.aggressor_side.get().value()) == 'S' && static_cast<char>(x.auction.get().value()) != 'O') {
                auto mtbt_trade_cancel_sell_aggressor = sim::to_mtbt_trade_cancel_sell_aggressor(x);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
            }
            if (static_cast<char>(x.auction.get().value()) == 'O') {
                auto mtbt_trade_cancel_pre_open = sim::to_mtbt_trade_cancel_pre_open(x);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
            }
            mtbt.flush();
        },
        [&](const sim::ipc_ns::order_published_message& o) {
            // order_published_message -> the feeds its transforms declare (NseFo.Complete.v20260907.Ipc.Transforms.xml).
            auto mtbt_new_order = sim::to_mtbt_new_order(o);
            mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
            sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
            sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
            mtbt.flush();
        });

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        mtbt_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    const Sender send{ to_engine };

    test(heard, send);
}

