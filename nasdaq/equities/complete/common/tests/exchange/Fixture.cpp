#define BOOST_TEST_MODULE exchange_tests
#include <boost/test/included/unit_test.hpp>

#include "Fixture.hpp"

#include <atomic>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include "exchange_state/ExchangeState.hpp"
#include "engine/Engine.hpp"
#include "run/Components.hpp"

// The exchange tests of Nasdaq.NsmEquities.Equities.MatchingEngine.Exchange.Verification, run on Nasdaq.NsmEquities.Equities.Complete.Exchange.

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
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, Joined<sim::orderentry::fix::Gateway<>, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>>&, Joined<sim::orderentry::fix::Gateway<>, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>>&)>& test) {
    Heard heard;
    std::function<void(const char*, std::size_t)> to_engine;
    // MAKER1's gateway, 1 of 5: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    std::function<void(const char*, std::size_t)> ouch_maker1_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> ouch_maker1(ouch_maker1_emit, 1, 5);
    ouch_maker1.allow("MAKER1", "maker10000");
    ouch_maker1.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_ouch_maker1 = [&](const auto& event) { if constexpr (requires { ouch_maker1.on_event(event); }) { ouch_maker1.on_event(event); } };
    sim::IpcEventServer ouch_maker1_events(tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1, tell_ouch_maker1);

    // TAKER1's gateway, 2 of 5: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    std::function<void(const char*, std::size_t)> ouch_taker1_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> ouch_taker1(ouch_taker1_emit, 2, 5);
    ouch_taker1.allow("TAKER1", "taker10000");
    ouch_taker1.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_ouch_taker1 = [&](const auto& event) { if constexpr (requires { ouch_taker1.on_event(event); }) { ouch_taker1.on_event(event); } };
    sim::IpcEventServer ouch_taker1_events(tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1, tell_ouch_taker1);

    // RISKST's gateway, 3 of 5: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    std::function<void(const char*, std::size_t)> ouch_riskst_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> ouch_riskst(ouch_riskst_emit, 3, 5);
    ouch_riskst.allow("RISKST", "riskst0000");
    ouch_riskst.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_ouch_riskst = [&](const auto& event) { if constexpr (requires { ouch_riskst.on_event(event); }) { ouch_riskst.on_event(event); } };
    sim::IpcEventServer ouch_riskst_events(tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst, tell_ouch_riskst);

    // DEFLT1's gateway, 4 of 5: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    std::function<void(const char*, std::size_t)> ouch_deflt1_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> ouch_deflt1(ouch_deflt1_emit, 4, 5);
    ouch_deflt1.allow("DEFLT1", "deflt10000");
    ouch_deflt1.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_ouch_deflt1 = [&](const auto& event) { if constexpr (requires { ouch_deflt1.on_event(event); }) { ouch_deflt1.on_event(event); } };
    sim::IpcEventServer ouch_deflt1_events(tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1, tell_ouch_deflt1);

    // DEFLT2's gateway, 5 of 5: it numbers its orders apart from the others', and is told every event it answers, as its component is.
    std::function<void(const char*, std::size_t)> ouch_deflt2_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> ouch_deflt2(ouch_deflt2_emit, 5, 5);
    ouch_deflt2.allow("DEFLT2", "deflt20000");
    ouch_deflt2.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_ouch_deflt2 = [&](const auto& event) { if constexpr (requires { ouch_deflt2.on_event(event); }) { ouch_deflt2.on_event(event); } };
    sim::IpcEventServer ouch_deflt2_events(tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2, tell_ouch_deflt2);

    // gatewayfixmakerorders: the venue's Ouch gateway, as its deployments make it, each client naming it allowed on it.
    auto gatewayfixmakerorders_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> gatewayfixmakerorders(gatewayfixmakerorders_emit, 7, 8);
    gatewayfixmakerorders.allow("TAKER1", "taker10000");
    gatewayfixmakerorders.allow("ASKER1", "asker10000");
    gatewayfixmakerorders.allow("FIXMKR", "fixmkr0000");
    gatewayfixmakerorders.allow("DEFLT1", "deflt10000");
    gatewayfixmakerorders.allow("DEFLT2", "deflt20000");
    gatewayfixmakerorders.allow("FIXETC", "fixetc0000");
    gatewayfixmakerorders.allow("FIXOPT", "fixopt0000");
    gatewayfixmakerorders.allow("FIXRSK", "fixrsk0000");
    gatewayfixmakerorders.routed();   // its clients' orders come over an order router
    gatewayfixmakerorders.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_gatewayfixmakerorders = [&](const auto& event) { if constexpr (requires { gatewayfixmakerorders.on_event(event); }) { gatewayfixmakerorders.on_event(event); } };
    sim::IpcEventServer gatewayfixmakerorders_events(tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders, tell_gatewayfixmakerorders);

    // gatewayfixtakerorders: the venue's Ouch gateway, as its deployments make it, each client naming it allowed on it.
    auto gatewayfixtakerorders_emit = [&](const char* b, std::size_t n) { to_engine(b, n); };
    sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>> gatewayfixtakerorders(gatewayfixtakerorders_emit, 8, 8);
    gatewayfixtakerorders.allow("FIXTKR", "fixtkr0000");
    gatewayfixtakerorders.routed();   // its clients' orders come over an order router
    gatewayfixtakerorders.backlog(10000, [&heard] { return heard.backlog; });   // its backlog rule, at its declared limit, measured as the test says
    auto tell_gatewayfixtakerorders = [&](const auto& event) { if constexpr (requires { gatewayfixtakerorders.on_event(event); }) { gatewayfixtakerorders.on_event(event); } };
    sim::IpcEventServer gatewayfixtakerorders_events(tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders, tell_gatewayfixtakerorders);

    // gatewayfixmaker: the venue's Fix order router, as its deployments make it, entering its clients' orders at gatewayfixmakerorders.
    sim::Wire gatewayfixmaker_line("gatewayfixmaker", "gatewayfixmakerorders");
    const Kept gatewayfixmaker_kept{ (std::filesystem::temp_directory_path() / ("exchange_tests_gatewayfixmaker." + std::to_string(::getpid()))).string() };
    const auto gatewayfixmaker_made = [&] {
        auto made = std::make_unique<sim::orderentry::fix::Gateway<>>([&](std::size_t client) { return gatewayfixmaker_line.dial(client); }, [&](std::size_t client) { gatewayfixmaker_line.hang(client); }, 1, 2);
        made->allow("TAKER1", "taker10000");
        made->allow("ASKER1", "asker10000");
        made->allow("FIXMKR", "fixmkr0000");
        made->allow("DEFLT1", "deflt10000");
        made->allow("DEFLT2", "deflt20000");
        made->allow("FIXETC", "fixetc0000");
        made->allow("FIXOPT", "fixopt0000");
        made->allow("FIXRSK", "fixrsk0000");
        made->journal(gatewayfixmaker_kept.path);
        return made;
    };
    Joined<sim::orderentry::fix::Gateway<>, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>> gatewayfixmaker{ gatewayfixmaker_made(), gatewayfixmaker_line, gatewayfixmakerorders, gatewayfixmaker_made };

    // gatewayfixtaker: the venue's Fix order router, as its deployments make it, entering its clients' orders at gatewayfixtakerorders.
    sim::Wire gatewayfixtaker_line("gatewayfixtaker", "gatewayfixtakerorders");
    const Kept gatewayfixtaker_kept{ (std::filesystem::temp_directory_path() / ("exchange_tests_gatewayfixtaker." + std::to_string(::getpid()))).string() };
    const auto gatewayfixtaker_made = [&] {
        auto made = std::make_unique<sim::orderentry::fix::Gateway<>>([&](std::size_t client) { return gatewayfixtaker_line.dial(client); }, [&](std::size_t client) { gatewayfixtaker_line.hang(client); }, 2, 2);
        made->allow("FIXTKR", "fixtkr0000");
        made->journal(gatewayfixtaker_kept.path);
        return made;
    };
    Joined<sim::orderentry::fix::Gateway<>, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>> gatewayfixtaker{ gatewayfixtaker_made(), gatewayfixtaker_line, gatewayfixtakerorders, gatewayfixtaker_made };

    // TotalView: its transforms, as its component runs them, publishing into what the test heard.
    Published totalview{ heard.totalview };
    Replayed to_glimpse;
    Replayed to_totalviewtcp;
    bool totalview_started = false;   // the start of the day sent: it is sent once
    sim::Listed totalview_listed;   // what the instrument store said of each instrument, as the engine said it on
    // Market data: each feed's events, translated by the transforms declared for it (NsmEquities.Ipc.Transforms.xml).
    sim::IpcRouteEventServer totalview_events(
        [&](const sim::ipc_ns::trade_message& t) {
            // trade_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (t.replaced_order_id.get().value() != 0) {
                auto totalview_replaced_traded = sim::to_totalview_replaced_traded(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
            }
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'N') {
                auto totalview_order_executed = sim::to_totalview_order_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
            }
            if (static_cast<char>(t.resting_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                auto totalview_crossed_resting = sim::to_totalview_crossed_resting(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
            }
            if (static_cast<char>(t.aggressor_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                auto totalview_crossed_aggressor = sim::to_totalview_crossed_aggressor(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
            }
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.aggressor_display.get().value()) != 'N') {
                auto totalview_discretion_taken = sim::to_totalview_discretion_taken(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
            }
            if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                auto totalview_hidden_executed = sim::to_totalview_hidden_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
            }
            if (static_cast<char>(t.auction.get().value()) == 'A') {
                auto totalview_extended_executed = sim::to_totalview_extended_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
            }
            if (static_cast<char>(t.auction.get().value()) == 'E') {
                auto totalview_extended_life_executed = sim::to_totalview_extended_life_executed(t, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_rested_message& o) {
            // order_rested_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(o.display.get().value()) == 'Y' && static_cast<char>(o.repriced.get().value()) != 'Y') {
                auto totalview_add_order = sim::to_totalview_add_order(o, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
            }
            if (static_cast<char>(o.display.get().value()) == 'A' && static_cast<char>(o.repriced.get().value()) != 'Y') {
                auto totalview_add_order_attributed = sim::to_totalview_add_order_attributed(o, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
            }
            if (static_cast<char>(o.repriced.get().value()) == 'Y' && static_cast<char>(o.display.get().value()) != 'N') {
                auto totalview_order_repriced = sim::to_totalview_order_repriced(o, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_canceled_message& c) {
            // order_canceled_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(c.display.get().value()) == 'Y') {
                auto totalview_order_delete = sim::to_totalview_order_delete(c, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_eliminated_message& e) {
            // order_eliminated_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(e.display.get().value()) == 'Y') {
                auto totalview_order_expired = sim::to_totalview_order_expired(e, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::phase_announced_message& s) {
            // The start of the day, once for the venue: the first time s says the day has started.
            if (!totalview_started && static_cast<char>(s.announcement.get().value()) == 'O') {
                totalview_started = true;
                auto totalview_start_of_messages = sim::to_totalview_start_of_messages(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
                for (const auto& instrument : totalview_listed.instruments()) {
                    auto totalview_stock_directory = sim::to_totalview_stock_directory(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                }
                for (const auto& instrument : totalview_listed.instruments()) {
                    auto totalview_reg_sho_spin = sim::to_totalview_reg_sho_spin(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                    auto totalview_trading_action_spin = sim::to_totalview_trading_action_spin(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                }
                for (const auto& instrument : totalview_listed.instruments()) {
                    auto totalview_market_participant_spin = sim::to_totalview_market_participant_spin(s, instrument, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                }
            }
            // phase_announced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(s.announcement.get().value()) != 'O' && static_cast<char>(s.announcement.get().value()) != 'C' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_system_event = sim::to_totalview_system_event(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXZZT") {
                auto totalview_end_of_messages = sim::to_totalview_end_of_messages(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'H' && s.release.get().value() != 0) {
                auto totalview_ipo_quoting_period_update = sim::to_totalview_ipo_quoting_period_update(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'W' && s.reason.get_trimmed().value() != std::string_view{"IPOE"}) {
                auto totalview_ipo_postponed = sim::to_totalview_ipo_postponed(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'W' && s.release.get().value() != 0) {
                auto totalview_ipo_postponed_release = sim::to_totalview_ipo_postponed_release(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"IPOE"}) {
                auto totalview_ipo_extended = sim::to_totalview_ipo_extended(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
            }
            if (s.reason.get_trimmed().value() != std::string_view{"OPER"} && (static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T') && (s.reason.get_trimmed().value() != std::string_view{"LUDP"} && s.reason.get_trimmed().value() != std::string_view{"LUDS"})) {
                auto totalview_stock_trading_action = sim::to_totalview_stock_trading_action(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"OPER"} && (static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                auto totalview_operational_halt = sim::to_totalview_operational_halt(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
            }
            if ((s.reason.get_trimmed().value() == std::string_view{"LUDP"} || s.reason.get_trimmed().value() == std::string_view{"LUDS"})) {
                auto totalview_luld_pause = sim::to_totalview_luld_pause(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'q' && s.reason.get_trimmed().value() != std::string_view{"OPER"}) {
                auto totalview_quotation = sim::to_totalview_quotation(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'q' && s.reason.get_trimmed().value() != std::string_view{"IPOQ"}) {
                auto totalview_quotation_collar = sim::to_totalview_quotation_collar(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
            }
            if ((s.reason.get_trimmed().value() == std::string_view{"LUDP"} || s.reason.get_trimmed().value() == std::string_view{"LUDS"})) {
                auto totalview_luld_collar = sim::to_totalview_luld_collar(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'X') {
                auto totalview_luld_collar_extended = sim::to_totalview_luld_collar_extended(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"MWC1"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_mwcb_status_1 = sim::to_totalview_mwcb_status_1(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"MWC2"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_mwcb_status_2 = sim::to_totalview_mwcb_status_2(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
            }
            if (s.reason.get_trimmed().value() == std::string_view{"MWC3"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                auto totalview_mwcb_status_3 = sim::to_totalview_mwcb_status_3(s);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
            }
            if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXZZT") {
                auto totalview_mwcb_decline_level = sim::to_totalview_mwcb_decline_level(s, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
            }
            totalview.flush();
            if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXZZT") totalview.end_session();
        },
        [&](const sim::ipc_ns::cross_completed_message& q) {
            // cross_completed_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(q.cross.get().value()) != 'I') {
                auto totalview_cross_trade = sim::to_totalview_cross_trade(q, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_cross_trade), sizeof totalview_cross_trade);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_cross_trade), sizeof totalview_cross_trade);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_cross_trade), sizeof totalview_cross_trade);
            }
            if (static_cast<char>(q.cross.get().value()) == 'I' && q.quantity.get().value() != 0) {
                auto totalview_halt_cross_trade = sim::to_totalview_halt_cross_trade(q, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::imbalance_indicated_message& i) {
            // imbalance_indicated_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(i.imbalance_direction.get().value()) != 'O') {
                auto totalview_noii = sim::to_totalview_noii(i, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_noii), sizeof totalview_noii);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_noii), sizeof totalview_noii);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_noii), sizeof totalview_noii);
            }
            if (static_cast<char>(i.imbalance_direction.get().value()) == 'O') {
                auto totalview_noii_insufficient = sim::to_totalview_noii_insufficient(i, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_replaced_message& w) {
            // order_replaced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(w.showing.get().value()) == 'C' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replace = sim::to_totalview_order_replace(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
            }
            if (static_cast<char>(w.showing.get().value()) == 'W' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_away = sim::to_totalview_order_replaced_away(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
            }
            if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_moved = sim::to_totalview_order_replaced_moved(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
            }
            if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_moved_add = sim::to_totalview_order_replaced_moved_add(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
            }
            if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_added = sim::to_totalview_order_replaced_added(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
            }
            if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_moved_add_attributed = sim::to_totalview_order_replaced_moved_add_attributed(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
            }
            if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                auto totalview_order_replaced_added_attributed = sim::to_totalview_order_replaced_added_attributed(w, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::order_reduced_message& y) {
            // order_reduced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(y.display.get().value()) == 'Y') {
                auto totalview_order_cancel = sim::to_totalview_order_cancel(y, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::trade_broken_message& x) {
            // trade_broken_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            auto totalview_broken_trade = sim::to_totalview_broken_trade(x, totalview_listed);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
            sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
            sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
            totalview.flush();
        },
        [&](const sim::ipc_ns::price_test_message& r) {
            // price_test_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
            if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                auto totalview_reg_sho_triggered = sim::to_totalview_reg_sho_triggered(r, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
            }
            if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                auto totalview_reg_sho_continued = sim::to_totalview_reg_sho_continued(r, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
            }
            totalview.flush();
        },
        [&](const sim::ipc_ns::instrument_message& l) { totalview_listed.on_instrument(l); });

    auto event_emit = [&](const char* b, std::size_t n) {
        heard.ipc.emplace_back(b, n);
        ouch_maker1_events.on_message(std::string_view(b, n));
        ouch_taker1_events.on_message(std::string_view(b, n));
        ouch_riskst_events.on_message(std::string_view(b, n));
        ouch_deflt1_events.on_message(std::string_view(b, n));
        ouch_deflt2_events.on_message(std::string_view(b, n));
        gatewayfixmakerorders_events.on_message(std::string_view(b, n));
        gatewayfixtakerorders_events.on_message(std::string_view(b, n));
        totalview_events.on_message(std::string_view(b, n));
    };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(event_emit), sim::instruments> engine(event_emit, trades);
    to_engine = [&](const char* b, std::size_t n) { Handed handed{ std::string_view(b, n) }; engine.step(handed); };
    const Sender send{ to_engine };

    test(heard, send, ouch_maker1, ouch_taker1, ouch_riskst, ouch_deflt1, ouch_deflt2, gatewayfixmaker, gatewayfixtaker);
}

// rule ShortSaleTestNextDay: TakenBack
// Says (Rule 201(b)(1)(ii) of Regulation SHO): the test applies "for the remainder of the day and the following day". The
// restriction of the first book its listing leaves untested, said by its engine as a day ends, is kept by the exchange
// state in a directory of the test's own; asked for the next trading day with no day before named, as a venue stating no calendar asks, it says back the
// newest day it keeps, and the engine handed it through its link puts the book under the test as its messages start,
// said in a Price Test of the reason Continued - once.
BOOST_AUTO_TEST_CASE(VerifyShortSaleTestNextDayIsTakenBack) {
    const std::string directory = (std::filesystem::temp_directory_path() / "exchange_tests_short_sale_next_day").string();
    std::filesystem::remove_all(directory);
    std::vector<std::string> back;   // what the exchange state says to the first engine's sequencer
    auto to_engine = [&back](std::size_t engine, const char* b, std::size_t n) { if (engine == 0) { back.emplace_back(b, n); } };
    sim::components::ExchangeState<decltype(to_engine)> exchange_state(to_engine, directory, std::string(), std::vector<std::string>{ "engine" }, std::vector<std::string>{  }, std::vector<sim::components::ExchangeStateTwin>{  });
    auto heard = [&exchange_state](const char* b, std::size_t n) { exchange_state.heard(std::string_view(b, n)); };

    // The engine, and the first book its listing does not put under the test already: a security the day starts under
    // it is said nothing more.
    std::vector<std::string> emitted;
    auto emit = [&emitted](const char* b, std::size_t n) { emitted.emplace_back(b, n); };
    std::atomic<std::uint64_t> trades{0};
    sim::components::Engine<decltype(emit), sim::instruments> engine(emit, trades);
    std::size_t kept_book = 0;
    while (kept_book < sim::instruments.size() && engine.book(kept_book).restricted()) { ++kept_book; }
    BOOST_REQUIRE(kept_book < sim::instruments.size());

    // The first day: each engine's part said, the first carrying that book's restriction.
    const std::vector<std::string> parts{ "engine" };
    for (const auto& part : parts) {
        std::vector<std::string> frames;
        if (part == parts.front()) {
            std::string frame;
            auto kept = [&frame](const char* b, std::size_t n) { frame.assign(b, n); };
            sim::exchange_state::emit_restriction(kept, sim::exchange_state::Restriction{ std::string(sim::instruments[kept_book]), part });
            frames.push_back(frame);
        }
        std::uint64_t sum = sim::exchange_state::basis;
        sim::exchange_state::emit_start(heard, 20261218, part);
        for (const auto& frame : frames) {
            sum = sim::exchange_state::summed(sum, frame);
            heard(frame.data(), frame.size());
        }
        sim::exchange_state::emit_end(heard, 20261218, part, static_cast<std::uint32_t>(frames.size()), sum);
    }

    // The next trading day asks, naming no day before it: the newest kept, 20261218, is said back.
    std::vector<std::string> asked;
    auto ask = [&asked](const char* b, std::size_t n) { asked.emplace_back(b, n); };
    sim::exchange_state::emit_asked(ask, 20261221, 0);
    exchange_state.heard(asked.front());
    BOOST_REQUIRE_EQUAL(back.size(), 3u);   // its start, the restriction, its end
    BOOST_CHECK(sim::exchange_state::restriction_of(back[1]).has_value());

    // The engine handed it through its link puts the book under the test as its messages start, said once.
    for (const auto& frame : back) {
        Handed link{ frame };
        engine.step(link);
    }
    BOOST_CHECK(!engine.book(kept_book).restricted());
    engine.restrict_kept(kept_book);
    engine.restrict_kept(kept_book);
    BOOST_CHECK(engine.book(kept_book).restricted());
    std::size_t tests = 0;
    for (auto& frame : emitted) {
        if (frame.size() > 2 && frame[2] == sim::IpcType::PriceTest) {
            ++tests;
            BOOST_CHECK(static_cast<char>(sim::ipc_ns::price_test_message::parse(reinterpret_cast<std::byte*>(frame.data()) + 3)->price_test_reason.get().value()) == 'C');
        }
    }
    BOOST_CHECK_EQUAL(tests, 1u);
    std::filesystem::remove_all(directory);
}
