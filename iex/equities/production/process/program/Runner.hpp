#pragma once

// Generated Investors Exchange Equities Production simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(Fix)--> [gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [deep] Deep market data
// [engine] --(ipc)--> [tops] Tops market data
// [engine] --(ipc)--> [deepplus] DeepPlus market data

#include "protocols/orderentry/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/tops/PacketPublisher.hpp"
#include <algorithm>
#include <cstddef>
#include <string>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>
#include <memory>
#include "protocols/marketdata/tops/book/Book.hpp"
#include <cstring>
#include <map>
#include <string>
#include "protocols/marketdata/deep/PacketPublisher.hpp"
#include <algorithm>
#include <cstddef>
#include <string>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>
#include <memory>
#include "protocols/marketdata/deep/book/Book.hpp"
#include "protocols/marketdata/deepplus/PacketPublisher.hpp"
#include <memory>
#include "protocols/marketdata/deepplus/book/Book.hpp"
#include "protocols/replay/deepsnap/ReplayServer.hpp"
#include "protocols/replay/deepsnap/SnapClient.hpp"
#include "protocols/replay/topssnap/ReplayServer.hpp"
#include "protocols/replay/topssnap/SnapClient.hpp"
#include "protocols/replay/deepplussnap/ReplayServer.hpp"
#include "protocols/replay/deepplussnap/SnapClient.hpp"
#include "protocols/replay/deepgapfill/ReplayServer.hpp"
#include "protocols/replay/deepgapfill/GapFillClient.hpp"
#include "protocols/replay/topsgapfill/ReplayServer.hpp"
#include "protocols/replay/topsgapfill/GapFillClient.hpp"
#include "protocols/replay/deepplusgapfill/ReplayServer.hpp"
#include "protocols/replay/deepplusgapfill/GapFillClient.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "store/Store.hpp"
#include "exchange_state/ExchangeState.hpp"
#include "operations/Operations.hpp"
#include "listing/Listing.hpp"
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

        std::puts("iex-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  MakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymakerbasic_port);
        std::printf("  order-entry  %s:%u  TakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytakerbasic_port);
        std::printf("  feed Tops A    %s:%u\n", cfg.tops_feed_a.host.c_str(), (unsigned)cfg.tops_feed_a.port);
        std::printf("  feed Tops B    %s:%u\n", cfg.tops_feed_b.host.c_str(), (unsigned)cfg.tops_feed_b.port);
        std::printf("  feed Deep A    %s:%u\n", cfg.deep_feed_a.host.c_str(), (unsigned)cfg.deep_feed_a.port);
        std::printf("  feed Deep B    %s:%u\n", cfg.deep_feed_b.host.c_str(), (unsigned)cfg.deep_feed_b.port);
        std::printf("  feed DeepPlus A %s:%u\n", cfg.deepplus_feed_a.host.c_str(), (unsigned)cfg.deepplus_feed_a.port);
        std::printf("  feed DeepPlus B %s:%u\n", cfg.deepplus_feed_b.host.c_str(), (unsigned)cfg.deepplus_feed_b.port);
        std::printf("  recording    dir=%s fix-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog tops_rec("recordings/marketdata/Tops.dat");
        net::UdpMulticastPublisher tops_mc_a(cfg.tops_feed_a.host, cfg.tops_feed_a.port);
        net::UdpMulticastPublisher tops_mc_b(cfg.tops_feed_b.host, cfg.tops_feed_b.port);
        sim::tops::PacketPublisher tops("", [&](const char* s, std::size_t n) { tops_rec(s, n); tops_mc_a(s, n); tops_mc_b(s, n); });
        sim::Listed tops_listed;   // what the instrument store said of each instrument, as the engine said it on
        const auto tops_book_held = std::make_unique<sim::tops::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
        auto& tops_book = *tops_book_held;
        std::map<std::string, iex::iexequities::tops::iextp::v1_66::quote_update_message> tops_quote_update_message_last;   // the last quote_update_message Tops published for each instrument: one from its book goes where it differs
        sim::MarketDataLog deep_rec("recordings/marketdata/Deep.dat");
        net::UdpMulticastPublisher deep_mc_a(cfg.deep_feed_a.host, cfg.deep_feed_a.port);
        net::UdpMulticastPublisher deep_mc_b(cfg.deep_feed_b.host, cfg.deep_feed_b.port);
        sim::deep::PacketPublisher deep("", [&](const char* s, std::size_t n) { deep_rec(s, n); deep_mc_a(s, n); deep_mc_b(s, n); });
        sim::Listed deep_listed;   // what the instrument store said of each instrument, as the engine said it on
        const auto deep_book_held = std::make_unique<sim::deep::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
        auto& deep_book = *deep_book_held;
        sim::MarketDataLog deepplus_rec("recordings/marketdata/DeepPlus.dat");
        net::UdpMulticastPublisher deepplus_mc_a(cfg.deepplus_feed_a.host, cfg.deepplus_feed_a.port);
        net::UdpMulticastPublisher deepplus_mc_b(cfg.deepplus_feed_b.host, cfg.deepplus_feed_b.port);
        sim::deepplus::PacketPublisher deepplus("", [&](const char* s, std::size_t n) { deepplus_rec(s, n); deepplus_mc_a(s, n); deepplus_mc_b(s, n); });
        sim::Listed deepplus_listed;   // what the instrument store said of each instrument, as the engine said it on
        sim::Numbering deepplus_numbers{48};   // its own numbers of orders and fills, each instrument's prefix above its count
        const auto deepplus_book_held = std::make_unique<sim::deepplus::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
        auto& deepplus_book = *deepplus_book_held;

        // Replay services: each is served the feed's messages and hands them to its own clients.
        sim::MessageQueue to_deepsnap("deep -> deepsnap");
        sim::replay::deepsnap::Server<std::function<void(const char*, std::size_t)>> deepsnap("");
        sim::MessageQueue to_topssnap("tops -> topssnap");
        sim::replay::topssnap::Server<std::function<void(const char*, std::size_t)>> topssnap("");
        sim::MessageQueue to_deepplussnap("deepplus -> deepplussnap");
        sim::replay::deepplussnap::Server<std::function<void(const char*, std::size_t)>> deepplussnap("");
        sim::MessageQueue to_deepgapfill("deep -> deepgapfill");
        sim::replay::deepgapfill::Server<std::function<void(const char*, std::size_t)>> deepgapfill("");
        sim::MessageQueue to_topsgapfill("tops -> topsgapfill");
        sim::replay::topsgapfill::Server<std::function<void(const char*, std::size_t)>> topsgapfill("");
        sim::MessageQueue to_deepplusgapfill("deepplus -> deepplusgapfill");
        sim::replay::deepplusgapfill::Server<std::function<void(const char*, std::size_t)>> deepplusgapfill("");

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer");
        sim::IpcQueue from_operations("operations -> sequencer");
        sim::IpcQueue from_listing("listing -> sequencer");
        sim::IpcQueue from_store("store -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_gatewaymakerbasic("engine -> gatewaymakerbasic");
        sim::IpcQueue to_clients_gatewaytakerbasic("engine -> gatewaytakerbasic");
        sim::IpcQueue to_deep("engine -> deep");
        sim::IpcQueue to_tops("engine -> tops");
        sim::IpcQueue to_deepplus("engine -> deepplus");
        sim::IpcQueue to_exchangestate_sequencer("sequencer -> exchangestate");
        sim::IpcQueue to_exchangestate_engine("engine -> exchangestate");
        sim::IpcQueue from_exchangestate("exchangestate -> sequencer");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (IexEquities.Ipc.Transforms.xml).
        // Deep publishes each event of the engine as one (<Events>): what it holds of one goes out as the event ends, in the order first made.
        std::vector<std::tuple<std::string, std::string, std::variant<iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message, iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message>>> deep_event;   // each message held: its key, its instrument, the message
        const auto deep_hold = [&](std::string key, std::string instrument, const auto& made) {
            const auto held = std::find_if(deep_event.begin(), deep_event.end(), [&](const auto& each) { return std::get<0>(each) == key; });
            if (held == deep_event.end()) { deep_event.emplace_back(std::move(key), std::move(instrument), made); }
            else { std::get<2>(*held) = made; }   // the last made of its key, where the first stood
        };
        const auto deep_event_ended = [&]() {
            if (deep_event.empty()) { return; }
            for (std::size_t at = 0; at < deep_event.size(); ++at) {
                const bool last = std::none_of(deep_event.begin() + static_cast<std::ptrdiff_t>(at) + 1, deep_event.end(), [&](const auto& later) { return std::get<1>(later) == std::get<1>(deep_event[at]); });   // the last held of its instrument
                if (const auto* made = std::get_if<0>(&std::get<2>(deep_event[at]))) {
                    auto message = *made;
                    if (last) { message.fields.event_flags.set(static_cast<std::remove_cvref_t<decltype(message.fields.event_flags.get().value())>>(1)); }
                    deep.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&message), sizeof message);
                }
                if (const auto* made = std::get_if<1>(&std::get<2>(deep_event[at]))) {
                    auto message = *made;
                    if (last) { message.fields.event_flags.set(static_cast<std::remove_cvref_t<decltype(message.fields.event_flags.get().value())>>(1)); }
                    deep.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&message), sizeof message);
                }
            }
            deep_event.clear();
            deep.flush();
        };
        sim::IpcEventServer deep_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked_1 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::deep::book::Quantity>(t.quantity.get().value()));
                const auto deep_booked_2 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::deep::book::Quantity>(t.quantity.get().value()));
                deep_book.top(sim::deep::book::Key::of(t.symbol.get().value()));
                // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N') {
                    auto deep_trade = sim::to_deep_trade(t, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                }
                if (static_cast<char>(t.auction.get().value()) != 'N') {
                    auto deep_cross_trade = sim::to_deep_cross_trade(t, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                }
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_traded_resting_buy = sim::to_deep_level_traded_resting_buy(t, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.symbol), sizeof deep_level_traded_resting_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.price), sizeof deep_level_traded_resting_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.symbol), sizeof deep_level_traded_resting_buy.fields.symbol), deep_level_traded_resting_buy);
                }
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_traded_resting_sell = sim::to_deep_level_traded_resting_sell(t, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.symbol), sizeof deep_level_traded_resting_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.price), sizeof deep_level_traded_resting_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.symbol), sizeof deep_level_traded_resting_sell.fields.symbol), deep_level_traded_resting_sell);
                }
                if (deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_traded_arriving_buy = sim::to_deep_level_traded_arriving_buy(t, deep_booked_2);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.symbol), sizeof deep_level_traded_arriving_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.price), sizeof deep_level_traded_arriving_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.symbol), sizeof deep_level_traded_arriving_buy.fields.symbol), deep_level_traded_arriving_buy);
                }
                if (deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_traded_arriving_sell = sim::to_deep_level_traded_arriving_sell(t, deep_booked_2);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.symbol), sizeof deep_level_traded_arriving_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.price), sizeof deep_level_traded_arriving_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.symbol), sizeof deep_level_traded_arriving_sell.fields.symbol), deep_level_traded_arriving_sell);
                }
                if (t.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked = static_cast<char>(o.display.get().value()) == 'Y' ? deep_book.order_add(static_cast<sim::deep::book::OrderId>(o.order_id.get().value()), sim::deep::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deep::book::Side::Bid : sim::deep::book::Side::Ask, static_cast<sim::deep::book::Price>(o.price.get().value()) * sim::deep::book::price_scale(4), static_cast<sim::deep::book::Quantity>(o.quantity.get().value())) : sim::deep::book::OrderAddReport{};
                // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_rested_buy = sim::to_deep_level_rested_buy(o, deep_booked);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.symbol), sizeof deep_level_rested_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.price), sizeof deep_level_rested_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.symbol), sizeof deep_level_rested_buy.fields.symbol), deep_level_rested_buy);
                }
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_rested_sell = sim::to_deep_level_rested_sell(o, deep_booked);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.symbol), sizeof deep_level_rested_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.price), sizeof deep_level_rested_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.symbol), sizeof deep_level_rested_sell.fields.symbol), deep_level_rested_sell);
                }
                if (o.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked = deep_book.order_delete(static_cast<sim::deep::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_canceled_buy = sim::to_deep_level_canceled_buy(c, deep_booked);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.symbol), sizeof deep_level_canceled_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.price), sizeof deep_level_canceled_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.symbol), sizeof deep_level_canceled_buy.fields.symbol), deep_level_canceled_buy);
                }
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_canceled_sell = sim::to_deep_level_canceled_sell(c, deep_booked);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.symbol), sizeof deep_level_canceled_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.price), sizeof deep_level_canceled_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.symbol), sizeof deep_level_canceled_sell.fields.symbol), deep_level_canceled_sell);
                }
                if (c.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked = deep_book.order_delete(static_cast<sim::deep::book::OrderId>(e.order_id.get().value()));
                // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_eliminated_buy = sim::to_deep_level_eliminated_buy(e, deep_booked);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.symbol), sizeof deep_level_eliminated_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.price), sizeof deep_level_eliminated_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.symbol), sizeof deep_level_eliminated_buy.fields.symbol), deep_level_eliminated_buy);
                }
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_eliminated_sell = sim::to_deep_level_eliminated_sell(e, deep_booked);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.symbol), sizeof deep_level_eliminated_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.price), sizeof deep_level_eliminated_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.symbol), sizeof deep_level_eliminated_sell.fields.symbol), deep_level_eliminated_sell);
                }
                if (e.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                    auto deep_system_event = sim::to_deep_system_event(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deep_start_of_system_hours = sim::to_deep_start_of_system_hours(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deep_end_of_messages = sim::to_deep_end_of_messages(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_security_directory = sim::to_deep_security_directory(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_short_sale_price_test_spin = sim::to_deep_short_sale_price_test_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_operational_halt_spin = sim::to_deep_operational_halt_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_trading_status_spin = sim::to_deep_trading_status_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_retail_liquidity_spin = sim::to_deep_retail_liquidity_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                }
                if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                    auto deep_trading_status = sim::to_deep_trading_status(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'A') {
                    auto deep_trading_status_accepting = sim::to_deep_trading_status_accepting(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                    auto deep_operational_halt = sim::to_deep_operational_halt(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'N') {
                    auto deep_operational_halt_lifted = sim::to_deep_operational_halt_lifted(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(q.cross.get().value()) == 'O' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_official_opening_price = sim::to_deep_official_opening_price(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_official_closing_price = sim::to_deep_official_closing_price(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                }
                if (static_cast<char>(q.cross.get().value()) == 'O') {
                    auto deep_opening_process_complete = sim::to_deep_opening_process_complete(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C') {
                    auto deep_closing_process_complete = sim::to_deep_closing_process_complete(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::imbalance_indicated_message& i) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // imbalance_indicated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (i.collar_reference.get().value() == 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_auction_information = sim::to_deep_auction_information(i);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                }
                if (i.collar_reference.get().value() != 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_volatility_auction_information = sim::to_deep_volatility_auction_information(i);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y' ? deep_book.order_replace(static_cast<sim::deep::book::OrderId>(w.order_id.get().value()), static_cast<sim::deep::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::deep::book::Price>(w.price.get().value()) * sim::deep::book::price_scale(4), static_cast<sim::deep::book::Quantity>(w.quantity.get().value())) : sim::deep::book::OrderReplaceReport{};
                const auto deep_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? deep_book.order_delete(static_cast<sim::deep::book::OrderId>(w.order_id.get().value())) : sim::deep::book::OrderDeleteReport{};
                const auto deep_booked_3 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N' ? deep_book.order_delete(static_cast<sim::deep::book::OrderId>(w.order_id.get().value())) : sim::deep::book::OrderDeleteReport{};
                // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid && deep_booked_1.moved != static_cast<sim::deep::book::Price>(0)) {
                    auto deep_level_replaced_left_buy = sim::to_deep_level_replaced_left_buy(w, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.symbol), sizeof deep_level_replaced_left_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.price), sizeof deep_level_replaced_left_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.symbol), sizeof deep_level_replaced_left_buy.fields.symbol), deep_level_replaced_left_buy);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask && deep_booked_1.moved != static_cast<sim::deep::book::Price>(0)) {
                    auto deep_level_replaced_left_sell = sim::to_deep_level_replaced_left_sell(w, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.symbol), sizeof deep_level_replaced_left_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.price), sizeof deep_level_replaced_left_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.symbol), sizeof deep_level_replaced_left_sell.fields.symbol), deep_level_replaced_left_sell);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_rested_buy = sim::to_deep_level_replaced_rested_buy(w, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.symbol), sizeof deep_level_replaced_rested_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.price), sizeof deep_level_replaced_rested_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.symbol), sizeof deep_level_replaced_rested_buy.fields.symbol), deep_level_replaced_rested_buy);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_rested_sell = sim::to_deep_level_replaced_rested_sell(w, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.symbol), sizeof deep_level_replaced_rested_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.price), sizeof deep_level_replaced_rested_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.symbol), sizeof deep_level_replaced_rested_sell.fields.symbol), deep_level_replaced_rested_sell);
                }
                if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y' && static_cast<char>(w.display.get().value()) != 'N' && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_emptied_buy = sim::to_deep_level_replaced_emptied_buy(w, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.symbol), sizeof deep_level_replaced_emptied_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.price), sizeof deep_level_replaced_emptied_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.symbol), sizeof deep_level_replaced_emptied_buy.fields.symbol), deep_level_replaced_emptied_buy);
                }
                if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y' && static_cast<char>(w.display.get().value()) != 'N' && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_emptied_sell = sim::to_deep_level_replaced_emptied_sell(w, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.symbol), sizeof deep_level_replaced_emptied_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.price), sizeof deep_level_replaced_emptied_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.symbol), sizeof deep_level_replaced_emptied_sell.fields.symbol), deep_level_replaced_emptied_sell);
                }
                if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && deep_booked_3.reported && deep_booked_3.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_hidden_buy = sim::to_deep_level_replaced_hidden_buy(w, deep_booked_3);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.symbol), sizeof deep_level_replaced_hidden_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.price), sizeof deep_level_replaced_hidden_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.symbol), sizeof deep_level_replaced_hidden_buy.fields.symbol), deep_level_replaced_hidden_buy);
                }
                if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && deep_booked_3.reported && deep_booked_3.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_hidden_sell = sim::to_deep_level_replaced_hidden_sell(w, deep_booked_3);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.symbol), sizeof deep_level_replaced_hidden_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.price), sizeof deep_level_replaced_hidden_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.symbol), sizeof deep_level_replaced_hidden_sell.fields.symbol), deep_level_replaced_hidden_sell);
                }
                if (static_cast<char>(w.arrival.get().value()) == 'Y' && deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_traded_buy = sim::to_deep_level_replaced_traded_buy(w, deep_booked_2);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.symbol), sizeof deep_level_replaced_traded_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.price), sizeof deep_level_replaced_traded_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.symbol), sizeof deep_level_replaced_traded_buy.fields.symbol), deep_level_replaced_traded_buy);
                }
                if (static_cast<char>(w.arrival.get().value()) == 'Y' && deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_traded_sell = sim::to_deep_level_replaced_traded_sell(w, deep_booked_2);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.symbol), sizeof deep_level_replaced_traded_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.price), sizeof deep_level_replaced_traded_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.symbol), sizeof deep_level_replaced_traded_sell.fields.symbol), deep_level_replaced_traded_sell);
                }
                if (w.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [&](const sim::ipc_ns::order_reduced_message& y) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked_1 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(y.order_id.get().value()), static_cast<sim::deep::book::Quantity>(y.quantity.get().value()));
                deep_book.top(sim::deep::book::Key::of(y.symbol.get().value()));
                // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_reduced_buy = sim::to_deep_level_reduced_buy(y, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.symbol), sizeof deep_level_reduced_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.price), sizeof deep_level_reduced_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.symbol), sizeof deep_level_reduced_buy.fields.symbol), deep_level_reduced_buy);
                }
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_reduced_sell = sim::to_deep_level_reduced_sell(y, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.symbol), sizeof deep_level_reduced_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.price), sizeof deep_level_reduced_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.symbol), sizeof deep_level_reduced_sell.fields.symbol), deep_level_reduced_sell);
                }
                if (y.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::trade_broken_message& x) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(x.auction.get().value()) == 'N') {
                    auto deep_trade_break = sim::to_deep_trade_break(x, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                }
                if (static_cast<char>(x.auction.get().value()) != 'N') {
                    auto deep_cross_trade_break = sim::to_deep_cross_trade_break(x, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::price_test_message& r) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                    auto deep_short_sale_price_test_triggered = sim::to_deep_short_sale_price_test_triggered(r);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                }
                if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                    auto deep_short_sale_price_test_continued = sim::to_deep_short_sale_price_test_continued(r);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::instrument_message& l) { deep_listed.on_instrument(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});
        // Tops publishes each event of the engine as one (<Events>): what it holds of one goes out as the event ends, in the order first made.
        std::vector<std::tuple<std::string, std::string, std::variant<iex::iexequities::tops::iextp::v1_66::quote_update_message>>> tops_event;   // each message held: its key, its instrument, the message
        const auto tops_hold = [&](std::string key, std::string instrument, const auto& made) {
            const auto held = std::find_if(tops_event.begin(), tops_event.end(), [&](const auto& each) { return std::get<0>(each) == key; });
            if (held == tops_event.end()) { tops_event.emplace_back(std::move(key), std::move(instrument), made); }
            else { std::get<2>(*held) = made; }   // the last made of its key, where the first stood
        };
        const auto tops_event_ended = [&]() {
            if (tops_event.empty()) { return; }
            for (std::size_t at = 0; at < tops_event.size(); ++at) {
                if (const auto* made = std::get_if<0>(&std::get<2>(tops_event[at]))) {
                    auto message = *made;
                    const auto message_last = tops_quote_update_message_last.find(std::string(reinterpret_cast<const char*>(&message.fields.symbol), sizeof message.fields.symbol));
                    if (message_last != tops_quote_update_message_last.end() && !(std::memcmp(&message_last->second.fields.ask_price, &message.fields.ask_price, sizeof message.fields.ask_price) != 0 || std::memcmp(&message_last->second.fields.ask_size, &message.fields.ask_size, sizeof message.fields.ask_size) != 0 || std::memcmp(&message_last->second.fields.bid_price, &message.fields.bid_price, sizeof message.fields.bid_price) != 0 || std::memcmp(&message_last->second.fields.bid_size, &message.fields.bid_size, sizeof message.fields.bid_size) != 0)) { continue; }   // the event left it as last published
                    tops_quote_update_message_last.insert_or_assign(std::string(reinterpret_cast<const char*>(&message.fields.symbol), sizeof message.fields.symbol), message);
                    tops.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&message), sizeof message);
                }
            }
            tops_event.clear();
            tops.flush();
        };
        sim::IpcEventServer tops_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                tops_book.order_execute(static_cast<sim::tops::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::tops::book::Quantity>(t.quantity.get().value()));
                tops_book.order_execute(static_cast<sim::tops::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::tops::book::Quantity>(t.quantity.get().value()));
                const auto tops_booked_3 = tops_book.top(sim::tops::book::Key::of(t.symbol.get().value()));
                // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N') {
                    auto tops_trade = sim::to_tops_trade(t, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                }
                if (static_cast<char>(t.auction.get().value()) != 'N') {
                    auto tops_cross_trade = sim::to_tops_cross_trade(t, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                }
                if (tops_booked_3.reported) {
                    auto tops_quote_traded = sim::to_tops_quote_traded(t, tops_booked_3);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_traded.fields.symbol), sizeof tops_quote_traded.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_traded.fields.symbol), sizeof tops_quote_traded.fields.symbol), tops_quote_traded);
                }
                if (t.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked = static_cast<char>(o.display.get().value()) == 'Y' ? tops_book.order_add(static_cast<sim::tops::book::OrderId>(o.order_id.get().value()), sim::tops::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::tops::book::Side::Bid : sim::tops::book::Side::Ask, static_cast<sim::tops::book::Price>(o.price.get().value()) * sim::tops::book::price_scale(4), static_cast<sim::tops::book::Quantity>(o.quantity.get().value())) : sim::tops::book::OrderAddReport{};
                // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked.reported) {
                    auto tops_quote_rested = sim::to_tops_quote_rested(o, tops_booked);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_rested.fields.symbol), sizeof tops_quote_rested.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_rested.fields.symbol), sizeof tops_quote_rested.fields.symbol), tops_quote_rested);
                }
                if (o.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked = tops_book.order_delete(static_cast<sim::tops::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked.reported) {
                    auto tops_quote_canceled = sim::to_tops_quote_canceled(c, tops_booked);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_canceled.fields.symbol), sizeof tops_quote_canceled.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_canceled.fields.symbol), sizeof tops_quote_canceled.fields.symbol), tops_quote_canceled);
                }
                if (c.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked = tops_book.order_delete(static_cast<sim::tops::book::OrderId>(e.order_id.get().value()));
                // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked.reported) {
                    auto tops_quote_eliminated = sim::to_tops_quote_eliminated(e, tops_booked);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_eliminated.fields.symbol), sizeof tops_quote_eliminated.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_eliminated.fields.symbol), sizeof tops_quote_eliminated.fields.symbol), tops_quote_eliminated);
                }
                if (e.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                    auto tops_system_event = sim::to_tops_system_event(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto tops_start_of_system_hours = sim::to_tops_start_of_system_hours(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto tops_end_of_messages = sim::to_tops_end_of_messages(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_security_directory = sim::to_tops_security_directory(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_short_sale_price_test_spin = sim::to_tops_short_sale_price_test_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_operational_halt_spin = sim::to_tops_operational_halt_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_trading_status_spin = sim::to_tops_trading_status_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_zero_quote = sim::to_tops_zero_quote(s);
                    tops_quote_update_message_last.insert_or_assign(std::string(reinterpret_cast<const char*>(&tops_zero_quote.fields.symbol), sizeof tops_zero_quote.fields.symbol), tops_zero_quote);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_retail_liquidity_spin = sim::to_tops_retail_liquidity_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                }
                if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                    auto tops_trading_status = sim::to_tops_trading_status(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'A') {
                    auto tops_trading_status_accepting = sim::to_tops_trading_status_accepting(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                    auto tops_operational_halt = sim::to_tops_operational_halt(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'N') {
                    auto tops_operational_halt_lifted = sim::to_tops_operational_halt_lifted(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(q.cross.get().value()) == 'O' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_official_opening_price = sim::to_tops_official_opening_price(q);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_official_closing_price = sim::to_tops_official_closing_price(q);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::imbalance_indicated_message& i) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // imbalance_indicated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (i.collar_reference.get().value() == 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_auction_information = sim::to_tops_auction_information(i);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                }
                if (i.collar_reference.get().value() != 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_volatility_auction_information = sim::to_tops_volatility_auction_information(i);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y' ? tops_book.order_replace(static_cast<sim::tops::book::OrderId>(w.order_id.get().value()), static_cast<sim::tops::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::tops::book::Price>(w.price.get().value()) * sim::tops::book::price_scale(4), static_cast<sim::tops::book::Quantity>(w.quantity.get().value())) : sim::tops::book::OrderReplaceReport{};
                const auto tops_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? tops_book.order_delete(static_cast<sim::tops::book::OrderId>(w.order_id.get().value())) : sim::tops::book::OrderDeleteReport{};
                const auto tops_booked_3 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N' ? tops_book.order_delete(static_cast<sim::tops::book::OrderId>(w.order_id.get().value())) : sim::tops::book::OrderDeleteReport{};
                // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && tops_booked_1.reported) {
                    auto tops_quote_replaced = sim::to_tops_quote_replaced(w, tops_booked_1);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced.fields.symbol), sizeof tops_quote_replaced.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced.fields.symbol), sizeof tops_quote_replaced.fields.symbol), tops_quote_replaced);
                }
                if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && tops_booked_3.reported) {
                    auto tops_quote_replaced_hidden = sim::to_tops_quote_replaced_hidden(w, tops_booked_3);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced_hidden.fields.symbol), sizeof tops_quote_replaced_hidden.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced_hidden.fields.symbol), sizeof tops_quote_replaced_hidden.fields.symbol), tops_quote_replaced_hidden);
                }
                if (static_cast<char>(w.arrival.get().value()) == 'Y' && tops_booked_2.reported) {
                    auto tops_quote_replaced_traded = sim::to_tops_quote_replaced_traded(w, tops_booked_2);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced_traded.fields.symbol), sizeof tops_quote_replaced_traded.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced_traded.fields.symbol), sizeof tops_quote_replaced_traded.fields.symbol), tops_quote_replaced_traded);
                }
                if (w.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [&](const sim::ipc_ns::order_reduced_message& y) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                tops_book.order_execute(static_cast<sim::tops::book::OrderId>(y.order_id.get().value()), static_cast<sim::tops::book::Quantity>(y.quantity.get().value()));
                const auto tops_booked_2 = tops_book.top(sim::tops::book::Key::of(y.symbol.get().value()));
                // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked_2.reported) {
                    auto tops_quote_reduced = sim::to_tops_quote_reduced(y, tops_booked_2);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_reduced.fields.symbol), sizeof tops_quote_reduced.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_reduced.fields.symbol), sizeof tops_quote_reduced.fields.symbol), tops_quote_reduced);
                }
                if (y.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::trade_broken_message& x) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(x.auction.get().value()) == 'N') {
                    auto tops_trade_break = sim::to_tops_trade_break(x, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                }
                if (static_cast<char>(x.auction.get().value()) != 'N') {
                    auto tops_cross_trade_break = sim::to_tops_cross_trade_break(x, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::price_test_message& r) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                    auto tops_short_sale_price_test_triggered = sim::to_tops_short_sale_price_test_triggered(r);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                }
                if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                    auto tops_short_sale_price_test_continued = sim::to_tops_short_sale_price_test_continued(r);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::instrument_message& l) { tops_listed.on_instrument(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});
        sim::IpcEventServer deepplus_events(
            [&](const sim::ipc_ns::trade_message& t) {
                deepplus_numbers.draw(t.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(t.symbol.get_trimmed().value()), static_cast<std::uint64_t>(t.execution_id.get().value()));   // and the message draws its own, kept by its match
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(t.quantity.get().value()));
                deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(t.quantity.get().value()));
                deepplus_book.top(sim::deepplus::book::Key::of(t.symbol.get().value()));
                // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'N') {
                    auto deepplus_order_executed = sim::to_deepplus_order_executed(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                }
                if (static_cast<char>(t.resting_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                    auto deepplus_cross_executed = sim::to_deepplus_cross_executed(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                }
                if (static_cast<char>(t.aggressor_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                    auto deepplus_cross_aggressor_executed = sim::to_deepplus_cross_aggressor_executed(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                }
                if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                    auto deepplus_trade = sim::to_deepplus_trade(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                }
                if (static_cast<char>(t.aggressor_display.get().value()) == 'N' && static_cast<char>(t.auction.get().value()) != 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                    auto deepplus_cross_trade = sim::to_deepplus_cross_trade(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                }
                if (t.replaced_order_id.get().value() != 0) {
                    auto deepplus_replaced_traded = sim::to_deepplus_replaced_traded(t, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                if (static_cast<char>(o.display.get().value()) == 'Y') { deepplus_book.order_add(static_cast<sim::deepplus::book::OrderId>(o.order_id.get().value()), sim::deepplus::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deepplus::book::Side::Bid : sim::deepplus::book::Side::Ask, static_cast<sim::deepplus::book::Price>(o.price.get().value()) * sim::deepplus::book::price_scale(4), static_cast<sim::deepplus::book::Quantity>(o.quantity.get().value())); }
                // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(o.display.get().value()) == 'Y') {
                    auto deepplus_add_order = sim::to_deepplus_add_order(o, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(c.display.get().value()) == 'Y') {
                    auto deepplus_order_delete = sim::to_deepplus_order_delete(c, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_accepted_message& a) {
                deepplus_numbers.order(a.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(a.symbol.get_trimmed().value()), static_cast<std::uint64_t>(a.order_id.get().value()));   // the order draws its number
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deepplus_booked = deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(e.order_id.get().value()));
                // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deepplus_booked.reported) {
                    auto deepplus_order_eliminated = sim::to_deepplus_order_eliminated(e, deepplus_numbers, deepplus_booked);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                    auto deepplus_system_event = sim::to_deepplus_system_event(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deepplus_start_of_system_hours = sim::to_deepplus_start_of_system_hours(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deepplus_end_of_messages = sim::to_deepplus_end_of_messages(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deepplus_security_directory = sim::to_deepplus_security_directory(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_short_sale_price_test_spin = sim::to_deepplus_short_sale_price_test_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_operational_halt_spin = sim::to_deepplus_operational_halt_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_trading_status_spin = sim::to_deepplus_trading_status_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_retail_liquidity_spin = sim::to_deepplus_retail_liquidity_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                }
                if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                    auto deepplus_trading_status = sim::to_deepplus_trading_status(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'A') {
                    auto deepplus_trading_status_accepting = sim::to_deepplus_trading_status_accepting(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                    auto deepplus_operational_halt = sim::to_deepplus_operational_halt(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'N') {
                    auto deepplus_operational_halt_lifted = sim::to_deepplus_operational_halt_lifted(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(q.cross.get().value()) == 'O') {
                    auto deepplus_opening_process_complete = sim::to_deepplus_opening_process_complete(q);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C') {
                    auto deepplus_closing_process_complete = sim::to_deepplus_closing_process_complete(q);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) {
                deepplus_numbers.order(w.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(w.symbol.get_trimmed().value()), static_cast<std::uint64_t>(w.replacement_id.get().value()));   // the order draws its number
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                if (static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y') { deepplus_book.order_replace(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value()), static_cast<sim::deepplus::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::deepplus::book::Price>(w.price.get().value()) * sim::deepplus::book::price_scale(4), static_cast<sim::deepplus::book::Quantity>(w.quantity.get().value())); }
                if (static_cast<char>(w.arrival.get().value()) == 'Y') { deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value())); }
                if (static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N') { deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value())); }
                // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto deepplus_replaced_delete = sim::to_deepplus_replaced_delete(w, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && w.quantity.get().value() != 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto deepplus_replaced_add = sim::to_deepplus_replaced_add(w, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_reduced_message& y) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deepplus_booked_1 = deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(y.order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(y.quantity.get().value()));
                deepplus_book.top(sim::deepplus::book::Key::of(y.symbol.get().value()));
                // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(y.display.get().value()) == 'Y' && deepplus_booked_1.reported) {
                    auto deepplus_order_reduced = sim::to_deepplus_order_reduced(y, deepplus_numbers, deepplus_booked_1);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::trade_broken_message& x) {
                // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(x.auction.get().value()) == 'N') {
                    auto deepplus_trade_break = sim::to_deepplus_trade_break(x, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                }
                if (static_cast<char>(x.auction.get().value()) != 'N') {
                    auto deepplus_cross_trade_break = sim::to_deepplus_cross_trade_break(x, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::price_test_message& r) {
                // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                    auto deepplus_short_sale_price_test_triggered = sim::to_deepplus_short_sale_price_test_triggered(r);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                }
                if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                    auto deepplus_short_sale_price_test_continued = sim::to_deepplus_short_sale_price_test_continued(r);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::instrument_message& l) { deepplus_listed.on_instrument(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_sequencer_gatewaymakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaymakerbasic_emit)> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 2);
        const int gatewaymakerbasic_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaymakerbasic.backlog(static_cast<std::size_t>(gatewaymakerbasic_backlog), [] { return sim::backlog(); });
        std::printf("iex-gatewaymakerbasic: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaymakerbasic_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaymakerbasic_backlog / 2);
        gatewaymakerbasic.allow("MAKER1", "maker10000");
        gatewaymakerbasic.allow("ARCLIM", "arclim0000");
        gatewaymakerbasic.allow("ARCNET", "arcnet0000");
        gatewaymakerbasic.allow("AIQMA1", "aiqma10000");
        gatewaymakerbasic.allow("AIQMA2", "aiqma20000");
        gatewaymakerbasic.allow("AIQOR1", "aiqor10000");
        gatewaymakerbasic.allow("AIQOR2", "aiqor20000");
        gatewaymakerbasic.allow("AIQMP1", "aiqmp10000");
        gatewaymakerbasic.allow("AIQMP2", "aiqmp20000");
        gatewaymakerbasic.allow("AIQDF1", "aiqdf10000");
        gatewaymakerbasic.allow("AIQDF2", "aiqdf20000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gatewaymakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaymakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaymakerbasic.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaymakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaymakerbasic.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaymakerbasic.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaymakerbasic.on_event(y); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gatewaymakerbasic.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaymakerbasic.on_event(x); },
            [](const sim::ipc_ns::price_test_message&) {},
            [&](const sim::ipc_ns::instrument_message& l) { gatewaymakerbasic.on_event(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});

        // TakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaytakerbasic_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_sequencer_gatewaytakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaytakerbasic_emit)> gatewaytakerbasic(gatewaytakerbasic_emit, 2, 2);
        const int gatewaytakerbasic_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaytakerbasic.backlog(static_cast<std::size_t>(gatewaytakerbasic_backlog), [] { return sim::backlog(); });
        std::printf("iex-gatewaytakerbasic: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaytakerbasic_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaytakerbasic_backlog / 2);
        gatewaytakerbasic.allow("TAKER1", "taker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gatewaytakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaytakerbasic.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytakerbasic.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaytakerbasic.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaytakerbasic.on_event(y); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gatewaytakerbasic.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaytakerbasic.on_event(x); },
            [](const sim::ipc_ns::price_test_message&) {},
            [&](const sim::ipc_ns::instrument_message& l) { gatewaytakerbasic.on_event(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            if (sim::exchange_state::is_exchange_state(std::string_view(b, n))) {
                sim::write_blocking(to_exchangestate_engine, b, n);
                return;
            }
            sim::write_blocking(to_clients_gatewaymakerbasic, b, n);
            sim::write_blocking(to_clients_gatewaytakerbasic, b, n);
            sim::write_blocking(to_deep, b, n);
            sim::write_blocking(to_tops, b, n);
            sim::write_blocking(to_deepplus, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit), sim::instruments> engine_component(event_emit, trades);
        engine_component.rule(cfg);   // its trading rules, as the venue's settings give them
        engine_component.dump(cfg.book_dump);
        // The venue's market operations: what its supervisor asks - a match broken - put in order with the
        // orders bound for the engine, on a link of its own to its sequencer. A served venue listens for the
        // supervisor on the port its simulator.ini gives; the startup run has no supervisor.
        auto operations_emit = [&](const char* b, std::size_t n) { sim::write_blocking(from_operations, b, n); };
        sim::components::Operations<decltype(operations_emit)> operations_component(operations_emit);
        if (serve) operations_component.supervise(cfg.supervisor_port);   // the supervisor's requests, where the settings give a port
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);
        // The trading day, as the venue's schedule states it: each engine's sequencer puts it in order
        // itself, among the orders it reads. A served venue makes each change on the clock, at the seconds
        // its simulator.ini [schedule] gives; the startup run asks the sequencer between its turns.
        sequencer_component.schedule().books(cfg.book_every == "phase");   // whether it asks for the engine's book after each change of phase
        { char* rest = nullptr; const long long each = std::strtoll(cfg.book_every.c_str(), &rest, 10); if (rest != cfg.book_every.c_str() && *rest == '\0') sequencer_component.schedule().books_each(each); }   // or every so many milliseconds
        sequencer_component.schedule().every(cfg.clock_tick_milliseconds);   // how often the venue's time is sent its engine
        sequencer_component.schedule().off(cfg.day_off);   // the changes the settings turn off for a served day
        if (serve) sequencer_component.serve(cfg.day_at);
        // The market listing a security the venue trades and does not list: each trading action it says - a
        // halt, a pause, a resumption - asked of the engine as a change of phase, on a link of its own to its
        // sequencer. A served venue says the listing market's timeline on the clock the schedule has started,
        // and listens for an operator on the port its simulator.ini gives; the startup run says none.
        auto listing_emit = [&](const char* b, std::size_t n) { sim::write_blocking(from_listing, b, n); };
        sim::components::Listing<decltype(listing_emit)> listing_component(listing_emit);
        if (serve) listing_component.listen(cfg.listing_port);   // an operator's trading actions, where the settings give a port
        if (serve) listing_component.serve(false);   // on the day's clock, which the schedule started
        // The instrument store: each instrument the settings select of the venue's instruments file, said once as
        // it starts, in the order selected, to the sequencer of the engine that trades it, which puts every one in its
        // engine's order before anything else. A file not there, or a symbol it does not list, stops the venue here.
        auto store_emit = [&](std::size_t, const char* b, std::size_t n) { sim::write_blocking(from_store, b, n); };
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
            const auto today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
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
        makerbasic.orders().trade(sim::instruments[1]);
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
        takerbasic.orders().trade(sim::instruments[1]);
        auto takerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); };
        std::size_t takerbasic_client = gatewaytakerbasic.connect(takerbasic_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/10000, /*cross*/20, /*size*/50, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        takerbasic.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gatewaymakerbasic_order_entry;
        std::map<int, std::size_t> gatewaymakerbasic_sessions;
        std::unique_ptr<net::TcpServer> gatewaytakerbasic_order_entry;
        std::map<int, std::size_t> gatewaytakerbasic_sessions;
        std::unique_ptr<net::TcpServer> deepsnap_server;
        std::map<int, std::size_t> deepsnap_sessions;
        std::unique_ptr<net::TcpServer> topssnap_server;
        std::map<int, std::size_t> topssnap_sessions;
        std::unique_ptr<net::TcpServer> deepplussnap_server;
        std::map<int, std::size_t> deepplussnap_sessions;
        std::unique_ptr<net::TcpServer> deepgapfill_server;
        std::map<int, std::size_t> deepgapfill_sessions;
        std::unique_ptr<net::TcpServer> topsgapfill_server;
        std::map<int, std::size_t> topsgapfill_sessions;
        std::unique_ptr<net::TcpServer> deepplusgapfill_server;
        std::map<int, std::size_t> deepplusgapfill_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gatewaymakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaymakerbasic_port);
            gatewaytakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaytakerbasic_port);
            deepsnap_server = std::make_unique<net::TcpServer>(cfg.deepsnap_replay_host, cfg.deepsnap_replay_port);
            topssnap_server = std::make_unique<net::TcpServer>(cfg.topssnap_replay_host, cfg.topssnap_replay_port);
            deepplussnap_server = std::make_unique<net::TcpServer>(cfg.deepplussnap_replay_host, cfg.deepplussnap_replay_port);
            deepgapfill_server = std::make_unique<net::TcpServer>(cfg.deepgapfill_replay_host, cfg.deepgapfill_replay_port);
            topsgapfill_server = std::make_unique<net::TcpServer>(cfg.topsgapfill_replay_host, cfg.topsgapfill_replay_port);
            deepplusgapfill_server = std::make_unique<net::TcpServer>(cfg.deepplusgapfill_replay_host, cfg.deepplusgapfill_replay_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(from_store, from_exchangestate, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, from_operations, from_listing); });
        sim::Component store_thread("store", [&] { return store_component.step(); });
        sim::Component exchangestate_thread("exchangestate", [&] {
            bool worked = false;
            worked = to_exchangestate_sequencer.read([&](std::string_view message) { exchange_state_component.heard(message); }) || worked;
            worked = to_exchangestate_engine.read([&](std::string_view message) { exchange_state_component.heard(message); }) || worked;
            return worked;
        });
        sim::Component operations_thread("operations", [&] { return operations_component.step(); });
        sim::Component listing_thread("listing", [&] { return listing_component.step(); });
        sim::Component deep_thread("deep", [&] {
            const bool worked = to_deep.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) deep_rec.mark(*asked); deep_events.on_message(message); });
            // A feed that has published nothing for a second says its session is alive, or over.
            deep.idle();
            return worked;
        });
        sim::Component tops_thread("tops", [&] {
            const bool worked = to_tops.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) tops_rec.mark(*asked); tops_events.on_message(message); });
            // A feed that has published nothing for a second says its session is alive, or over.
            tops.idle();
            return worked;
        });
        sim::Component deepplus_thread("deepplus", [&] {
            const bool worked = to_deepplus.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) deepplus_rec.mark(*asked); deepplus_events.on_message(message); });
            // A feed that has published nothing for a second says its session is alive, or over.
            deepplus.idle();
            return worked;
        });
        sim::Component deepsnap_thread("deepsnap", [&] {
            bool worked = to_deepsnap.read([&](std::string_view message) { deepsnap.on_message(message.data(), message.size()); });
            if (deepsnap_server) worked = deepsnap_server->poll([&](int fd, std::string_view bytes) {
                deepsnap.on_bytes(deepsnap_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepsnap_sessions.find(fd); gone != deepsnap_sessions.end()) {
                    deepsnap.disconnect(gone->second);
                    deepsnap_sessions.erase(gone);
                }
            }, [&](int fd) { deepsnap_sessions.emplace(fd, deepsnap.connect([server = deepsnap_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            deepsnap.tick();
            for (auto session = deepsnap_sessions.begin(); session != deepsnap_sessions.end(); ) {
                if (!deepsnap.ended(session->second)) { ++session; continue; }
                if (deepsnap_server && !deepsnap_server->drained(session->first)) { ++session; continue; }
                if (deepsnap_server) deepsnap_server->close(session->first);
                deepsnap.disconnect(session->second);
                session = deepsnap_sessions.erase(session);
                worked = true;
            }
            return deepsnap.pump() || worked;
        });
        sim::Component topssnap_thread("topssnap", [&] {
            bool worked = to_topssnap.read([&](std::string_view message) { topssnap.on_message(message.data(), message.size()); });
            if (topssnap_server) worked = topssnap_server->poll([&](int fd, std::string_view bytes) {
                topssnap.on_bytes(topssnap_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = topssnap_sessions.find(fd); gone != topssnap_sessions.end()) {
                    topssnap.disconnect(gone->second);
                    topssnap_sessions.erase(gone);
                }
            }, [&](int fd) { topssnap_sessions.emplace(fd, topssnap.connect([server = topssnap_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            topssnap.tick();
            for (auto session = topssnap_sessions.begin(); session != topssnap_sessions.end(); ) {
                if (!topssnap.ended(session->second)) { ++session; continue; }
                if (topssnap_server && !topssnap_server->drained(session->first)) { ++session; continue; }
                if (topssnap_server) topssnap_server->close(session->first);
                topssnap.disconnect(session->second);
                session = topssnap_sessions.erase(session);
                worked = true;
            }
            return topssnap.pump() || worked;
        });
        sim::Component deepplussnap_thread("deepplussnap", [&] {
            bool worked = to_deepplussnap.read([&](std::string_view message) { deepplussnap.on_message(message.data(), message.size()); });
            if (deepplussnap_server) worked = deepplussnap_server->poll([&](int fd, std::string_view bytes) {
                deepplussnap.on_bytes(deepplussnap_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepplussnap_sessions.find(fd); gone != deepplussnap_sessions.end()) {
                    deepplussnap.disconnect(gone->second);
                    deepplussnap_sessions.erase(gone);
                }
            }, [&](int fd) { deepplussnap_sessions.emplace(fd, deepplussnap.connect([server = deepplussnap_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            deepplussnap.tick();
            for (auto session = deepplussnap_sessions.begin(); session != deepplussnap_sessions.end(); ) {
                if (!deepplussnap.ended(session->second)) { ++session; continue; }
                if (deepplussnap_server && !deepplussnap_server->drained(session->first)) { ++session; continue; }
                if (deepplussnap_server) deepplussnap_server->close(session->first);
                deepplussnap.disconnect(session->second);
                session = deepplussnap_sessions.erase(session);
                worked = true;
            }
            return deepplussnap.pump() || worked;
        });
        sim::Component deepgapfill_thread("deepgapfill", [&] {
            bool worked = to_deepgapfill.read([&](std::string_view message) { deepgapfill.on_message(message.data(), message.size()); });
            if (deepgapfill_server) worked = deepgapfill_server->poll([&](int fd, std::string_view bytes) {
                deepgapfill.on_bytes(deepgapfill_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepgapfill_sessions.find(fd); gone != deepgapfill_sessions.end()) {
                    deepgapfill.disconnect(gone->second);
                    deepgapfill_sessions.erase(gone);
                }
            }, [&](int fd) { deepgapfill_sessions.emplace(fd, deepgapfill.connect([server = deepgapfill_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            deepgapfill.tick();
            for (auto session = deepgapfill_sessions.begin(); session != deepgapfill_sessions.end(); ) {
                if (!deepgapfill.ended(session->second)) { ++session; continue; }
                if (deepgapfill_server && !deepgapfill_server->drained(session->first)) { ++session; continue; }
                if (deepgapfill_server) deepgapfill_server->close(session->first);
                deepgapfill.disconnect(session->second);
                session = deepgapfill_sessions.erase(session);
                worked = true;
            }
            return deepgapfill.pump() || worked;
        });
        sim::Component topsgapfill_thread("topsgapfill", [&] {
            bool worked = to_topsgapfill.read([&](std::string_view message) { topsgapfill.on_message(message.data(), message.size()); });
            if (topsgapfill_server) worked = topsgapfill_server->poll([&](int fd, std::string_view bytes) {
                topsgapfill.on_bytes(topsgapfill_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = topsgapfill_sessions.find(fd); gone != topsgapfill_sessions.end()) {
                    topsgapfill.disconnect(gone->second);
                    topsgapfill_sessions.erase(gone);
                }
            }, [&](int fd) { topsgapfill_sessions.emplace(fd, topsgapfill.connect([server = topsgapfill_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            topsgapfill.tick();
            for (auto session = topsgapfill_sessions.begin(); session != topsgapfill_sessions.end(); ) {
                if (!topsgapfill.ended(session->second)) { ++session; continue; }
                if (topsgapfill_server && !topsgapfill_server->drained(session->first)) { ++session; continue; }
                if (topsgapfill_server) topsgapfill_server->close(session->first);
                topsgapfill.disconnect(session->second);
                session = topsgapfill_sessions.erase(session);
                worked = true;
            }
            return topsgapfill.pump() || worked;
        });
        sim::Component deepplusgapfill_thread("deepplusgapfill", [&] {
            bool worked = to_deepplusgapfill.read([&](std::string_view message) { deepplusgapfill.on_message(message.data(), message.size()); });
            if (deepplusgapfill_server) worked = deepplusgapfill_server->poll([&](int fd, std::string_view bytes) {
                deepplusgapfill.on_bytes(deepplusgapfill_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepplusgapfill_sessions.find(fd); gone != deepplusgapfill_sessions.end()) {
                    deepplusgapfill.disconnect(gone->second);
                    deepplusgapfill_sessions.erase(gone);
                }
            }, [&](int fd) { deepplusgapfill_sessions.emplace(fd, deepplusgapfill.connect([server = deepplusgapfill_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            deepplusgapfill.tick();
            for (auto session = deepplusgapfill_sessions.begin(); session != deepplusgapfill_sessions.end(); ) {
                if (!deepplusgapfill.ended(session->second)) { ++session; continue; }
                if (deepplusgapfill_server && !deepplusgapfill_server->drained(session->first)) { ++session; continue; }
                if (deepplusgapfill_server) deepplusgapfill_server->close(session->first);
                deepplusgapfill.disconnect(session->second);
                session = deepplusgapfill_sessions.erase(session);
                worked = true;
            }
            return deepplusgapfill.pump() || worked;
        });
        sim::Component gatewaymakerbasic_thread("gatewaymakerbasic", [&] {
            bool worked = to_clients_gatewaymakerbasic.read([&](std::string_view message) { gatewaymakerbasic_events.on_message(message); });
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
            bool worked = to_clients_gatewaytakerbasic.read([&](std::string_view message) { gatewaytakerbasic_events.on_message(message); });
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

        engine_thread.start();
        sequencer_thread.start();
        store_thread.start();   // before the day and the gateways, though its sequencer puts every instrument first whatever starts first
        exchangestate_thread.start();   // its sequencers step nothing on until it says the day before back
        operations_thread.start();
        listing_thread.start();
        deep_thread.start();
        tops_thread.start();
        deepplus_thread.start();
        gatewaymakerbasic_thread.start();
        gatewaytakerbasic_thread.start();
        deepsnap_thread.start();
        topssnap_thread.start();
        deepplussnap_thread.start();
        deepgapfill_thread.start();
        topsgapfill_thread.start();
        deepplusgapfill_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_operations, &from_listing, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_deep, &to_tops, &to_deepplus, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_deepsnap, &to_topssnap, &to_deepplussnap, &to_deepgapfill, &to_topsgapfill, &to_deepplusgapfill }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &operations_thread, &listing_thread, &store_thread, &exchangestate_thread, &deep_thread, &tops_thread, &deepplus_thread, &makerbasic_thread, &takerbasic_thread, &deepsnap_thread, &topssnap_thread, &deepplussnap_thread, &deepgapfill_thread, &topsgapfill_thread, &deepplusgapfill_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                for (const auto& scheduled : decltype(sequencer_component)::Scheduling::schedule) {
                    if (!(tick == scheduled.tick)) continue;
                    sequencer_component.ask(scheduled);   // put in order on its next pass
                    settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_operations, &from_listing, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_deep, &to_tops, &to_deepplus, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_deepsnap, &to_topssnap, &to_deepplussnap, &to_deepgapfill, &to_topsgapfill, &to_deepplusgapfill }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &operations_thread, &listing_thread, &store_thread, &exchangestate_thread, &deep_thread, &tops_thread, &deepplus_thread, &makerbasic_thread, &takerbasic_thread, &deepsnap_thread, &topssnap_thread, &deepplussnap_thread, &deepgapfill_thread, &topsgapfill_thread, &deepplusgapfill_thread }, std::chrono::milliseconds(5000)) && settled;
                }
                sequencer_component.indicate();
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_operations, &from_listing, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_deep, &to_tops, &to_deepplus, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_deepsnap, &to_topssnap, &to_deepplussnap, &to_deepgapfill, &to_topsgapfill, &to_deepplusgapfill }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &operations_thread, &listing_thread, &store_thread, &exchangestate_thread, &deep_thread, &tops_thread, &deepplus_thread, &makerbasic_thread, &takerbasic_thread, &deepsnap_thread, &topssnap_thread, &deepplussnap_thread, &deepgapfill_thread, &topsgapfill_thread, &deepplusgapfill_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_operations, &from_listing, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_deep, &to_tops, &to_deepplus, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_deepsnap, &to_topssnap, &to_deepplussnap, &to_deepgapfill, &to_topsgapfill, &to_deepplusgapfill }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &operations_thread, &listing_thread, &store_thread, &exchangestate_thread, &deep_thread, &tops_thread, &deepplus_thread, &makerbasic_thread, &takerbasic_thread, &deepsnap_thread, &topssnap_thread, &deepplussnap_thread, &deepgapfill_thread, &topsgapfill_thread, &deepplusgapfill_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_operations, &from_listing, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_deep, &to_tops, &to_deepplus, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_deepsnap, &to_topssnap, &to_deepplussnap, &to_deepgapfill, &to_topsgapfill, &to_deepplusgapfill }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &operations_thread, &listing_thread, &store_thread, &exchangestate_thread, &deep_thread, &tops_thread, &deepplus_thread, &makerbasic_thread, &takerbasic_thread, &deepsnap_thread, &topssnap_thread, &deepplussnap_thread, &deepgapfill_thread, &topsgapfill_thread, &deepplusgapfill_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            for (const auto& scheduled : decltype(sequencer_component)::Scheduling::schedule) {
                if (!(scheduled.tick >= 20)) continue;
                sequencer_component.ask(scheduled);   // put in order on its next pass
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_operations, &from_listing, &sequencer_component.asks(), &from_store, &to_exchangestate_sequencer, &to_exchangestate_engine, &from_exchangestate, &to_deep, &to_tops, &to_deepplus, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_deepsnap, &to_topssnap, &to_deepplussnap, &to_deepgapfill, &to_topsgapfill, &to_deepplusgapfill }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &operations_thread, &listing_thread, &store_thread, &exchangestate_thread, &deep_thread, &tops_thread, &deepplus_thread, &makerbasic_thread, &takerbasic_thread, &deepsnap_thread, &topssnap_thread, &deepplussnap_thread, &deepgapfill_thread, &topsgapfill_thread, &deepplusgapfill_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("iex-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("iex-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            while (serving.load(std::memory_order_acquire))
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::puts("iex-simulator: stopping");
        }

        // Stop in producer order. Each link a component reads is closed once it has stopped: nothing
        // reads it again, so a component still writing to it - the gateway answering a trader that
        // has gone - stops waiting for room, and is free to stop in its turn.
        makerbasic_thread.stop();
        to_makerbasic.close();
        takerbasic_thread.stop();
        to_takerbasic.close();
        gatewaymakerbasic_thread.stop();
        to_clients_gatewaymakerbasic.close();
        from_makerbasic.close();
        gatewaytakerbasic_thread.stop();
        to_clients_gatewaytakerbasic.close();
        from_takerbasic.close();
        operations_thread.stop();
        listing_thread.stop();
        store_thread.stop();
        exchangestate_thread.stop();
        to_exchangestate_sequencer.close();
        to_exchangestate_engine.close();
        sequencer_thread.stop();
        from_store.close();
        from_exchangestate.close();
        to_sequencer_gatewaymakerbasic.close();
        to_sequencer_gatewaytakerbasic.close();
        from_operations.close();
        from_listing.close();
        engine_thread.stop();
        sequenced.close();
        deep_thread.stop();
        to_deep.close();
        tops_thread.stop();
        to_tops.close();
        deepplus_thread.stop();
        to_deepplus.close();
        deepsnap_thread.stop();
        to_deepsnap.close();
        topssnap_thread.stop();
        to_topssnap.close();
        deepplussnap_thread.stop();
        to_deepplussnap.close();
        deepgapfill_thread.stop();
        to_deepgapfill.close();
        topsgapfill_thread.stop();
        to_topsgapfill.close();
        deepplusgapfill_thread.stop();
        to_deepplusgapfill.close();

        // DeepSnap self-check: a client asks for the latest snapshot, and is served it whole; one asking past the last message is refused.
        {
            struct watcher {
                std::uint64_t length = 0, messages = 0, number = 0;
                long long reason = 0;
                bool was_started = false, was_refused = false, was_ended = false;
                std::string served;   // every frame, as it was sent
                void refused(long long why, std::string_view frame) { was_refused = true; reason = why; served.append(frame); }
                void started(std::uint64_t whole, std::string_view frame) { was_started = true; length = whole; served.append(frame); }
                void message(std::string_view frame) { ++messages; served.append(frame); }
                void ended(std::uint64_t said, std::string_view frame) { was_ended = true; number = said; served.append(frame); }
            };
            auto ask = [&](std::uint64_t minimum) {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { deepsnap.on_bytes(session, b, n); };
                sim::replay::deepsnap::snap::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = deepsnap.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(deepsnap.stream(), minimum);
                deepsnap.pump();
                deepsnap.disconnect(session);
                return watched;
            };
            const auto latest = ask(0);
            const auto past = ask(deepsnap.seen() + 1);
            if (std::FILE* out = std::fopen("recordings/marketdata/DeepSnap.snapshot", "wb")) { std::fwrite(latest.served.data(), 1, latest.served.size(), out); std::fclose(out); }
            std::printf("iex-simulator: DeepSnap served %llu messages in %zu bytes (its Start says %llu)%s, its End saying %llu of %llu published; asked past the last, %s\n",
                        (unsigned long long)latest.messages, latest.served.size(), (unsigned long long)latest.length, latest.was_ended ? "" : " (no End)",
                        (unsigned long long)latest.number, (unsigned long long)deepsnap.seen(), past.was_refused ? "refused" : "not refused");
        }
        // TopsSnap self-check: a client asks for the latest snapshot, and is served it whole; one asking past the last message is refused.
        {
            struct watcher {
                std::uint64_t length = 0, messages = 0, number = 0;
                long long reason = 0;
                bool was_started = false, was_refused = false, was_ended = false;
                std::string served;   // every frame, as it was sent
                void refused(long long why, std::string_view frame) { was_refused = true; reason = why; served.append(frame); }
                void started(std::uint64_t whole, std::string_view frame) { was_started = true; length = whole; served.append(frame); }
                void message(std::string_view frame) { ++messages; served.append(frame); }
                void ended(std::uint64_t said, std::string_view frame) { was_ended = true; number = said; served.append(frame); }
            };
            auto ask = [&](std::uint64_t minimum) {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { topssnap.on_bytes(session, b, n); };
                sim::replay::topssnap::snap::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = topssnap.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(topssnap.stream(), minimum);
                topssnap.pump();
                topssnap.disconnect(session);
                return watched;
            };
            const auto latest = ask(0);
            const auto past = ask(topssnap.seen() + 1);
            if (std::FILE* out = std::fopen("recordings/marketdata/TopsSnap.snapshot", "wb")) { std::fwrite(latest.served.data(), 1, latest.served.size(), out); std::fclose(out); }
            std::printf("iex-simulator: TopsSnap served %llu messages in %zu bytes (its Start says %llu)%s, its End saying %llu of %llu published; asked past the last, %s\n",
                        (unsigned long long)latest.messages, latest.served.size(), (unsigned long long)latest.length, latest.was_ended ? "" : " (no End)",
                        (unsigned long long)latest.number, (unsigned long long)topssnap.seen(), past.was_refused ? "refused" : "not refused");
        }
        // DeepPlusSnap self-check: a client asks for the latest snapshot, and is served it whole; one asking past the last message is refused.
        {
            struct watcher {
                std::uint64_t length = 0, messages = 0, number = 0;
                long long reason = 0;
                bool was_started = false, was_refused = false, was_ended = false;
                std::string served;   // every frame, as it was sent
                void refused(long long why, std::string_view frame) { was_refused = true; reason = why; served.append(frame); }
                void started(std::uint64_t whole, std::string_view frame) { was_started = true; length = whole; served.append(frame); }
                void message(std::string_view frame) { ++messages; served.append(frame); }
                void ended(std::uint64_t said, std::string_view frame) { was_ended = true; number = said; served.append(frame); }
            };
            auto ask = [&](std::uint64_t minimum) {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { deepplussnap.on_bytes(session, b, n); };
                sim::replay::deepplussnap::snap::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = deepplussnap.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(deepplussnap.stream(), minimum);
                deepplussnap.pump();
                deepplussnap.disconnect(session);
                return watched;
            };
            const auto latest = ask(0);
            const auto past = ask(deepplussnap.seen() + 1);
            if (std::FILE* out = std::fopen("recordings/marketdata/DeepPlusSnap.snapshot", "wb")) { std::fwrite(latest.served.data(), 1, latest.served.size(), out); std::fclose(out); }
            std::printf("iex-simulator: DeepPlusSnap served %llu messages in %zu bytes (its Start says %llu)%s, its End saying %llu of %llu published; asked past the last, %s\n",
                        (unsigned long long)latest.messages, latest.served.size(), (unsigned long long)latest.length, latest.was_ended ? "" : " (no End)",
                        (unsigned long long)latest.number, (unsigned long long)deepplussnap.seen(), past.was_refused ? "refused" : "not refused");
        }
        // DeepGapFill self-check: a client asks for every message published, and is sent them in order; one asking from 0 is refused.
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
            auto ask = [&](std::uint64_t from, std::uint64_t to) {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { deepgapfill.on_bytes(session, b, n); };
                sim::replay::deepgapfill::gapfill::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = deepgapfill.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(deepgapfill.stream(), { { from, to } });
                while (deepgapfill.pump()) {}
                const bool ended = deepgapfill.ended(session);
                deepgapfill.disconnect(session);
                return std::pair{ watched, ended };
            };
            const auto [all, closed] = ask(1, deepgapfill.seen());
            const auto [refused, ended] = ask(0, 1);
            std::printf("iex-simulator: DeepGapFill sent %llu messages in %llu packets%s of the %llu published, %s; asked from 0, %s\n",
                        (unsigned long long)all.messages, (unsigned long long)all.packets, all.ordered ? " in order" : " out of order", (unsigned long long)deepgapfill.seen(),
                        closed ? "its session over" : "its session still open", ended && refused.packets == 0 ? "refused" : "not refused");
        }
        // TopsGapFill self-check: a client asks for every message published, and is sent them in order; one asking from 0 is refused.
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
            auto ask = [&](std::uint64_t from, std::uint64_t to) {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { topsgapfill.on_bytes(session, b, n); };
                sim::replay::topsgapfill::gapfill::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = topsgapfill.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(topsgapfill.stream(), { { from, to } });
                while (topsgapfill.pump()) {}
                const bool ended = topsgapfill.ended(session);
                topsgapfill.disconnect(session);
                return std::pair{ watched, ended };
            };
            const auto [all, closed] = ask(1, topsgapfill.seen());
            const auto [refused, ended] = ask(0, 1);
            std::printf("iex-simulator: TopsGapFill sent %llu messages in %llu packets%s of the %llu published, %s; asked from 0, %s\n",
                        (unsigned long long)all.messages, (unsigned long long)all.packets, all.ordered ? " in order" : " out of order", (unsigned long long)topsgapfill.seen(),
                        closed ? "its session over" : "its session still open", ended && refused.packets == 0 ? "refused" : "not refused");
        }
        // DeepPlusGapFill self-check: a client asks for every message published, and is sent them in order; one asking from 0 is refused.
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
            auto ask = [&](std::uint64_t from, std::uint64_t to) {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { deepplusgapfill.on_bytes(session, b, n); };
                sim::replay::deepplusgapfill::gapfill::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = deepplusgapfill.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(deepplusgapfill.stream(), { { from, to } });
                while (deepplusgapfill.pump()) {}
                const bool ended = deepplusgapfill.ended(session);
                deepplusgapfill.disconnect(session);
                return std::pair{ watched, ended };
            };
            const auto [all, closed] = ask(1, deepplusgapfill.seen());
            const auto [refused, ended] = ask(0, 1);
            std::printf("iex-simulator: DeepPlusGapFill sent %llu messages in %llu packets%s of the %llu published, %s; asked from 0, %s\n",
                        (unsigned long long)all.messages, (unsigned long long)all.packets, all.ordered ? " in order" : " out of order", (unsigned long long)deepplusgapfill.seen(),
                        closed ? "its session over" : "its session still open", ended && refused.packets == 0 ? "refused" : "not refused");
        }

        std::printf("iex-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, IEXTradeBust=%llu, OrderCancelReject=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? makerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().ExecutionReport,
            (unsigned long long)makerbasic.answers().IEXTradeBust,
            (unsigned long long)makerbasic.answers().OrderCancelReject);
        std::printf("iex-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, IEXTradeBust=%llu, OrderCancelReject=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? takerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().ExecutionReport,
            (unsigned long long)takerbasic.answers().IEXTradeBust,
            (unsigned long long)takerbasic.answers().OrderCancelReject);
        std::printf("iex-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
