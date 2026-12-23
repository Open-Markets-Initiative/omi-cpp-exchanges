#pragma once

// Generated Nasdaq Stock Market Production simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(SoupBin Tcp)--> [gateway] --(ipc)--> [engine]
// participants --(Fix)--> [Fix gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [totalview] TotalView market data

#include "protocols/orderentry/Gateway.hpp"
#include "protocols/orderentry/fix/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/fix/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "traders/CaptureQuotes.hpp"
#include "traders/CaptureRequests.hpp"
#include "protocols/marketdata/totalview/PacketPublisher.hpp"
#include "protocols/replay/glimpse/ReplayServer.hpp"
#include "protocols/replay/glimpse/SoupBinClient.hpp"
#include "protocols/replay/totalviewtcp/ReplayServer.hpp"
#include "protocols/replay/totalviewtcp/SoupBinClient.hpp"
#include "protocols/replay/totalviewrerequest/ReplayServer.hpp"
#include "protocols/replay/totalviewrerequest/RerequestClient.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "run/Wire.hpp"
#include "protocols/ipc/Routes.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "store/Store.hpp"
#include "exchange_state/ExchangeState.hpp"
#include "operations/Operations.hpp"
#include "restart/Restart.hpp"
#include "MarketDataLog.hpp"
#include "SimulatorConfiguration.hpp"
#include "net/Network.hpp"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <csignal>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <thread>
#include <type_traits>

#include "Settings.hpp"

namespace program {

// --serve runs until interrupted; the handler only asks, the run does the stopping.
inline std::atomic<bool> serving{true};
inline void on_interrupt(int) { serving.store(false, std::memory_order_release); }

// The venue's run, from its options: the startup run, or with --serve the live venue.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;
        const bool serve = options.serve;

        std::puts("nasdaq-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  MakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymakerbasic_port);
        std::printf("  order-entry  %s:%u  TakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytakerbasic_port);
        std::printf("  order-entry  %s:%u  Replay's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayreplay_port);
        std::printf("  order-entry  %s:%u  Requests's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayrequests_port);
        std::printf("  order-entry  %s:%u  MakerSecond's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymakersecond_port);
        std::printf("  order-entry  %s:%u  TakerSecond's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytakersecond_port);
        std::printf("  order-entry  %s:%u  FixMaker's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixmaker_port);
        std::printf("  order-entry  %s:%u  FixTaker's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixtaker_port);
        std::printf("  order-entry  %s:%u  FixMakerOrders's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixmakerorders_port);
        std::printf("  order-entry  %s:%u  FixTakerOrders's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixtakerorders_port);
        std::printf("  feed TotalView A %s:%u\n", cfg.totalview_feed_a.host.c_str(), (unsigned)cfg.totalview_feed_a.port);
        std::printf("  feed TotalView B %s:%u\n", cfg.totalview_feed_b.host.c_str(), (unsigned)cfg.totalview_feed_b.port);
        std::printf("  recording    dir=%s order-entry-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog totalview_rec("recordings/marketdata/TotalView.dat");
        net::UdpMulticastPublisher totalview_mc_a(cfg.totalview_feed_a.host, cfg.totalview_feed_a.port);
        net::UdpMulticastPublisher totalview_mc_b(cfg.totalview_feed_b.host, cfg.totalview_feed_b.port);
        sim::totalview::PacketPublisher totalview("NSMTV00001", [&](const char* s, std::size_t n) { totalview_rec(s, n); totalview_mc_a(s, n); totalview_mc_b(s, n); });
        bool totalview_started = false;   // the start of the day sent: it is sent once
        sim::Listed totalview_listed;   // what the instrument store said of each instrument, as the engine said it on

        // Replay services: each is served the feed's messages and hands them to its own clients.
        sim::MessageQueue to_glimpse("totalview -> glimpse");
        sim::replay::glimpse::Server<std::function<void(const char*, std::size_t)>, sim::clock::Nanos> glimpse("NSMGL00001");
        glimpse.allow("MAKER1", "maker10000");
        glimpse.allow("TAKER1", "taker10000");
        glimpse.allow("REPLAY", "replay0000");
        glimpse.allow("ASKER1", "asker10000");
        glimpse.allow("TESTER", "tester0000");
        glimpse.allow("MAKER2", "maker20000");
        glimpse.allow("TAKER2", "taker20000");
        glimpse.allow("FIXMKR", "fixmkr0000");
        glimpse.allow("FIXTKR", "fixtkr0000");
        glimpse.allow("DEFLT1", "deflt10000");
        glimpse.allow("DEFLT2", "deflt20000");
        glimpse.allow("RISKST", "riskst0000");
        glimpse.allow("RSTRCT", "rstrct0000");
        glimpse.allow("RATEDP", "ratedp0000");
        glimpse.allow("KILLSW", "killsw0000");
        glimpse.allow("GROSSX", "grossx0000");
        glimpse.allow("FATFNG", "fatfng0000");
        glimpse.allow("LOCREQ", "locreq0000");
        glimpse.allow("OUCETC", "oucetc0000");
        glimpse.allow("HALTCX", "haltcx0000");
        glimpse.allow("MELOBY", "meloby0000");
        glimpse.allow("MELOSL", "melosl0000");
        glimpse.allow("MELOPG", "melopg0000");
        glimpse.allow("FIXETC", "fixetc0000");
        glimpse.allow("FIXOPT", "fixopt0000");
        glimpse.allow("FIXRSK", "fixrsk0000");
        sim::MessageQueue to_totalviewtcp("totalview -> totalviewtcp");
        sim::replay::totalviewtcp::Server<std::function<void(const char*, std::size_t)>, sim::clock::Nanos> totalviewtcp("NSMTV00001");
        totalviewtcp.allow("MAKER1", "maker10000");
        totalviewtcp.allow("TAKER1", "taker10000");
        totalviewtcp.allow("REPLAY", "replay0000");
        totalviewtcp.allow("ASKER1", "asker10000");
        totalviewtcp.allow("TESTER", "tester0000");
        totalviewtcp.allow("MAKER2", "maker20000");
        totalviewtcp.allow("TAKER2", "taker20000");
        totalviewtcp.allow("FIXMKR", "fixmkr0000");
        totalviewtcp.allow("FIXTKR", "fixtkr0000");
        totalviewtcp.allow("DEFLT1", "deflt10000");
        totalviewtcp.allow("DEFLT2", "deflt20000");
        totalviewtcp.allow("RISKST", "riskst0000");
        totalviewtcp.allow("RSTRCT", "rstrct0000");
        totalviewtcp.allow("RATEDP", "ratedp0000");
        totalviewtcp.allow("KILLSW", "killsw0000");
        totalviewtcp.allow("GROSSX", "grossx0000");
        totalviewtcp.allow("FATFNG", "fatfng0000");
        totalviewtcp.allow("LOCREQ", "locreq0000");
        totalviewtcp.allow("OUCETC", "oucetc0000");
        totalviewtcp.allow("HALTCX", "haltcx0000");
        totalviewtcp.allow("MELOBY", "meloby0000");
        totalviewtcp.allow("MELOSL", "melosl0000");
        totalviewtcp.allow("MELOPG", "melopg0000");
        totalviewtcp.allow("FIXETC", "fixetc0000");
        totalviewtcp.allow("FIXOPT", "fixopt0000");
        totalviewtcp.allow("FIXRSK", "fixrsk0000");
        sim::MessageQueue to_totalviewrerequest("totalview -> totalviewrerequest");
        sim::replay::totalviewrerequest::Server<std::function<void(const char*, std::size_t)>> totalviewrerequest("NSMTV00001");

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer");
        sim::IpcQueue to_sequencer_gatewayreplay("gatewayreplay -> sequencer");
        sim::IpcQueue to_sequencer_gatewayrequests("gatewayrequests -> sequencer");
        sim::IpcQueue to_sequencer_gatewaymakersecond("gatewaymakersecond -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytakersecond("gatewaytakersecond -> sequencer");
        sim::IpcQueue to_sequencer_gatewayfixmakerorders("gatewayfixmakerorders -> sequencer");
        sim::IpcQueue to_sequencer_gatewayfixtakerorders("gatewayfixtakerorders -> sequencer");
        sim::IpcQueue from_operations("operations -> sequencer");
        sim::IpcQueue from_store("store -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_gatewaymakerbasic("engine -> gatewaymakerbasic");
        sim::IpcQueue to_clients_gatewaytakerbasic("engine -> gatewaytakerbasic");
        sim::IpcQueue to_clients_gatewayreplay("engine -> gatewayreplay");
        sim::IpcQueue to_clients_gatewayrequests("engine -> gatewayrequests");
        sim::IpcQueue to_clients_gatewaymakersecond("engine -> gatewaymakersecond");
        sim::IpcQueue to_clients_gatewaytakersecond("engine -> gatewaytakersecond");
        sim::IpcQueue to_clients_gatewayfixmakerorders("engine -> gatewayfixmakerorders");
        sim::IpcQueue to_clients_gatewayfixtakerorders("engine -> gatewayfixtakerorders");
        sim::IpcQueue to_totalview("engine -> totalview");
        sim::IpcQueue to_exchangestate_sequencer("sequencer -> exchangestate");
        sim::IpcQueue to_exchangestate_engine("engine -> exchangestate");
        sim::IpcQueue from_exchangestate("exchangestate -> sequencer");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (NsmEquities.Ipc.Transforms.xml).
        sim::IpcRouteEventServer totalview_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // trade_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (t.replaced_order_id.get().value() != 0) {
                    auto totalview_replaced_traded = sim::to_totalview_replaced_traded(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                }
                if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'N') {
                    auto totalview_order_executed = sim::to_totalview_order_executed(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                }
                if (static_cast<char>(t.resting_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                    auto totalview_crossed_resting = sim::to_totalview_crossed_resting(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_crossed_resting), sizeof totalview_crossed_resting);
                }
                if (static_cast<char>(t.aggressor_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                    auto totalview_crossed_aggressor = sim::to_totalview_crossed_aggressor(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_crossed_aggressor), sizeof totalview_crossed_aggressor);
                }
                if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.aggressor_display.get().value()) != 'N') {
                    auto totalview_discretion_taken = sim::to_totalview_discretion_taken(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                }
                if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                    auto totalview_hidden_executed = sim::to_totalview_hidden_executed(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                }
                if (static_cast<char>(t.auction.get().value()) == 'A') {
                    auto totalview_extended_executed = sim::to_totalview_extended_executed(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_extended_executed), sizeof totalview_extended_executed);
                }
                if (static_cast<char>(t.auction.get().value()) == 'E') {
                    auto totalview_extended_life_executed = sim::to_totalview_extended_life_executed(t, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_extended_life_executed), sizeof totalview_extended_life_executed);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                }
                if (static_cast<char>(o.display.get().value()) == 'A' && static_cast<char>(o.repriced.get().value()) != 'Y') {
                    auto totalview_add_order_attributed = sim::to_totalview_add_order_attributed(o, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                }
                if (static_cast<char>(o.repriced.get().value()) == 'Y' && static_cast<char>(o.display.get().value()) != 'N') {
                    auto totalview_order_repriced = sim::to_totalview_order_repriced(o, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
                    for (const auto& instrument : totalview_listed.instruments()) {
                        auto totalview_stock_directory = sim::to_totalview_stock_directory(s, instrument, totalview_listed);
                        totalview.publish_message(reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                        sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                        sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                        sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
                    }
                    for (const auto& instrument : totalview_listed.instruments()) {
                        auto totalview_reg_sho_spin = sim::to_totalview_reg_sho_spin(s, instrument, totalview_listed);
                        totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                        sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                        sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                        sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_reg_sho_spin), sizeof totalview_reg_sho_spin);
                        auto totalview_trading_action_spin = sim::to_totalview_trading_action_spin(s, instrument, totalview_listed);
                        totalview.publish_message(reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                        sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                        sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                        sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_trading_action_spin), sizeof totalview_trading_action_spin);
                    }
                    for (const auto& instrument : totalview_listed.instruments()) {
                        auto totalview_market_participant_spin = sim::to_totalview_market_participant_spin(s, instrument, totalview_listed);
                        totalview.publish_message(reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                        sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                        sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                        sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_market_participant_spin), sizeof totalview_market_participant_spin);
                    }
                }
                // phase_announced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) != 'O' && static_cast<char>(s.announcement.get().value()) != 'C' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZVZZT") {
                    auto totalview_system_event = sim::to_totalview_system_event(s);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_system_event), sizeof totalview_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXZZT") {
                    auto totalview_end_of_messages = sim::to_totalview_end_of_messages(s);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_end_of_messages), sizeof totalview_end_of_messages);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'H' && s.release.get().value() != 0) {
                    auto totalview_ipo_quoting_period_update = sim::to_totalview_ipo_quoting_period_update(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_ipo_quoting_period_update), sizeof totalview_ipo_quoting_period_update);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'W' && s.reason.get_trimmed().value() != std::string_view{"IPOE"}) {
                    auto totalview_ipo_postponed = sim::to_totalview_ipo_postponed(s);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_ipo_postponed), sizeof totalview_ipo_postponed);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'W' && s.release.get().value() != 0) {
                    auto totalview_ipo_postponed_release = sim::to_totalview_ipo_postponed_release(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_ipo_postponed_release), sizeof totalview_ipo_postponed_release);
                }
                if (s.reason.get_trimmed().value() == std::string_view{"IPOE"}) {
                    auto totalview_ipo_extended = sim::to_totalview_ipo_extended(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_ipo_extended), sizeof totalview_ipo_extended);
                }
                if (s.reason.get_trimmed().value() != std::string_view{"OPER"} && (static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T') && (s.reason.get_trimmed().value() != std::string_view{"LUDP"} && s.reason.get_trimmed().value() != std::string_view{"LUDS"})) {
                    auto totalview_stock_trading_action = sim::to_totalview_stock_trading_action(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_stock_trading_action), sizeof totalview_stock_trading_action);
                }
                if (s.reason.get_trimmed().value() == std::string_view{"OPER"} && (static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                    auto totalview_operational_halt = sim::to_totalview_operational_halt(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_operational_halt), sizeof totalview_operational_halt);
                }
                if ((s.reason.get_trimmed().value() == std::string_view{"LUDP"} || s.reason.get_trimmed().value() == std::string_view{"LUDS"})) {
                    auto totalview_luld_pause = sim::to_totalview_luld_pause(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_luld_pause), sizeof totalview_luld_pause);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'q' && s.reason.get_trimmed().value() != std::string_view{"OPER"}) {
                    auto totalview_quotation = sim::to_totalview_quotation(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_quotation), sizeof totalview_quotation);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'q' && s.reason.get_trimmed().value() != std::string_view{"IPOQ"}) {
                    auto totalview_quotation_collar = sim::to_totalview_quotation_collar(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_quotation_collar), sizeof totalview_quotation_collar);
                }
                if ((s.reason.get_trimmed().value() == std::string_view{"LUDP"} || s.reason.get_trimmed().value() == std::string_view{"LUDS"})) {
                    auto totalview_luld_collar = sim::to_totalview_luld_collar(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_luld_collar), sizeof totalview_luld_collar);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'X') {
                    auto totalview_luld_collar_extended = sim::to_totalview_luld_collar_extended(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_luld_collar_extended), sizeof totalview_luld_collar_extended);
                }
                if (s.reason.get_trimmed().value() == std::string_view{"MWC1"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                    auto totalview_mwcb_status_1 = sim::to_totalview_mwcb_status_1(s);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_mwcb_status_1), sizeof totalview_mwcb_status_1);
                }
                if (s.reason.get_trimmed().value() == std::string_view{"MWC2"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                    auto totalview_mwcb_status_2 = sim::to_totalview_mwcb_status_2(s);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_mwcb_status_2), sizeof totalview_mwcb_status_2);
                }
                if (s.reason.get_trimmed().value() == std::string_view{"MWC3"} && s.symbol.get_trimmed().value() == "ZVZZT") {
                    auto totalview_mwcb_status_3 = sim::to_totalview_mwcb_status_3(s);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_mwcb_status_3), sizeof totalview_mwcb_status_3);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXZZT") {
                    auto totalview_mwcb_decline_level = sim::to_totalview_mwcb_decline_level(s, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_mwcb_decline_level), sizeof totalview_mwcb_decline_level);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_cross_trade), sizeof totalview_cross_trade);
                }
                if (static_cast<char>(q.cross.get().value()) == 'I' && q.quantity.get().value() != 0) {
                    auto totalview_halt_cross_trade = sim::to_totalview_halt_cross_trade(q, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_halt_cross_trade), sizeof totalview_halt_cross_trade);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_noii), sizeof totalview_noii);
                }
                if (static_cast<char>(i.imbalance_direction.get().value()) == 'O') {
                    auto totalview_noii_insufficient = sim::to_totalview_noii_insufficient(i, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_noii_insufficient), sizeof totalview_noii_insufficient);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                }
                if (static_cast<char>(w.showing.get().value()) == 'W' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_away = sim::to_totalview_order_replaced_away(w, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                }
                if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_moved = sim::to_totalview_order_replaced_moved(w, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                }
                if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_moved_add = sim::to_totalview_order_replaced_moved_add(w, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                }
                if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_added = sim::to_totalview_order_replaced_added(w, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                }
                if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_moved_add_attributed = sim::to_totalview_order_replaced_moved_add_attributed(w, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                }
                if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_added_attributed = sim::to_totalview_order_replaced_added_attributed(w, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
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
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                }
                totalview.flush();
            },
            [&](const sim::ipc_ns::trade_broken_message& x) {
                // trade_broken_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                auto totalview_broken_trade = sim::to_totalview_broken_trade(x, totalview_listed);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
                sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
                sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
                sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_broken_trade), sizeof totalview_broken_trade);
                totalview.flush();
            },
            [&](const sim::ipc_ns::price_test_message& r) {
                // price_test_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                    auto totalview_reg_sho_triggered = sim::to_totalview_reg_sho_triggered(r, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_reg_sho_triggered), sizeof totalview_reg_sho_triggered);
                }
                if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                    auto totalview_reg_sho_continued = sim::to_totalview_reg_sho_continued(r, totalview_listed);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                    sim::write_blocking(to_totalviewrerequest, reinterpret_cast<const char*>(&totalview_reg_sho_continued), sizeof totalview_reg_sho_continued);
                }
                totalview.flush();
            },
            [&](const sim::ipc_ns::instrument_message& l) { totalview_listed.on_instrument(l); });

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewaymakerbasic_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) {
            if (gatewaymakerbasic_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaymakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaymakerbasic_emit)> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 8);
        const int gatewaymakerbasic_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaymakerbasic.backlog(static_cast<std::size_t>(gatewaymakerbasic_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewaymakerbasic: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaymakerbasic_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaymakerbasic_backlog / 2);
        gatewaymakerbasic.allow("MAKER1", "maker10000");
        gatewaymakerbasic.allow("DEFLT1", "deflt10000");
        gatewaymakerbasic.allow("DEFLT2", "deflt20000");
        gatewaymakerbasic.allow("RISKST", "riskst0000");
        gatewaymakerbasic.allow("RSTRCT", "rstrct0000");
        gatewaymakerbasic.allow("RATEDP", "ratedp0000");
        gatewaymakerbasic.allow("KILLSW", "killsw0000");
        gatewaymakerbasic.allow("GROSSX", "grossx0000");
        gatewaymakerbasic.allow("FATFNG", "fatfng0000");
        gatewaymakerbasic.allow("LOCREQ", "locreq0000");
        gatewaymakerbasic.allow("OUCETC", "oucetc0000");
        gatewaymakerbasic.allow("HALTCX", "haltcx0000");
        gatewaymakerbasic.allow("MELOBY", "meloby0000");
        gatewaymakerbasic.allow("MELOSL", "melosl0000");
        gatewaymakerbasic.allow("MELOPG", "melopg0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaymakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaymakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaymakerbasic.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaymakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaymakerbasic.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaymakerbasic.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaymakerbasic.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaymakerbasic.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaymakerbasic.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaymakerbasic.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaymakerbasic.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaymakerbasic.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewaymakerbasic_take = [&](std::string_view message) { gatewaymakerbasic_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewaymakerbasic.journal(cfg.restart_inputs + ".gatewaymakerbasic", gatewaymakerbasic_quiet, gatewaymakerbasic_take);

        // TakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewaytakerbasic_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewaytakerbasic_emit = [&](const char* b, std::size_t n) {
            if (gatewaytakerbasic_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaytakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaytakerbasic_emit)> gatewaytakerbasic(gatewaytakerbasic_emit, 2, 8);
        const int gatewaytakerbasic_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaytakerbasic.backlog(static_cast<std::size_t>(gatewaytakerbasic_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewaytakerbasic: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaytakerbasic_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaytakerbasic_backlog / 2);
        gatewaytakerbasic.allow("TAKER1", "taker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaytakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaytakerbasic.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytakerbasic.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaytakerbasic.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaytakerbasic.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaytakerbasic.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaytakerbasic.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaytakerbasic.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaytakerbasic.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaytakerbasic.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewaytakerbasic_take = [&](std::string_view message) { gatewaytakerbasic_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewaytakerbasic.journal(cfg.restart_inputs + ".gatewaytakerbasic", gatewaytakerbasic_quiet, gatewaytakerbasic_take);

        // Replay's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewayreplay_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayreplay_emit = [&](const char* b, std::size_t n) {
            if (gatewayreplay_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewayreplay, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewayreplay_emit)> gatewayreplay(gatewayreplay_emit, 3, 8);
        const int gatewayreplay_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayreplay.backlog(static_cast<std::size_t>(gatewayreplay_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayreplay: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayreplay_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayreplay_backlog / 2);
        gatewayreplay.allow("REPLAY", "replay0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayreplay_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayreplay.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayreplay.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayreplay.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayreplay.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayreplay.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayreplay.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayreplay.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayreplay.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayreplay.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayreplay.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayreplay.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayreplay.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayreplay.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayreplay_take = [&](std::string_view message) { gatewayreplay_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewayreplay.journal(cfg.restart_inputs + ".gatewayreplay", gatewayreplay_quiet, gatewayreplay_take);

        // Requests's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewayrequests_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayrequests_emit = [&](const char* b, std::size_t n) {
            if (gatewayrequests_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewayrequests, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewayrequests_emit)> gatewayrequests(gatewayrequests_emit, 4, 8);
        const int gatewayrequests_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayrequests.backlog(static_cast<std::size_t>(gatewayrequests_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayrequests: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayrequests_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayrequests_backlog / 2);
        gatewayrequests.allow("ASKER1", "asker10000");
        gatewayrequests.allow("TESTER", "tester0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayrequests_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayrequests.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayrequests.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayrequests.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayrequests.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayrequests.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayrequests.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayrequests.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayrequests.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayrequests.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayrequests.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayrequests.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayrequests.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayrequests.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayrequests_take = [&](std::string_view message) { gatewayrequests_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewayrequests.journal(cfg.restart_inputs + ".gatewayrequests", gatewayrequests_quiet, gatewayrequests_take);

        // MakerSecond's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewaymakersecond_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewaymakersecond_emit = [&](const char* b, std::size_t n) {
            if (gatewaymakersecond_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaymakersecond, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaymakersecond_emit)> gatewaymakersecond(gatewaymakersecond_emit, 5, 8);
        const int gatewaymakersecond_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaymakersecond.backlog(static_cast<std::size_t>(gatewaymakersecond_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewaymakersecond: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaymakersecond_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaymakersecond_backlog / 2);
        gatewaymakersecond.allow("MAKER2", "maker20000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaymakersecond_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaymakersecond.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaymakersecond.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakersecond.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakersecond.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaymakersecond.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaymakersecond.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaymakersecond.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaymakersecond.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaymakersecond.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaymakersecond.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaymakersecond.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaymakersecond.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaymakersecond.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewaymakersecond_take = [&](std::string_view message) { gatewaymakersecond_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewaymakersecond.journal(cfg.restart_inputs + ".gatewaymakersecond", gatewaymakersecond_quiet, gatewaymakersecond_take);

        // TakerSecond's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewaytakersecond_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewaytakersecond_emit = [&](const char* b, std::size_t n) {
            if (gatewaytakersecond_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaytakersecond, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaytakersecond_emit)> gatewaytakersecond(gatewaytakersecond_emit, 6, 8);
        const int gatewaytakersecond_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaytakersecond.backlog(static_cast<std::size_t>(gatewaytakersecond_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewaytakersecond: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaytakersecond_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaytakersecond_backlog / 2);
        gatewaytakersecond.allow("TAKER2", "taker20000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaytakersecond_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytakersecond.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaytakersecond.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakersecond.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakersecond.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytakersecond.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytakersecond.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaytakersecond.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaytakersecond.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaytakersecond.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaytakersecond.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaytakersecond.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaytakersecond.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaytakersecond.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewaytakersecond_take = [&](std::string_view message) { gatewaytakersecond_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewaytakersecond.journal(cfg.restart_inputs + ".gatewaytakersecond", gatewaytakersecond_quiet, gatewaytakersecond_take);

        // FixMakerOrders's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewayfixmakerorders_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayfixmakerorders_emit = [&](const char* b, std::size_t n) {
            if (gatewayfixmakerorders_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewayfixmakerorders, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewayfixmakerorders_emit)> gatewayfixmakerorders(gatewayfixmakerorders_emit, 7, 8);
        const int gatewayfixmakerorders_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayfixmakerorders.backlog(static_cast<std::size_t>(gatewayfixmakerorders_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayfixmakerorders: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayfixmakerorders_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayfixmakerorders_backlog / 2);
        gatewayfixmakerorders.allow("TAKER1", "taker10000");
        gatewayfixmakerorders.allow("ASKER1", "asker10000");
        gatewayfixmakerorders.allow("FIXMKR", "fixmkr0000");
        gatewayfixmakerorders.allow("DEFLT1", "deflt10000");
        gatewayfixmakerorders.allow("DEFLT2", "deflt20000");
        gatewayfixmakerorders.allow("FIXETC", "fixetc0000");
        gatewayfixmakerorders.allow("FIXOPT", "fixopt0000");
        gatewayfixmakerorders.allow("FIXRSK", "fixrsk0000");
        gatewayfixmakerorders.routed();   // its clients' orders come over an order router

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayfixmakerorders_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayfixmakerorders.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayfixmakerorders.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayfixmakerorders.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayfixmakerorders.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayfixmakerorders.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayfixmakerorders.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayfixmakerorders.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayfixmakerorders.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayfixmakerorders.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayfixmakerorders.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayfixmakerorders.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayfixmakerorders.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayfixmakerorders.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayfixmakerorders_take = [&](std::string_view message) { gatewayfixmakerorders_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewayfixmakerorders.journal(cfg.restart_inputs + ".gatewayfixmakerorders", gatewayfixmakerorders_quiet, gatewayfixmakerorders_take);

        // FixTakerOrders's gateway: each client's session reaches the engine as framed Ipc messages.
        bool gatewayfixtakerorders_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayfixtakerorders_emit = [&](const char* b, std::size_t n) {
            if (gatewayfixtakerorders_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencer_gatewayfixtakerorders, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewayfixtakerorders_emit)> gatewayfixtakerorders(gatewayfixtakerorders_emit, 8, 8);
        const int gatewayfixtakerorders_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayfixtakerorders.backlog(static_cast<std::size_t>(gatewayfixtakerorders_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayfixtakerorders: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayfixtakerorders_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayfixtakerorders_backlog / 2);
        gatewayfixtakerorders.allow("FIXTKR", "fixtkr0000");
        gatewayfixtakerorders.routed();   // its clients' orders come over an order router

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayfixtakerorders_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayfixtakerorders.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayfixtakerorders.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayfixtakerorders.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayfixtakerorders.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayfixtakerorders.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayfixtakerorders.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayfixtakerorders.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayfixtakerorders.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayfixtakerorders.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayfixtakerorders.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayfixtakerorders.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayfixtakerorders.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayfixtakerorders.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayfixtakerorders_take = [&](std::string_view message) { gatewayfixtakerorders_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        if (serve) gatewayfixtakerorders.journal(cfg.restart_inputs + ".gatewayfixtakerorders", gatewayfixtakerorders_quiet, gatewayfixtakerorders_take);

        sim::Wire gatewayfixmaker_line("gatewayfixmaker", "gatewayfixmakerorders");
        // FixMaker's order router: each client's orders entered at gatewayfixmakerorders, as that gateway's own client.
        sim::orderentry::fix::Gateway<> gatewayfixmaker([&](std::size_t client) { return gatewayfixmaker_line.dial(client); }, [&](std::size_t client) { gatewayfixmaker_line.hang(client); }, 1, 2);
        gatewayfixmaker.allow("TAKER1", "taker10000");
        gatewayfixmaker.allow("ASKER1", "asker10000");
        gatewayfixmaker.allow("FIXMKR", "fixmkr0000");
        gatewayfixmaker.allow("DEFLT1", "deflt10000");
        gatewayfixmaker.allow("DEFLT2", "deflt20000");
        gatewayfixmaker.allow("FIXETC", "fixetc0000");
        gatewayfixmaker.allow("FIXOPT", "fixopt0000");
        gatewayfixmaker.allow("FIXRSK", "fixrsk0000");
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds: its
        // clients' orders and sessions are as they were, and it asks its target for what it was told since.
        if (serve) gatewayfixmaker.journal(cfg.restart_inputs + ".gatewayfixmaker");

        sim::Wire gatewayfixtaker_line("gatewayfixtaker", "gatewayfixtakerorders");
        // FixTaker's order router: each client's orders entered at gatewayfixtakerorders, as that gateway's own client.
        sim::orderentry::fix::Gateway<> gatewayfixtaker([&](std::size_t client) { return gatewayfixtaker_line.dial(client); }, [&](std::size_t client) { gatewayfixtaker_line.hang(client); }, 2, 2);
        gatewayfixtaker.allow("FIXTKR", "fixtkr0000");
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds: its
        // clients' orders and sessions are as they were, and it asks its target for what it was told since.
        if (serve) gatewayfixtaker.journal(cfg.restart_inputs + ".gatewayfixtaker");

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            if (sim::exchange_state::is_exchange_state(std::string_view(b, n))) {
                sim::write_blocking(to_exchangestate_engine, b, n);
                return;
            }
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewaymakerbasic, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewaytakerbasic, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewayreplay, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewayrequests, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewaymakersecond, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewaytakersecond, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewayfixmakerorders, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_ouch_gateway>(to_clients_gatewayfixtakerorders, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_total_view_feed>(to_totalview, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit), sim::instruments> engine_component(event_emit, trades);
        engine_component.rule(cfg);   // its trading rules, as the venue's settings give them
        engine_component.dump(cfg.book_dump);
        // The venue's market operations: what its supervisor asks - a match broken - put in order with the
        // orders bound for the engine, on a link of its own to its sequencer. A served venue listens for the
        // supervisor on the port its simulator.ini gives; the startup run has no supervisor.
        auto operations_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::complete_market_operations_inbound_sequencer>(from_operations, b, n); };
        sim::components::Operations<decltype(operations_emit)> operations_component(operations_emit);
        if (serve) operations_component.supervise(cfg.supervisor_port);   // the supervisor's requests, where the settings give a port
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::complete_inbound_sequencer_matching_engine>(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);
        // Served, it keeps everything it hands the engine, and carries on the day a journal already
        // there holds: the startup run keeps nothing, so it is the same every time.
        if (serve) sequencer_component.keep(cfg.restart_journal);
        // The trading day, as the venue's schedule states it: each engine's sequencer puts it in order
        // itself, among the orders it reads. A served venue makes each change on the clock, at the seconds
        // its simulator.ini [schedule] gives; the startup run asks the sequencer between its turns.
        sequencer_component.schedule().books(cfg.book_every == "phase");   // whether it asks for the engine's book after each change of phase
        { char* rest = nullptr; const long long each = std::strtoll(cfg.book_every.c_str(), &rest, 10); if (rest != cfg.book_every.c_str() && *rest == '\0') sequencer_component.schedule().books_each(each); }   // or every so many milliseconds
        sequencer_component.schedule().every(cfg.clock_tick_milliseconds);   // how often the venue's time is sent its engine
        sequencer_component.schedule().off(cfg.day_off);   // the changes the settings turn off for a served day
        // Served, from when its day started: kept the first time, so a venue started again carries
        // its day on rather than starting it over.
        if (serve) sequencer_component.serve(cfg.day_at, sim::restart::day_started(cfg.restart_day));
        // The instrument store: each instrument the settings select of the venue's instruments file, said once as
        // it starts, in the order selected, to the sequencer of the engine that trades it, which puts every one in its
        // engine's order before anything else. A file not there, or a symbol it does not list, stops the venue here.
        auto store_emit = [&](std::size_t, const char* b, std::size_t n) { sim::routes::carry<sim::routes::complete_instruments_store_inbound_sequencer>(from_store, b, n); };
        sim::components::Store<decltype(store_emit)> store_component(store_emit, sim::components::listed_or_stop(cfg.instruments_file, cfg.instruments_select));
        // The exchange state: as the day ends, what each engine carries and whose each order is, kept under the day's date in
        // the directory a served venue's settings give; as the day starts, the day before said back to each engine's
        // sequencer, which reads it after the instruments. The startup run keeps none, and is said an empty exchange state.
        auto exchange_state_emit = [&](std::size_t engine, const char* b, std::size_t n) { switch (engine) { case 0: sim::write_blocking(from_exchangestate, b, n); break; default: break; } };
        sim::components::ExchangeState<decltype(exchange_state_emit)> exchange_state_component(exchange_state_emit, serve ? cfg.exchange_state_directory : std::string(), serve ? cfg.exchange_state_from : std::string(), std::vector<std::string>{ "engine" }, std::vector<std::string>{  }, std::vector<sim::components::ExchangeStateTwin>{  });
        // Each engine's sequencer asks for the day before: the business date served, and the day before it. The startup
        // run asks for none, and is said an empty exchange state.
        struct ExchangeStateAsk { decltype(to_exchangestate_sequencer)* link; void operator()(const char* b, std::size_t n) const { sim::write_blocking(*link, b, n); } };
        if (serve) {
            const auto today = std::chrono::floor<std::chrono::days>(sim::restart::day_started(cfg.restart_day));
            ExchangeStateAsk to_exchangestate_sequencer_ask{ &to_exchangestate_sequencer };
            sim::exchange_state::emit_asked(to_exchangestate_sequencer_ask, sim::exchange_state::dated(today), 0);
        } else {
            ExchangeStateAsk to_exchangestate_sequencer_ask{ &to_exchangestate_sequencer };
            sim::exchange_state::emit_asked(to_exchangestate_sequencer_ask, 0, 0);
        }

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic("gatewaymakerbasic -> makerbasic");
        sim::MessageQueue from_makerbasic("makerbasic -> gatewaymakerbasic");
        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "MAKER1", "maker10000", makerbasic_send);
        makerbasic.orders().trade(sim::instruments[0]);
        auto makerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); };
        std::size_t makerbasic_client = gatewaymakerbasic.connect(makerbasic_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/10000, /*spread*/10, /*size*/100, /*levels*/3, /*tick*/1);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        sim::Turn makerbasic_turn;
        makerbasic.login();
        sim::MessageQueue to_takerbasic("gatewaytakerbasic -> takerbasic");
        sim::MessageQueue from_takerbasic("takerbasic -> gatewaytakerbasic");
        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "TAKER1", "taker10000", takerbasic_send);
        takerbasic.orders().trade(sim::instruments[0]);
        auto takerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); };
        std::size_t takerbasic_client = gatewaytakerbasic.connect(takerbasic_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/10000, /*cross*/20, /*size*/50, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        takerbasic.login();
        sim::MessageQueue to_replay("gatewayreplay -> replay");
        sim::MessageQueue from_replay("replay -> gatewayreplay");
        auto replay_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_replay, b, n); };
        sim::traders::Trader<decltype(replay_send)> replay("Replay", "REPLAY", "replay0000", replay_send);
        replay.orders().trade(sim::instruments[0]);
        auto replay_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_replay, b, n); };
        std::size_t replay_client = gatewayreplay.connect(replay_reply);
        // Replay takes its orders from a capture of Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026: what that market showed,
        // posted here as this trader's own orders. A capture it cannot read leaves it quiet.
        sim::traders::Capture replay_capture("captures/TotalView.pcap");
        if (!replay_capture.ok())
            std::printf("nasdaq-simulator: trader Replay has no orders — captures/TotalView.pcap %s\n", replay_capture.error().c_str());
        sim::traders::CaptureQuotes replay_read(replay_capture);
        sim::traders::CaptureMaker<std::remove_reference_t<decltype(replay.orders())>> replay_strategy(replay_read.quotes(), /*quotes*/4);
        int replay_ticks = 0;
        std::chrono::steady_clock::time_point replay_paced{};   // when a served trader next orders
        sim::Turn replay_turn;
        replay.login();
        sim::MessageQueue to_requests("gatewayrequests -> requests");
        sim::MessageQueue from_requests("requests -> gatewayrequests");
        auto requests_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_requests, b, n); };
        sim::traders::Trader<decltype(requests_send)> requests("Requests", "ASKER1", "asker10000", requests_send);
        requests.orders().trade(sim::instruments[0]);
        auto requests_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_requests, b, n); };
        std::size_t requests_client = gatewayrequests.connect(requests_reply);
        // Requests takes its orders from a capture of this venue's own order entry: the requests a
        // client sent, replayed here as this trader's own. A capture it cannot read leaves it quiet.
        sim::traders::Capture requests_capture("captures/Ouch.pcap", sim::traders::Capture::every_side{});
        if (!requests_capture.ok())
            std::printf("nasdaq-simulator: trader Requests has no orders — captures/Ouch.pcap %s\n", requests_capture.error().c_str());
        sim::traders::CaptureRequests requests_read(requests_capture);
        sim::traders::CaptureReplay<std::remove_reference_t<decltype(requests.orders())>> requests_strategy(requests_read.requests(), /*quotes*/3);
        int requests_ticks = 0;
        std::chrono::steady_clock::time_point requests_paced{};   // when a served trader next orders
        sim::Turn requests_turn;
        requests.login();
        sim::MessageQueue to_makersecond("gatewaymakersecond -> makersecond");
        sim::MessageQueue from_makersecond("makersecond -> gatewaymakersecond");
        auto makersecond_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makersecond, b, n); };
        sim::traders::Trader<decltype(makersecond_send)> makersecond("MakerSecond", "MAKER2", "maker20000", makersecond_send);
        makersecond.orders().trade(sim::instruments[1]);
        auto makersecond_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makersecond, b, n); };
        std::size_t makersecond_client = gatewaymakersecond.connect(makersecond_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makersecond.orders())>> makersecond_strategy(/*mid*/10000, /*spread*/10, /*size*/100, /*levels*/3, /*tick*/1);
        int makersecond_ticks = 0;
        std::chrono::steady_clock::time_point makersecond_paced{};   // when a served trader next orders
        sim::Turn makersecond_turn;
        makersecond.login();
        sim::MessageQueue to_takersecond("gatewaytakersecond -> takersecond");
        sim::MessageQueue from_takersecond("takersecond -> gatewaytakersecond");
        auto takersecond_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takersecond, b, n); };
        sim::traders::Trader<decltype(takersecond_send)> takersecond("TakerSecond", "TAKER2", "taker20000", takersecond_send);
        takersecond.orders().trade(sim::instruments[1]);
        auto takersecond_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takersecond, b, n); };
        std::size_t takersecond_client = gatewaytakersecond.connect(takersecond_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takersecond.orders())>> takersecond_strategy(/*mid*/10000, /*cross*/20, /*size*/50, /*period*/3);
        int takersecond_ticks = 0;
        std::chrono::steady_clock::time_point takersecond_paced{};   // when a served trader next orders
        sim::Turn takersecond_turn;
        takersecond.login();
        sim::MessageQueue to_fixmaker("gatewayfixmaker -> fixmaker");
        sim::MessageQueue from_fixmaker("fixmaker -> gatewayfixmaker");
        auto fixmaker_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_fixmaker, b, n); };
        sim::traders::fix::Trader<decltype(fixmaker_send)> fixmaker("FixMaker", "FIXMKR", "fixmkr0000", fixmaker_send);
        fixmaker.orders().trade(sim::instruments[1]);
        auto fixmaker_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_fixmaker, b, n); };
        std::size_t fixmaker_client = gatewayfixmaker.connect(fixmaker_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(fixmaker.orders())>> fixmaker_strategy(/*mid*/10000, /*spread*/40, /*size*/100, /*levels*/3, /*tick*/1);
        int fixmaker_ticks = 0;
        std::chrono::steady_clock::time_point fixmaker_paced{};   // when a served trader next orders
        sim::Turn fixmaker_turn;
        // Served, it keeps its session's numbers, and logs on where a trader started before it left off.
        if (serve) fixmaker.keep(cfg.restart_traders + ".fixmaker");
        fixmaker.login();
        sim::MessageQueue to_fixtaker("gatewayfixtaker -> fixtaker");
        sim::MessageQueue from_fixtaker("fixtaker -> gatewayfixtaker");
        auto fixtaker_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_fixtaker, b, n); };
        sim::traders::fix::Trader<decltype(fixtaker_send)> fixtaker("FixTaker", "FIXTKR", "fixtkr0000", fixtaker_send);
        fixtaker.orders().trade(sim::instruments[1]);
        auto fixtaker_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_fixtaker, b, n); };
        std::size_t fixtaker_client = gatewayfixtaker.connect(fixtaker_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(fixtaker.orders())>> fixtaker_strategy(/*mid*/10000, /*cross*/20, /*size*/50, /*period*/9);
        int fixtaker_ticks = 0;
        std::chrono::steady_clock::time_point fixtaker_paced{};   // when a served trader next orders
        sim::Turn fixtaker_turn;
        // Served, it keeps its session's numbers, and logs on where a trader started before it left off.
        if (serve) fixtaker.keep(cfg.restart_traders + ".fixtaker");
        fixtaker.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gatewaymakerbasic_order_entry;
        std::map<int, std::size_t> gatewaymakerbasic_sessions;
        std::unique_ptr<net::TcpServer> gatewaytakerbasic_order_entry;
        std::map<int, std::size_t> gatewaytakerbasic_sessions;
        std::unique_ptr<net::TcpServer> gatewayreplay_order_entry;
        std::map<int, std::size_t> gatewayreplay_sessions;
        std::unique_ptr<net::TcpServer> gatewayrequests_order_entry;
        std::map<int, std::size_t> gatewayrequests_sessions;
        std::unique_ptr<net::TcpServer> gatewaymakersecond_order_entry;
        std::map<int, std::size_t> gatewaymakersecond_sessions;
        std::unique_ptr<net::TcpServer> gatewaytakersecond_order_entry;
        std::map<int, std::size_t> gatewaytakersecond_sessions;
        std::unique_ptr<net::TcpServer> gatewayfixmakerorders_order_entry;
        std::map<int, std::size_t> gatewayfixmakerorders_sessions;
        std::unique_ptr<net::TcpServer> gatewayfixtakerorders_order_entry;
        std::map<int, std::size_t> gatewayfixtakerorders_sessions;
        std::unique_ptr<net::TcpServer> gatewayfixmaker_order_entry;
        std::map<int, std::size_t> gatewayfixmaker_sessions;
        std::unique_ptr<net::TcpServer> gatewayfixtaker_order_entry;
        std::map<int, std::size_t> gatewayfixtaker_sessions;
        std::unique_ptr<net::TcpServer> glimpse_server;
        std::map<int, std::size_t> glimpse_sessions;
        std::unique_ptr<net::TcpServer> totalviewtcp_server;
        std::map<int, std::size_t> totalviewtcp_sessions;
        std::unique_ptr<net::UdpServer> totalviewrerequest_server;
        std::map<int, std::size_t> totalviewrerequest_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gatewaymakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaymakerbasic_port);
            gatewaytakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaytakerbasic_port);
            gatewayreplay_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayreplay_port);
            gatewayrequests_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayrequests_port);
            gatewaymakersecond_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaymakersecond_port);
            gatewaytakersecond_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaytakersecond_port);
            gatewayfixmakerorders_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayfixmakerorders_port);
            gatewayfixtakerorders_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayfixtakerorders_port);
            gatewayfixmaker_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayfixmaker_port);
            gatewayfixtaker_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayfixtaker_port);
            glimpse_server = std::make_unique<net::TcpServer>(cfg.glimpse_replay_host, cfg.glimpse_replay_port);
            totalviewtcp_server = std::make_unique<net::TcpServer>(cfg.totalviewtcp_replay_host, cfg.totalviewtcp_replay_port);
            totalviewrerequest_server = std::make_unique<net::UdpServer>(cfg.totalviewrerequest_replay_host, cfg.totalviewrerequest_replay_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(from_store, from_exchangestate, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, to_sequencer_gatewayreplay, to_sequencer_gatewayrequests, to_sequencer_gatewaymakersecond, to_sequencer_gatewaytakersecond, to_sequencer_gatewayfixmakerorders, to_sequencer_gatewayfixtakerorders, from_operations); });
        sim::Component store_thread("store", [&] { return store_component.step(); });
        sim::Component exchangestate_thread("exchangestate", [&] {
            bool worked = false;
            worked = to_exchangestate_sequencer.read([&](std::string_view message) { exchange_state_component.heard(message); }) || worked;
            worked = to_exchangestate_engine.read([&](std::string_view message) { exchange_state_component.heard(message); }) || worked;
            return worked;
        });
        sim::Component operations_thread("operations", [&] { return operations_component.step(); });
        sim::Component totalview_thread("totalview", [&] {
            const bool worked = to_totalview.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) totalview_rec.mark(*asked); totalview_events.on_message(message); });
            // A feed that has published nothing for a second says its session is alive, or over.
            totalview.idle();
            return worked;
        });
        sim::Component glimpse_thread("glimpse", [&] {
            bool worked = to_glimpse.read([&](std::string_view message) { glimpse.on_message(message.data(), message.size()); });
            if (glimpse_server) worked = glimpse_server->poll([&](int fd, std::string_view bytes) {
                glimpse.on_bytes(glimpse_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = glimpse_sessions.find(fd); gone != glimpse_sessions.end()) {
                    glimpse.disconnect(gone->second);
                    glimpse_sessions.erase(gone);
                }
            }, [&](int fd) { glimpse_sessions.emplace(fd, glimpse.connect([server = glimpse_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            glimpse.tick();
            for (auto session = glimpse_sessions.begin(); session != glimpse_sessions.end(); ) {
                if (!glimpse.ended(session->second)) { ++session; continue; }
                if (glimpse_server) glimpse_server->close(session->first);
                glimpse.disconnect(session->second);
                session = glimpse_sessions.erase(session);
                worked = true;
            }
            return glimpse.pump() || worked;
        });
        sim::Component totalviewtcp_thread("totalviewtcp", [&] {
            bool worked = to_totalviewtcp.read([&](std::string_view message) { totalviewtcp.on_message(message.data(), message.size()); });
            if (totalviewtcp_server) worked = totalviewtcp_server->poll([&](int fd, std::string_view bytes) {
                totalviewtcp.on_bytes(totalviewtcp_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = totalviewtcp_sessions.find(fd); gone != totalviewtcp_sessions.end()) {
                    totalviewtcp.disconnect(gone->second);
                    totalviewtcp_sessions.erase(gone);
                }
            }, [&](int fd) { totalviewtcp_sessions.emplace(fd, totalviewtcp.connect([server = totalviewtcp_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            totalviewtcp.tick();
            for (auto session = totalviewtcp_sessions.begin(); session != totalviewtcp_sessions.end(); ) {
                if (!totalviewtcp.ended(session->second)) { ++session; continue; }
                if (totalviewtcp_server) totalviewtcp_server->close(session->first);
                totalviewtcp.disconnect(session->second);
                session = totalviewtcp_sessions.erase(session);
                worked = true;
            }
            return totalviewtcp.pump() || worked;
        });
        sim::Component totalviewrerequest_thread("totalviewrerequest", [&] {
            bool worked = to_totalviewrerequest.read([&](std::string_view message) { totalviewrerequest.on_message(message.data(), message.size()); });
            if (totalviewrerequest_server) worked = totalviewrerequest_server->poll([&](int fd, std::string_view bytes) {
                totalviewrerequest.on_bytes(totalviewrerequest_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = totalviewrerequest_sessions.find(fd); gone != totalviewrerequest_sessions.end()) {
                    totalviewrerequest.disconnect(gone->second);
                    totalviewrerequest_sessions.erase(gone);
                }
            }, [&](int fd) { totalviewrerequest_sessions.emplace(fd, totalviewrerequest.connect([server = totalviewrerequest_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            totalviewrerequest.tick();
            for (auto session = totalviewrerequest_sessions.begin(); session != totalviewrerequest_sessions.end(); ) {
                if (!totalviewrerequest.ended(session->second)) { ++session; continue; }
                if (totalviewrerequest_server && !totalviewrerequest_server->drained(session->first)) { ++session; continue; }
                if (totalviewrerequest_server) totalviewrerequest_server->close(session->first);
                totalviewrerequest.disconnect(session->second);
                session = totalviewrerequest_sessions.erase(session);
                worked = true;
            }
            return totalviewrerequest.pump() || worked;
        });
        sim::Component gatewaymakerbasic_thread("gatewaymakerbasic", [&] {
            bool worked = to_clients_gatewaymakerbasic.read([&](std::string_view message) { gatewaymakerbasic.take_event(message, gatewaymakerbasic_take); });
            worked = from_makerbasic.read([&](std::string_view bytes) { gatewaymakerbasic.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaymakerbasic_order_entry) worked = gatewaymakerbasic_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaymakerbasic.on_bytes(gatewaymakerbasic_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaymakerbasic_sessions.find(fd); gone != gatewaymakerbasic_sessions.end()) {
                    gatewaymakerbasic.disconnect(gone->second);
                    gatewaymakerbasic_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaymakerbasic_sessions.emplace(fd, gatewaymakerbasic.connect([server = gatewaymakerbasic_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaymakerbasic.tick();
            if (gatewaymakerbasic.ended(makerbasic_client)) {
                gatewaymakerbasic.disconnect(makerbasic_client);
                makerbasic_client = gatewaymakerbasic.connect(makerbasic_reply);
                worked = true;
            }
            for (auto session = gatewaymakerbasic_sessions.begin(); session != gatewaymakerbasic_sessions.end(); ) {
                if (!gatewaymakerbasic.ended(session->second)) { ++session; continue; }
                if (gatewaymakerbasic_order_entry) gatewaymakerbasic_order_entry->close(session->first);
                gatewaymakerbasic.disconnect(session->second);
                session = gatewaymakerbasic_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewaytakerbasic_thread("gatewaytakerbasic", [&] {
            bool worked = to_clients_gatewaytakerbasic.read([&](std::string_view message) { gatewaytakerbasic.take_event(message, gatewaytakerbasic_take); });
            worked = from_takerbasic.read([&](std::string_view bytes) { gatewaytakerbasic.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaytakerbasic_order_entry) worked = gatewaytakerbasic_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaytakerbasic.on_bytes(gatewaytakerbasic_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaytakerbasic_sessions.find(fd); gone != gatewaytakerbasic_sessions.end()) {
                    gatewaytakerbasic.disconnect(gone->second);
                    gatewaytakerbasic_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaytakerbasic_sessions.emplace(fd, gatewaytakerbasic.connect([server = gatewaytakerbasic_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaytakerbasic.tick();
            if (gatewaytakerbasic.ended(takerbasic_client)) {
                gatewaytakerbasic.disconnect(takerbasic_client);
                takerbasic_client = gatewaytakerbasic.connect(takerbasic_reply);
                worked = true;
            }
            for (auto session = gatewaytakerbasic_sessions.begin(); session != gatewaytakerbasic_sessions.end(); ) {
                if (!gatewaytakerbasic.ended(session->second)) { ++session; continue; }
                if (gatewaytakerbasic_order_entry) gatewaytakerbasic_order_entry->close(session->first);
                gatewaytakerbasic.disconnect(session->second);
                session = gatewaytakerbasic_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayreplay_thread("gatewayreplay", [&] {
            bool worked = to_clients_gatewayreplay.read([&](std::string_view message) { gatewayreplay.take_event(message, gatewayreplay_take); });
            worked = from_replay.read([&](std::string_view bytes) { gatewayreplay.on_bytes(replay_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewayreplay_order_entry) worked = gatewayreplay_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayreplay.on_bytes(gatewayreplay_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayreplay_sessions.find(fd); gone != gatewayreplay_sessions.end()) {
                    gatewayreplay.disconnect(gone->second);
                    gatewayreplay_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayreplay_sessions.emplace(fd, gatewayreplay.connect([server = gatewayreplay_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayreplay.tick();
            if (gatewayreplay.ended(replay_client)) {
                gatewayreplay.disconnect(replay_client);
                replay_client = gatewayreplay.connect(replay_reply);
                worked = true;
            }
            for (auto session = gatewayreplay_sessions.begin(); session != gatewayreplay_sessions.end(); ) {
                if (!gatewayreplay.ended(session->second)) { ++session; continue; }
                if (gatewayreplay_order_entry) gatewayreplay_order_entry->close(session->first);
                gatewayreplay.disconnect(session->second);
                session = gatewayreplay_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayrequests_thread("gatewayrequests", [&] {
            bool worked = to_clients_gatewayrequests.read([&](std::string_view message) { gatewayrequests.take_event(message, gatewayrequests_take); });
            worked = from_requests.read([&](std::string_view bytes) { gatewayrequests.on_bytes(requests_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewayrequests_order_entry) worked = gatewayrequests_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayrequests.on_bytes(gatewayrequests_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayrequests_sessions.find(fd); gone != gatewayrequests_sessions.end()) {
                    gatewayrequests.disconnect(gone->second);
                    gatewayrequests_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayrequests_sessions.emplace(fd, gatewayrequests.connect([server = gatewayrequests_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayrequests.tick();
            if (gatewayrequests.ended(requests_client)) {
                gatewayrequests.disconnect(requests_client);
                requests_client = gatewayrequests.connect(requests_reply);
                worked = true;
            }
            for (auto session = gatewayrequests_sessions.begin(); session != gatewayrequests_sessions.end(); ) {
                if (!gatewayrequests.ended(session->second)) { ++session; continue; }
                if (gatewayrequests_order_entry) gatewayrequests_order_entry->close(session->first);
                gatewayrequests.disconnect(session->second);
                session = gatewayrequests_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewaymakersecond_thread("gatewaymakersecond", [&] {
            bool worked = to_clients_gatewaymakersecond.read([&](std::string_view message) { gatewaymakersecond.take_event(message, gatewaymakersecond_take); });
            worked = from_makersecond.read([&](std::string_view bytes) { gatewaymakersecond.on_bytes(makersecond_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaymakersecond_order_entry) worked = gatewaymakersecond_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaymakersecond.on_bytes(gatewaymakersecond_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaymakersecond_sessions.find(fd); gone != gatewaymakersecond_sessions.end()) {
                    gatewaymakersecond.disconnect(gone->second);
                    gatewaymakersecond_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaymakersecond_sessions.emplace(fd, gatewaymakersecond.connect([server = gatewaymakersecond_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaymakersecond.tick();
            if (gatewaymakersecond.ended(makersecond_client)) {
                gatewaymakersecond.disconnect(makersecond_client);
                makersecond_client = gatewaymakersecond.connect(makersecond_reply);
                worked = true;
            }
            for (auto session = gatewaymakersecond_sessions.begin(); session != gatewaymakersecond_sessions.end(); ) {
                if (!gatewaymakersecond.ended(session->second)) { ++session; continue; }
                if (gatewaymakersecond_order_entry) gatewaymakersecond_order_entry->close(session->first);
                gatewaymakersecond.disconnect(session->second);
                session = gatewaymakersecond_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewaytakersecond_thread("gatewaytakersecond", [&] {
            bool worked = to_clients_gatewaytakersecond.read([&](std::string_view message) { gatewaytakersecond.take_event(message, gatewaytakersecond_take); });
            worked = from_takersecond.read([&](std::string_view bytes) { gatewaytakersecond.on_bytes(takersecond_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaytakersecond_order_entry) worked = gatewaytakersecond_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaytakersecond.on_bytes(gatewaytakersecond_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaytakersecond_sessions.find(fd); gone != gatewaytakersecond_sessions.end()) {
                    gatewaytakersecond.disconnect(gone->second);
                    gatewaytakersecond_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaytakersecond_sessions.emplace(fd, gatewaytakersecond.connect([server = gatewaytakersecond_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaytakersecond.tick();
            if (gatewaytakersecond.ended(takersecond_client)) {
                gatewaytakersecond.disconnect(takersecond_client);
                takersecond_client = gatewaytakersecond.connect(takersecond_reply);
                worked = true;
            }
            for (auto session = gatewaytakersecond_sessions.begin(); session != gatewaytakersecond_sessions.end(); ) {
                if (!gatewaytakersecond.ended(session->second)) { ++session; continue; }
                if (gatewaytakersecond_order_entry) gatewaytakersecond_order_entry->close(session->first);
                gatewaytakersecond.disconnect(session->second);
                session = gatewaytakersecond_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayfixmakerorders_thread("gatewayfixmakerorders", [&] {
            bool worked = to_clients_gatewayfixmakerorders.read([&](std::string_view message) { gatewayfixmakerorders.take_event(message, gatewayfixmakerorders_take); });
            worked = gatewayfixmaker_line.serve(gatewayfixmakerorders) || worked;
            if (gatewayfixmakerorders_order_entry) worked = gatewayfixmakerorders_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayfixmakerorders.on_bytes(gatewayfixmakerorders_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayfixmakerorders_sessions.find(fd); gone != gatewayfixmakerorders_sessions.end()) {
                    gatewayfixmakerorders.disconnect(gone->second);
                    gatewayfixmakerorders_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayfixmakerorders_sessions.emplace(fd, gatewayfixmakerorders.connect([server = gatewayfixmakerorders_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayfixmakerorders.tick();
            for (auto session = gatewayfixmakerorders_sessions.begin(); session != gatewayfixmakerorders_sessions.end(); ) {
                if (!gatewayfixmakerorders.ended(session->second)) { ++session; continue; }
                if (gatewayfixmakerorders_order_entry) gatewayfixmakerorders_order_entry->close(session->first);
                gatewayfixmakerorders.disconnect(session->second);
                session = gatewayfixmakerorders_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayfixtakerorders_thread("gatewayfixtakerorders", [&] {
            bool worked = to_clients_gatewayfixtakerorders.read([&](std::string_view message) { gatewayfixtakerorders.take_event(message, gatewayfixtakerorders_take); });
            worked = gatewayfixtaker_line.serve(gatewayfixtakerorders) || worked;
            if (gatewayfixtakerorders_order_entry) worked = gatewayfixtakerorders_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayfixtakerorders.on_bytes(gatewayfixtakerorders_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayfixtakerorders_sessions.find(fd); gone != gatewayfixtakerorders_sessions.end()) {
                    gatewayfixtakerorders.disconnect(gone->second);
                    gatewayfixtakerorders_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayfixtakerorders_sessions.emplace(fd, gatewayfixtakerorders.connect([server = gatewayfixtakerorders_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayfixtakerorders.tick();
            for (auto session = gatewayfixtakerorders_sessions.begin(); session != gatewayfixtakerorders_sessions.end(); ) {
                if (!gatewayfixtakerorders.ended(session->second)) { ++session; continue; }
                if (gatewayfixtakerorders_order_entry) gatewayfixtakerorders_order_entry->close(session->first);
                gatewayfixtakerorders.disconnect(session->second);
                session = gatewayfixtakerorders_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayfixmaker_thread("gatewayfixmaker", [&] {
            bool worked = gatewayfixmaker_line.poll(gatewayfixmaker);
            worked = from_fixmaker.read([&](std::string_view bytes) { gatewayfixmaker.on_bytes(fixmaker_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewayfixmaker_order_entry) worked = gatewayfixmaker_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayfixmaker.on_bytes(gatewayfixmaker_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayfixmaker_sessions.find(fd); gone != gatewayfixmaker_sessions.end()) {
                    gatewayfixmaker.disconnect(gone->second);
                    gatewayfixmaker_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayfixmaker_sessions.emplace(fd, gatewayfixmaker.connect([server = gatewayfixmaker_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayfixmaker.tick();
            if (gatewayfixmaker.ended(fixmaker_client)) {
                gatewayfixmaker.disconnect(fixmaker_client);
                fixmaker_client = gatewayfixmaker.connect(fixmaker_reply);
                worked = true;
            }
            for (auto session = gatewayfixmaker_sessions.begin(); session != gatewayfixmaker_sessions.end(); ) {
                if (!gatewayfixmaker.ended(session->second)) { ++session; continue; }
                if (gatewayfixmaker_order_entry) gatewayfixmaker_order_entry->close(session->first);
                gatewayfixmaker.disconnect(session->second);
                session = gatewayfixmaker_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayfixtaker_thread("gatewayfixtaker", [&] {
            bool worked = gatewayfixtaker_line.poll(gatewayfixtaker);
            worked = from_fixtaker.read([&](std::string_view bytes) { gatewayfixtaker.on_bytes(fixtaker_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewayfixtaker_order_entry) worked = gatewayfixtaker_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayfixtaker.on_bytes(gatewayfixtaker_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayfixtaker_sessions.find(fd); gone != gatewayfixtaker_sessions.end()) {
                    gatewayfixtaker.disconnect(gone->second);
                    gatewayfixtaker_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayfixtaker_sessions.emplace(fd, gatewayfixtaker.connect([server = gatewayfixtaker_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayfixtaker.tick();
            if (gatewayfixtaker.ended(fixtaker_client)) {
                gatewayfixtaker.disconnect(fixtaker_client);
                fixtaker_client = gatewayfixtaker.connect(fixtaker_reply);
                worked = true;
            }
            for (auto session = gatewayfixtaker_sessions.begin(); session != gatewayfixtaker_sessions.end(); ) {
                if (!gatewayfixtaker.ended(session->second)) { ++session; continue; }
                if (gatewayfixtaker_order_entry) gatewayfixtaker_order_entry->close(session->first);
                gatewayfixtaker.disconnect(session->second);
                session = gatewayfixtaker_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component makerbasic_thread("makerbasic", [&] {
            bool worked = to_makerbasic.read([&](std::string_view bytes) { makerbasic.on_bytes(bytes.data(), bytes.size()); });
            makerbasic.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic.logged_in() && sim::clock::paced() >= makerbasic_paced) {
                    makerbasic_strategy.step(makerbasic.orders());
                    ++makerbasic_ticks;
                    makerbasic_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic_turn.asked()) return worked;
            if (makerbasic.logged_in()) { makerbasic_strategy.step(makerbasic.orders()); ++makerbasic_ticks; }
            makerbasic_turn.taken();
            return true;
        });
        sim::Component takerbasic_thread("takerbasic", [&] {
            bool worked = to_takerbasic.read([&](std::string_view bytes) { takerbasic.on_bytes(bytes.data(), bytes.size()); });
            takerbasic.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic.logged_in() && sim::clock::paced() >= takerbasic_paced) {
                    takerbasic_strategy.step(takerbasic.orders());
                    ++takerbasic_ticks;
                    takerbasic_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic_turn.asked()) return worked;
            if (takerbasic.logged_in()) { takerbasic_strategy.step(takerbasic.orders()); ++takerbasic_ticks; }
            takerbasic_turn.taken();
            return true;
        });
        sim::Component replay_thread("replay", [&] {
            bool worked = to_replay.read([&](std::string_view bytes) { replay.on_bytes(bytes.data(), bytes.size()); });
            replay.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (replay.logged_in() && sim::clock::paced() >= replay_paced) {
                    replay_strategy.step(replay.orders());
                    ++replay_ticks;
                    replay_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!replay_turn.asked()) return worked;
            if (replay.logged_in()) { replay_strategy.step(replay.orders()); ++replay_ticks; }
            replay_turn.taken();
            return true;
        });
        sim::Component requests_thread("requests", [&] {
            bool worked = to_requests.read([&](std::string_view bytes) { requests.on_bytes(bytes.data(), bytes.size()); });
            requests.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (requests.logged_in() && sim::clock::paced() >= requests_paced) {
                    requests_strategy.step(requests.orders());
                    ++requests_ticks;
                    requests_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!requests_turn.asked()) return worked;
            if (requests.logged_in()) { requests_strategy.step(requests.orders()); ++requests_ticks; }
            requests_turn.taken();
            return true;
        });
        sim::Component makersecond_thread("makersecond", [&] {
            bool worked = to_makersecond.read([&](std::string_view bytes) { makersecond.on_bytes(bytes.data(), bytes.size()); });
            makersecond.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makersecond.logged_in() && sim::clock::paced() >= makersecond_paced) {
                    makersecond_strategy.step(makersecond.orders());
                    ++makersecond_ticks;
                    makersecond_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makersecond_turn.asked()) return worked;
            if (makersecond.logged_in()) { makersecond_strategy.step(makersecond.orders()); ++makersecond_ticks; }
            makersecond_turn.taken();
            return true;
        });
        sim::Component takersecond_thread("takersecond", [&] {
            bool worked = to_takersecond.read([&](std::string_view bytes) { takersecond.on_bytes(bytes.data(), bytes.size()); });
            takersecond.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takersecond.logged_in() && sim::clock::paced() >= takersecond_paced) {
                    takersecond_strategy.step(takersecond.orders());
                    ++takersecond_ticks;
                    takersecond_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takersecond_turn.asked()) return worked;
            if (takersecond.logged_in()) { takersecond_strategy.step(takersecond.orders()); ++takersecond_ticks; }
            takersecond_turn.taken();
            return true;
        });
        sim::Component fixmaker_thread("fixmaker", [&] {
            bool worked = to_fixmaker.read([&](std::string_view bytes) { fixmaker.on_bytes(bytes.data(), bytes.size()); });
            fixmaker.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (fixmaker.logged_in() && sim::clock::paced() >= fixmaker_paced) {
                    fixmaker_strategy.step(fixmaker.orders());
                    ++fixmaker_ticks;
                    fixmaker_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!fixmaker_turn.asked()) return worked;
            if (fixmaker.logged_in()) { fixmaker_strategy.step(fixmaker.orders()); ++fixmaker_ticks; }
            fixmaker_turn.taken();
            return true;
        });
        sim::Component fixtaker_thread("fixtaker", [&] {
            bool worked = to_fixtaker.read([&](std::string_view bytes) { fixtaker.on_bytes(bytes.data(), bytes.size()); });
            fixtaker.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (fixtaker.logged_in() && sim::clock::paced() >= fixtaker_paced) {
                    fixtaker_strategy.step(fixtaker.orders());
                    ++fixtaker_ticks;
                    fixtaker_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!fixtaker_turn.asked()) return worked;
            if (fixtaker.logged_in()) { fixtaker_strategy.step(fixtaker.orders()); ++fixtaker_ticks; }
            fixtaker_turn.taken();
            return true;
        });

        engine_thread.start();
        sequencer_thread.start();
        store_thread.start();   // before the day and the gateways, though its sequencer puts every instrument first whatever starts first
        exchangestate_thread.start();   // its sequencers step nothing on until it says the day before back
        operations_thread.start();
        totalview_thread.start();
        gatewaymakerbasic_thread.start();
        gatewaytakerbasic_thread.start();
        gatewayreplay_thread.start();
        gatewayrequests_thread.start();
        gatewaymakersecond_thread.start();
        gatewaytakersecond_thread.start();
        gatewayfixmakerorders_thread.start();
        gatewayfixtakerorders_thread.start();
        gatewayfixmaker_thread.start();
        gatewayfixtaker_thread.start();
        glimpse_thread.start();
        totalviewtcp_thread.start();
        totalviewrerequest_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();
        replay_thread.start();
        requests_thread.start();
        makersecond_thread.start();
        takersecond_thread.start();
        fixmaker_thread.start();
        fixtaker_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                for (const auto& scheduled : decltype(sequencer_component)::Scheduling::schedule) {
                    if (!(tick == scheduled.tick)) continue;
                    sequencer_component.ask(scheduled);   // put in order on its next pass
                    settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                }
                sequencer_component.indicate();
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                replay_turn.ask();
                settled = replay_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                requests_turn.ask();
                settled = requests_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                makersecond_turn.ask();
                settled = makersecond_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                takersecond_turn.ask();
                settled = takersecond_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                fixmaker_turn.ask();
                settled = fixmaker_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
                fixtaker_turn.ask();
                settled = fixtaker_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            for (const auto& scheduled : decltype(sequencer_component)::Scheduling::schedule) {
                if (!(scheduled.tick >= 20)) continue;
                sequencer_component.ask(scheduled);   // put in order on its next pass
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &to_sequencer_gatewaymakersecond, &to_sequencer_gatewaytakersecond, &to_sequencer_gatewayfixmakerorders, &to_sequencer_gatewayfixtakerorders, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &to_clients_gatewaymakersecond, &to_clients_gatewaytakersecond, &to_clients_gatewayfixmakerorders, &to_clients_gatewayfixtakerorders, &from_operations, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_makersecond, &from_makersecond, &to_takersecond, &from_takersecond, &to_fixmaker, &from_fixmaker, &to_fixtaker, &from_fixtaker, &gatewayfixmaker_line.asked, &gatewayfixmaker_line.answered, &gatewayfixtaker_line.asked, &gatewayfixtaker_line.answered, &to_glimpse, &to_totalviewtcp, &to_totalviewrerequest }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &gatewaymakersecond_thread, &gatewaytakersecond_thread, &gatewayfixmakerorders_thread, &gatewayfixtakerorders_thread, &gatewayfixmaker_thread, &gatewayfixtaker_thread, &operations_thread, &store_thread, &exchangestate_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &makersecond_thread, &takersecond_thread, &fixmaker_thread, &fixtaker_thread, &glimpse_thread, &totalviewtcp_thread, &totalviewrerequest_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("nasdaq-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("nasdaq-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            while (serving.load(std::memory_order_acquire))
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::puts("nasdaq-simulator: stopping");
        }

        // Stop in producer order. Each link a component reads is closed once it has stopped: nothing
        // reads it again, so a component still writing to it - the gateway answering a trader that
        // has gone - stops waiting for room, and is free to stop in its turn.
        makerbasic_thread.stop();
        to_makerbasic.close();
        takerbasic_thread.stop();
        to_takerbasic.close();
        replay_thread.stop();
        to_replay.close();
        requests_thread.stop();
        to_requests.close();
        makersecond_thread.stop();
        to_makersecond.close();
        takersecond_thread.stop();
        to_takersecond.close();
        fixmaker_thread.stop();
        to_fixmaker.close();
        fixtaker_thread.stop();
        to_fixtaker.close();
        gatewayfixmaker_thread.stop();
        gatewayfixmaker_line.answered.close();
        from_fixmaker.close();
        gatewayfixtaker_thread.stop();
        gatewayfixtaker_line.answered.close();
        from_fixtaker.close();
        gatewaymakerbasic_thread.stop();
        to_clients_gatewaymakerbasic.close();
        from_makerbasic.close();
        gatewaytakerbasic_thread.stop();
        to_clients_gatewaytakerbasic.close();
        from_takerbasic.close();
        gatewayreplay_thread.stop();
        to_clients_gatewayreplay.close();
        from_replay.close();
        gatewayrequests_thread.stop();
        to_clients_gatewayrequests.close();
        from_requests.close();
        gatewaymakersecond_thread.stop();
        to_clients_gatewaymakersecond.close();
        from_makersecond.close();
        gatewaytakersecond_thread.stop();
        to_clients_gatewaytakersecond.close();
        from_takersecond.close();
        gatewayfixmakerorders_thread.stop();
        to_clients_gatewayfixmakerorders.close();
        gatewayfixmaker_line.asked.close();
        gatewayfixtakerorders_thread.stop();
        to_clients_gatewayfixtakerorders.close();
        gatewayfixtaker_line.asked.close();
        operations_thread.stop();
        store_thread.stop();
        exchangestate_thread.stop();
        to_exchangestate_sequencer.close();
        to_exchangestate_engine.close();
        sequencer_thread.stop();
        from_store.close();
        from_exchangestate.close();
        to_sequencer_gatewaymakerbasic.close();
        to_sequencer_gatewaytakerbasic.close();
        to_sequencer_gatewayreplay.close();
        to_sequencer_gatewayrequests.close();
        to_sequencer_gatewaymakersecond.close();
        to_sequencer_gatewaytakersecond.close();
        to_sequencer_gatewayfixmakerorders.close();
        to_sequencer_gatewayfixtakerorders.close();
        from_operations.close();
        engine_thread.stop();
        sequenced.close();
        totalview_thread.stop();
        to_totalview.close();
        glimpse_thread.stop();
        to_glimpse.close();
        totalviewtcp_thread.stop();
        to_totalviewtcp.close();
        totalviewrerequest_thread.stop();
        to_totalviewrerequest.close();

        // Glimpse self-check: a client logs in and is served the book as it stands.
        {
            struct watcher {
                std::uint64_t messages = 0;
                std::uint64_t resume = 0;
                bool over = false;
                char refused = 0;
                void accepted(std::string_view, std::uint64_t sequence) { resume = sequence; }
                void rejected(sim::replay::glimpse::soupbin::status reason) { refused = static_cast<char>(reason); }
                void message(std::string_view) { ++messages; }
                void ended() { over = true; }
                void silent() { over = true; }
            } watched;
            std::size_t session = 0;
            auto to_service = [&](const char* b, std::size_t n) { glimpse.on_bytes(session, b, n); };
            sim::replay::glimpse::soupbin::Client<decltype(to_service), watcher> reader(to_service, watched);
            session = glimpse.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
            reader.login("MAKER1", "maker10000");
            glimpse.pump();
            std::printf("nasdaq-simulator: Glimpse served %llu messages%s, resume from %llu\n",
                        (unsigned long long)watched.messages, watched.over ? " then ended the session" : "", (unsigned long long)watched.resume);
        }
        // TotalViewTcp self-check: a client logs in and is served the stream.
        {
            struct watcher {
                std::uint64_t messages = 0;
                std::uint64_t resume = 0;
                bool over = false;
                char refused = 0;
                void accepted(std::string_view, std::uint64_t sequence) { resume = sequence; }
                void rejected(sim::replay::totalviewtcp::soupbin::status reason) { refused = static_cast<char>(reason); }
                void message(std::string_view) { ++messages; }
                void ended() { over = true; }
                void silent() { over = true; }
            } watched;
            std::size_t session = 0;
            auto to_service = [&](const char* b, std::size_t n) { totalviewtcp.on_bytes(session, b, n); };
            sim::replay::totalviewtcp::soupbin::Client<decltype(to_service), watcher> reader(to_service, watched);
            session = totalviewtcp.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
            reader.login("MAKER1", "maker10000", {}, 1);   // from the first message of the session
            totalviewtcp.pump();
            std::printf("nasdaq-simulator: TotalViewTcp served %llu messages%s, resume from %llu\n",
                        (unsigned long long)watched.messages, watched.over ? " then ended the session" : "", (unsigned long long)watched.resume);
        }
        // TotalViewRerequest self-check: a client asks for every message published, asking again from the first it was not sent, and is sent them in order; one asking from 0 is sent nothing.
        {
            struct watcher {
                std::uint64_t packets = 0, messages = 0, next = 1;
                bool ordered = true;
                void packet(std::uint64_t first, std::uint64_t count, std::uint64_t, std::string_view) {
                    if (first != next) ordered = false;
                    next = first + count;
                    ++packets;
                    messages += count;
                }
            };
            auto ask = [&](watcher& watched, std::uint64_t from, std::uint64_t many) {
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { totalviewrerequest.on_bytes(session, b, n); };
                sim::replay::totalviewrerequest::rerequest::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = totalviewrerequest.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(totalviewrerequest.session(), from, many);
                while (totalviewrerequest.pump()) {}
                totalviewrerequest.disconnect(session);
            };
            watcher all;
            while (all.next <= totalviewrerequest.seen()) {
                const std::uint64_t before = all.messages;
                ask(all, all.next, totalviewrerequest.seen() - all.next + 1);
                if (all.messages == before) break;   // sent nothing: asking again would be sent nothing again
            }
            watcher refused;
            ask(refused, 0, 1);
            std::printf("nasdaq-simulator: TotalViewRerequest sent %llu messages in %llu packets%s of the %llu published; asked from 0, %s\n",
                        (unsigned long long)all.messages, (unsigned long long)all.packets, all.ordered ? " in order" : " out of order", (unsigned long long)totalviewrerequest.seen(),
                        refused.packets == 0 ? "sent nothing" : "sent something");
        }

        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, system_event=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? makerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().mass_cancel_response_message,
            (unsigned long long)makerbasic.answers().disable_order_entry_response_message,
            (unsigned long long)makerbasic.answers().enable_order_entry_response_message,
            (unsigned long long)makerbasic.answers().rejected_order_message,
            (unsigned long long)makerbasic.answers().account_query_response_message,
            (unsigned long long)makerbasic.answers().system_event_message,
            (unsigned long long)makerbasic.answers().order_accepted_message,
            (unsigned long long)makerbasic.answers().replaced_message,
            (unsigned long long)makerbasic.answers().order_modified_message,
            (unsigned long long)makerbasic.answers().order_executed_message,
            (unsigned long long)makerbasic.answers().broken_trade_message,
            (unsigned long long)makerbasic.answers().order_restated_message,
            (unsigned long long)makerbasic.answers().order_priority_update_message,
            (unsigned long long)makerbasic.answers().cancel_pending_message,
            (unsigned long long)makerbasic.answers().cancel_reject_message,
            (unsigned long long)makerbasic.answers().aiq_canceled_message,
            (unsigned long long)makerbasic.answers().canceled_message);
        if (makerbasic.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", makerbasic.name().c_str(),
                        (unsigned long long)makerbasic.silences(), makerbasic.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, system_event=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? takerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().mass_cancel_response_message,
            (unsigned long long)takerbasic.answers().disable_order_entry_response_message,
            (unsigned long long)takerbasic.answers().enable_order_entry_response_message,
            (unsigned long long)takerbasic.answers().rejected_order_message,
            (unsigned long long)takerbasic.answers().account_query_response_message,
            (unsigned long long)takerbasic.answers().system_event_message,
            (unsigned long long)takerbasic.answers().order_accepted_message,
            (unsigned long long)takerbasic.answers().replaced_message,
            (unsigned long long)takerbasic.answers().order_modified_message,
            (unsigned long long)takerbasic.answers().order_executed_message,
            (unsigned long long)takerbasic.answers().broken_trade_message,
            (unsigned long long)takerbasic.answers().order_restated_message,
            (unsigned long long)takerbasic.answers().order_priority_update_message,
            (unsigned long long)takerbasic.answers().cancel_pending_message,
            (unsigned long long)takerbasic.answers().cancel_reject_message,
            (unsigned long long)takerbasic.answers().aiq_canceled_message,
            (unsigned long long)takerbasic.answers().canceled_message);
        if (takerbasic.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", takerbasic.name().c_str(),
                        (unsigned long long)takerbasic.silences(), takerbasic.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s replayed %zu quotes from captures/TotalView.pcap\n", replay.name().c_str(), replay_strategy.available());
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, system_event=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    replay.name().c_str(), replay.logged_in() ? replay.session_name().c_str() : "not logged in",
                    (unsigned long long)replay.entered(), (unsigned long long)replay.canceled(),
            (unsigned long long)replay.answers().mass_cancel_response_message,
            (unsigned long long)replay.answers().disable_order_entry_response_message,
            (unsigned long long)replay.answers().enable_order_entry_response_message,
            (unsigned long long)replay.answers().rejected_order_message,
            (unsigned long long)replay.answers().account_query_response_message,
            (unsigned long long)replay.answers().system_event_message,
            (unsigned long long)replay.answers().order_accepted_message,
            (unsigned long long)replay.answers().replaced_message,
            (unsigned long long)replay.answers().order_modified_message,
            (unsigned long long)replay.answers().order_executed_message,
            (unsigned long long)replay.answers().broken_trade_message,
            (unsigned long long)replay.answers().order_restated_message,
            (unsigned long long)replay.answers().order_priority_update_message,
            (unsigned long long)replay.answers().cancel_pending_message,
            (unsigned long long)replay.answers().cancel_reject_message,
            (unsigned long long)replay.answers().aiq_canceled_message,
            (unsigned long long)replay.answers().canceled_message);
        if (replay.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", replay.name().c_str(),
                        (unsigned long long)replay.silences(), replay.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s replayed %zu quotes from captures/Ouch.pcap\n", requests.name().c_str(), requests_strategy.available());
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, system_event=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    requests.name().c_str(), requests.logged_in() ? requests.session_name().c_str() : "not logged in",
                    (unsigned long long)requests.entered(), (unsigned long long)requests.canceled(),
            (unsigned long long)requests.answers().mass_cancel_response_message,
            (unsigned long long)requests.answers().disable_order_entry_response_message,
            (unsigned long long)requests.answers().enable_order_entry_response_message,
            (unsigned long long)requests.answers().rejected_order_message,
            (unsigned long long)requests.answers().account_query_response_message,
            (unsigned long long)requests.answers().system_event_message,
            (unsigned long long)requests.answers().order_accepted_message,
            (unsigned long long)requests.answers().replaced_message,
            (unsigned long long)requests.answers().order_modified_message,
            (unsigned long long)requests.answers().order_executed_message,
            (unsigned long long)requests.answers().broken_trade_message,
            (unsigned long long)requests.answers().order_restated_message,
            (unsigned long long)requests.answers().order_priority_update_message,
            (unsigned long long)requests.answers().cancel_pending_message,
            (unsigned long long)requests.answers().cancel_reject_message,
            (unsigned long long)requests.answers().aiq_canceled_message,
            (unsigned long long)requests.answers().canceled_message);
        if (requests.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", requests.name().c_str(),
                        (unsigned long long)requests.silences(), requests.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, system_event=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    makersecond.name().c_str(), makersecond.logged_in() ? makersecond.session_name().c_str() : "not logged in",
                    (unsigned long long)makersecond.entered(), (unsigned long long)makersecond.canceled(),
            (unsigned long long)makersecond.answers().mass_cancel_response_message,
            (unsigned long long)makersecond.answers().disable_order_entry_response_message,
            (unsigned long long)makersecond.answers().enable_order_entry_response_message,
            (unsigned long long)makersecond.answers().rejected_order_message,
            (unsigned long long)makersecond.answers().account_query_response_message,
            (unsigned long long)makersecond.answers().system_event_message,
            (unsigned long long)makersecond.answers().order_accepted_message,
            (unsigned long long)makersecond.answers().replaced_message,
            (unsigned long long)makersecond.answers().order_modified_message,
            (unsigned long long)makersecond.answers().order_executed_message,
            (unsigned long long)makersecond.answers().broken_trade_message,
            (unsigned long long)makersecond.answers().order_restated_message,
            (unsigned long long)makersecond.answers().order_priority_update_message,
            (unsigned long long)makersecond.answers().cancel_pending_message,
            (unsigned long long)makersecond.answers().cancel_reject_message,
            (unsigned long long)makersecond.answers().aiq_canceled_message,
            (unsigned long long)makersecond.answers().canceled_message);
        if (makersecond.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", makersecond.name().c_str(),
                        (unsigned long long)makersecond.silences(), makersecond.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, system_event=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    takersecond.name().c_str(), takersecond.logged_in() ? takersecond.session_name().c_str() : "not logged in",
                    (unsigned long long)takersecond.entered(), (unsigned long long)takersecond.canceled(),
            (unsigned long long)takersecond.answers().mass_cancel_response_message,
            (unsigned long long)takersecond.answers().disable_order_entry_response_message,
            (unsigned long long)takersecond.answers().enable_order_entry_response_message,
            (unsigned long long)takersecond.answers().rejected_order_message,
            (unsigned long long)takersecond.answers().account_query_response_message,
            (unsigned long long)takersecond.answers().system_event_message,
            (unsigned long long)takersecond.answers().order_accepted_message,
            (unsigned long long)takersecond.answers().replaced_message,
            (unsigned long long)takersecond.answers().order_modified_message,
            (unsigned long long)takersecond.answers().order_executed_message,
            (unsigned long long)takersecond.answers().broken_trade_message,
            (unsigned long long)takersecond.answers().order_restated_message,
            (unsigned long long)takersecond.answers().order_priority_update_message,
            (unsigned long long)takersecond.answers().cancel_pending_message,
            (unsigned long long)takersecond.answers().cancel_reject_message,
            (unsigned long long)takersecond.answers().aiq_canceled_message,
            (unsigned long long)takersecond.answers().canceled_message);
        if (takersecond.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", takersecond.name().c_str(),
                        (unsigned long long)takersecond.silences(), takersecond.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, OrderCancelReject=%llu, OrderPurgeResponse=%llu\n",
                    fixmaker.name().c_str(), fixmaker.logged_in() ? fixmaker.session_name().c_str() : "not logged in",
                    (unsigned long long)fixmaker.entered(), (unsigned long long)fixmaker.canceled(),
            (unsigned long long)fixmaker.answers().ExecutionReport,
            (unsigned long long)fixmaker.answers().OrderCancelReject,
            (unsigned long long)fixmaker.answers().OrderPurgeResponse);
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, OrderCancelReject=%llu, OrderPurgeResponse=%llu\n",
                    fixtaker.name().c_str(), fixtaker.logged_in() ? fixtaker.session_name().c_str() : "not logged in",
                    (unsigned long long)fixtaker.entered(), (unsigned long long)fixtaker.canceled(),
            (unsigned long long)fixtaker.answers().ExecutionReport,
            (unsigned long long)fixtaker.answers().OrderCancelReject,
            (unsigned long long)fixtaker.answers().OrderPurgeResponse);
        std::printf("nasdaq-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
