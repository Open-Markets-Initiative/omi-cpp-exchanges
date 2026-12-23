#pragma once

// Generated Cme Globex Complete simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(Cme iLink3)--> [gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [equity] Equity market data
// [engine] --(ipc)--> [equityoptions] EquityOptions market data
// [engine] --(ipc)--> [rates] Rates market data
// [engine] --(ipc)--> [rateoptions] RateOptions market data
// [engine] --(ipc)--> [fxfutures] FxFutures market data
// [engine] --(ipc)--> [commodityfutures] CommodityFutures market data
// [engine] --(ipc)--> [equityfutures318] EquityFutures318 market data
// [engine] --(ipc)--> [equityoptions319] EquityOptions319 market data
// [engine] --(ipc)--> [fxoptions] FxOptions market data
// [engine] --(ipc)--> [channel324] Channel324 market data
// [engine] --(ipc)--> [eventbasedcontracts] EventBasedContracts market data
// [engine] --(ipc)--> [eventcontractsii] EventContractsIi market data
// [engine] --(ipc)--> [cbotcommodityfutures] CbotCommodityFutures market data
// [engine] --(ipc)--> [cbotcommodityoptions] CbotCommodityOptions market data
// [engine] --(ipc)--> [cbotinterestratefutures] CbotInterestRateFutures market data
// [engine] --(ipc)--> [cbotinterestrateoptions] CbotInterestRateOptions market data
// [engine] --(ipc)--> [cbotinterestratefuturesii] CbotInterestRateFuturesIi market data
// [engine] --(ipc)--> [channel352] Channel352 market data
// [engine] --(ipc)--> [channel353] Channel353 market data
// [engine] --(ipc)--> [comexoptions] ComexOptions market data
// [engine] --(ipc)--> [nymexcrudeandcruderefinedfutures] NymexCrudeAndCrudeRefinedFutures market data
// [engine] --(ipc)--> [nymexcrudeandcruderefinedoptions] NymexCrudeAndCrudeRefinedOptions market data
// [engine] --(ipc)--> [nymexnatgasandothernoncrudeenergyfutures] NymexNatGasAndOtherNonCrudeEnergyFutures market data
// [engine] --(ipc)--> [bmdfutures] BmdFutures market data
// [engine] --(ipc)--> [equityoptions323] EquityOptions323 market data
// [engine] --(ipc)--> [cbotequityindexfutures] CbotEquityIndexFutures market data

#include "protocols/orderentry/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/equity/PacketPublisher.hpp"
#include "protocols/marketdata/equity/Mdp3Feed.hpp"
#include "protocols/marketdata/equity/Mdp3Definitions.hpp"
#include "protocols/marketdata/equityoptions/PacketPublisher.hpp"
#include "protocols/marketdata/equityoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/equityoptions/Mdp3Definitions.hpp"
#include "protocols/marketdata/rates/PacketPublisher.hpp"
#include "protocols/marketdata/rates/Mdp3Feed.hpp"
#include "protocols/marketdata/rates/Mdp3Definitions.hpp"
#include "protocols/marketdata/rateoptions/PacketPublisher.hpp"
#include "protocols/marketdata/rateoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/rateoptions/Mdp3Definitions.hpp"
#include "protocols/marketdata/fxfutures/PacketPublisher.hpp"
#include "protocols/marketdata/fxfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/fxfutures/Mdp3Definitions.hpp"
#include "protocols/marketdata/commodityfutures/PacketPublisher.hpp"
#include "protocols/marketdata/commodityfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/commodityfutures/Mdp3Definitions.hpp"
#include "protocols/marketdata/equityfutures318/PacketPublisher.hpp"
#include "protocols/marketdata/equityfutures318/Mdp3Feed.hpp"
#include "protocols/marketdata/equityfutures318/Mdp3Definitions.hpp"
#include "protocols/marketdata/equityoptions319/PacketPublisher.hpp"
#include "protocols/marketdata/equityoptions319/Mdp3Feed.hpp"
#include "protocols/marketdata/equityoptions319/Mdp3Definitions.hpp"
#include "protocols/marketdata/fxoptions/PacketPublisher.hpp"
#include "protocols/marketdata/fxoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/fxoptions/Mdp3Definitions.hpp"
#include "protocols/marketdata/channel324/PacketPublisher.hpp"
#include "protocols/marketdata/channel324/Mdp3Feed.hpp"
#include "protocols/marketdata/channel324/Mdp3Definitions.hpp"
#include "protocols/marketdata/eventbasedcontracts/PacketPublisher.hpp"
#include "protocols/marketdata/eventbasedcontracts/Mdp3Feed.hpp"
#include "protocols/marketdata/eventbasedcontracts/Mdp3Definitions.hpp"
#include "protocols/marketdata/eventcontractsii/PacketPublisher.hpp"
#include "protocols/marketdata/eventcontractsii/Mdp3Feed.hpp"
#include "protocols/marketdata/eventcontractsii/Mdp3Definitions.hpp"
#include "protocols/marketdata/cbotcommodityfutures/PacketPublisher.hpp"
#include "protocols/marketdata/cbotcommodityfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotcommodityfutures/Mdp3Definitions.hpp"
#include "protocols/marketdata/cbotcommodityoptions/PacketPublisher.hpp"
#include "protocols/marketdata/cbotcommodityoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotcommodityoptions/Mdp3Definitions.hpp"
#include "protocols/marketdata/cbotinterestratefutures/PacketPublisher.hpp"
#include "protocols/marketdata/cbotinterestratefutures/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotinterestratefutures/Mdp3Definitions.hpp"
#include "protocols/marketdata/cbotinterestrateoptions/PacketPublisher.hpp"
#include "protocols/marketdata/cbotinterestrateoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotinterestrateoptions/Mdp3Definitions.hpp"
#include "protocols/marketdata/cbotinterestratefuturesii/PacketPublisher.hpp"
#include "protocols/marketdata/cbotinterestratefuturesii/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotinterestratefuturesii/Mdp3Definitions.hpp"
#include "protocols/marketdata/channel352/PacketPublisher.hpp"
#include "protocols/marketdata/channel352/Mdp3Feed.hpp"
#include "protocols/marketdata/channel352/Mdp3Definitions.hpp"
#include "protocols/marketdata/channel353/PacketPublisher.hpp"
#include "protocols/marketdata/channel353/Mdp3Feed.hpp"
#include "protocols/marketdata/channel353/Mdp3Definitions.hpp"
#include "protocols/marketdata/comexoptions/PacketPublisher.hpp"
#include "protocols/marketdata/comexoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/comexoptions/Mdp3Definitions.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedfutures/PacketPublisher.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedfutures/Mdp3Definitions.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedoptions/PacketPublisher.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedoptions/Mdp3Definitions.hpp"
#include "protocols/marketdata/nymexnatgasandothernoncrudeenergyfutures/PacketPublisher.hpp"
#include "protocols/marketdata/nymexnatgasandothernoncrudeenergyfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/nymexnatgasandothernoncrudeenergyfutures/Mdp3Definitions.hpp"
#include "protocols/marketdata/bmdfutures/PacketPublisher.hpp"
#include "protocols/marketdata/bmdfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/bmdfutures/Mdp3Definitions.hpp"
#include "protocols/marketdata/equityoptions323/PacketPublisher.hpp"
#include "protocols/marketdata/equityoptions323/Mdp3Feed.hpp"
#include "protocols/marketdata/equityoptions323/Mdp3Definitions.hpp"
#include "protocols/marketdata/cbotequityindexfutures/PacketPublisher.hpp"
#include "protocols/marketdata/cbotequityindexfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotequityindexfutures/Mdp3Definitions.hpp"
#include "run/Components.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "day/Day.hpp"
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

        std::puts("cme-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  board64's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway64_port);
        std::printf("  order-entry  %s:%u  board54's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway54_port);
        std::printf("  order-entry  %s:%u  board50's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway50_port);
        std::printf("  order-entry  %s:%u  board82's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway82_port);
        std::printf("  order-entry  %s:%u  board52's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway52_port);
        std::printf("  order-entry  %s:%u  board56's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway56_port);
        std::printf("  order-entry  %s:%u  board58's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway58_port);
        std::printf("  order-entry  %s:%u  board60's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway60_port);
        std::printf("  order-entry  %s:%u  board61's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway61_port);
        std::printf("  order-entry  %s:%u  board62's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway62_port);
        std::printf("  order-entry  %s:%u  board68's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway68_port);
        std::printf("  order-entry  %s:%u  board70's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway70_port);
        std::printf("  order-entry  %s:%u  board71's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway71_port);
        std::printf("  order-entry  %s:%u  board72's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway72_port);
        std::printf("  order-entry  %s:%u  board74's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway74_port);
        std::printf("  order-entry  %s:%u  board76's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway76_port);
        std::printf("  order-entry  %s:%u  board78's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway78_port);
        std::printf("  order-entry  %s:%u  board80's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway80_port);
        std::printf("  order-entry  %s:%u  board84's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway84_port);
        std::printf("  order-entry  %s:%u  board88's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway88_port);
        std::printf("  order-entry  %s:%u  board90's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway90_port);
        std::printf("  order-entry  %s:%u  every engine's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayconvenience_port);
        std::printf("  feed Equity    %s:%u\n", cfg.equity_feed.host.c_str(), (unsigned)cfg.equity_feed.port);
        std::printf("  feed EquityOptions %s:%u\n", cfg.equityoptions_feed.host.c_str(), (unsigned)cfg.equityoptions_feed.port);
        std::printf("  feed Rates     %s:%u\n", cfg.rates_feed.host.c_str(), (unsigned)cfg.rates_feed.port);
        std::printf("  feed RateOptions %s:%u\n", cfg.rateoptions_feed.host.c_str(), (unsigned)cfg.rateoptions_feed.port);
        std::printf("  feed FxFutures %s:%u\n", cfg.fxfutures_feed.host.c_str(), (unsigned)cfg.fxfutures_feed.port);
        std::printf("  feed CommodityFutures %s:%u\n", cfg.commodityfutures_feed.host.c_str(), (unsigned)cfg.commodityfutures_feed.port);
        std::printf("  feed EquityFutures318 %s:%u\n", cfg.equityfutures318_feed.host.c_str(), (unsigned)cfg.equityfutures318_feed.port);
        std::printf("  feed EquityOptions319 %s:%u\n", cfg.equityoptions319_feed.host.c_str(), (unsigned)cfg.equityoptions319_feed.port);
        std::printf("  feed FxOptions %s:%u\n", cfg.fxoptions_feed.host.c_str(), (unsigned)cfg.fxoptions_feed.port);
        std::printf("  feed Channel324 %s:%u\n", cfg.channel324_feed.host.c_str(), (unsigned)cfg.channel324_feed.port);
        std::printf("  feed EventBasedContracts %s:%u\n", cfg.eventbasedcontracts_feed.host.c_str(), (unsigned)cfg.eventbasedcontracts_feed.port);
        std::printf("  feed EventContractsIi %s:%u\n", cfg.eventcontractsii_feed.host.c_str(), (unsigned)cfg.eventcontractsii_feed.port);
        std::printf("  feed CbotCommodityFutures %s:%u\n", cfg.cbotcommodityfutures_feed.host.c_str(), (unsigned)cfg.cbotcommodityfutures_feed.port);
        std::printf("  feed CbotCommodityOptions %s:%u\n", cfg.cbotcommodityoptions_feed.host.c_str(), (unsigned)cfg.cbotcommodityoptions_feed.port);
        std::printf("  feed CbotInterestRateFutures %s:%u\n", cfg.cbotinterestratefutures_feed.host.c_str(), (unsigned)cfg.cbotinterestratefutures_feed.port);
        std::printf("  feed CbotInterestRateOptions %s:%u\n", cfg.cbotinterestrateoptions_feed.host.c_str(), (unsigned)cfg.cbotinterestrateoptions_feed.port);
        std::printf("  feed CbotInterestRateFuturesIi %s:%u\n", cfg.cbotinterestratefuturesii_feed.host.c_str(), (unsigned)cfg.cbotinterestratefuturesii_feed.port);
        std::printf("  feed Channel352 %s:%u\n", cfg.channel352_feed.host.c_str(), (unsigned)cfg.channel352_feed.port);
        std::printf("  feed Channel353 %s:%u\n", cfg.channel353_feed.host.c_str(), (unsigned)cfg.channel353_feed.port);
        std::printf("  feed ComexOptions %s:%u\n", cfg.comexoptions_feed.host.c_str(), (unsigned)cfg.comexoptions_feed.port);
        std::printf("  feed NymexCrudeAndCrudeRefinedFutures %s:%u\n", cfg.nymexcrudeandcruderefinedfutures_feed.host.c_str(), (unsigned)cfg.nymexcrudeandcruderefinedfutures_feed.port);
        std::printf("  feed NymexCrudeAndCrudeRefinedOptions %s:%u\n", cfg.nymexcrudeandcruderefinedoptions_feed.host.c_str(), (unsigned)cfg.nymexcrudeandcruderefinedoptions_feed.port);
        std::printf("  feed NymexNatGasAndOtherNonCrudeEnergyFutures %s:%u\n", cfg.nymexnatgasandothernoncrudeenergyfutures_feed.host.c_str(), (unsigned)cfg.nymexnatgasandothernoncrudeenergyfutures_feed.port);
        std::printf("  feed BmdFutures %s:%u\n", cfg.bmdfutures_feed.host.c_str(), (unsigned)cfg.bmdfutures_feed.port);
        std::printf("  feed EquityOptions323 %s:%u\n", cfg.equityoptions323_feed.host.c_str(), (unsigned)cfg.equityoptions323_feed.port);
        std::printf("  feed CbotEquityIndexFutures %s:%u\n", cfg.cbotequityindexfutures_feed.host.c_str(), (unsigned)cfg.cbotequityindexfutures_feed.port);
        std::printf("  recording    dir=%s order-entry-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog equity_rec("recordings/marketdata/Equity.dat");
        net::UdpMulticastPublisher equity_mc(cfg.equity_feed.host, cfg.equity_feed.port);
        sim::equity::PacketPublisher equity("", [&](const char* s, std::size_t n) { equity_rec(s, n); equity_mc(s, n); });
        sim::equity::Mdp3Feed<decltype(equity)> equity_book(equity);
        const auto equity_publishes = [](std::int64_t security) { return security == 10252; };
        const auto equity_announces = [](std::string_view group) { return group == "ES"; };
        sim::MarketDataLog equity_looped_rec("recordings/marketdata/EquityDefinitions.dat");
        net::UdpMulticastPublisher equity_looped_mc(cfg.equity_definitions.host, cfg.equity_definitions.port);
        sim::equity::PacketPublisher equity_looped("", [&](const char* s, std::size_t n) { equity_looped_rec(s, n); equity_looped_mc(s, n); });
        sim::equity::Mdp3Definitions<decltype(equity_looped)> equity_definitions(equity_looped);
        equity_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equity_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equity_looped.last_packet() / 20);
        sim::equity::Mdp3Definitions<decltype(equity)> equity_startup(equity);
        equity_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equity_recovery_rec("recordings/marketdata/EquityRecovery.dat");
        net::UdpMulticastPublisher equity_recovery_mc(cfg.equity_recovery.host, cfg.equity_recovery.port);
        sim::equity::PacketPublisher equity_recovery("", [&](const char* s, std::size_t n) { equity_recovery_rec(s, n); equity_recovery_mc(s, n); });
        auto equity_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog equityoptions_rec("recordings/marketdata/EquityOptions.dat");
        net::UdpMulticastPublisher equityoptions_mc(cfg.equityoptions_feed.host, cfg.equityoptions_feed.port);
        sim::equityoptions::PacketPublisher equityoptions("", [&](const char* s, std::size_t n) { equityoptions_rec(s, n); equityoptions_mc(s, n); });
        sim::equityoptions::Mdp3Feed<decltype(equityoptions)> equityoptions_book(equityoptions);
        const auto equityoptions_publishes = [](std::int64_t security) { return security == 42301262; };
        const auto equityoptions_announces = [](std::string_view group) { return group == "EW"; };
        sim::MarketDataLog equityoptions_looped_rec("recordings/marketdata/EquityOptionsDefinitions.dat");
        net::UdpMulticastPublisher equityoptions_looped_mc(cfg.equityoptions_definitions.host, cfg.equityoptions_definitions.port);
        sim::equityoptions::PacketPublisher equityoptions_looped("", [&](const char* s, std::size_t n) { equityoptions_looped_rec(s, n); equityoptions_looped_mc(s, n); });
        sim::equityoptions::Mdp3Definitions<decltype(equityoptions_looped)> equityoptions_definitions(equityoptions_looped);
        equityoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions_looped.last_packet() / 500);
        sim::equityoptions::Mdp3Definitions<decltype(equityoptions)> equityoptions_startup(equityoptions);
        equityoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equityoptions_recovery_rec("recordings/marketdata/EquityOptionsRecovery.dat");
        net::UdpMulticastPublisher equityoptions_recovery_mc(cfg.equityoptions_recovery.host, cfg.equityoptions_recovery.port);
        sim::equityoptions::PacketPublisher equityoptions_recovery("", [&](const char* s, std::size_t n) { equityoptions_recovery_rec(s, n); equityoptions_recovery_mc(s, n); });
        auto equityoptions_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog rates_rec("recordings/marketdata/Rates.dat");
        net::UdpMulticastPublisher rates_mc(cfg.rates_feed.host, cfg.rates_feed.port);
        sim::rates::PacketPublisher rates("", [&](const char* s, std::size_t n) { rates_rec(s, n); rates_mc(s, n); });
        sim::rates::Mdp3Feed<decltype(rates)> rates_book(rates);
        const auto rates_publishes = [](std::int64_t security) { return security == 254052 || security == 29807; };
        const auto rates_announces = [](std::string_view group) { return group == "SS"; };
        sim::MarketDataLog rates_looped_rec("recordings/marketdata/RatesDefinitions.dat");
        net::UdpMulticastPublisher rates_looped_mc(cfg.rates_definitions.host, cfg.rates_definitions.port);
        sim::rates::PacketPublisher rates_looped("", [&](const char* s, std::size_t n) { rates_looped_rec(s, n); rates_looped_mc(s, n); });
        sim::rates::Mdp3Definitions<decltype(rates_looped)> rates_definitions(rates_looped);
        rates_definitions.replay();   // the loop a client joining late learns every instrument from
        auto rates_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rates_looped.last_packet() / 100);
        sim::rates::Mdp3Definitions<decltype(rates)> rates_startup(rates);
        rates_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog rates_recovery_rec("recordings/marketdata/RatesRecovery.dat");
        net::UdpMulticastPublisher rates_recovery_mc(cfg.rates_recovery.host, cfg.rates_recovery.port);
        sim::rates::PacketPublisher rates_recovery("", [&](const char* s, std::size_t n) { rates_recovery_rec(s, n); rates_recovery_mc(s, n); });
        auto rates_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog rateoptions_rec("recordings/marketdata/RateOptions.dat");
        net::UdpMulticastPublisher rateoptions_mc(cfg.rateoptions_feed.host, cfg.rateoptions_feed.port);
        sim::rateoptions::PacketPublisher rateoptions("", [&](const char* s, std::size_t n) { rateoptions_rec(s, n); rateoptions_mc(s, n); });
        sim::rateoptions::Mdp3Feed<decltype(rateoptions)> rateoptions_book(rateoptions);
        const auto rateoptions_publishes = [](std::int64_t security) { return security == 543860; };
        const auto rateoptions_announces = [](std::string_view group) { return group == "JE"; };
        sim::MarketDataLog rateoptions_looped_rec("recordings/marketdata/RateOptionsDefinitions.dat");
        net::UdpMulticastPublisher rateoptions_looped_mc(cfg.rateoptions_definitions.host, cfg.rateoptions_definitions.port);
        sim::rateoptions::PacketPublisher rateoptions_looped("", [&](const char* s, std::size_t n) { rateoptions_looped_rec(s, n); rateoptions_looped_mc(s, n); });
        sim::rateoptions::Mdp3Definitions<decltype(rateoptions_looped)> rateoptions_definitions(rateoptions_looped);
        rateoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto rateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rateoptions_looped.last_packet() / 500);
        sim::rateoptions::Mdp3Definitions<decltype(rateoptions)> rateoptions_startup(rateoptions);
        rateoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog rateoptions_recovery_rec("recordings/marketdata/RateOptionsRecovery.dat");
        net::UdpMulticastPublisher rateoptions_recovery_mc(cfg.rateoptions_recovery.host, cfg.rateoptions_recovery.port);
        sim::rateoptions::PacketPublisher rateoptions_recovery("", [&](const char* s, std::size_t n) { rateoptions_recovery_rec(s, n); rateoptions_recovery_mc(s, n); });
        auto rateoptions_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog fxfutures_rec("recordings/marketdata/FxFutures.dat");
        net::UdpMulticastPublisher fxfutures_mc(cfg.fxfutures_feed.host, cfg.fxfutures_feed.port);
        sim::fxfutures::PacketPublisher fxfutures("", [&](const char* s, std::size_t n) { fxfutures_rec(s, n); fxfutures_mc(s, n); });
        sim::fxfutures::Mdp3Feed<decltype(fxfutures)> fxfutures_book(fxfutures);
        const auto fxfutures_publishes = [](std::int64_t security) { return security == 37056 || security == 255498 || security == 42009092; };
        const auto fxfutures_announces = [](std::string_view group) { return group == "6S" || group == "6L" || group == "01"; };
        sim::MarketDataLog fxfutures_looped_rec("recordings/marketdata/FxFuturesDefinitions.dat");
        net::UdpMulticastPublisher fxfutures_looped_mc(cfg.fxfutures_definitions.host, cfg.fxfutures_definitions.port);
        sim::fxfutures::PacketPublisher fxfutures_looped("", [&](const char* s, std::size_t n) { fxfutures_looped_rec(s, n); fxfutures_looped_mc(s, n); });
        sim::fxfutures::Mdp3Definitions<decltype(fxfutures_looped)> fxfutures_definitions(fxfutures_looped);
        fxfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto fxfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxfutures_looped.last_packet() / 100);
        sim::fxfutures::Mdp3Definitions<decltype(fxfutures)> fxfutures_startup(fxfutures);
        fxfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog fxfutures_recovery_rec("recordings/marketdata/FxFuturesRecovery.dat");
        net::UdpMulticastPublisher fxfutures_recovery_mc(cfg.fxfutures_recovery.host, cfg.fxfutures_recovery.port);
        sim::fxfutures::PacketPublisher fxfutures_recovery("", [&](const char* s, std::size_t n) { fxfutures_recovery_rec(s, n); fxfutures_recovery_mc(s, n); });
        auto fxfutures_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog commodityfutures_rec("recordings/marketdata/CommodityFutures.dat");
        net::UdpMulticastPublisher commodityfutures_mc(cfg.commodityfutures_feed.host, cfg.commodityfutures_feed.port);
        sim::commodityfutures::PacketPublisher commodityfutures("", [&](const char* s, std::size_t n) { commodityfutures_rec(s, n); commodityfutures_mc(s, n); });
        sim::commodityfutures::Mdp3Feed<decltype(commodityfutures)> commodityfutures_book(commodityfutures);
        const auto commodityfutures_publishes = [](std::int64_t security) { return security == 705041 || security == 42211895 || security == 42006429; };
        const auto commodityfutures_announces = [](std::string_view group) { return group == "UC" || group == "CB" || group == "HW"; };
        sim::MarketDataLog commodityfutures_looped_rec("recordings/marketdata/CommodityFuturesDefinitions.dat");
        net::UdpMulticastPublisher commodityfutures_looped_mc(cfg.commodityfutures_definitions.host, cfg.commodityfutures_definitions.port);
        sim::commodityfutures::PacketPublisher commodityfutures_looped("", [&](const char* s, std::size_t n) { commodityfutures_looped_rec(s, n); commodityfutures_looped_mc(s, n); });
        sim::commodityfutures::Mdp3Definitions<decltype(commodityfutures_looped)> commodityfutures_definitions(commodityfutures_looped);
        commodityfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto commodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * commodityfutures_looped.last_packet() / 250);
        sim::commodityfutures::Mdp3Definitions<decltype(commodityfutures)> commodityfutures_startup(commodityfutures);
        commodityfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog commodityfutures_recovery_rec("recordings/marketdata/CommodityFuturesRecovery.dat");
        net::UdpMulticastPublisher commodityfutures_recovery_mc(cfg.commodityfutures_recovery.host, cfg.commodityfutures_recovery.port);
        sim::commodityfutures::PacketPublisher commodityfutures_recovery("", [&](const char* s, std::size_t n) { commodityfutures_recovery_rec(s, n); commodityfutures_recovery_mc(s, n); });
        auto commodityfutures_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog equityfutures318_rec("recordings/marketdata/EquityFutures318.dat");
        net::UdpMulticastPublisher equityfutures318_mc(cfg.equityfutures318_feed.host, cfg.equityfutures318_feed.port);
        sim::equityfutures318::PacketPublisher equityfutures318("", [&](const char* s, std::size_t n) { equityfutures318_rec(s, n); equityfutures318_mc(s, n); });
        sim::equityfutures318::Mdp3Feed<decltype(equityfutures318)> equityfutures318_book(equityfutures318);
        const auto equityfutures318_publishes = [](std::int64_t security) { return security == 7525 || security == 261401; };
        const auto equityfutures318_announces = [](std::string_view group) { return group == "0B" || group == "NQ"; };
        sim::MarketDataLog equityfutures318_looped_rec("recordings/marketdata/EquityFutures318Definitions.dat");
        net::UdpMulticastPublisher equityfutures318_looped_mc(cfg.equityfutures318_definitions.host, cfg.equityfutures318_definitions.port);
        sim::equityfutures318::PacketPublisher equityfutures318_looped("", [&](const char* s, std::size_t n) { equityfutures318_looped_rec(s, n); equityfutures318_looped_mc(s, n); });
        sim::equityfutures318::Mdp3Definitions<decltype(equityfutures318_looped)> equityfutures318_definitions(equityfutures318_looped);
        equityfutures318_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equityfutures318_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityfutures318_looped.last_packet() / 25);
        sim::equityfutures318::Mdp3Definitions<decltype(equityfutures318)> equityfutures318_startup(equityfutures318);
        equityfutures318_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equityfutures318_recovery_rec("recordings/marketdata/EquityFutures318Recovery.dat");
        net::UdpMulticastPublisher equityfutures318_recovery_mc(cfg.equityfutures318_recovery.host, cfg.equityfutures318_recovery.port);
        sim::equityfutures318::PacketPublisher equityfutures318_recovery("", [&](const char* s, std::size_t n) { equityfutures318_recovery_rec(s, n); equityfutures318_recovery_mc(s, n); });
        auto equityfutures318_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog equityoptions319_rec("recordings/marketdata/EquityOptions319.dat");
        net::UdpMulticastPublisher equityoptions319_mc(cfg.equityoptions319_feed.host, cfg.equityoptions319_feed.port);
        sim::equityoptions319::PacketPublisher equityoptions319("", [&](const char* s, std::size_t n) { equityoptions319_rec(s, n); equityoptions319_mc(s, n); });
        sim::equityoptions319::Mdp3Feed<decltype(equityoptions319)> equityoptions319_book(equityoptions319);
        const auto equityoptions319_publishes = [](std::int64_t security) { return security == 42845996; };
        const auto equityoptions319_announces = [](std::string_view group) { return group == "S5"; };
        sim::MarketDataLog equityoptions319_looped_rec("recordings/marketdata/EquityOptions319Definitions.dat");
        net::UdpMulticastPublisher equityoptions319_looped_mc(cfg.equityoptions319_definitions.host, cfg.equityoptions319_definitions.port);
        sim::equityoptions319::PacketPublisher equityoptions319_looped("", [&](const char* s, std::size_t n) { equityoptions319_looped_rec(s, n); equityoptions319_looped_mc(s, n); });
        sim::equityoptions319::Mdp3Definitions<decltype(equityoptions319_looped)> equityoptions319_definitions(equityoptions319_looped);
        equityoptions319_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equityoptions319_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions319_looped.last_packet() / 600);
        sim::equityoptions319::Mdp3Definitions<decltype(equityoptions319)> equityoptions319_startup(equityoptions319);
        equityoptions319_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equityoptions319_recovery_rec("recordings/marketdata/EquityOptions319Recovery.dat");
        net::UdpMulticastPublisher equityoptions319_recovery_mc(cfg.equityoptions319_recovery.host, cfg.equityoptions319_recovery.port);
        sim::equityoptions319::PacketPublisher equityoptions319_recovery("", [&](const char* s, std::size_t n) { equityoptions319_recovery_rec(s, n); equityoptions319_recovery_mc(s, n); });
        auto equityoptions319_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog fxoptions_rec("recordings/marketdata/FxOptions.dat");
        net::UdpMulticastPublisher fxoptions_mc(cfg.fxoptions_feed.host, cfg.fxoptions_feed.port);
        sim::fxoptions::PacketPublisher fxoptions("", [&](const char* s, std::size_t n) { fxoptions_rec(s, n); fxoptions_mc(s, n); });
        sim::fxoptions::Mdp3Feed<decltype(fxoptions)> fxoptions_book(fxoptions);
        const auto fxoptions_publishes = [](std::int64_t security) { return security == 42131282; };
        const auto fxoptions_announces = [](std::string_view group) { return group == "YB"; };
        sim::MarketDataLog fxoptions_looped_rec("recordings/marketdata/FxOptionsDefinitions.dat");
        net::UdpMulticastPublisher fxoptions_looped_mc(cfg.fxoptions_definitions.host, cfg.fxoptions_definitions.port);
        sim::fxoptions::PacketPublisher fxoptions_looped("", [&](const char* s, std::size_t n) { fxoptions_looped_rec(s, n); fxoptions_looped_mc(s, n); });
        sim::fxoptions::Mdp3Definitions<decltype(fxoptions_looped)> fxoptions_definitions(fxoptions_looped);
        fxoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto fxoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxoptions_looped.last_packet() / 600);
        sim::fxoptions::Mdp3Definitions<decltype(fxoptions)> fxoptions_startup(fxoptions);
        fxoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog fxoptions_recovery_rec("recordings/marketdata/FxOptionsRecovery.dat");
        net::UdpMulticastPublisher fxoptions_recovery_mc(cfg.fxoptions_recovery.host, cfg.fxoptions_recovery.port);
        sim::fxoptions::PacketPublisher fxoptions_recovery("", [&](const char* s, std::size_t n) { fxoptions_recovery_rec(s, n); fxoptions_recovery_mc(s, n); });
        auto fxoptions_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog channel324_rec("recordings/marketdata/Channel324.dat");
        net::UdpMulticastPublisher channel324_mc(cfg.channel324_feed.host, cfg.channel324_feed.port);
        sim::channel324::PacketPublisher channel324("", [&](const char* s, std::size_t n) { channel324_rec(s, n); channel324_mc(s, n); });
        sim::channel324::Mdp3Feed<decltype(channel324)> channel324_book(channel324);
        const auto channel324_publishes = [](std::int64_t security) { return security == 42000874; };
        const auto channel324_announces = [](std::string_view group) { return group == "SCVX0"; };
        sim::MarketDataLog channel324_looped_rec("recordings/marketdata/Channel324Definitions.dat");
        net::UdpMulticastPublisher channel324_looped_mc(cfg.channel324_definitions.host, cfg.channel324_definitions.port);
        sim::channel324::PacketPublisher channel324_looped("", [&](const char* s, std::size_t n) { channel324_looped_rec(s, n); channel324_looped_mc(s, n); });
        sim::channel324::Mdp3Definitions<decltype(channel324_looped)> channel324_definitions(channel324_looped);
        channel324_definitions.replay();   // the loop a client joining late learns every instrument from
        auto channel324_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel324_looped.last_packet() / 100);
        sim::channel324::Mdp3Definitions<decltype(channel324)> channel324_startup(channel324);
        channel324_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog channel324_recovery_rec("recordings/marketdata/Channel324Recovery.dat");
        net::UdpMulticastPublisher channel324_recovery_mc(cfg.channel324_recovery.host, cfg.channel324_recovery.port);
        sim::channel324::PacketPublisher channel324_recovery("", [&](const char* s, std::size_t n) { channel324_recovery_rec(s, n); channel324_recovery_mc(s, n); });
        auto channel324_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog eventbasedcontracts_rec("recordings/marketdata/EventBasedContracts.dat");
        net::UdpMulticastPublisher eventbasedcontracts_mc(cfg.eventbasedcontracts_feed.host, cfg.eventbasedcontracts_feed.port);
        sim::eventbasedcontracts::PacketPublisher eventbasedcontracts("", [&](const char* s, std::size_t n) { eventbasedcontracts_rec(s, n); eventbasedcontracts_mc(s, n); });
        sim::eventbasedcontracts::Mdp3Feed<decltype(eventbasedcontracts)> eventbasedcontracts_book(eventbasedcontracts);
        const auto eventbasedcontracts_publishes = [](std::int64_t security) { return security == 42010426; };
        const auto eventbasedcontracts_announces = [](std::string_view group) { return group == "G1"; };
        sim::MarketDataLog eventbasedcontracts_looped_rec("recordings/marketdata/EventBasedContractsDefinitions.dat");
        net::UdpMulticastPublisher eventbasedcontracts_looped_mc(cfg.eventbasedcontracts_definitions.host, cfg.eventbasedcontracts_definitions.port);
        sim::eventbasedcontracts::PacketPublisher eventbasedcontracts_looped("", [&](const char* s, std::size_t n) { eventbasedcontracts_looped_rec(s, n); eventbasedcontracts_looped_mc(s, n); });
        sim::eventbasedcontracts::Mdp3Definitions<decltype(eventbasedcontracts_looped)> eventbasedcontracts_definitions(eventbasedcontracts_looped);
        eventbasedcontracts_definitions.replay();   // the loop a client joining late learns every instrument from
        auto eventbasedcontracts_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventbasedcontracts_looped.last_packet() / 100);
        sim::eventbasedcontracts::Mdp3Definitions<decltype(eventbasedcontracts)> eventbasedcontracts_startup(eventbasedcontracts);
        eventbasedcontracts_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog eventbasedcontracts_recovery_rec("recordings/marketdata/EventBasedContractsRecovery.dat");
        net::UdpMulticastPublisher eventbasedcontracts_recovery_mc(cfg.eventbasedcontracts_recovery.host, cfg.eventbasedcontracts_recovery.port);
        sim::eventbasedcontracts::PacketPublisher eventbasedcontracts_recovery("", [&](const char* s, std::size_t n) { eventbasedcontracts_recovery_rec(s, n); eventbasedcontracts_recovery_mc(s, n); });
        auto eventbasedcontracts_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog eventcontractsii_rec("recordings/marketdata/EventContractsIi.dat");
        net::UdpMulticastPublisher eventcontractsii_mc(cfg.eventcontractsii_feed.host, cfg.eventcontractsii_feed.port);
        sim::eventcontractsii::PacketPublisher eventcontractsii("", [&](const char* s, std::size_t n) { eventcontractsii_rec(s, n); eventcontractsii_mc(s, n); });
        sim::eventcontractsii::Mdp3Feed<decltype(eventcontractsii)> eventcontractsii_book(eventcontractsii);
        const auto eventcontractsii_publishes = [](std::int64_t security) { return security == 42002633 || security == 42369840; };
        const auto eventcontractsii_announces = [](std::string_view group) { return group == "0E" || group == "VK"; };
        sim::MarketDataLog eventcontractsii_looped_rec("recordings/marketdata/EventContractsIiDefinitions.dat");
        net::UdpMulticastPublisher eventcontractsii_looped_mc(cfg.eventcontractsii_definitions.host, cfg.eventcontractsii_definitions.port);
        sim::eventcontractsii::PacketPublisher eventcontractsii_looped("", [&](const char* s, std::size_t n) { eventcontractsii_looped_rec(s, n); eventcontractsii_looped_mc(s, n); });
        sim::eventcontractsii::Mdp3Definitions<decltype(eventcontractsii_looped)> eventcontractsii_definitions(eventcontractsii_looped);
        eventcontractsii_definitions.replay();   // the loop a client joining late learns every instrument from
        auto eventcontractsii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventcontractsii_looped.last_packet() / 100);
        sim::eventcontractsii::Mdp3Definitions<decltype(eventcontractsii)> eventcontractsii_startup(eventcontractsii);
        eventcontractsii_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog eventcontractsii_recovery_rec("recordings/marketdata/EventContractsIiRecovery.dat");
        net::UdpMulticastPublisher eventcontractsii_recovery_mc(cfg.eventcontractsii_recovery.host, cfg.eventcontractsii_recovery.port);
        sim::eventcontractsii::PacketPublisher eventcontractsii_recovery("", [&](const char* s, std::size_t n) { eventcontractsii_recovery_rec(s, n); eventcontractsii_recovery_mc(s, n); });
        auto eventcontractsii_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog cbotcommodityfutures_rec("recordings/marketdata/CbotCommodityFutures.dat");
        net::UdpMulticastPublisher cbotcommodityfutures_mc(cfg.cbotcommodityfutures_feed.host, cfg.cbotcommodityfutures_feed.port);
        sim::cbotcommodityfutures::PacketPublisher cbotcommodityfutures("", [&](const char* s, std::size_t n) { cbotcommodityfutures_rec(s, n); cbotcommodityfutures_mc(s, n); });
        sim::cbotcommodityfutures::Mdp3Feed<decltype(cbotcommodityfutures)> cbotcommodityfutures_book(cbotcommodityfutures);
        const auto cbotcommodityfutures_publishes = [](std::int64_t security) { return security == 42032528; };
        const auto cbotcommodityfutures_announces = [](std::string_view group) { return group == "AW"; };
        sim::MarketDataLog cbotcommodityfutures_looped_rec("recordings/marketdata/CbotCommodityFuturesDefinitions.dat");
        net::UdpMulticastPublisher cbotcommodityfutures_looped_mc(cfg.cbotcommodityfutures_definitions.host, cfg.cbotcommodityfutures_definitions.port);
        sim::cbotcommodityfutures::PacketPublisher cbotcommodityfutures_looped("", [&](const char* s, std::size_t n) { cbotcommodityfutures_looped_rec(s, n); cbotcommodityfutures_looped_mc(s, n); });
        sim::cbotcommodityfutures::Mdp3Definitions<decltype(cbotcommodityfutures_looped)> cbotcommodityfutures_definitions(cbotcommodityfutures_looped);
        cbotcommodityfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotcommodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityfutures_looped.last_packet() / 100);
        sim::cbotcommodityfutures::Mdp3Definitions<decltype(cbotcommodityfutures)> cbotcommodityfutures_startup(cbotcommodityfutures);
        cbotcommodityfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotcommodityfutures_recovery_rec("recordings/marketdata/CbotCommodityFuturesRecovery.dat");
        net::UdpMulticastPublisher cbotcommodityfutures_recovery_mc(cfg.cbotcommodityfutures_recovery.host, cfg.cbotcommodityfutures_recovery.port);
        sim::cbotcommodityfutures::PacketPublisher cbotcommodityfutures_recovery("", [&](const char* s, std::size_t n) { cbotcommodityfutures_recovery_rec(s, n); cbotcommodityfutures_recovery_mc(s, n); });
        auto cbotcommodityfutures_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog cbotcommodityoptions_rec("recordings/marketdata/CbotCommodityOptions.dat");
        net::UdpMulticastPublisher cbotcommodityoptions_mc(cfg.cbotcommodityoptions_feed.host, cfg.cbotcommodityoptions_feed.port);
        sim::cbotcommodityoptions::PacketPublisher cbotcommodityoptions("", [&](const char* s, std::size_t n) { cbotcommodityoptions_rec(s, n); cbotcommodityoptions_mc(s, n); });
        sim::cbotcommodityoptions::Mdp3Feed<decltype(cbotcommodityoptions)> cbotcommodityoptions_book(cbotcommodityoptions);
        const auto cbotcommodityoptions_publishes = [](std::int64_t security) { return security == 42196214; };
        const auto cbotcommodityoptions_announces = [](std::string_view group) { return group == "0O"; };
        sim::MarketDataLog cbotcommodityoptions_looped_rec("recordings/marketdata/CbotCommodityOptionsDefinitions.dat");
        net::UdpMulticastPublisher cbotcommodityoptions_looped_mc(cfg.cbotcommodityoptions_definitions.host, cfg.cbotcommodityoptions_definitions.port);
        sim::cbotcommodityoptions::PacketPublisher cbotcommodityoptions_looped("", [&](const char* s, std::size_t n) { cbotcommodityoptions_looped_rec(s, n); cbotcommodityoptions_looped_mc(s, n); });
        sim::cbotcommodityoptions::Mdp3Definitions<decltype(cbotcommodityoptions_looped)> cbotcommodityoptions_definitions(cbotcommodityoptions_looped);
        cbotcommodityoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotcommodityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityoptions_looped.last_packet() / 400);
        sim::cbotcommodityoptions::Mdp3Definitions<decltype(cbotcommodityoptions)> cbotcommodityoptions_startup(cbotcommodityoptions);
        cbotcommodityoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotcommodityoptions_recovery_rec("recordings/marketdata/CbotCommodityOptionsRecovery.dat");
        net::UdpMulticastPublisher cbotcommodityoptions_recovery_mc(cfg.cbotcommodityoptions_recovery.host, cfg.cbotcommodityoptions_recovery.port);
        sim::cbotcommodityoptions::PacketPublisher cbotcommodityoptions_recovery("", [&](const char* s, std::size_t n) { cbotcommodityoptions_recovery_rec(s, n); cbotcommodityoptions_recovery_mc(s, n); });
        auto cbotcommodityoptions_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog cbotinterestratefutures_rec("recordings/marketdata/CbotInterestRateFutures.dat");
        net::UdpMulticastPublisher cbotinterestratefutures_mc(cfg.cbotinterestratefutures_feed.host, cfg.cbotinterestratefutures_feed.port);
        sim::cbotinterestratefutures::PacketPublisher cbotinterestratefutures("", [&](const char* s, std::size_t n) { cbotinterestratefutures_rec(s, n); cbotinterestratefutures_mc(s, n); });
        sim::cbotinterestratefutures::Mdp3Feed<decltype(cbotinterestratefutures)> cbotinterestratefutures_book(cbotinterestratefutures);
        const auto cbotinterestratefutures_publishes = [](std::int64_t security) { return security == 42003813 || security == 42413280; };
        const auto cbotinterestratefutures_announces = [](std::string_view group) { return group == "MR" || group == "ZT"; };
        sim::MarketDataLog cbotinterestratefutures_looped_rec("recordings/marketdata/CbotInterestRateFuturesDefinitions.dat");
        net::UdpMulticastPublisher cbotinterestratefutures_looped_mc(cfg.cbotinterestratefutures_definitions.host, cfg.cbotinterestratefutures_definitions.port);
        sim::cbotinterestratefutures::PacketPublisher cbotinterestratefutures_looped("", [&](const char* s, std::size_t n) { cbotinterestratefutures_looped_rec(s, n); cbotinterestratefutures_looped_mc(s, n); });
        sim::cbotinterestratefutures::Mdp3Definitions<decltype(cbotinterestratefutures_looped)> cbotinterestratefutures_definitions(cbotinterestratefutures_looped);
        cbotinterestratefutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotinterestratefutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefutures_looped.last_packet() / 50);
        sim::cbotinterestratefutures::Mdp3Definitions<decltype(cbotinterestratefutures)> cbotinterestratefutures_startup(cbotinterestratefutures);
        cbotinterestratefutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotinterestratefutures_recovery_rec("recordings/marketdata/CbotInterestRateFuturesRecovery.dat");
        net::UdpMulticastPublisher cbotinterestratefutures_recovery_mc(cfg.cbotinterestratefutures_recovery.host, cfg.cbotinterestratefutures_recovery.port);
        sim::cbotinterestratefutures::PacketPublisher cbotinterestratefutures_recovery("", [&](const char* s, std::size_t n) { cbotinterestratefutures_recovery_rec(s, n); cbotinterestratefutures_recovery_mc(s, n); });
        auto cbotinterestratefutures_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog cbotinterestrateoptions_rec("recordings/marketdata/CbotInterestRateOptions.dat");
        net::UdpMulticastPublisher cbotinterestrateoptions_mc(cfg.cbotinterestrateoptions_feed.host, cfg.cbotinterestrateoptions_feed.port);
        sim::cbotinterestrateoptions::PacketPublisher cbotinterestrateoptions("", [&](const char* s, std::size_t n) { cbotinterestrateoptions_rec(s, n); cbotinterestrateoptions_mc(s, n); });
        sim::cbotinterestrateoptions::Mdp3Feed<decltype(cbotinterestrateoptions)> cbotinterestrateoptions_book(cbotinterestrateoptions);
        const auto cbotinterestrateoptions_publishes = [](std::int64_t security) { return security == 42654683; };
        const auto cbotinterestrateoptions_announces = [](std::string_view group) { return group == "T1"; };
        sim::MarketDataLog cbotinterestrateoptions_looped_rec("recordings/marketdata/CbotInterestRateOptionsDefinitions.dat");
        net::UdpMulticastPublisher cbotinterestrateoptions_looped_mc(cfg.cbotinterestrateoptions_definitions.host, cfg.cbotinterestrateoptions_definitions.port);
        sim::cbotinterestrateoptions::PacketPublisher cbotinterestrateoptions_looped("", [&](const char* s, std::size_t n) { cbotinterestrateoptions_looped_rec(s, n); cbotinterestrateoptions_looped_mc(s, n); });
        sim::cbotinterestrateoptions::Mdp3Definitions<decltype(cbotinterestrateoptions_looped)> cbotinterestrateoptions_definitions(cbotinterestrateoptions_looped);
        cbotinterestrateoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotinterestrateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestrateoptions_looped.last_packet() / 500);
        sim::cbotinterestrateoptions::Mdp3Definitions<decltype(cbotinterestrateoptions)> cbotinterestrateoptions_startup(cbotinterestrateoptions);
        cbotinterestrateoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotinterestrateoptions_recovery_rec("recordings/marketdata/CbotInterestRateOptionsRecovery.dat");
        net::UdpMulticastPublisher cbotinterestrateoptions_recovery_mc(cfg.cbotinterestrateoptions_recovery.host, cfg.cbotinterestrateoptions_recovery.port);
        sim::cbotinterestrateoptions::PacketPublisher cbotinterestrateoptions_recovery("", [&](const char* s, std::size_t n) { cbotinterestrateoptions_recovery_rec(s, n); cbotinterestrateoptions_recovery_mc(s, n); });
        auto cbotinterestrateoptions_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog cbotinterestratefuturesii_rec("recordings/marketdata/CbotInterestRateFuturesIi.dat");
        net::UdpMulticastPublisher cbotinterestratefuturesii_mc(cfg.cbotinterestratefuturesii_feed.host, cfg.cbotinterestratefuturesii_feed.port);
        sim::cbotinterestratefuturesii::PacketPublisher cbotinterestratefuturesii("", [&](const char* s, std::size_t n) { cbotinterestratefuturesii_rec(s, n); cbotinterestratefuturesii_mc(s, n); });
        sim::cbotinterestratefuturesii::Mdp3Feed<decltype(cbotinterestratefuturesii)> cbotinterestratefuturesii_book(cbotinterestratefuturesii);
        const auto cbotinterestratefuturesii_publishes = [](std::int64_t security) { return security == 141642; };
        const auto cbotinterestratefuturesii_announces = [](std::string_view group) { return group == "ZQ"; };
        sim::MarketDataLog cbotinterestratefuturesii_looped_rec("recordings/marketdata/CbotInterestRateFuturesIiDefinitions.dat");
        net::UdpMulticastPublisher cbotinterestratefuturesii_looped_mc(cfg.cbotinterestratefuturesii_definitions.host, cfg.cbotinterestratefuturesii_definitions.port);
        sim::cbotinterestratefuturesii::PacketPublisher cbotinterestratefuturesii_looped("", [&](const char* s, std::size_t n) { cbotinterestratefuturesii_looped_rec(s, n); cbotinterestratefuturesii_looped_mc(s, n); });
        sim::cbotinterestratefuturesii::Mdp3Definitions<decltype(cbotinterestratefuturesii_looped)> cbotinterestratefuturesii_definitions(cbotinterestratefuturesii_looped);
        cbotinterestratefuturesii_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotinterestratefuturesii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefuturesii_looped.last_packet() / 50);
        sim::cbotinterestratefuturesii::Mdp3Definitions<decltype(cbotinterestratefuturesii)> cbotinterestratefuturesii_startup(cbotinterestratefuturesii);
        cbotinterestratefuturesii_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotinterestratefuturesii_recovery_rec("recordings/marketdata/CbotInterestRateFuturesIiRecovery.dat");
        net::UdpMulticastPublisher cbotinterestratefuturesii_recovery_mc(cfg.cbotinterestratefuturesii_recovery.host, cfg.cbotinterestratefuturesii_recovery.port);
        sim::cbotinterestratefuturesii::PacketPublisher cbotinterestratefuturesii_recovery("", [&](const char* s, std::size_t n) { cbotinterestratefuturesii_recovery_rec(s, n); cbotinterestratefuturesii_recovery_mc(s, n); });
        auto cbotinterestratefuturesii_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog channel352_rec("recordings/marketdata/Channel352.dat");
        net::UdpMulticastPublisher channel352_mc(cfg.channel352_feed.host, cfg.channel352_feed.port);
        sim::channel352::PacketPublisher channel352("", [&](const char* s, std::size_t n) { channel352_rec(s, n); channel352_mc(s, n); });
        sim::channel352::Mdp3Feed<decltype(channel352)> channel352_book(channel352);
        const auto channel352_publishes = [](std::int64_t security) { return security == 42033481 || security == 42031480; };
        const auto channel352_announces = [](std::string_view group) { return group == "PF" || group == "HE"; };
        sim::MarketDataLog channel352_looped_rec("recordings/marketdata/Channel352Definitions.dat");
        net::UdpMulticastPublisher channel352_looped_mc(cfg.channel352_definitions.host, cfg.channel352_definitions.port);
        sim::channel352::PacketPublisher channel352_looped("", [&](const char* s, std::size_t n) { channel352_looped_rec(s, n); channel352_looped_mc(s, n); });
        sim::channel352::Mdp3Definitions<decltype(channel352_looped)> channel352_definitions(channel352_looped);
        channel352_definitions.replay();   // the loop a client joining late learns every instrument from
        auto channel352_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel352_looped.last_packet() / 100);
        sim::channel352::Mdp3Definitions<decltype(channel352)> channel352_startup(channel352);
        channel352_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog channel352_recovery_rec("recordings/marketdata/Channel352Recovery.dat");
        net::UdpMulticastPublisher channel352_recovery_mc(cfg.channel352_recovery.host, cfg.channel352_recovery.port);
        sim::channel352::PacketPublisher channel352_recovery("", [&](const char* s, std::size_t n) { channel352_recovery_rec(s, n); channel352_recovery_mc(s, n); });
        auto channel352_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog channel353_rec("recordings/marketdata/Channel353.dat");
        net::UdpMulticastPublisher channel353_mc(cfg.channel353_feed.host, cfg.channel353_feed.port);
        sim::channel353::PacketPublisher channel353("", [&](const char* s, std::size_t n) { channel353_rec(s, n); channel353_mc(s, n); });
        sim::channel353::Mdp3Feed<decltype(channel353)> channel353_book(channel353);
        const auto channel353_publishes = [](std::int64_t security) { return security == 42709584; };
        const auto channel353_announces = [](std::string_view group) { return group == "F0"; };
        sim::MarketDataLog channel353_looped_rec("recordings/marketdata/Channel353Definitions.dat");
        net::UdpMulticastPublisher channel353_looped_mc(cfg.channel353_definitions.host, cfg.channel353_definitions.port);
        sim::channel353::PacketPublisher channel353_looped("", [&](const char* s, std::size_t n) { channel353_looped_rec(s, n); channel353_looped_mc(s, n); });
        sim::channel353::Mdp3Definitions<decltype(channel353_looped)> channel353_definitions(channel353_looped);
        channel353_definitions.replay();   // the loop a client joining late learns every instrument from
        auto channel353_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel353_looped.last_packet() / 100);
        sim::channel353::Mdp3Definitions<decltype(channel353)> channel353_startup(channel353);
        channel353_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog channel353_recovery_rec("recordings/marketdata/Channel353Recovery.dat");
        net::UdpMulticastPublisher channel353_recovery_mc(cfg.channel353_recovery.host, cfg.channel353_recovery.port);
        sim::channel353::PacketPublisher channel353_recovery("", [&](const char* s, std::size_t n) { channel353_recovery_rec(s, n); channel353_recovery_mc(s, n); });
        auto channel353_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog comexoptions_rec("recordings/marketdata/ComexOptions.dat");
        net::UdpMulticastPublisher comexoptions_mc(cfg.comexoptions_feed.host, cfg.comexoptions_feed.port);
        sim::comexoptions::PacketPublisher comexoptions("", [&](const char* s, std::size_t n) { comexoptions_rec(s, n); comexoptions_mc(s, n); });
        sim::comexoptions::Mdp3Feed<decltype(comexoptions)> comexoptions_book(comexoptions);
        const auto comexoptions_publishes = [](std::int64_t security) { return security == 42812432 || security == 42153518; };
        const auto comexoptions_announces = [](std::string_view group) { return group == "SO" || group == "OG"; };
        sim::MarketDataLog comexoptions_looped_rec("recordings/marketdata/ComexOptionsDefinitions.dat");
        net::UdpMulticastPublisher comexoptions_looped_mc(cfg.comexoptions_definitions.host, cfg.comexoptions_definitions.port);
        sim::comexoptions::PacketPublisher comexoptions_looped("", [&](const char* s, std::size_t n) { comexoptions_looped_rec(s, n); comexoptions_looped_mc(s, n); });
        sim::comexoptions::Mdp3Definitions<decltype(comexoptions_looped)> comexoptions_definitions(comexoptions_looped);
        comexoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto comexoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * comexoptions_looped.last_packet() / 2000);
        sim::comexoptions::Mdp3Definitions<decltype(comexoptions)> comexoptions_startup(comexoptions);
        comexoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog comexoptions_recovery_rec("recordings/marketdata/ComexOptionsRecovery.dat");
        net::UdpMulticastPublisher comexoptions_recovery_mc(cfg.comexoptions_recovery.host, cfg.comexoptions_recovery.port);
        sim::comexoptions::PacketPublisher comexoptions_recovery("", [&](const char* s, std::size_t n) { comexoptions_recovery_rec(s, n); comexoptions_recovery_mc(s, n); });
        auto comexoptions_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog nymexcrudeandcruderefinedfutures_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedFutures.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedfutures_mc(cfg.nymexcrudeandcruderefinedfutures_feed.host, cfg.nymexcrudeandcruderefinedfutures_feed.port);
        sim::nymexcrudeandcruderefinedfutures::PacketPublisher nymexcrudeandcruderefinedfutures("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedfutures_rec(s, n); nymexcrudeandcruderefinedfutures_mc(s, n); });
        sim::nymexcrudeandcruderefinedfutures::Mdp3Feed<decltype(nymexcrudeandcruderefinedfutures)> nymexcrudeandcruderefinedfutures_book(nymexcrudeandcruderefinedfutures);
        const auto nymexcrudeandcruderefinedfutures_publishes = [](std::int64_t security) { return security == 447685 || security == 641009; };
        const auto nymexcrudeandcruderefinedfutures_announces = [](std::string_view group) { return group == "CL" || group == "PT"; };
        sim::MarketDataLog nymexcrudeandcruderefinedfutures_looped_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedFuturesDefinitions.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedfutures_looped_mc(cfg.nymexcrudeandcruderefinedfutures_definitions.host, cfg.nymexcrudeandcruderefinedfutures_definitions.port);
        sim::nymexcrudeandcruderefinedfutures::PacketPublisher nymexcrudeandcruderefinedfutures_looped("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedfutures_looped_rec(s, n); nymexcrudeandcruderefinedfutures_looped_mc(s, n); });
        sim::nymexcrudeandcruderefinedfutures::Mdp3Definitions<decltype(nymexcrudeandcruderefinedfutures_looped)> nymexcrudeandcruderefinedfutures_definitions(nymexcrudeandcruderefinedfutures_looped);
        nymexcrudeandcruderefinedfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto nymexcrudeandcruderefinedfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedfutures_looped.last_packet() / 800);
        sim::nymexcrudeandcruderefinedfutures::Mdp3Definitions<decltype(nymexcrudeandcruderefinedfutures)> nymexcrudeandcruderefinedfutures_startup(nymexcrudeandcruderefinedfutures);
        nymexcrudeandcruderefinedfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog nymexcrudeandcruderefinedfutures_recovery_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedFuturesRecovery.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedfutures_recovery_mc(cfg.nymexcrudeandcruderefinedfutures_recovery.host, cfg.nymexcrudeandcruderefinedfutures_recovery.port);
        sim::nymexcrudeandcruderefinedfutures::PacketPublisher nymexcrudeandcruderefinedfutures_recovery("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedfutures_recovery_rec(s, n); nymexcrudeandcruderefinedfutures_recovery_mc(s, n); });
        auto nymexcrudeandcruderefinedfutures_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog nymexcrudeandcruderefinedoptions_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedOptions.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedoptions_mc(cfg.nymexcrudeandcruderefinedoptions_feed.host, cfg.nymexcrudeandcruderefinedoptions_feed.port);
        sim::nymexcrudeandcruderefinedoptions::PacketPublisher nymexcrudeandcruderefinedoptions("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedoptions_rec(s, n); nymexcrudeandcruderefinedoptions_mc(s, n); });
        sim::nymexcrudeandcruderefinedoptions::Mdp3Feed<decltype(nymexcrudeandcruderefinedoptions)> nymexcrudeandcruderefinedoptions_book(nymexcrudeandcruderefinedoptions);
        const auto nymexcrudeandcruderefinedoptions_publishes = [](std::int64_t security) { return security == 67529; };
        const auto nymexcrudeandcruderefinedoptions_announces = [](std::string_view group) { return group == "LO"; };
        sim::MarketDataLog nymexcrudeandcruderefinedoptions_looped_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedOptionsDefinitions.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedoptions_looped_mc(cfg.nymexcrudeandcruderefinedoptions_definitions.host, cfg.nymexcrudeandcruderefinedoptions_definitions.port);
        sim::nymexcrudeandcruderefinedoptions::PacketPublisher nymexcrudeandcruderefinedoptions_looped("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedoptions_looped_rec(s, n); nymexcrudeandcruderefinedoptions_looped_mc(s, n); });
        sim::nymexcrudeandcruderefinedoptions::Mdp3Definitions<decltype(nymexcrudeandcruderefinedoptions_looped)> nymexcrudeandcruderefinedoptions_definitions(nymexcrudeandcruderefinedoptions_looped);
        nymexcrudeandcruderefinedoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto nymexcrudeandcruderefinedoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedoptions_looped.last_packet() / 100);
        sim::nymexcrudeandcruderefinedoptions::Mdp3Definitions<decltype(nymexcrudeandcruderefinedoptions)> nymexcrudeandcruderefinedoptions_startup(nymexcrudeandcruderefinedoptions);
        nymexcrudeandcruderefinedoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog nymexcrudeandcruderefinedoptions_recovery_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedOptionsRecovery.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedoptions_recovery_mc(cfg.nymexcrudeandcruderefinedoptions_recovery.host, cfg.nymexcrudeandcruderefinedoptions_recovery.port);
        sim::nymexcrudeandcruderefinedoptions::PacketPublisher nymexcrudeandcruderefinedoptions_recovery("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedoptions_recovery_rec(s, n); nymexcrudeandcruderefinedoptions_recovery_mc(s, n); });
        auto nymexcrudeandcruderefinedoptions_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog nymexnatgasandothernoncrudeenergyfutures_rec("recordings/marketdata/NymexNatGasAndOtherNonCrudeEnergyFutures.dat");
        net::UdpMulticastPublisher nymexnatgasandothernoncrudeenergyfutures_mc(cfg.nymexnatgasandothernoncrudeenergyfutures_feed.host, cfg.nymexnatgasandothernoncrudeenergyfutures_feed.port);
        sim::nymexnatgasandothernoncrudeenergyfutures::PacketPublisher nymexnatgasandothernoncrudeenergyfutures("", [&](const char* s, std::size_t n) { nymexnatgasandothernoncrudeenergyfutures_rec(s, n); nymexnatgasandothernoncrudeenergyfutures_mc(s, n); });
        sim::nymexnatgasandothernoncrudeenergyfutures::Mdp3Feed<decltype(nymexnatgasandothernoncrudeenergyfutures)> nymexnatgasandothernoncrudeenergyfutures_book(nymexnatgasandothernoncrudeenergyfutures);
        const auto nymexnatgasandothernoncrudeenergyfutures_publishes = [](std::int64_t security) { return security == 42141409 || security == 16141; };
        const auto nymexnatgasandothernoncrudeenergyfutures_announces = [](std::string_view group) { return group == "PW" || group == "NG"; };
        sim::MarketDataLog nymexnatgasandothernoncrudeenergyfutures_looped_rec("recordings/marketdata/NymexNatGasAndOtherNonCrudeEnergyFuturesDefinitions.dat");
        net::UdpMulticastPublisher nymexnatgasandothernoncrudeenergyfutures_looped_mc(cfg.nymexnatgasandothernoncrudeenergyfutures_definitions.host, cfg.nymexnatgasandothernoncrudeenergyfutures_definitions.port);
        sim::nymexnatgasandothernoncrudeenergyfutures::PacketPublisher nymexnatgasandothernoncrudeenergyfutures_looped("", [&](const char* s, std::size_t n) { nymexnatgasandothernoncrudeenergyfutures_looped_rec(s, n); nymexnatgasandothernoncrudeenergyfutures_looped_mc(s, n); });
        sim::nymexnatgasandothernoncrudeenergyfutures::Mdp3Definitions<decltype(nymexnatgasandothernoncrudeenergyfutures_looped)> nymexnatgasandothernoncrudeenergyfutures_definitions(nymexnatgasandothernoncrudeenergyfutures_looped);
        nymexnatgasandothernoncrudeenergyfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto nymexnatgasandothernoncrudeenergyfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexnatgasandothernoncrudeenergyfutures_looped.last_packet() / 100);
        sim::nymexnatgasandothernoncrudeenergyfutures::Mdp3Definitions<decltype(nymexnatgasandothernoncrudeenergyfutures)> nymexnatgasandothernoncrudeenergyfutures_startup(nymexnatgasandothernoncrudeenergyfutures);
        nymexnatgasandothernoncrudeenergyfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog nymexnatgasandothernoncrudeenergyfutures_recovery_rec("recordings/marketdata/NymexNatGasAndOtherNonCrudeEnergyFuturesRecovery.dat");
        net::UdpMulticastPublisher nymexnatgasandothernoncrudeenergyfutures_recovery_mc(cfg.nymexnatgasandothernoncrudeenergyfutures_recovery.host, cfg.nymexnatgasandothernoncrudeenergyfutures_recovery.port);
        sim::nymexnatgasandothernoncrudeenergyfutures::PacketPublisher nymexnatgasandothernoncrudeenergyfutures_recovery("", [&](const char* s, std::size_t n) { nymexnatgasandothernoncrudeenergyfutures_recovery_rec(s, n); nymexnatgasandothernoncrudeenergyfutures_recovery_mc(s, n); });
        auto nymexnatgasandothernoncrudeenergyfutures_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog bmdfutures_rec("recordings/marketdata/BmdFutures.dat");
        net::UdpMulticastPublisher bmdfutures_mc(cfg.bmdfutures_feed.host, cfg.bmdfutures_feed.port);
        sim::bmdfutures::PacketPublisher bmdfutures("", [&](const char* s, std::size_t n) { bmdfutures_rec(s, n); bmdfutures_mc(s, n); });
        sim::bmdfutures::Mdp3Feed<decltype(bmdfutures)> bmdfutures_book(bmdfutures);
        const auto bmdfutures_publishes = [](std::int64_t security) { return security == 42162170; };
        const auto bmdfutures_announces = [](std::string_view group) { return group == "BR"; };
        sim::MarketDataLog bmdfutures_looped_rec("recordings/marketdata/BmdFuturesDefinitions.dat");
        net::UdpMulticastPublisher bmdfutures_looped_mc(cfg.bmdfutures_definitions.host, cfg.bmdfutures_definitions.port);
        sim::bmdfutures::PacketPublisher bmdfutures_looped("", [&](const char* s, std::size_t n) { bmdfutures_looped_rec(s, n); bmdfutures_looped_mc(s, n); });
        sim::bmdfutures::Mdp3Definitions<decltype(bmdfutures_looped)> bmdfutures_definitions(bmdfutures_looped);
        bmdfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto bmdfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * bmdfutures_looped.last_packet() / 50);
        sim::bmdfutures::Mdp3Definitions<decltype(bmdfutures)> bmdfutures_startup(bmdfutures);
        bmdfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog bmdfutures_recovery_rec("recordings/marketdata/BmdFuturesRecovery.dat");
        net::UdpMulticastPublisher bmdfutures_recovery_mc(cfg.bmdfutures_recovery.host, cfg.bmdfutures_recovery.port);
        sim::bmdfutures::PacketPublisher bmdfutures_recovery("", [&](const char* s, std::size_t n) { bmdfutures_recovery_rec(s, n); bmdfutures_recovery_mc(s, n); });
        auto bmdfutures_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog equityoptions323_rec("recordings/marketdata/EquityOptions323.dat");
        net::UdpMulticastPublisher equityoptions323_mc(cfg.equityoptions323_feed.host, cfg.equityoptions323_feed.port);
        sim::equityoptions323::PacketPublisher equityoptions323("", [&](const char* s, std::size_t n) { equityoptions323_rec(s, n); equityoptions323_mc(s, n); });
        sim::equityoptions323::Mdp3Feed<decltype(equityoptions323)> equityoptions323_book(equityoptions323);
        const auto equityoptions323_publishes = [](std::int64_t security) { return security == 42907120; };
        const auto equityoptions323_announces = [](std::string_view group) { return group == "EO"; };
        sim::MarketDataLog equityoptions323_looped_rec("recordings/marketdata/EquityOptions323Definitions.dat");
        net::UdpMulticastPublisher equityoptions323_looped_mc(cfg.equityoptions323_definitions.host, cfg.equityoptions323_definitions.port);
        sim::equityoptions323::PacketPublisher equityoptions323_looped("", [&](const char* s, std::size_t n) { equityoptions323_looped_rec(s, n); equityoptions323_looped_mc(s, n); });
        sim::equityoptions323::Mdp3Definitions<decltype(equityoptions323_looped)> equityoptions323_definitions(equityoptions323_looped);
        equityoptions323_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equityoptions323_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions323_looped.last_packet() / 900);
        sim::equityoptions323::Mdp3Definitions<decltype(equityoptions323)> equityoptions323_startup(equityoptions323);
        equityoptions323_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equityoptions323_recovery_rec("recordings/marketdata/EquityOptions323Recovery.dat");
        net::UdpMulticastPublisher equityoptions323_recovery_mc(cfg.equityoptions323_recovery.host, cfg.equityoptions323_recovery.port);
        sim::equityoptions323::PacketPublisher equityoptions323_recovery("", [&](const char* s, std::size_t n) { equityoptions323_recovery_rec(s, n); equityoptions323_recovery_mc(s, n); });
        auto equityoptions323_recovery_due = std::chrono::steady_clock::now();
        sim::MarketDataLog cbotequityindexfutures_rec("recordings/marketdata/CbotEquityIndexFutures.dat");
        net::UdpMulticastPublisher cbotequityindexfutures_mc(cfg.cbotequityindexfutures_feed.host, cfg.cbotequityindexfutures_feed.port);
        sim::cbotequityindexfutures::PacketPublisher cbotequityindexfutures("", [&](const char* s, std::size_t n) { cbotequityindexfutures_rec(s, n); cbotequityindexfutures_mc(s, n); });
        sim::cbotequityindexfutures::Mdp3Feed<decltype(cbotequityindexfutures)> cbotequityindexfutures_book(cbotequityindexfutures);
        const auto cbotequityindexfutures_publishes = [](std::int64_t security) { return security == 42004778; };
        const auto cbotequityindexfutures_announces = [](std::string_view group) { return group == "YM"; };
        sim::MarketDataLog cbotequityindexfutures_looped_rec("recordings/marketdata/CbotEquityIndexFuturesDefinitions.dat");
        net::UdpMulticastPublisher cbotequityindexfutures_looped_mc(cfg.cbotequityindexfutures_definitions.host, cfg.cbotequityindexfutures_definitions.port);
        sim::cbotequityindexfutures::PacketPublisher cbotequityindexfutures_looped("", [&](const char* s, std::size_t n) { cbotequityindexfutures_looped_rec(s, n); cbotequityindexfutures_looped_mc(s, n); });
        sim::cbotequityindexfutures::Mdp3Definitions<decltype(cbotequityindexfutures_looped)> cbotequityindexfutures_definitions(cbotequityindexfutures_looped);
        cbotequityindexfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotequityindexfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotequityindexfutures_looped.last_packet() / 20);
        sim::cbotequityindexfutures::Mdp3Definitions<decltype(cbotequityindexfutures)> cbotequityindexfutures_startup(cbotequityindexfutures);
        cbotequityindexfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotequityindexfutures_recovery_rec("recordings/marketdata/CbotEquityIndexFuturesRecovery.dat");
        net::UdpMulticastPublisher cbotequityindexfutures_recovery_mc(cfg.cbotequityindexfutures_recovery.host, cfg.cbotequityindexfutures_recovery.port);
        sim::cbotequityindexfutures::PacketPublisher cbotequityindexfutures_recovery("", [&](const char* s, std::size_t n) { cbotequityindexfutures_recovery_rec(s, n); cbotequityindexfutures_recovery_mc(s, n); });
        auto cbotequityindexfutures_recovery_due = std::chrono::steady_clock::now();

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer64_gateway64("gateway64 -> sequencer64");
        sim::IpcQueue to_sequencer54_gateway54("gateway54 -> sequencer54");
        sim::IpcQueue to_sequencer50_gateway50("gateway50 -> sequencer50");
        sim::IpcQueue to_sequencer82_gateway82("gateway82 -> sequencer82");
        sim::IpcQueue to_sequencer52_gateway52("gateway52 -> sequencer52");
        sim::IpcQueue to_sequencer56_gateway56("gateway56 -> sequencer56");
        sim::IpcQueue to_sequencer58_gateway58("gateway58 -> sequencer58");
        sim::IpcQueue to_sequencer60_gateway60("gateway60 -> sequencer60");
        sim::IpcQueue to_sequencer61_gateway61("gateway61 -> sequencer61");
        sim::IpcQueue to_sequencer62_gateway62("gateway62 -> sequencer62");
        sim::IpcQueue to_sequencer68_gateway68("gateway68 -> sequencer68");
        sim::IpcQueue to_sequencer70_gateway70("gateway70 -> sequencer70");
        sim::IpcQueue to_sequencer71_gateway71("gateway71 -> sequencer71");
        sim::IpcQueue to_sequencer72_gateway72("gateway72 -> sequencer72");
        sim::IpcQueue to_sequencer74_gateway74("gateway74 -> sequencer74");
        sim::IpcQueue to_sequencer76_gateway76("gateway76 -> sequencer76");
        sim::IpcQueue to_sequencer78_gateway78("gateway78 -> sequencer78");
        sim::IpcQueue to_sequencer80_gateway80("gateway80 -> sequencer80");
        sim::IpcQueue to_sequencer84_gateway84("gateway84 -> sequencer84");
        sim::IpcQueue to_sequencer88_gateway88("gateway88 -> sequencer88");
        sim::IpcQueue to_sequencer90_gateway90("gateway90 -> sequencer90");
        sim::IpcQueue to_sequencer64_gatewayconvenience("gatewayconvenience -> sequencer64");
        sim::IpcQueue to_sequencer54_gatewayconvenience("gatewayconvenience -> sequencer54");
        sim::IpcQueue to_sequencer50_gatewayconvenience("gatewayconvenience -> sequencer50");
        sim::IpcQueue to_sequencer82_gatewayconvenience("gatewayconvenience -> sequencer82");
        sim::IpcQueue to_sequencer52_gatewayconvenience("gatewayconvenience -> sequencer52");
        sim::IpcQueue to_sequencer56_gatewayconvenience("gatewayconvenience -> sequencer56");
        sim::IpcQueue to_sequencer58_gatewayconvenience("gatewayconvenience -> sequencer58");
        sim::IpcQueue to_sequencer60_gatewayconvenience("gatewayconvenience -> sequencer60");
        sim::IpcQueue to_sequencer61_gatewayconvenience("gatewayconvenience -> sequencer61");
        sim::IpcQueue to_sequencer62_gatewayconvenience("gatewayconvenience -> sequencer62");
        sim::IpcQueue to_sequencer68_gatewayconvenience("gatewayconvenience -> sequencer68");
        sim::IpcQueue to_sequencer70_gatewayconvenience("gatewayconvenience -> sequencer70");
        sim::IpcQueue to_sequencer71_gatewayconvenience("gatewayconvenience -> sequencer71");
        sim::IpcQueue to_sequencer72_gatewayconvenience("gatewayconvenience -> sequencer72");
        sim::IpcQueue to_sequencer74_gatewayconvenience("gatewayconvenience -> sequencer74");
        sim::IpcQueue to_sequencer76_gatewayconvenience("gatewayconvenience -> sequencer76");
        sim::IpcQueue to_sequencer78_gatewayconvenience("gatewayconvenience -> sequencer78");
        sim::IpcQueue to_sequencer80_gatewayconvenience("gatewayconvenience -> sequencer80");
        sim::IpcQueue to_sequencer84_gatewayconvenience("gatewayconvenience -> sequencer84");
        sim::IpcQueue to_sequencer88_gatewayconvenience("gatewayconvenience -> sequencer88");
        sim::IpcQueue to_sequencer90_gatewayconvenience("gatewayconvenience -> sequencer90");
        sim::IpcQueue from_day64("scheduler -> sequencer64");
        sim::IpcQueue from_day54("scheduler -> sequencer54");
        sim::IpcQueue from_day50("scheduler -> sequencer50");
        sim::IpcQueue from_day82("scheduler -> sequencer82");
        sim::IpcQueue from_day52("scheduler -> sequencer52");
        sim::IpcQueue from_day56("scheduler -> sequencer56");
        sim::IpcQueue from_day58("scheduler -> sequencer58");
        sim::IpcQueue from_day60("scheduler -> sequencer60");
        sim::IpcQueue from_day61("scheduler -> sequencer61");
        sim::IpcQueue from_day62("scheduler -> sequencer62");
        sim::IpcQueue from_day68("scheduler -> sequencer68");
        sim::IpcQueue from_day70("scheduler -> sequencer70");
        sim::IpcQueue from_day71("scheduler -> sequencer71");
        sim::IpcQueue from_day72("scheduler -> sequencer72");
        sim::IpcQueue from_day74("scheduler -> sequencer74");
        sim::IpcQueue from_day76("scheduler -> sequencer76");
        sim::IpcQueue from_day78("scheduler -> sequencer78");
        sim::IpcQueue from_day80("scheduler -> sequencer80");
        sim::IpcQueue from_day84("scheduler -> sequencer84");
        sim::IpcQueue from_day88("scheduler -> sequencer88");
        sim::IpcQueue from_day90("scheduler -> sequencer90");
        sim::IpcQueue sequenced64("sequencer64 -> board64");
        sim::IpcQueue sequenced54("sequencer54 -> board54");
        sim::IpcQueue sequenced50("sequencer50 -> board50");
        sim::IpcQueue sequenced82("sequencer82 -> board82");
        sim::IpcQueue sequenced52("sequencer52 -> board52");
        sim::IpcQueue sequenced56("sequencer56 -> board56");
        sim::IpcQueue sequenced58("sequencer58 -> board58");
        sim::IpcQueue sequenced60("sequencer60 -> board60");
        sim::IpcQueue sequenced61("sequencer61 -> board61");
        sim::IpcQueue sequenced62("sequencer62 -> board62");
        sim::IpcQueue sequenced68("sequencer68 -> board68");
        sim::IpcQueue sequenced70("sequencer70 -> board70");
        sim::IpcQueue sequenced71("sequencer71 -> board71");
        sim::IpcQueue sequenced72("sequencer72 -> board72");
        sim::IpcQueue sequenced74("sequencer74 -> board74");
        sim::IpcQueue sequenced76("sequencer76 -> board76");
        sim::IpcQueue sequenced78("sequencer78 -> board78");
        sim::IpcQueue sequenced80("sequencer80 -> board80");
        sim::IpcQueue sequenced84("sequencer84 -> board84");
        sim::IpcQueue sequenced88("sequencer88 -> board88");
        sim::IpcQueue sequenced90("sequencer90 -> board90");
        sim::IpcQueue to_clients64_gateway64("board64 -> gateway64");
        sim::IpcQueue to_clients64_gatewayconvenience("board64 -> gatewayconvenience");
        sim::IpcQueue to_clients54_gateway54("board54 -> gateway54");
        sim::IpcQueue to_clients54_gatewayconvenience("board54 -> gatewayconvenience");
        sim::IpcQueue to_clients50_gateway50("board50 -> gateway50");
        sim::IpcQueue to_clients50_gatewayconvenience("board50 -> gatewayconvenience");
        sim::IpcQueue to_clients82_gateway82("board82 -> gateway82");
        sim::IpcQueue to_clients82_gatewayconvenience("board82 -> gatewayconvenience");
        sim::IpcQueue to_clients52_gateway52("board52 -> gateway52");
        sim::IpcQueue to_clients52_gatewayconvenience("board52 -> gatewayconvenience");
        sim::IpcQueue to_clients56_gateway56("board56 -> gateway56");
        sim::IpcQueue to_clients56_gatewayconvenience("board56 -> gatewayconvenience");
        sim::IpcQueue to_clients58_gateway58("board58 -> gateway58");
        sim::IpcQueue to_clients58_gatewayconvenience("board58 -> gatewayconvenience");
        sim::IpcQueue to_clients60_gateway60("board60 -> gateway60");
        sim::IpcQueue to_clients60_gatewayconvenience("board60 -> gatewayconvenience");
        sim::IpcQueue to_clients61_gateway61("board61 -> gateway61");
        sim::IpcQueue to_clients61_gatewayconvenience("board61 -> gatewayconvenience");
        sim::IpcQueue to_clients62_gateway62("board62 -> gateway62");
        sim::IpcQueue to_clients62_gatewayconvenience("board62 -> gatewayconvenience");
        sim::IpcQueue to_clients68_gateway68("board68 -> gateway68");
        sim::IpcQueue to_clients68_gatewayconvenience("board68 -> gatewayconvenience");
        sim::IpcQueue to_clients70_gateway70("board70 -> gateway70");
        sim::IpcQueue to_clients70_gatewayconvenience("board70 -> gatewayconvenience");
        sim::IpcQueue to_clients71_gateway71("board71 -> gateway71");
        sim::IpcQueue to_clients71_gatewayconvenience("board71 -> gatewayconvenience");
        sim::IpcQueue to_clients72_gateway72("board72 -> gateway72");
        sim::IpcQueue to_clients72_gatewayconvenience("board72 -> gatewayconvenience");
        sim::IpcQueue to_clients74_gateway74("board74 -> gateway74");
        sim::IpcQueue to_clients74_gatewayconvenience("board74 -> gatewayconvenience");
        sim::IpcQueue to_clients76_gateway76("board76 -> gateway76");
        sim::IpcQueue to_clients76_gatewayconvenience("board76 -> gatewayconvenience");
        sim::IpcQueue to_clients78_gateway78("board78 -> gateway78");
        sim::IpcQueue to_clients78_gatewayconvenience("board78 -> gatewayconvenience");
        sim::IpcQueue to_clients80_gateway80("board80 -> gateway80");
        sim::IpcQueue to_clients80_gatewayconvenience("board80 -> gatewayconvenience");
        sim::IpcQueue to_clients84_gateway84("board84 -> gateway84");
        sim::IpcQueue to_clients84_gatewayconvenience("board84 -> gatewayconvenience");
        sim::IpcQueue to_clients88_gateway88("board88 -> gateway88");
        sim::IpcQueue to_clients88_gatewayconvenience("board88 -> gatewayconvenience");
        sim::IpcQueue to_clients90_gateway90("board90 -> gateway90");
        sim::IpcQueue to_clients90_gatewayconvenience("board90 -> gatewayconvenience");
        sim::IpcQueue to_equity("board64 -> equity");
        sim::IpcQueue to_equityoptions("board54 -> equityoptions");
        sim::IpcQueue to_rates("board82 -> rates");
        sim::IpcQueue to_rateoptions("board50 -> rateoptions");
        sim::IpcQueue to_fxfutures("board88 -> fxfutures");
        sim::IpcQueue to_commodityfutures("board70 -> commodityfutures");
        sim::IpcQueue to_equityfutures318("board68 -> equityfutures318");
        sim::IpcQueue to_equityoptions319("board72 -> equityoptions319");
        sim::IpcQueue to_fxoptions("board52 -> fxoptions");
        sim::IpcQueue to_channel324("board62 -> channel324");
        sim::IpcQueue to_eventbasedcontracts("board74 -> eventbasedcontracts");
        sim::IpcQueue to_eventcontractsii("board90 -> eventcontractsii");
        sim::IpcQueue to_cbotcommodityfutures("board70 -> cbotcommodityfutures");
        sim::IpcQueue to_cbotcommodityoptions("board60 -> cbotcommodityoptions");
        sim::IpcQueue to_cbotinterestratefutures("board84 -> cbotinterestratefutures");
        sim::IpcQueue to_cbotinterestrateoptions("board58 -> cbotinterestrateoptions");
        sim::IpcQueue to_cbotinterestratefuturesii("board82 -> cbotinterestratefuturesii");
        sim::IpcQueue to_channel352("board71 -> channel352");
        sim::IpcQueue to_channel353("board61 -> channel353");
        sim::IpcQueue to_comexoptions("board76 -> comexoptions");
        sim::IpcQueue to_nymexcrudeandcruderefinedfutures("board80 -> nymexcrudeandcruderefinedfutures");
        sim::IpcQueue to_nymexcrudeandcruderefinedoptions("board56 -> nymexcrudeandcruderefinedoptions");
        sim::IpcQueue to_nymexnatgasandothernoncrudeenergyfutures("board78 -> nymexnatgasandothernoncrudeenergyfutures");
        sim::IpcQueue to_bmdfutures("board60 -> bmdfutures");
        sim::IpcQueue to_equityoptions323("board54 -> equityoptions323");
        sim::IpcQueue to_cbotequityindexfutures("board68 -> cbotequityindexfutures");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer equity_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equity_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equity_publishes(o.security_id.get().value()))
                    equity_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equity_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equity_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equity_book.announced(s, s.timestamp.get().value(), equity_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer equityoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equityoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equityoptions_publishes(o.security_id.get().value()))
                    equityoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equityoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equityoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equityoptions_book.announced(s, s.timestamp.get().value(), equityoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer rates_events(
            [&](const sim::ipc_ns::trade_message& t) {
                rates_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (rates_publishes(o.security_id.get().value()))
                    rates_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { rates_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { rates_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                rates_book.announced(s, s.timestamp.get().value(), rates_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer rateoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                rateoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (rateoptions_publishes(o.security_id.get().value()))
                    rateoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { rateoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { rateoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                rateoptions_book.announced(s, s.timestamp.get().value(), rateoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer fxfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                fxfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (fxfutures_publishes(o.security_id.get().value()))
                    fxfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { fxfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { fxfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                fxfutures_book.announced(s, s.timestamp.get().value(), fxfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer commodityfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                commodityfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (commodityfutures_publishes(o.security_id.get().value()))
                    commodityfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { commodityfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { commodityfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                commodityfutures_book.announced(s, s.timestamp.get().value(), commodityfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer equityfutures318_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equityfutures318_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equityfutures318_publishes(o.security_id.get().value()))
                    equityfutures318_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equityfutures318_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equityfutures318_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equityfutures318_book.announced(s, s.timestamp.get().value(), equityfutures318_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer equityoptions319_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equityoptions319_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equityoptions319_publishes(o.security_id.get().value()))
                    equityoptions319_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equityoptions319_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equityoptions319_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equityoptions319_book.announced(s, s.timestamp.get().value(), equityoptions319_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer fxoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                fxoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (fxoptions_publishes(o.security_id.get().value()))
                    fxoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { fxoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { fxoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                fxoptions_book.announced(s, s.timestamp.get().value(), fxoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer channel324_events(
            [&](const sim::ipc_ns::trade_message& t) {
                channel324_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (channel324_publishes(o.security_id.get().value()))
                    channel324_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { channel324_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { channel324_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                channel324_book.announced(s, s.timestamp.get().value(), channel324_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer eventbasedcontracts_events(
            [&](const sim::ipc_ns::trade_message& t) {
                eventbasedcontracts_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (eventbasedcontracts_publishes(o.security_id.get().value()))
                    eventbasedcontracts_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { eventbasedcontracts_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { eventbasedcontracts_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                eventbasedcontracts_book.announced(s, s.timestamp.get().value(), eventbasedcontracts_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer eventcontractsii_events(
            [&](const sim::ipc_ns::trade_message& t) {
                eventcontractsii_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (eventcontractsii_publishes(o.security_id.get().value()))
                    eventcontractsii_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { eventcontractsii_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { eventcontractsii_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                eventcontractsii_book.announced(s, s.timestamp.get().value(), eventcontractsii_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer cbotcommodityfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotcommodityfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotcommodityfutures_publishes(o.security_id.get().value()))
                    cbotcommodityfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotcommodityfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotcommodityfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotcommodityfutures_book.announced(s, s.timestamp.get().value(), cbotcommodityfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer cbotcommodityoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotcommodityoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotcommodityoptions_publishes(o.security_id.get().value()))
                    cbotcommodityoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotcommodityoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotcommodityoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotcommodityoptions_book.announced(s, s.timestamp.get().value(), cbotcommodityoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer cbotinterestratefutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotinterestratefutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotinterestratefutures_publishes(o.security_id.get().value()))
                    cbotinterestratefutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotinterestratefutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotinterestratefutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotinterestratefutures_book.announced(s, s.timestamp.get().value(), cbotinterestratefutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer cbotinterestrateoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotinterestrateoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotinterestrateoptions_publishes(o.security_id.get().value()))
                    cbotinterestrateoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotinterestrateoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotinterestrateoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotinterestrateoptions_book.announced(s, s.timestamp.get().value(), cbotinterestrateoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer cbotinterestratefuturesii_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotinterestratefuturesii_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotinterestratefuturesii_publishes(o.security_id.get().value()))
                    cbotinterestratefuturesii_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotinterestratefuturesii_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotinterestratefuturesii_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotinterestratefuturesii_book.announced(s, s.timestamp.get().value(), cbotinterestratefuturesii_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer channel352_events(
            [&](const sim::ipc_ns::trade_message& t) {
                channel352_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (channel352_publishes(o.security_id.get().value()))
                    channel352_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { channel352_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { channel352_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                channel352_book.announced(s, s.timestamp.get().value(), channel352_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer channel353_events(
            [&](const sim::ipc_ns::trade_message& t) {
                channel353_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (channel353_publishes(o.security_id.get().value()))
                    channel353_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { channel353_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { channel353_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                channel353_book.announced(s, s.timestamp.get().value(), channel353_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer comexoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                comexoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (comexoptions_publishes(o.security_id.get().value()))
                    comexoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { comexoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { comexoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                comexoptions_book.announced(s, s.timestamp.get().value(), comexoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer nymexcrudeandcruderefinedfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                nymexcrudeandcruderefinedfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (nymexcrudeandcruderefinedfutures_publishes(o.security_id.get().value()))
                    nymexcrudeandcruderefinedfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { nymexcrudeandcruderefinedfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { nymexcrudeandcruderefinedfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                nymexcrudeandcruderefinedfutures_book.announced(s, s.timestamp.get().value(), nymexcrudeandcruderefinedfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer nymexcrudeandcruderefinedoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                nymexcrudeandcruderefinedoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (nymexcrudeandcruderefinedoptions_publishes(o.security_id.get().value()))
                    nymexcrudeandcruderefinedoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { nymexcrudeandcruderefinedoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { nymexcrudeandcruderefinedoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                nymexcrudeandcruderefinedoptions_book.announced(s, s.timestamp.get().value(), nymexcrudeandcruderefinedoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer nymexnatgasandothernoncrudeenergyfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                nymexnatgasandothernoncrudeenergyfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (nymexnatgasandothernoncrudeenergyfutures_publishes(o.security_id.get().value()))
                    nymexnatgasandothernoncrudeenergyfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { nymexnatgasandothernoncrudeenergyfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { nymexnatgasandothernoncrudeenergyfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                nymexnatgasandothernoncrudeenergyfutures_book.announced(s, s.timestamp.get().value(), nymexnatgasandothernoncrudeenergyfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer bmdfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                bmdfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (bmdfutures_publishes(o.security_id.get().value()))
                    bmdfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { bmdfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { bmdfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                bmdfutures_book.announced(s, s.timestamp.get().value(), bmdfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer equityoptions323_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equityoptions323_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equityoptions323_publishes(o.security_id.get().value()))
                    equityoptions323_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equityoptions323_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equityoptions323_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equityoptions323_book.announced(s, s.timestamp.get().value(), equityoptions323_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});
        sim::IpcEventServer cbotequityindexfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotequityindexfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotequityindexfutures_publishes(o.security_id.get().value()))
                    cbotequityindexfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotequityindexfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotequityindexfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotequityindexfutures_book.announced(s, s.timestamp.get().value(), cbotequityindexfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board64's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway64_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 0: sim::write_blocking(to_sequencer64_gateway64, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway64_emit)> gateway64(gateway64_emit, 1, 22);
        gateway64.allow("TST", "TESTR");
        gateway64.allow("M64", "MAKER");
        gateway64.allow("T64", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway64.reach(0);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway64_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway64.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway64.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway64.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway64.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway64.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board54's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway54_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 1: sim::write_blocking(to_sequencer54_gateway54, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway54_emit)> gateway54(gateway54_emit, 2, 22);
        gateway54.allow("TST", "TESTR");
        gateway54.allow("M54", "MAKER");
        gateway54.allow("T54", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway54.reach(1);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway54_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway54.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway54.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway54.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway54.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway54.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board50's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway50_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 2: sim::write_blocking(to_sequencer50_gateway50, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway50_emit)> gateway50(gateway50_emit, 3, 22);
        gateway50.allow("TST", "TESTR");
        gateway50.allow("M50", "MAKER");
        gateway50.allow("T50", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway50.reach(2);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway50_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway50.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway50.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway50.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway50.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway50.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board82's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway82_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 3: sim::write_blocking(to_sequencer82_gateway82, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway82_emit)> gateway82(gateway82_emit, 4, 22);
        gateway82.allow("TST", "TESTR");
        gateway82.allow("M82", "MAKER");
        gateway82.allow("T82", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway82.reach(3);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway82_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway82.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway82.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway82.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway82.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway82.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board52's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway52_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 4: sim::write_blocking(to_sequencer52_gateway52, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway52_emit)> gateway52(gateway52_emit, 5, 22);
        gateway52.allow("TST", "TESTR");
        gateway52.allow("M52", "MAKER");
        gateway52.allow("T52", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway52.reach(4);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway52_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway52.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway52.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway52.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway52.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway52.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board56's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway56_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 5: sim::write_blocking(to_sequencer56_gateway56, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway56_emit)> gateway56(gateway56_emit, 6, 22);
        gateway56.allow("TST", "TESTR");
        gateway56.allow("M56", "MAKER");
        gateway56.allow("T56", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway56.reach(5);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway56_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway56.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway56.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway56.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway56.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway56.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board58's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway58_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 6: sim::write_blocking(to_sequencer58_gateway58, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway58_emit)> gateway58(gateway58_emit, 7, 22);
        gateway58.allow("TST", "TESTR");
        gateway58.allow("M58", "MAKER");
        gateway58.allow("T58", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway58.reach(6);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway58_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway58.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway58.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway58.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway58.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway58.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board60's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway60_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 7: sim::write_blocking(to_sequencer60_gateway60, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway60_emit)> gateway60(gateway60_emit, 8, 22);
        gateway60.allow("TST", "TESTR");
        gateway60.allow("M60", "MAKER");
        gateway60.allow("T60", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway60.reach(7);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway60_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway60.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway60.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway60.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway60.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway60.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board61's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway61_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 8: sim::write_blocking(to_sequencer61_gateway61, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway61_emit)> gateway61(gateway61_emit, 9, 22);
        gateway61.allow("TST", "TESTR");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway61.reach(8);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway61_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway61.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway61.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway61.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway61.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway61.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board62's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway62_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 9: sim::write_blocking(to_sequencer62_gateway62, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway62_emit)> gateway62(gateway62_emit, 10, 22);
        gateway62.allow("TST", "TESTR");
        gateway62.allow("M62", "MAKER");
        gateway62.allow("T62", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway62.reach(9);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway62_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway62.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway62.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway62.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway62.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway62.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board68's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway68_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 10: sim::write_blocking(to_sequencer68_gateway68, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway68_emit)> gateway68(gateway68_emit, 11, 22);
        gateway68.allow("TST", "TESTR");
        gateway68.allow("M68", "MAKER");
        gateway68.allow("T68", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway68.reach(10);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway68_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway68.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway68.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway68.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway68.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway68.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board70's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway70_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 11: sim::write_blocking(to_sequencer70_gateway70, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway70_emit)> gateway70(gateway70_emit, 12, 22);
        gateway70.allow("TST", "TESTR");
        gateway70.allow("M70", "MAKER");
        gateway70.allow("T70", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway70.reach(11);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway70_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway70.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway70.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway70.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway70.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway70.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board71's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway71_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 12: sim::write_blocking(to_sequencer71_gateway71, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway71_emit)> gateway71(gateway71_emit, 13, 22);
        gateway71.allow("TST", "TESTR");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway71.reach(12);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway71_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway71.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway71.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway71.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway71.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway71.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board72's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway72_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 13: sim::write_blocking(to_sequencer72_gateway72, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway72_emit)> gateway72(gateway72_emit, 14, 22);
        gateway72.allow("TST", "TESTR");
        gateway72.allow("M72", "MAKER");
        gateway72.allow("T72", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway72.reach(13);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway72_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway72.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway72.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway72.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway72.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway72.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board74's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway74_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 14: sim::write_blocking(to_sequencer74_gateway74, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway74_emit)> gateway74(gateway74_emit, 15, 22);
        gateway74.allow("TST", "TESTR");
        gateway74.allow("M74", "MAKER");
        gateway74.allow("T74", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway74.reach(14);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway74_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway74.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway74.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway74.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway74.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway74.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board76's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway76_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 15: sim::write_blocking(to_sequencer76_gateway76, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway76_emit)> gateway76(gateway76_emit, 16, 22);
        gateway76.allow("TST", "TESTR");
        gateway76.allow("M76", "MAKER");
        gateway76.allow("T76", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway76.reach(15);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway76_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway76.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway76.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway76.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway76.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway76.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board78's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway78_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 16: sim::write_blocking(to_sequencer78_gateway78, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway78_emit)> gateway78(gateway78_emit, 17, 22);
        gateway78.allow("TST", "TESTR");
        gateway78.allow("M78", "MAKER");
        gateway78.allow("T78", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway78.reach(16);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway78_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway78.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway78.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway78.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway78.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway78.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board80's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway80_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 17: sim::write_blocking(to_sequencer80_gateway80, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway80_emit)> gateway80(gateway80_emit, 18, 22);
        gateway80.allow("TST", "TESTR");
        gateway80.allow("M80", "MAKER");
        gateway80.allow("T80", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway80.reach(17);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway80_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway80.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway80.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway80.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway80.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway80.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board84's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway84_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 18: sim::write_blocking(to_sequencer84_gateway84, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway84_emit)> gateway84(gateway84_emit, 19, 22);
        gateway84.allow("TST", "TESTR");
        gateway84.allow("M84", "MAKER");
        gateway84.allow("T84", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway84.reach(18);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway84_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway84.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway84.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway84.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway84.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway84.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board88's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway88_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 19: sim::write_blocking(to_sequencer88_gateway88, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway88_emit)> gateway88(gateway88_emit, 20, 22);
        gateway88.allow("TST", "TESTR");
        gateway88.allow("M88", "MAKER");
        gateway88.allow("T88", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway88.reach(19);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway88_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway88.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway88.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway88.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway88.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway88.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // board90's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway90_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 20: sim::write_blocking(to_sequencer90_gateway90, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway90_emit)> gateway90(gateway90_emit, 21, 22);
        gateway90.allow("TST", "TESTR");
        gateway90.allow("M90", "MAKER");
        gateway90.allow("T90", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway90.reach(20);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway90_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway90.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway90.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway90.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway90.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway90.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // every engine's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewayconvenience_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 0: sim::write_blocking(to_sequencer64_gatewayconvenience, b, n); break;
                case 1: sim::write_blocking(to_sequencer54_gatewayconvenience, b, n); break;
                case 2: sim::write_blocking(to_sequencer50_gatewayconvenience, b, n); break;
                case 3: sim::write_blocking(to_sequencer82_gatewayconvenience, b, n); break;
                case 4: sim::write_blocking(to_sequencer52_gatewayconvenience, b, n); break;
                case 5: sim::write_blocking(to_sequencer56_gatewayconvenience, b, n); break;
                case 6: sim::write_blocking(to_sequencer58_gatewayconvenience, b, n); break;
                case 7: sim::write_blocking(to_sequencer60_gatewayconvenience, b, n); break;
                case 8: sim::write_blocking(to_sequencer61_gatewayconvenience, b, n); break;
                case 9: sim::write_blocking(to_sequencer62_gatewayconvenience, b, n); break;
                case 10: sim::write_blocking(to_sequencer68_gatewayconvenience, b, n); break;
                case 11: sim::write_blocking(to_sequencer70_gatewayconvenience, b, n); break;
                case 12: sim::write_blocking(to_sequencer71_gatewayconvenience, b, n); break;
                case 13: sim::write_blocking(to_sequencer72_gatewayconvenience, b, n); break;
                case 14: sim::write_blocking(to_sequencer74_gatewayconvenience, b, n); break;
                case 15: sim::write_blocking(to_sequencer76_gatewayconvenience, b, n); break;
                case 16: sim::write_blocking(to_sequencer78_gatewayconvenience, b, n); break;
                case 17: sim::write_blocking(to_sequencer80_gatewayconvenience, b, n); break;
                case 18: sim::write_blocking(to_sequencer84_gatewayconvenience, b, n); break;
                case 19: sim::write_blocking(to_sequencer88_gatewayconvenience, b, n); break;
                case 20: sim::write_blocking(to_sequencer90_gatewayconvenience, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no segment trades\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gatewayconvenience_emit)> gatewayconvenience(gatewayconvenience_emit, 22, 22);
        gatewayconvenience.allow("TST", "TESTR");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gatewayconvenience_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayconvenience.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayconvenience.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayconvenience.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayconvenience.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayconvenience.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // Segment 64's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board64_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients64_gateway64, b, n);
            sim::write_blocking(to_clients64_gatewayconvenience, b, n);
            sim::write_blocking(to_equity, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(board64_emit), sim::segment64_instruments> board64_component(board64_emit, trades);
        // Segment 54's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board54_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients54_gateway54, b, n);
            sim::write_blocking(to_clients54_gatewayconvenience, b, n);
            sim::write_blocking(to_equityoptions, b, n);
            sim::write_blocking(to_equityoptions323, b, n);
        };
        sim::components::Engine<decltype(board54_emit), sim::segment54_instruments> board54_component(board54_emit, trades);
        // Segment 50's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board50_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients50_gateway50, b, n);
            sim::write_blocking(to_clients50_gatewayconvenience, b, n);
            sim::write_blocking(to_rateoptions, b, n);
        };
        sim::components::Engine<decltype(board50_emit), sim::segment50_instruments> board50_component(board50_emit, trades);
        // Segment 82's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board82_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients82_gateway82, b, n);
            sim::write_blocking(to_clients82_gatewayconvenience, b, n);
            sim::write_blocking(to_rates, b, n);
            sim::write_blocking(to_cbotinterestratefuturesii, b, n);
        };
        sim::components::Engine<decltype(board82_emit), sim::segment82_instruments> board82_component(board82_emit, trades);
        // Segment 52's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board52_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients52_gateway52, b, n);
            sim::write_blocking(to_clients52_gatewayconvenience, b, n);
            sim::write_blocking(to_fxoptions, b, n);
        };
        sim::components::Engine<decltype(board52_emit), sim::segment52_instruments> board52_component(board52_emit, trades);
        // Segment 56's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board56_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients56_gateway56, b, n);
            sim::write_blocking(to_clients56_gatewayconvenience, b, n);
            sim::write_blocking(to_nymexcrudeandcruderefinedoptions, b, n);
        };
        sim::components::Engine<decltype(board56_emit), sim::segment56_instruments> board56_component(board56_emit, trades);
        // Segment 58's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board58_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients58_gateway58, b, n);
            sim::write_blocking(to_clients58_gatewayconvenience, b, n);
            sim::write_blocking(to_cbotinterestrateoptions, b, n);
        };
        sim::components::Engine<decltype(board58_emit), sim::segment58_instruments> board58_component(board58_emit, trades);
        // Segment 60's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board60_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients60_gateway60, b, n);
            sim::write_blocking(to_clients60_gatewayconvenience, b, n);
            sim::write_blocking(to_cbotcommodityoptions, b, n);
            sim::write_blocking(to_bmdfutures, b, n);
        };
        sim::components::Engine<decltype(board60_emit), sim::segment60_instruments> board60_component(board60_emit, trades);
        // Segment 61's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board61_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients61_gateway61, b, n);
            sim::write_blocking(to_clients61_gatewayconvenience, b, n);
            sim::write_blocking(to_channel353, b, n);
        };
        sim::components::Engine<decltype(board61_emit), sim::segment61_instruments> board61_component(board61_emit, trades);
        // Segment 62's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board62_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients62_gateway62, b, n);
            sim::write_blocking(to_clients62_gatewayconvenience, b, n);
            sim::write_blocking(to_channel324, b, n);
        };
        sim::components::Engine<decltype(board62_emit), sim::segment62_instruments> board62_component(board62_emit, trades);
        // Segment 68's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board68_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients68_gateway68, b, n);
            sim::write_blocking(to_clients68_gatewayconvenience, b, n);
            sim::write_blocking(to_equityfutures318, b, n);
            sim::write_blocking(to_cbotequityindexfutures, b, n);
        };
        sim::components::Engine<decltype(board68_emit), sim::segment68_instruments> board68_component(board68_emit, trades);
        // Segment 70's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board70_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients70_gateway70, b, n);
            sim::write_blocking(to_clients70_gatewayconvenience, b, n);
            sim::write_blocking(to_commodityfutures, b, n);
            sim::write_blocking(to_cbotcommodityfutures, b, n);
        };
        sim::components::Engine<decltype(board70_emit), sim::segment70_instruments> board70_component(board70_emit, trades);
        // Segment 71's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board71_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients71_gateway71, b, n);
            sim::write_blocking(to_clients71_gatewayconvenience, b, n);
            sim::write_blocking(to_channel352, b, n);
        };
        sim::components::Engine<decltype(board71_emit), sim::segment71_instruments> board71_component(board71_emit, trades);
        // Segment 72's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board72_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients72_gateway72, b, n);
            sim::write_blocking(to_clients72_gatewayconvenience, b, n);
            sim::write_blocking(to_equityoptions319, b, n);
        };
        sim::components::Engine<decltype(board72_emit), sim::segment72_instruments> board72_component(board72_emit, trades);
        // Segment 74's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board74_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients74_gateway74, b, n);
            sim::write_blocking(to_clients74_gatewayconvenience, b, n);
            sim::write_blocking(to_eventbasedcontracts, b, n);
        };
        sim::components::Engine<decltype(board74_emit), sim::segment74_instruments> board74_component(board74_emit, trades);
        // Segment 76's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board76_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients76_gateway76, b, n);
            sim::write_blocking(to_clients76_gatewayconvenience, b, n);
            sim::write_blocking(to_comexoptions, b, n);
        };
        sim::components::Engine<decltype(board76_emit), sim::segment76_instruments> board76_component(board76_emit, trades);
        // Segment 78's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board78_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients78_gateway78, b, n);
            sim::write_blocking(to_clients78_gatewayconvenience, b, n);
            sim::write_blocking(to_nymexnatgasandothernoncrudeenergyfutures, b, n);
        };
        sim::components::Engine<decltype(board78_emit), sim::segment78_instruments> board78_component(board78_emit, trades);
        // Segment 80's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board80_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients80_gateway80, b, n);
            sim::write_blocking(to_clients80_gatewayconvenience, b, n);
            sim::write_blocking(to_nymexcrudeandcruderefinedfutures, b, n);
        };
        sim::components::Engine<decltype(board80_emit), sim::segment80_instruments> board80_component(board80_emit, trades);
        // Segment 84's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board84_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients84_gateway84, b, n);
            sim::write_blocking(to_clients84_gatewayconvenience, b, n);
            sim::write_blocking(to_cbotinterestratefutures, b, n);
        };
        sim::components::Engine<decltype(board84_emit), sim::segment84_instruments> board84_component(board84_emit, trades);
        // Segment 88's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board88_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients88_gateway88, b, n);
            sim::write_blocking(to_clients88_gatewayconvenience, b, n);
            sim::write_blocking(to_fxfutures, b, n);
        };
        sim::components::Engine<decltype(board88_emit), sim::segment88_instruments> board88_component(board88_emit, trades);
        // Segment 90's engine: its events framed onto the queues of the gateway and of each feed of its segment.
        auto board90_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients90_gateway90, b, n);
            sim::write_blocking(to_clients90_gatewayconvenience, b, n);
            sim::write_blocking(to_eventcontractsii, b, n);
        };
        sim::components::Engine<decltype(board90_emit), sim::segment90_instruments> board90_component(board90_emit, trades);
        // The trading day: it asks the engine for each change of phase over the Ipc, on a link of
        // its own. A served venue asks on the clock, at the seconds its simulator.ini gives; the
        // startup run asks between its turns.
        auto day_emit = [&](const char* b, std::size_t n) { sim::write_blocking(from_day64, b, n); sim::write_blocking(from_day54, b, n); sim::write_blocking(from_day50, b, n); sim::write_blocking(from_day82, b, n); sim::write_blocking(from_day52, b, n); sim::write_blocking(from_day56, b, n); sim::write_blocking(from_day58, b, n); sim::write_blocking(from_day60, b, n); sim::write_blocking(from_day61, b, n); sim::write_blocking(from_day62, b, n); sim::write_blocking(from_day68, b, n); sim::write_blocking(from_day70, b, n); sim::write_blocking(from_day71, b, n); sim::write_blocking(from_day72, b, n); sim::write_blocking(from_day74, b, n); sim::write_blocking(from_day76, b, n); sim::write_blocking(from_day78, b, n); sim::write_blocking(from_day80, b, n); sim::write_blocking(from_day84, b, n); sim::write_blocking(from_day88, b, n); sim::write_blocking(from_day90, b, n); };
        sim::components::Day<decltype(day_emit)> day_component(day_emit);
        day_component.off(cfg.day_off);   // the changes the settings turn off for a served day
        if (serve) day_component.serve(cfg.day_at);
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer64_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced64, b, n); };
        sim::components::Sequencer<decltype(sequencer64_emit)> sequencer64_component(sequencer64_emit);
        auto sequencer54_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced54, b, n); };
        sim::components::Sequencer<decltype(sequencer54_emit)> sequencer54_component(sequencer54_emit);
        auto sequencer50_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced50, b, n); };
        sim::components::Sequencer<decltype(sequencer50_emit)> sequencer50_component(sequencer50_emit);
        auto sequencer82_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced82, b, n); };
        sim::components::Sequencer<decltype(sequencer82_emit)> sequencer82_component(sequencer82_emit);
        auto sequencer52_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced52, b, n); };
        sim::components::Sequencer<decltype(sequencer52_emit)> sequencer52_component(sequencer52_emit);
        auto sequencer56_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced56, b, n); };
        sim::components::Sequencer<decltype(sequencer56_emit)> sequencer56_component(sequencer56_emit);
        auto sequencer58_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced58, b, n); };
        sim::components::Sequencer<decltype(sequencer58_emit)> sequencer58_component(sequencer58_emit);
        auto sequencer60_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced60, b, n); };
        sim::components::Sequencer<decltype(sequencer60_emit)> sequencer60_component(sequencer60_emit);
        auto sequencer61_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced61, b, n); };
        sim::components::Sequencer<decltype(sequencer61_emit)> sequencer61_component(sequencer61_emit);
        auto sequencer62_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced62, b, n); };
        sim::components::Sequencer<decltype(sequencer62_emit)> sequencer62_component(sequencer62_emit);
        auto sequencer68_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced68, b, n); };
        sim::components::Sequencer<decltype(sequencer68_emit)> sequencer68_component(sequencer68_emit);
        auto sequencer70_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced70, b, n); };
        sim::components::Sequencer<decltype(sequencer70_emit)> sequencer70_component(sequencer70_emit);
        auto sequencer71_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced71, b, n); };
        sim::components::Sequencer<decltype(sequencer71_emit)> sequencer71_component(sequencer71_emit);
        auto sequencer72_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced72, b, n); };
        sim::components::Sequencer<decltype(sequencer72_emit)> sequencer72_component(sequencer72_emit);
        auto sequencer74_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced74, b, n); };
        sim::components::Sequencer<decltype(sequencer74_emit)> sequencer74_component(sequencer74_emit);
        auto sequencer76_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced76, b, n); };
        sim::components::Sequencer<decltype(sequencer76_emit)> sequencer76_component(sequencer76_emit);
        auto sequencer78_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced78, b, n); };
        sim::components::Sequencer<decltype(sequencer78_emit)> sequencer78_component(sequencer78_emit);
        auto sequencer80_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced80, b, n); };
        sim::components::Sequencer<decltype(sequencer80_emit)> sequencer80_component(sequencer80_emit);
        auto sequencer84_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced84, b, n); };
        sim::components::Sequencer<decltype(sequencer84_emit)> sequencer84_component(sequencer84_emit);
        auto sequencer88_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced88, b, n); };
        sim::components::Sequencer<decltype(sequencer88_emit)> sequencer88_component(sequencer88_emit);
        auto sequencer90_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced90, b, n); };
        sim::components::Sequencer<decltype(sequencer90_emit)> sequencer90_component(sequencer90_emit);

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic64("gateway64 -> makerbasic64");
        sim::MessageQueue from_makerbasic64("makerbasic64 -> gateway64");
        auto makerbasic64_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic64, b, n); };
        sim::traders::Trader<decltype(makerbasic64_send)> makerbasic64("MakerBasic64", "M64", "MAKER", makerbasic64_send);
        makerbasic64.orders().trade(sim::instruments[0]);
        auto makerbasic64_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic64, b, n); };
        std::size_t makerbasic64_client = gateway64.connect(makerbasic64_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic64.orders())>> makerbasic64_strategy(/*mid*/761400000000000, /*spread*/50000000000, /*size*/10, /*levels*/3, /*tick*/25000000000);
        int makerbasic64_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic64_paced{};   // when a served trader next orders
        sim::Turn makerbasic64_turn;
        makerbasic64.login();
        sim::MessageQueue to_takerbasic64("gateway64 -> takerbasic64");
        sim::MessageQueue from_takerbasic64("takerbasic64 -> gateway64");
        auto takerbasic64_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic64, b, n); };
        sim::traders::Trader<decltype(takerbasic64_send)> takerbasic64("TakerBasic64", "T64", "TAKER", takerbasic64_send);
        takerbasic64.orders().trade(sim::instruments[0]);
        auto takerbasic64_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic64, b, n); };
        std::size_t takerbasic64_client = gateway64.connect(takerbasic64_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic64.orders())>> takerbasic64_strategy(/*mid*/761400000000000, /*cross*/50000000000, /*size*/5, /*period*/3);
        int takerbasic64_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic64_paced{};   // when a served trader next orders
        sim::Turn takerbasic64_turn;
        takerbasic64.login();
        sim::MessageQueue to_makerbasic54("gateway54 -> makerbasic54");
        sim::MessageQueue from_makerbasic54("makerbasic54 -> gateway54");
        auto makerbasic54_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic54, b, n); };
        sim::traders::Trader<decltype(makerbasic54_send)> makerbasic54("MakerBasic54", "M54", "MAKER", makerbasic54_send);
        makerbasic54.orders().trade(sim::instruments[1]);
        auto makerbasic54_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic54, b, n); };
        std::size_t makerbasic54_client = gateway54.connect(makerbasic54_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic54.orders())>> makerbasic54_strategy(/*mid*/18000000000000, /*spread*/100000000000, /*size*/10, /*levels*/3, /*tick*/50000000000);
        int makerbasic54_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic54_paced{};   // when a served trader next orders
        sim::Turn makerbasic54_turn;
        makerbasic54.login();
        sim::MessageQueue to_takerbasic54("gateway54 -> takerbasic54");
        sim::MessageQueue from_takerbasic54("takerbasic54 -> gateway54");
        auto takerbasic54_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic54, b, n); };
        sim::traders::Trader<decltype(takerbasic54_send)> takerbasic54("TakerBasic54", "T54", "TAKER", takerbasic54_send);
        takerbasic54.orders().trade(sim::instruments[1]);
        auto takerbasic54_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic54, b, n); };
        std::size_t takerbasic54_client = gateway54.connect(takerbasic54_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic54.orders())>> takerbasic54_strategy(/*mid*/18000000000000, /*cross*/100000000000, /*size*/5, /*period*/3);
        int takerbasic54_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic54_paced{};   // when a served trader next orders
        sim::Turn takerbasic54_turn;
        takerbasic54.login();
        sim::MessageQueue to_makerbasic50("gateway50 -> makerbasic50");
        sim::MessageQueue from_makerbasic50("makerbasic50 -> gateway50");
        auto makerbasic50_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic50, b, n); };
        sim::traders::Trader<decltype(makerbasic50_send)> makerbasic50("MakerBasic50", "M50", "MAKER", makerbasic50_send);
        makerbasic50.orders().trade(sim::instruments[3]);
        auto makerbasic50_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic50, b, n); };
        std::size_t makerbasic50_client = gateway50.connect(makerbasic50_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic50.orders())>> makerbasic50_strategy(/*mid*/4500000000, /*spread*/500000000, /*size*/10, /*levels*/3, /*tick*/250000000);
        int makerbasic50_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic50_paced{};   // when a served trader next orders
        sim::Turn makerbasic50_turn;
        makerbasic50.login();
        sim::MessageQueue to_takerbasic50("gateway50 -> takerbasic50");
        sim::MessageQueue from_takerbasic50("takerbasic50 -> gateway50");
        auto takerbasic50_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic50, b, n); };
        sim::traders::Trader<decltype(takerbasic50_send)> takerbasic50("TakerBasic50", "T50", "TAKER", takerbasic50_send);
        takerbasic50.orders().trade(sim::instruments[3]);
        auto takerbasic50_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic50, b, n); };
        std::size_t takerbasic50_client = gateway50.connect(takerbasic50_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic50.orders())>> takerbasic50_strategy(/*mid*/4500000000, /*cross*/500000000, /*size*/5, /*period*/3);
        int takerbasic50_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic50_paced{};   // when a served trader next orders
        sim::Turn takerbasic50_turn;
        takerbasic50.login();
        sim::MessageQueue to_makerbasic82("gateway82 -> makerbasic82");
        sim::MessageQueue from_makerbasic82("makerbasic82 -> gateway82");
        auto makerbasic82_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic82, b, n); };
        sim::traders::Trader<decltype(makerbasic82_send)> makerbasic82("MakerBasic82", "M82", "MAKER", makerbasic82_send);
        makerbasic82.orders().trade(sim::instruments[4]);
        auto makerbasic82_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic82, b, n); };
        std::size_t makerbasic82_client = gateway82.connect(makerbasic82_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic82.orders())>> makerbasic82_strategy(/*mid*/9587000000000, /*spread*/1000000000, /*size*/10, /*levels*/3, /*tick*/500000000);
        int makerbasic82_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic82_paced{};   // when a served trader next orders
        sim::Turn makerbasic82_turn;
        makerbasic82.login();
        sim::MessageQueue to_takerbasic82("gateway82 -> takerbasic82");
        sim::MessageQueue from_takerbasic82("takerbasic82 -> gateway82");
        auto takerbasic82_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic82, b, n); };
        sim::traders::Trader<decltype(takerbasic82_send)> takerbasic82("TakerBasic82", "T82", "TAKER", takerbasic82_send);
        takerbasic82.orders().trade(sim::instruments[4]);
        auto takerbasic82_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic82, b, n); };
        std::size_t takerbasic82_client = gateway82.connect(takerbasic82_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic82.orders())>> takerbasic82_strategy(/*mid*/9587000000000, /*cross*/1000000000, /*size*/5, /*period*/3);
        int takerbasic82_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic82_paced{};   // when a served trader next orders
        sim::Turn takerbasic82_turn;
        takerbasic82.login();
        sim::MessageQueue to_makerbasic52("gateway52 -> makerbasic52");
        sim::MessageQueue from_makerbasic52("makerbasic52 -> gateway52");
        auto makerbasic52_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic52, b, n); };
        sim::traders::Trader<decltype(makerbasic52_send)> makerbasic52("MakerBasic52", "M52", "MAKER", makerbasic52_send);
        makerbasic52.orders().trade(sim::instruments[7]);
        auto makerbasic52_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic52, b, n); };
        std::size_t makerbasic52_client = gateway52.connect(makerbasic52_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic52.orders())>> makerbasic52_strategy(/*mid*/404000000000, /*spread*/2000000000, /*size*/10, /*levels*/3, /*tick*/1000000000);
        int makerbasic52_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic52_paced{};   // when a served trader next orders
        sim::Turn makerbasic52_turn;
        makerbasic52.login();
        sim::MessageQueue to_takerbasic52("gateway52 -> takerbasic52");
        sim::MessageQueue from_takerbasic52("takerbasic52 -> gateway52");
        auto takerbasic52_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic52, b, n); };
        sim::traders::Trader<decltype(takerbasic52_send)> takerbasic52("TakerBasic52", "T52", "TAKER", takerbasic52_send);
        takerbasic52.orders().trade(sim::instruments[7]);
        auto takerbasic52_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic52, b, n); };
        std::size_t takerbasic52_client = gateway52.connect(takerbasic52_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic52.orders())>> takerbasic52_strategy(/*mid*/404000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic52_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic52_paced{};   // when a served trader next orders
        sim::Turn takerbasic52_turn;
        takerbasic52.login();
        sim::MessageQueue to_makerbasic56("gateway56 -> makerbasic56");
        sim::MessageQueue from_makerbasic56("makerbasic56 -> gateway56");
        auto makerbasic56_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic56, b, n); };
        sim::traders::Trader<decltype(makerbasic56_send)> makerbasic56("MakerBasic56", "M56", "MAKER", makerbasic56_send);
        makerbasic56.orders().trade(sim::instruments[8]);
        auto makerbasic56_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic56, b, n); };
        std::size_t makerbasic56_client = gateway56.connect(makerbasic56_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic56.orders())>> makerbasic56_strategy(/*mid*/280000000000, /*spread*/2000000000, /*size*/10, /*levels*/3, /*tick*/1000000000);
        int makerbasic56_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic56_paced{};   // when a served trader next orders
        sim::Turn makerbasic56_turn;
        makerbasic56.login();
        sim::MessageQueue to_takerbasic56("gateway56 -> takerbasic56");
        sim::MessageQueue from_takerbasic56("takerbasic56 -> gateway56");
        auto takerbasic56_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic56, b, n); };
        sim::traders::Trader<decltype(takerbasic56_send)> takerbasic56("TakerBasic56", "T56", "TAKER", takerbasic56_send);
        takerbasic56.orders().trade(sim::instruments[8]);
        auto takerbasic56_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic56, b, n); };
        std::size_t takerbasic56_client = gateway56.connect(takerbasic56_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic56.orders())>> takerbasic56_strategy(/*mid*/280000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic56_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic56_paced{};   // when a served trader next orders
        sim::Turn takerbasic56_turn;
        takerbasic56.login();
        sim::MessageQueue to_makerbasic58("gateway58 -> makerbasic58");
        sim::MessageQueue from_makerbasic58("makerbasic58 -> gateway58");
        auto makerbasic58_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic58, b, n); };
        sim::traders::Trader<decltype(makerbasic58_send)> makerbasic58("MakerBasic58", "M58", "MAKER", makerbasic58_send);
        makerbasic58.orders().trade(sim::instruments[9]);
        auto makerbasic58_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic58, b, n); };
        std::size_t makerbasic58_client = gateway58.connect(makerbasic58_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic58.orders())>> makerbasic58_strategy(/*mid*/984375000, /*spread*/31250000, /*size*/10, /*levels*/3, /*tick*/15625000);
        int makerbasic58_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic58_paced{};   // when a served trader next orders
        sim::Turn makerbasic58_turn;
        makerbasic58.login();
        sim::MessageQueue to_takerbasic58("gateway58 -> takerbasic58");
        sim::MessageQueue from_takerbasic58("takerbasic58 -> gateway58");
        auto takerbasic58_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic58, b, n); };
        sim::traders::Trader<decltype(takerbasic58_send)> takerbasic58("TakerBasic58", "T58", "TAKER", takerbasic58_send);
        takerbasic58.orders().trade(sim::instruments[9]);
        auto takerbasic58_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic58, b, n); };
        std::size_t takerbasic58_client = gateway58.connect(takerbasic58_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic58.orders())>> takerbasic58_strategy(/*mid*/984375000, /*cross*/31250000, /*size*/5, /*period*/3);
        int takerbasic58_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic58_paced{};   // when a served trader next orders
        sim::Turn takerbasic58_turn;
        takerbasic58.login();
        sim::MessageQueue to_makerbasic60("gateway60 -> makerbasic60");
        sim::MessageQueue from_makerbasic60("makerbasic60 -> gateway60");
        auto makerbasic60_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic60, b, n); };
        sim::traders::Trader<decltype(makerbasic60_send)> makerbasic60("MakerBasic60", "M60", "MAKER", makerbasic60_send);
        makerbasic60.orders().trade(sim::instruments[11]);
        auto makerbasic60_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic60, b, n); };
        std::size_t makerbasic60_client = gateway60.connect(makerbasic60_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic60.orders())>> makerbasic60_strategy(/*mid*/1135000000000, /*spread*/10000000000, /*size*/10, /*levels*/3, /*tick*/5000000000);
        int makerbasic60_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic60_paced{};   // when a served trader next orders
        sim::Turn makerbasic60_turn;
        makerbasic60.login();
        sim::MessageQueue to_takerbasic60("gateway60 -> takerbasic60");
        sim::MessageQueue from_takerbasic60("takerbasic60 -> gateway60");
        auto takerbasic60_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic60, b, n); };
        sim::traders::Trader<decltype(takerbasic60_send)> takerbasic60("TakerBasic60", "T60", "TAKER", takerbasic60_send);
        takerbasic60.orders().trade(sim::instruments[11]);
        auto takerbasic60_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic60, b, n); };
        std::size_t takerbasic60_client = gateway60.connect(takerbasic60_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic60.orders())>> takerbasic60_strategy(/*mid*/1135000000000, /*cross*/10000000000, /*size*/5, /*period*/3);
        int takerbasic60_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic60_paced{};   // when a served trader next orders
        sim::Turn takerbasic60_turn;
        takerbasic60.login();
        sim::MessageQueue to_makerbasic62("gateway62 -> makerbasic62");
        sim::MessageQueue from_makerbasic62("makerbasic62 -> gateway62");
        auto makerbasic62_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic62, b, n); };
        sim::traders::Trader<decltype(makerbasic62_send)> makerbasic62("MakerBasic62", "M62", "MAKER", makerbasic62_send);
        makerbasic62.orders().trade(sim::instruments[13]);
        auto makerbasic62_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic62, b, n); };
        std::size_t makerbasic62_client = gateway62.connect(makerbasic62_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic62.orders())>> makerbasic62_strategy(/*mid*/23534000000000, /*spread*/2000000000, /*size*/10, /*levels*/3, /*tick*/1000000000);
        int makerbasic62_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic62_paced{};   // when a served trader next orders
        sim::Turn makerbasic62_turn;
        makerbasic62.login();
        sim::MessageQueue to_takerbasic62("gateway62 -> takerbasic62");
        sim::MessageQueue from_takerbasic62("takerbasic62 -> gateway62");
        auto takerbasic62_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic62, b, n); };
        sim::traders::Trader<decltype(takerbasic62_send)> takerbasic62("TakerBasic62", "T62", "TAKER", takerbasic62_send);
        takerbasic62.orders().trade(sim::instruments[13]);
        auto takerbasic62_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic62, b, n); };
        std::size_t takerbasic62_client = gateway62.connect(takerbasic62_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic62.orders())>> takerbasic62_strategy(/*mid*/23534000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic62_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic62_paced{};   // when a served trader next orders
        sim::Turn takerbasic62_turn;
        takerbasic62.login();
        sim::MessageQueue to_makerbasic68("gateway68 -> makerbasic68");
        sim::MessageQueue from_makerbasic68("makerbasic68 -> gateway68");
        auto makerbasic68_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic68, b, n); };
        sim::traders::Trader<decltype(makerbasic68_send)> makerbasic68("MakerBasic68", "M68", "MAKER", makerbasic68_send);
        makerbasic68.orders().trade(sim::instruments[15]);
        auto makerbasic68_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic68, b, n); };
        std::size_t makerbasic68_client = gateway68.connect(makerbasic68_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic68.orders())>> makerbasic68_strategy(/*mid*/2853400000000000, /*spread*/50000000000, /*size*/10, /*levels*/3, /*tick*/25000000000);
        int makerbasic68_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic68_paced{};   // when a served trader next orders
        sim::Turn makerbasic68_turn;
        makerbasic68.login();
        sim::MessageQueue to_takerbasic68("gateway68 -> takerbasic68");
        sim::MessageQueue from_takerbasic68("takerbasic68 -> gateway68");
        auto takerbasic68_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic68, b, n); };
        sim::traders::Trader<decltype(takerbasic68_send)> takerbasic68("TakerBasic68", "T68", "TAKER", takerbasic68_send);
        takerbasic68.orders().trade(sim::instruments[15]);
        auto takerbasic68_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic68, b, n); };
        std::size_t takerbasic68_client = gateway68.connect(takerbasic68_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic68.orders())>> takerbasic68_strategy(/*mid*/2853400000000000, /*cross*/50000000000, /*size*/5, /*period*/3);
        int takerbasic68_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic68_paced{};   // when a served trader next orders
        sim::Turn takerbasic68_turn;
        takerbasic68.login();
        sim::MessageQueue to_makerbasic70("gateway70 -> makerbasic70");
        sim::MessageQueue from_makerbasic70("makerbasic70 -> gateway70");
        auto makerbasic70_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic70, b, n); };
        sim::traders::Trader<decltype(makerbasic70_send)> makerbasic70("MakerBasic70", "M70", "MAKER", makerbasic70_send);
        makerbasic70.orders().trade(sim::instruments[18]);
        auto makerbasic70_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic70, b, n); };
        std::size_t makerbasic70_client = gateway70.connect(makerbasic70_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic70.orders())>> makerbasic70_strategy(/*mid*/141000000000000, /*spread*/50000000000, /*size*/10, /*levels*/3, /*tick*/25000000000);
        int makerbasic70_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic70_paced{};   // when a served trader next orders
        sim::Turn makerbasic70_turn;
        makerbasic70.login();
        sim::MessageQueue to_takerbasic70("gateway70 -> takerbasic70");
        sim::MessageQueue from_takerbasic70("takerbasic70 -> gateway70");
        auto takerbasic70_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic70, b, n); };
        sim::traders::Trader<decltype(takerbasic70_send)> takerbasic70("TakerBasic70", "T70", "TAKER", takerbasic70_send);
        takerbasic70.orders().trade(sim::instruments[18]);
        auto takerbasic70_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic70, b, n); };
        std::size_t takerbasic70_client = gateway70.connect(takerbasic70_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic70.orders())>> takerbasic70_strategy(/*mid*/141000000000000, /*cross*/50000000000, /*size*/5, /*period*/3);
        int takerbasic70_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic70_paced{};   // when a served trader next orders
        sim::Turn takerbasic70_turn;
        takerbasic70.login();
        sim::MessageQueue to_makerbasic72("gateway72 -> makerbasic72");
        sim::MessageQueue from_makerbasic72("makerbasic72 -> gateway72");
        auto makerbasic72_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic72, b, n); };
        sim::traders::Trader<decltype(makerbasic72_send)> makerbasic72("MakerBasic72", "M72", "MAKER", makerbasic72_send);
        makerbasic72.orders().trade(sim::instruments[23]);
        auto makerbasic72_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic72, b, n); };
        std::size_t makerbasic72_client = gateway72.connect(makerbasic72_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic72.orders())>> makerbasic72_strategy(/*mid*/45800000000000, /*spread*/100000000000, /*size*/10, /*levels*/3, /*tick*/50000000000);
        int makerbasic72_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic72_paced{};   // when a served trader next orders
        sim::Turn makerbasic72_turn;
        makerbasic72.login();
        sim::MessageQueue to_takerbasic72("gateway72 -> takerbasic72");
        sim::MessageQueue from_takerbasic72("takerbasic72 -> gateway72");
        auto takerbasic72_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic72, b, n); };
        sim::traders::Trader<decltype(takerbasic72_send)> takerbasic72("TakerBasic72", "T72", "TAKER", takerbasic72_send);
        takerbasic72.orders().trade(sim::instruments[23]);
        auto takerbasic72_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic72, b, n); };
        std::size_t takerbasic72_client = gateway72.connect(takerbasic72_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic72.orders())>> takerbasic72_strategy(/*mid*/45800000000000, /*cross*/100000000000, /*size*/5, /*period*/3);
        int takerbasic72_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic72_paced{};   // when a served trader next orders
        sim::Turn takerbasic72_turn;
        takerbasic72.login();
        sim::MessageQueue to_makerbasic74("gateway74 -> makerbasic74");
        sim::MessageQueue from_makerbasic74("makerbasic74 -> gateway74");
        auto makerbasic74_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic74, b, n); };
        sim::traders::Trader<decltype(makerbasic74_send)> makerbasic74("MakerBasic74", "M74", "MAKER", makerbasic74_send);
        makerbasic74.orders().trade(sim::instruments[24]);
        auto makerbasic74_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic74, b, n); };
        std::size_t makerbasic74_client = gateway74.connect(makerbasic74_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic74.orders())>> makerbasic74_strategy(/*mid*/389900000000000, /*spread*/50000000000, /*size*/10, /*levels*/3, /*tick*/25000000000);
        int makerbasic74_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic74_paced{};   // when a served trader next orders
        sim::Turn makerbasic74_turn;
        makerbasic74.login();
        sim::MessageQueue to_takerbasic74("gateway74 -> takerbasic74");
        sim::MessageQueue from_takerbasic74("takerbasic74 -> gateway74");
        auto takerbasic74_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic74, b, n); };
        sim::traders::Trader<decltype(takerbasic74_send)> takerbasic74("TakerBasic74", "T74", "TAKER", takerbasic74_send);
        takerbasic74.orders().trade(sim::instruments[24]);
        auto takerbasic74_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic74, b, n); };
        std::size_t takerbasic74_client = gateway74.connect(takerbasic74_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic74.orders())>> takerbasic74_strategy(/*mid*/389900000000000, /*cross*/50000000000, /*size*/5, /*period*/3);
        int takerbasic74_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic74_paced{};   // when a served trader next orders
        sim::Turn takerbasic74_turn;
        takerbasic74.login();
        sim::MessageQueue to_makerbasic76("gateway76 -> makerbasic76");
        sim::MessageQueue from_makerbasic76("makerbasic76 -> gateway76");
        auto makerbasic76_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic76, b, n); };
        sim::traders::Trader<decltype(makerbasic76_send)> makerbasic76("MakerBasic76", "M76", "MAKER", makerbasic76_send);
        makerbasic76.orders().trade(sim::instruments[25]);
        auto makerbasic76_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic76, b, n); };
        std::size_t makerbasic76_client = gateway76.connect(makerbasic76_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic76.orders())>> makerbasic76_strategy(/*mid*/43000000000, /*spread*/2000000000, /*size*/10, /*levels*/3, /*tick*/1000000000);
        int makerbasic76_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic76_paced{};   // when a served trader next orders
        sim::Turn makerbasic76_turn;
        makerbasic76.login();
        sim::MessageQueue to_takerbasic76("gateway76 -> takerbasic76");
        sim::MessageQueue from_takerbasic76("takerbasic76 -> gateway76");
        auto takerbasic76_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic76, b, n); };
        sim::traders::Trader<decltype(takerbasic76_send)> takerbasic76("TakerBasic76", "T76", "TAKER", takerbasic76_send);
        takerbasic76.orders().trade(sim::instruments[25]);
        auto takerbasic76_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic76, b, n); };
        std::size_t takerbasic76_client = gateway76.connect(takerbasic76_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic76.orders())>> takerbasic76_strategy(/*mid*/43000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic76_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic76_paced{};   // when a served trader next orders
        sim::Turn takerbasic76_turn;
        takerbasic76.login();
        sim::MessageQueue to_makerbasic78("gateway78 -> makerbasic78");
        sim::MessageQueue from_makerbasic78("makerbasic78 -> gateway78");
        auto makerbasic78_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic78, b, n); };
        sim::traders::Trader<decltype(makerbasic78_send)> makerbasic78("MakerBasic78", "M78", "MAKER", makerbasic78_send);
        makerbasic78.orders().trade(sim::instruments[27]);
        auto makerbasic78_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic78, b, n); };
        std::size_t makerbasic78_client = gateway78.connect(makerbasic78_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic78.orders())>> makerbasic78_strategy(/*mid*/3101000000000, /*spread*/2000000000, /*size*/10, /*levels*/3, /*tick*/1000000000);
        int makerbasic78_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic78_paced{};   // when a served trader next orders
        sim::Turn makerbasic78_turn;
        makerbasic78.login();
        sim::MessageQueue to_takerbasic78("gateway78 -> takerbasic78");
        sim::MessageQueue from_takerbasic78("takerbasic78 -> gateway78");
        auto takerbasic78_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic78, b, n); };
        sim::traders::Trader<decltype(takerbasic78_send)> takerbasic78("TakerBasic78", "T78", "TAKER", takerbasic78_send);
        takerbasic78.orders().trade(sim::instruments[27]);
        auto takerbasic78_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic78, b, n); };
        std::size_t takerbasic78_client = gateway78.connect(takerbasic78_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic78.orders())>> takerbasic78_strategy(/*mid*/3101000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic78_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic78_paced{};   // when a served trader next orders
        sim::Turn takerbasic78_turn;
        takerbasic78.login();
        sim::MessageQueue to_makerbasic80("gateway80 -> makerbasic80");
        sim::MessageQueue from_makerbasic80("makerbasic80 -> gateway80");
        auto makerbasic80_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic80, b, n); };
        sim::traders::Trader<decltype(makerbasic80_send)> makerbasic80("MakerBasic80", "M80", "MAKER", makerbasic80_send);
        makerbasic80.orders().trade(sim::instruments[29]);
        auto makerbasic80_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic80, b, n); };
        std::size_t makerbasic80_client = gateway80.connect(makerbasic80_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic80.orders())>> makerbasic80_strategy(/*mid*/10412000000000, /*spread*/2000000000, /*size*/10, /*levels*/3, /*tick*/1000000000);
        int makerbasic80_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic80_paced{};   // when a served trader next orders
        sim::Turn makerbasic80_turn;
        makerbasic80.login();
        sim::MessageQueue to_takerbasic80("gateway80 -> takerbasic80");
        sim::MessageQueue from_takerbasic80("takerbasic80 -> gateway80");
        auto takerbasic80_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic80, b, n); };
        sim::traders::Trader<decltype(takerbasic80_send)> takerbasic80("TakerBasic80", "T80", "TAKER", takerbasic80_send);
        takerbasic80.orders().trade(sim::instruments[29]);
        auto takerbasic80_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic80, b, n); };
        std::size_t takerbasic80_client = gateway80.connect(takerbasic80_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic80.orders())>> takerbasic80_strategy(/*mid*/10412000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic80_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic80_paced{};   // when a served trader next orders
        sim::Turn takerbasic80_turn;
        takerbasic80.login();
        sim::MessageQueue to_makerbasic84("gateway84 -> makerbasic84");
        sim::MessageQueue from_makerbasic84("makerbasic84 -> gateway84");
        auto makerbasic84_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic84, b, n); };
        sim::traders::Trader<decltype(makerbasic84_send)> makerbasic84("MakerBasic84", "M84", "MAKER", makerbasic84_send);
        makerbasic84.orders().trade(sim::instruments[31]);
        auto makerbasic84_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic84, b, n); };
        std::size_t makerbasic84_client = gateway84.connect(makerbasic84_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic84.orders())>> makerbasic84_strategy(/*mid*/9268000000000, /*spread*/1000000000, /*size*/10, /*levels*/3, /*tick*/500000000);
        int makerbasic84_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic84_paced{};   // when a served trader next orders
        sim::Turn makerbasic84_turn;
        makerbasic84.login();
        sim::MessageQueue to_takerbasic84("gateway84 -> takerbasic84");
        sim::MessageQueue from_takerbasic84("takerbasic84 -> gateway84");
        auto takerbasic84_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic84, b, n); };
        sim::traders::Trader<decltype(takerbasic84_send)> takerbasic84("TakerBasic84", "T84", "TAKER", takerbasic84_send);
        takerbasic84.orders().trade(sim::instruments[31]);
        auto takerbasic84_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic84, b, n); };
        std::size_t takerbasic84_client = gateway84.connect(takerbasic84_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic84.orders())>> takerbasic84_strategy(/*mid*/9268000000000, /*cross*/1000000000, /*size*/5, /*period*/3);
        int takerbasic84_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic84_paced{};   // when a served trader next orders
        sim::Turn takerbasic84_turn;
        takerbasic84.login();
        sim::MessageQueue to_makerbasic88("gateway88 -> makerbasic88");
        sim::MessageQueue from_makerbasic88("makerbasic88 -> gateway88");
        auto makerbasic88_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic88, b, n); };
        sim::traders::Trader<decltype(makerbasic88_send)> makerbasic88("MakerBasic88", "M88", "MAKER", makerbasic88_send);
        makerbasic88.orders().trade(sim::instruments[33]);
        auto makerbasic88_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic88, b, n); };
        std::size_t makerbasic88_client = gateway88.connect(makerbasic88_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic88.orders())>> makerbasic88_strategy(/*mid*/136000000000, /*spread*/1000000000, /*size*/10, /*levels*/3, /*tick*/500000000);
        int makerbasic88_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic88_paced{};   // when a served trader next orders
        sim::Turn makerbasic88_turn;
        makerbasic88.login();
        sim::MessageQueue to_takerbasic88("gateway88 -> takerbasic88");
        sim::MessageQueue from_takerbasic88("takerbasic88 -> gateway88");
        auto takerbasic88_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic88, b, n); };
        sim::traders::Trader<decltype(takerbasic88_send)> takerbasic88("TakerBasic88", "T88", "TAKER", takerbasic88_send);
        takerbasic88.orders().trade(sim::instruments[33]);
        auto takerbasic88_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic88, b, n); };
        std::size_t takerbasic88_client = gateway88.connect(takerbasic88_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic88.orders())>> takerbasic88_strategy(/*mid*/136000000000, /*cross*/1000000000, /*size*/5, /*period*/3);
        int takerbasic88_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic88_paced{};   // when a served trader next orders
        sim::Turn takerbasic88_turn;
        takerbasic88.login();
        sim::MessageQueue to_makerbasic90("gateway90 -> makerbasic90");
        sim::MessageQueue from_makerbasic90("makerbasic90 -> gateway90");
        auto makerbasic90_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic90, b, n); };
        sim::traders::Trader<decltype(makerbasic90_send)> makerbasic90("MakerBasic90", "M90", "MAKER", makerbasic90_send);
        makerbasic90.orders().trade(sim::instruments[36]);
        auto makerbasic90_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic90, b, n); };
        std::size_t makerbasic90_client = gateway90.connect(makerbasic90_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic90.orders())>> makerbasic90_strategy(/*mid*/50000000000, /*spread*/2000000000, /*size*/10, /*levels*/3, /*tick*/1000000000);
        int makerbasic90_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic90_paced{};   // when a served trader next orders
        sim::Turn makerbasic90_turn;
        makerbasic90.login();
        sim::MessageQueue to_takerbasic90("gateway90 -> takerbasic90");
        sim::MessageQueue from_takerbasic90("takerbasic90 -> gateway90");
        auto takerbasic90_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic90, b, n); };
        sim::traders::Trader<decltype(takerbasic90_send)> takerbasic90("TakerBasic90", "T90", "TAKER", takerbasic90_send);
        takerbasic90.orders().trade(sim::instruments[36]);
        auto takerbasic90_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic90, b, n); };
        std::size_t takerbasic90_client = gateway90.connect(takerbasic90_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic90.orders())>> takerbasic90_strategy(/*mid*/50000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic90_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic90_paced{};   // when a served trader next orders
        sim::Turn takerbasic90_turn;
        takerbasic90.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gateway64_order_entry;
        std::map<int, std::size_t> gateway64_sessions;
        std::unique_ptr<net::TcpServer> gateway54_order_entry;
        std::map<int, std::size_t> gateway54_sessions;
        std::unique_ptr<net::TcpServer> gateway50_order_entry;
        std::map<int, std::size_t> gateway50_sessions;
        std::unique_ptr<net::TcpServer> gateway82_order_entry;
        std::map<int, std::size_t> gateway82_sessions;
        std::unique_ptr<net::TcpServer> gateway52_order_entry;
        std::map<int, std::size_t> gateway52_sessions;
        std::unique_ptr<net::TcpServer> gateway56_order_entry;
        std::map<int, std::size_t> gateway56_sessions;
        std::unique_ptr<net::TcpServer> gateway58_order_entry;
        std::map<int, std::size_t> gateway58_sessions;
        std::unique_ptr<net::TcpServer> gateway60_order_entry;
        std::map<int, std::size_t> gateway60_sessions;
        std::unique_ptr<net::TcpServer> gateway61_order_entry;
        std::map<int, std::size_t> gateway61_sessions;
        std::unique_ptr<net::TcpServer> gateway62_order_entry;
        std::map<int, std::size_t> gateway62_sessions;
        std::unique_ptr<net::TcpServer> gateway68_order_entry;
        std::map<int, std::size_t> gateway68_sessions;
        std::unique_ptr<net::TcpServer> gateway70_order_entry;
        std::map<int, std::size_t> gateway70_sessions;
        std::unique_ptr<net::TcpServer> gateway71_order_entry;
        std::map<int, std::size_t> gateway71_sessions;
        std::unique_ptr<net::TcpServer> gateway72_order_entry;
        std::map<int, std::size_t> gateway72_sessions;
        std::unique_ptr<net::TcpServer> gateway74_order_entry;
        std::map<int, std::size_t> gateway74_sessions;
        std::unique_ptr<net::TcpServer> gateway76_order_entry;
        std::map<int, std::size_t> gateway76_sessions;
        std::unique_ptr<net::TcpServer> gateway78_order_entry;
        std::map<int, std::size_t> gateway78_sessions;
        std::unique_ptr<net::TcpServer> gateway80_order_entry;
        std::map<int, std::size_t> gateway80_sessions;
        std::unique_ptr<net::TcpServer> gateway84_order_entry;
        std::map<int, std::size_t> gateway84_sessions;
        std::unique_ptr<net::TcpServer> gateway88_order_entry;
        std::map<int, std::size_t> gateway88_sessions;
        std::unique_ptr<net::TcpServer> gateway90_order_entry;
        std::map<int, std::size_t> gateway90_sessions;
        std::unique_ptr<net::TcpServer> gatewayconvenience_order_entry;
        std::map<int, std::size_t> gatewayconvenience_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gateway64_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway64_port);
            gateway54_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway54_port);
            gateway50_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway50_port);
            gateway82_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway82_port);
            gateway52_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway52_port);
            gateway56_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway56_port);
            gateway58_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway58_port);
            gateway60_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway60_port);
            gateway61_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway61_port);
            gateway62_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway62_port);
            gateway68_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway68_port);
            gateway70_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway70_port);
            gateway71_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway71_port);
            gateway72_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway72_port);
            gateway74_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway74_port);
            gateway76_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway76_port);
            gateway78_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway78_port);
            gateway80_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway80_port);
            gateway84_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway84_port);
            gateway88_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway88_port);
            gateway90_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway90_port);
            gatewayconvenience_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayconvenience_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component board64_thread("board64", [&] { return board64_component.step(sequenced64); });
        sim::Component sequencer64_thread("sequencer64", [&] { return sequencer64_component.step(to_sequencer64_gateway64, to_sequencer64_gatewayconvenience, from_day64); });
        sim::Component board54_thread("board54", [&] { return board54_component.step(sequenced54); });
        sim::Component sequencer54_thread("sequencer54", [&] { return sequencer54_component.step(to_sequencer54_gateway54, to_sequencer54_gatewayconvenience, from_day54); });
        sim::Component board50_thread("board50", [&] { return board50_component.step(sequenced50); });
        sim::Component sequencer50_thread("sequencer50", [&] { return sequencer50_component.step(to_sequencer50_gateway50, to_sequencer50_gatewayconvenience, from_day50); });
        sim::Component board82_thread("board82", [&] { return board82_component.step(sequenced82); });
        sim::Component sequencer82_thread("sequencer82", [&] { return sequencer82_component.step(to_sequencer82_gateway82, to_sequencer82_gatewayconvenience, from_day82); });
        sim::Component board52_thread("board52", [&] { return board52_component.step(sequenced52); });
        sim::Component sequencer52_thread("sequencer52", [&] { return sequencer52_component.step(to_sequencer52_gateway52, to_sequencer52_gatewayconvenience, from_day52); });
        sim::Component board56_thread("board56", [&] { return board56_component.step(sequenced56); });
        sim::Component sequencer56_thread("sequencer56", [&] { return sequencer56_component.step(to_sequencer56_gateway56, to_sequencer56_gatewayconvenience, from_day56); });
        sim::Component board58_thread("board58", [&] { return board58_component.step(sequenced58); });
        sim::Component sequencer58_thread("sequencer58", [&] { return sequencer58_component.step(to_sequencer58_gateway58, to_sequencer58_gatewayconvenience, from_day58); });
        sim::Component board60_thread("board60", [&] { return board60_component.step(sequenced60); });
        sim::Component sequencer60_thread("sequencer60", [&] { return sequencer60_component.step(to_sequencer60_gateway60, to_sequencer60_gatewayconvenience, from_day60); });
        sim::Component board61_thread("board61", [&] { return board61_component.step(sequenced61); });
        sim::Component sequencer61_thread("sequencer61", [&] { return sequencer61_component.step(to_sequencer61_gateway61, to_sequencer61_gatewayconvenience, from_day61); });
        sim::Component board62_thread("board62", [&] { return board62_component.step(sequenced62); });
        sim::Component sequencer62_thread("sequencer62", [&] { return sequencer62_component.step(to_sequencer62_gateway62, to_sequencer62_gatewayconvenience, from_day62); });
        sim::Component board68_thread("board68", [&] { return board68_component.step(sequenced68); });
        sim::Component sequencer68_thread("sequencer68", [&] { return sequencer68_component.step(to_sequencer68_gateway68, to_sequencer68_gatewayconvenience, from_day68); });
        sim::Component board70_thread("board70", [&] { return board70_component.step(sequenced70); });
        sim::Component sequencer70_thread("sequencer70", [&] { return sequencer70_component.step(to_sequencer70_gateway70, to_sequencer70_gatewayconvenience, from_day70); });
        sim::Component board71_thread("board71", [&] { return board71_component.step(sequenced71); });
        sim::Component sequencer71_thread("sequencer71", [&] { return sequencer71_component.step(to_sequencer71_gateway71, to_sequencer71_gatewayconvenience, from_day71); });
        sim::Component board72_thread("board72", [&] { return board72_component.step(sequenced72); });
        sim::Component sequencer72_thread("sequencer72", [&] { return sequencer72_component.step(to_sequencer72_gateway72, to_sequencer72_gatewayconvenience, from_day72); });
        sim::Component board74_thread("board74", [&] { return board74_component.step(sequenced74); });
        sim::Component sequencer74_thread("sequencer74", [&] { return sequencer74_component.step(to_sequencer74_gateway74, to_sequencer74_gatewayconvenience, from_day74); });
        sim::Component board76_thread("board76", [&] { return board76_component.step(sequenced76); });
        sim::Component sequencer76_thread("sequencer76", [&] { return sequencer76_component.step(to_sequencer76_gateway76, to_sequencer76_gatewayconvenience, from_day76); });
        sim::Component board78_thread("board78", [&] { return board78_component.step(sequenced78); });
        sim::Component sequencer78_thread("sequencer78", [&] { return sequencer78_component.step(to_sequencer78_gateway78, to_sequencer78_gatewayconvenience, from_day78); });
        sim::Component board80_thread("board80", [&] { return board80_component.step(sequenced80); });
        sim::Component sequencer80_thread("sequencer80", [&] { return sequencer80_component.step(to_sequencer80_gateway80, to_sequencer80_gatewayconvenience, from_day80); });
        sim::Component board84_thread("board84", [&] { return board84_component.step(sequenced84); });
        sim::Component sequencer84_thread("sequencer84", [&] { return sequencer84_component.step(to_sequencer84_gateway84, to_sequencer84_gatewayconvenience, from_day84); });
        sim::Component board88_thread("board88", [&] { return board88_component.step(sequenced88); });
        sim::Component sequencer88_thread("sequencer88", [&] { return sequencer88_component.step(to_sequencer88_gateway88, to_sequencer88_gatewayconvenience, from_day88); });
        sim::Component board90_thread("board90", [&] { return board90_component.step(sequenced90); });
        sim::Component sequencer90_thread("sequencer90", [&] { return sequencer90_component.step(to_sequencer90_gateway90, to_sequencer90_gatewayconvenience, from_day90); });
        sim::Component day_thread("day", [&] { return day_component.step(); });
        sim::Component equity_thread("equity", [&] {
            const bool worked = to_equity.read([&](std::string_view message) { equity_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= equity_recovery_due) {
                equity_book.recover(equity_recovery);
                equity_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equity_recovery.last_packet() / 45);
            }
            return worked;
        });
        sim::Component equityoptions_thread("equityoptions", [&] {
            const bool worked = to_equityoptions.read([&](std::string_view message) { equityoptions_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= equityoptions_recovery_due) {
                equityoptions_book.recover(equityoptions_recovery);
                equityoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions_recovery.last_packet() / 260);
            }
            return worked;
        });
        sim::Component rates_thread("rates", [&] {
            const bool worked = to_rates.read([&](std::string_view message) { rates_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= rates_recovery_due) {
                rates_book.recover(rates_recovery);
                rates_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rates_recovery.last_packet() / 190);
            }
            return worked;
        });
        sim::Component rateoptions_thread("rateoptions", [&] {
            const bool worked = to_rateoptions.read([&](std::string_view message) { rateoptions_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= rateoptions_recovery_due) {
                rateoptions_book.recover(rateoptions_recovery);
                rateoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rateoptions_recovery.last_packet() / 55);
            }
            return worked;
        });
        sim::Component fxfutures_thread("fxfutures", [&] {
            const bool worked = to_fxfutures.read([&](std::string_view message) { fxfutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= fxfutures_recovery_due) {
                fxfutures_book.recover(fxfutures_recovery);
                fxfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxfutures_recovery.last_packet() / 90);
            }
            return worked;
        });
        sim::Component commodityfutures_thread("commodityfutures", [&] {
            const bool worked = to_commodityfutures.read([&](std::string_view message) { commodityfutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= commodityfutures_recovery_due) {
                commodityfutures_book.recover(commodityfutures_recovery);
                commodityfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * commodityfutures_recovery.last_packet() / 20);
            }
            return worked;
        });
        sim::Component equityfutures318_thread("equityfutures318", [&] {
            const bool worked = to_equityfutures318.read([&](std::string_view message) { equityfutures318_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= equityfutures318_recovery_due) {
                equityfutures318_book.recover(equityfutures318_recovery);
                equityfutures318_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityfutures318_recovery.last_packet() / 85);
            }
            return worked;
        });
        sim::Component equityoptions319_thread("equityoptions319", [&] {
            const bool worked = to_equityoptions319.read([&](std::string_view message) { equityoptions319_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= equityoptions319_recovery_due) {
                equityoptions319_book.recover(equityoptions319_recovery);
                equityoptions319_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions319_recovery.last_packet() / 55);
            }
            return worked;
        });
        sim::Component fxoptions_thread("fxoptions", [&] {
            const bool worked = to_fxoptions.read([&](std::string_view message) { fxoptions_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= fxoptions_recovery_due) {
                fxoptions_book.recover(fxoptions_recovery);
                fxoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxoptions_recovery.last_packet() / 75);
            }
            return worked;
        });
        sim::Component channel324_thread("channel324", [&] {
            const bool worked = to_channel324.read([&](std::string_view message) { channel324_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= channel324_recovery_due) {
                channel324_book.recover(channel324_recovery);
                channel324_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel324_recovery.last_packet() / 50);
            }
            return worked;
        });
        sim::Component eventbasedcontracts_thread("eventbasedcontracts", [&] {
            const bool worked = to_eventbasedcontracts.read([&](std::string_view message) { eventbasedcontracts_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= eventbasedcontracts_recovery_due) {
                eventbasedcontracts_book.recover(eventbasedcontracts_recovery);
                eventbasedcontracts_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventbasedcontracts_recovery.last_packet() / 90);
            }
            return worked;
        });
        sim::Component eventcontractsii_thread("eventcontractsii", [&] {
            const bool worked = to_eventcontractsii.read([&](std::string_view message) { eventcontractsii_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= eventcontractsii_recovery_due) {
                eventcontractsii_book.recover(eventcontractsii_recovery);
                eventcontractsii_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventcontractsii_recovery.last_packet() / 45);
            }
            return worked;
        });
        sim::Component cbotcommodityfutures_thread("cbotcommodityfutures", [&] {
            const bool worked = to_cbotcommodityfutures.read([&](std::string_view message) { cbotcommodityfutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= cbotcommodityfutures_recovery_due) {
                cbotcommodityfutures_book.recover(cbotcommodityfutures_recovery);
                cbotcommodityfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityfutures_recovery.last_packet() / 50);
            }
            return worked;
        });
        sim::Component cbotcommodityoptions_thread("cbotcommodityoptions", [&] {
            const bool worked = to_cbotcommodityoptions.read([&](std::string_view message) { cbotcommodityoptions_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= cbotcommodityoptions_recovery_due) {
                cbotcommodityoptions_book.recover(cbotcommodityoptions_recovery);
                cbotcommodityoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityoptions_recovery.last_packet() / 50);
            }
            return worked;
        });
        sim::Component cbotinterestratefutures_thread("cbotinterestratefutures", [&] {
            const bool worked = to_cbotinterestratefutures.read([&](std::string_view message) { cbotinterestratefutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= cbotinterestratefutures_recovery_due) {
                cbotinterestratefutures_book.recover(cbotinterestratefutures_recovery);
                cbotinterestratefutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefutures_recovery.last_packet() / 165);
            }
            return worked;
        });
        sim::Component cbotinterestrateoptions_thread("cbotinterestrateoptions", [&] {
            const bool worked = to_cbotinterestrateoptions.read([&](std::string_view message) { cbotinterestrateoptions_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= cbotinterestrateoptions_recovery_due) {
                cbotinterestrateoptions_book.recover(cbotinterestrateoptions_recovery);
                cbotinterestrateoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestrateoptions_recovery.last_packet() / 195);
            }
            return worked;
        });
        sim::Component cbotinterestratefuturesii_thread("cbotinterestratefuturesii", [&] {
            const bool worked = to_cbotinterestratefuturesii.read([&](std::string_view message) { cbotinterestratefuturesii_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= cbotinterestratefuturesii_recovery_due) {
                cbotinterestratefuturesii_book.recover(cbotinterestratefuturesii_recovery);
                cbotinterestratefuturesii_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefuturesii_recovery.last_packet() / 165);
            }
            return worked;
        });
        sim::Component channel352_thread("channel352", [&] {
            const bool worked = to_channel352.read([&](std::string_view message) { channel352_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= channel352_recovery_due) {
                channel352_book.recover(channel352_recovery);
                channel352_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel352_recovery.last_packet() / 50);
            }
            return worked;
        });
        sim::Component channel353_thread("channel353", [&] {
            const bool worked = to_channel353.read([&](std::string_view message) { channel353_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= channel353_recovery_due) {
                channel353_book.recover(channel353_recovery);
                channel353_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel353_recovery.last_packet() / 50);
            }
            return worked;
        });
        sim::Component comexoptions_thread("comexoptions", [&] {
            const bool worked = to_comexoptions.read([&](std::string_view message) { comexoptions_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= comexoptions_recovery_due) {
                comexoptions_book.recover(comexoptions_recovery);
                comexoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * comexoptions_recovery.last_packet() / 1000);
            }
            return worked;
        });
        sim::Component nymexcrudeandcruderefinedfutures_thread("nymexcrudeandcruderefinedfutures", [&] {
            const bool worked = to_nymexcrudeandcruderefinedfutures.read([&](std::string_view message) { nymexcrudeandcruderefinedfutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedfutures_recovery_due) {
                nymexcrudeandcruderefinedfutures_book.recover(nymexcrudeandcruderefinedfutures_recovery);
                nymexcrudeandcruderefinedfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedfutures_recovery.last_packet() / 520);
            }
            return worked;
        });
        sim::Component nymexcrudeandcruderefinedoptions_thread("nymexcrudeandcruderefinedoptions", [&] {
            const bool worked = to_nymexcrudeandcruderefinedoptions.read([&](std::string_view message) { nymexcrudeandcruderefinedoptions_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedoptions_recovery_due) {
                nymexcrudeandcruderefinedoptions_book.recover(nymexcrudeandcruderefinedoptions_recovery);
                nymexcrudeandcruderefinedoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedoptions_recovery.last_packet() / 235);
            }
            return worked;
        });
        sim::Component nymexnatgasandothernoncrudeenergyfutures_thread("nymexnatgasandothernoncrudeenergyfutures", [&] {
            const bool worked = to_nymexnatgasandothernoncrudeenergyfutures.read([&](std::string_view message) { nymexnatgasandothernoncrudeenergyfutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= nymexnatgasandothernoncrudeenergyfutures_recovery_due) {
                nymexnatgasandothernoncrudeenergyfutures_book.recover(nymexnatgasandothernoncrudeenergyfutures_recovery);
                nymexnatgasandothernoncrudeenergyfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexnatgasandothernoncrudeenergyfutures_recovery.last_packet() / 155);
            }
            return worked;
        });
        sim::Component bmdfutures_thread("bmdfutures", [&] {
            const bool worked = to_bmdfutures.read([&](std::string_view message) { bmdfutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= bmdfutures_recovery_due) {
                bmdfutures_book.recover(bmdfutures_recovery);
                bmdfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * bmdfutures_recovery.last_packet() / 20);
            }
            return worked;
        });
        sim::Component equityoptions323_thread("equityoptions323", [&] {
            const bool worked = to_equityoptions323.read([&](std::string_view message) { equityoptions323_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= equityoptions323_recovery_due) {
                equityoptions323_book.recover(equityoptions323_recovery);
                equityoptions323_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions323_recovery.last_packet() / 300);
            }
            return worked;
        });
        sim::Component cbotequityindexfutures_thread("cbotequityindexfutures", [&] {
            const bool worked = to_cbotequityindexfutures.read([&](std::string_view message) { cbotequityindexfutures_events.on_message(message); });
            // The recovery loop snapshots the book, so it comes round on the thread that keeps it.
            if (std::chrono::steady_clock::now() >= cbotequityindexfutures_recovery_due) {
                cbotequityindexfutures_book.recover(cbotequityindexfutures_recovery);
                cbotequityindexfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotequityindexfutures_recovery.last_packet() / 30);
            }
            return worked;
        });
        sim::Component gateway64_thread("gateway64", [&] {
            bool worked = to_clients64_gateway64.read([&](std::string_view message) { gateway64_events.on_message(message); });
            worked = from_makerbasic64.read([&](std::string_view bytes) { gateway64.on_bytes(makerbasic64_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic64.read([&](std::string_view bytes) { gateway64.on_bytes(takerbasic64_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway64_order_entry) worked = gateway64_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway64.on_bytes(gateway64_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway64_sessions.find(fd); gone != gateway64_sessions.end()) {
                    gateway64.disconnect(gone->second);
                    gateway64_sessions.erase(gone);
                }
            }, [&](int fd) { gateway64_sessions.emplace(fd, gateway64.connect([server = gateway64_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway64.tick();
            if (gateway64.ended(makerbasic64_client)) {
                gateway64.disconnect(makerbasic64_client);
                makerbasic64_client = gateway64.connect(makerbasic64_reply);
                worked = true;
            }
            if (gateway64.ended(takerbasic64_client)) {
                gateway64.disconnect(takerbasic64_client);
                takerbasic64_client = gateway64.connect(takerbasic64_reply);
                worked = true;
            }
            for (auto session = gateway64_sessions.begin(); session != gateway64_sessions.end(); ) {
                if (!gateway64.ended(session->second)) { ++session; continue; }
                if (gateway64_order_entry) gateway64_order_entry->close(session->first);
                gateway64.disconnect(session->second);
                session = gateway64_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway54_thread("gateway54", [&] {
            bool worked = to_clients54_gateway54.read([&](std::string_view message) { gateway54_events.on_message(message); });
            worked = from_makerbasic54.read([&](std::string_view bytes) { gateway54.on_bytes(makerbasic54_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic54.read([&](std::string_view bytes) { gateway54.on_bytes(takerbasic54_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway54_order_entry) worked = gateway54_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway54.on_bytes(gateway54_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway54_sessions.find(fd); gone != gateway54_sessions.end()) {
                    gateway54.disconnect(gone->second);
                    gateway54_sessions.erase(gone);
                }
            }, [&](int fd) { gateway54_sessions.emplace(fd, gateway54.connect([server = gateway54_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway54.tick();
            if (gateway54.ended(makerbasic54_client)) {
                gateway54.disconnect(makerbasic54_client);
                makerbasic54_client = gateway54.connect(makerbasic54_reply);
                worked = true;
            }
            if (gateway54.ended(takerbasic54_client)) {
                gateway54.disconnect(takerbasic54_client);
                takerbasic54_client = gateway54.connect(takerbasic54_reply);
                worked = true;
            }
            for (auto session = gateway54_sessions.begin(); session != gateway54_sessions.end(); ) {
                if (!gateway54.ended(session->second)) { ++session; continue; }
                if (gateway54_order_entry) gateway54_order_entry->close(session->first);
                gateway54.disconnect(session->second);
                session = gateway54_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway50_thread("gateway50", [&] {
            bool worked = to_clients50_gateway50.read([&](std::string_view message) { gateway50_events.on_message(message); });
            worked = from_makerbasic50.read([&](std::string_view bytes) { gateway50.on_bytes(makerbasic50_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic50.read([&](std::string_view bytes) { gateway50.on_bytes(takerbasic50_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway50_order_entry) worked = gateway50_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway50.on_bytes(gateway50_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway50_sessions.find(fd); gone != gateway50_sessions.end()) {
                    gateway50.disconnect(gone->second);
                    gateway50_sessions.erase(gone);
                }
            }, [&](int fd) { gateway50_sessions.emplace(fd, gateway50.connect([server = gateway50_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway50.tick();
            if (gateway50.ended(makerbasic50_client)) {
                gateway50.disconnect(makerbasic50_client);
                makerbasic50_client = gateway50.connect(makerbasic50_reply);
                worked = true;
            }
            if (gateway50.ended(takerbasic50_client)) {
                gateway50.disconnect(takerbasic50_client);
                takerbasic50_client = gateway50.connect(takerbasic50_reply);
                worked = true;
            }
            for (auto session = gateway50_sessions.begin(); session != gateway50_sessions.end(); ) {
                if (!gateway50.ended(session->second)) { ++session; continue; }
                if (gateway50_order_entry) gateway50_order_entry->close(session->first);
                gateway50.disconnect(session->second);
                session = gateway50_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway82_thread("gateway82", [&] {
            bool worked = to_clients82_gateway82.read([&](std::string_view message) { gateway82_events.on_message(message); });
            worked = from_makerbasic82.read([&](std::string_view bytes) { gateway82.on_bytes(makerbasic82_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic82.read([&](std::string_view bytes) { gateway82.on_bytes(takerbasic82_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway82_order_entry) worked = gateway82_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway82.on_bytes(gateway82_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway82_sessions.find(fd); gone != gateway82_sessions.end()) {
                    gateway82.disconnect(gone->second);
                    gateway82_sessions.erase(gone);
                }
            }, [&](int fd) { gateway82_sessions.emplace(fd, gateway82.connect([server = gateway82_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway82.tick();
            if (gateway82.ended(makerbasic82_client)) {
                gateway82.disconnect(makerbasic82_client);
                makerbasic82_client = gateway82.connect(makerbasic82_reply);
                worked = true;
            }
            if (gateway82.ended(takerbasic82_client)) {
                gateway82.disconnect(takerbasic82_client);
                takerbasic82_client = gateway82.connect(takerbasic82_reply);
                worked = true;
            }
            for (auto session = gateway82_sessions.begin(); session != gateway82_sessions.end(); ) {
                if (!gateway82.ended(session->second)) { ++session; continue; }
                if (gateway82_order_entry) gateway82_order_entry->close(session->first);
                gateway82.disconnect(session->second);
                session = gateway82_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway52_thread("gateway52", [&] {
            bool worked = to_clients52_gateway52.read([&](std::string_view message) { gateway52_events.on_message(message); });
            worked = from_makerbasic52.read([&](std::string_view bytes) { gateway52.on_bytes(makerbasic52_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic52.read([&](std::string_view bytes) { gateway52.on_bytes(takerbasic52_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway52_order_entry) worked = gateway52_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway52.on_bytes(gateway52_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway52_sessions.find(fd); gone != gateway52_sessions.end()) {
                    gateway52.disconnect(gone->second);
                    gateway52_sessions.erase(gone);
                }
            }, [&](int fd) { gateway52_sessions.emplace(fd, gateway52.connect([server = gateway52_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway52.tick();
            if (gateway52.ended(makerbasic52_client)) {
                gateway52.disconnect(makerbasic52_client);
                makerbasic52_client = gateway52.connect(makerbasic52_reply);
                worked = true;
            }
            if (gateway52.ended(takerbasic52_client)) {
                gateway52.disconnect(takerbasic52_client);
                takerbasic52_client = gateway52.connect(takerbasic52_reply);
                worked = true;
            }
            for (auto session = gateway52_sessions.begin(); session != gateway52_sessions.end(); ) {
                if (!gateway52.ended(session->second)) { ++session; continue; }
                if (gateway52_order_entry) gateway52_order_entry->close(session->first);
                gateway52.disconnect(session->second);
                session = gateway52_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway56_thread("gateway56", [&] {
            bool worked = to_clients56_gateway56.read([&](std::string_view message) { gateway56_events.on_message(message); });
            worked = from_makerbasic56.read([&](std::string_view bytes) { gateway56.on_bytes(makerbasic56_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic56.read([&](std::string_view bytes) { gateway56.on_bytes(takerbasic56_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway56_order_entry) worked = gateway56_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway56.on_bytes(gateway56_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway56_sessions.find(fd); gone != gateway56_sessions.end()) {
                    gateway56.disconnect(gone->second);
                    gateway56_sessions.erase(gone);
                }
            }, [&](int fd) { gateway56_sessions.emplace(fd, gateway56.connect([server = gateway56_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway56.tick();
            if (gateway56.ended(makerbasic56_client)) {
                gateway56.disconnect(makerbasic56_client);
                makerbasic56_client = gateway56.connect(makerbasic56_reply);
                worked = true;
            }
            if (gateway56.ended(takerbasic56_client)) {
                gateway56.disconnect(takerbasic56_client);
                takerbasic56_client = gateway56.connect(takerbasic56_reply);
                worked = true;
            }
            for (auto session = gateway56_sessions.begin(); session != gateway56_sessions.end(); ) {
                if (!gateway56.ended(session->second)) { ++session; continue; }
                if (gateway56_order_entry) gateway56_order_entry->close(session->first);
                gateway56.disconnect(session->second);
                session = gateway56_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway58_thread("gateway58", [&] {
            bool worked = to_clients58_gateway58.read([&](std::string_view message) { gateway58_events.on_message(message); });
            worked = from_makerbasic58.read([&](std::string_view bytes) { gateway58.on_bytes(makerbasic58_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic58.read([&](std::string_view bytes) { gateway58.on_bytes(takerbasic58_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway58_order_entry) worked = gateway58_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway58.on_bytes(gateway58_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway58_sessions.find(fd); gone != gateway58_sessions.end()) {
                    gateway58.disconnect(gone->second);
                    gateway58_sessions.erase(gone);
                }
            }, [&](int fd) { gateway58_sessions.emplace(fd, gateway58.connect([server = gateway58_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway58.tick();
            if (gateway58.ended(makerbasic58_client)) {
                gateway58.disconnect(makerbasic58_client);
                makerbasic58_client = gateway58.connect(makerbasic58_reply);
                worked = true;
            }
            if (gateway58.ended(takerbasic58_client)) {
                gateway58.disconnect(takerbasic58_client);
                takerbasic58_client = gateway58.connect(takerbasic58_reply);
                worked = true;
            }
            for (auto session = gateway58_sessions.begin(); session != gateway58_sessions.end(); ) {
                if (!gateway58.ended(session->second)) { ++session; continue; }
                if (gateway58_order_entry) gateway58_order_entry->close(session->first);
                gateway58.disconnect(session->second);
                session = gateway58_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway60_thread("gateway60", [&] {
            bool worked = to_clients60_gateway60.read([&](std::string_view message) { gateway60_events.on_message(message); });
            worked = from_makerbasic60.read([&](std::string_view bytes) { gateway60.on_bytes(makerbasic60_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic60.read([&](std::string_view bytes) { gateway60.on_bytes(takerbasic60_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway60_order_entry) worked = gateway60_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway60.on_bytes(gateway60_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway60_sessions.find(fd); gone != gateway60_sessions.end()) {
                    gateway60.disconnect(gone->second);
                    gateway60_sessions.erase(gone);
                }
            }, [&](int fd) { gateway60_sessions.emplace(fd, gateway60.connect([server = gateway60_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway60.tick();
            if (gateway60.ended(makerbasic60_client)) {
                gateway60.disconnect(makerbasic60_client);
                makerbasic60_client = gateway60.connect(makerbasic60_reply);
                worked = true;
            }
            if (gateway60.ended(takerbasic60_client)) {
                gateway60.disconnect(takerbasic60_client);
                takerbasic60_client = gateway60.connect(takerbasic60_reply);
                worked = true;
            }
            for (auto session = gateway60_sessions.begin(); session != gateway60_sessions.end(); ) {
                if (!gateway60.ended(session->second)) { ++session; continue; }
                if (gateway60_order_entry) gateway60_order_entry->close(session->first);
                gateway60.disconnect(session->second);
                session = gateway60_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway61_thread("gateway61", [&] {
            bool worked = to_clients61_gateway61.read([&](std::string_view message) { gateway61_events.on_message(message); });
            if (gateway61_order_entry) worked = gateway61_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway61.on_bytes(gateway61_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway61_sessions.find(fd); gone != gateway61_sessions.end()) {
                    gateway61.disconnect(gone->second);
                    gateway61_sessions.erase(gone);
                }
            }, [&](int fd) { gateway61_sessions.emplace(fd, gateway61.connect([server = gateway61_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway61.tick();
            for (auto session = gateway61_sessions.begin(); session != gateway61_sessions.end(); ) {
                if (!gateway61.ended(session->second)) { ++session; continue; }
                if (gateway61_order_entry) gateway61_order_entry->close(session->first);
                gateway61.disconnect(session->second);
                session = gateway61_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway62_thread("gateway62", [&] {
            bool worked = to_clients62_gateway62.read([&](std::string_view message) { gateway62_events.on_message(message); });
            worked = from_makerbasic62.read([&](std::string_view bytes) { gateway62.on_bytes(makerbasic62_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic62.read([&](std::string_view bytes) { gateway62.on_bytes(takerbasic62_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway62_order_entry) worked = gateway62_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway62.on_bytes(gateway62_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway62_sessions.find(fd); gone != gateway62_sessions.end()) {
                    gateway62.disconnect(gone->second);
                    gateway62_sessions.erase(gone);
                }
            }, [&](int fd) { gateway62_sessions.emplace(fd, gateway62.connect([server = gateway62_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway62.tick();
            if (gateway62.ended(makerbasic62_client)) {
                gateway62.disconnect(makerbasic62_client);
                makerbasic62_client = gateway62.connect(makerbasic62_reply);
                worked = true;
            }
            if (gateway62.ended(takerbasic62_client)) {
                gateway62.disconnect(takerbasic62_client);
                takerbasic62_client = gateway62.connect(takerbasic62_reply);
                worked = true;
            }
            for (auto session = gateway62_sessions.begin(); session != gateway62_sessions.end(); ) {
                if (!gateway62.ended(session->second)) { ++session; continue; }
                if (gateway62_order_entry) gateway62_order_entry->close(session->first);
                gateway62.disconnect(session->second);
                session = gateway62_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway68_thread("gateway68", [&] {
            bool worked = to_clients68_gateway68.read([&](std::string_view message) { gateway68_events.on_message(message); });
            worked = from_makerbasic68.read([&](std::string_view bytes) { gateway68.on_bytes(makerbasic68_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic68.read([&](std::string_view bytes) { gateway68.on_bytes(takerbasic68_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway68_order_entry) worked = gateway68_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway68.on_bytes(gateway68_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway68_sessions.find(fd); gone != gateway68_sessions.end()) {
                    gateway68.disconnect(gone->second);
                    gateway68_sessions.erase(gone);
                }
            }, [&](int fd) { gateway68_sessions.emplace(fd, gateway68.connect([server = gateway68_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway68.tick();
            if (gateway68.ended(makerbasic68_client)) {
                gateway68.disconnect(makerbasic68_client);
                makerbasic68_client = gateway68.connect(makerbasic68_reply);
                worked = true;
            }
            if (gateway68.ended(takerbasic68_client)) {
                gateway68.disconnect(takerbasic68_client);
                takerbasic68_client = gateway68.connect(takerbasic68_reply);
                worked = true;
            }
            for (auto session = gateway68_sessions.begin(); session != gateway68_sessions.end(); ) {
                if (!gateway68.ended(session->second)) { ++session; continue; }
                if (gateway68_order_entry) gateway68_order_entry->close(session->first);
                gateway68.disconnect(session->second);
                session = gateway68_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway70_thread("gateway70", [&] {
            bool worked = to_clients70_gateway70.read([&](std::string_view message) { gateway70_events.on_message(message); });
            worked = from_makerbasic70.read([&](std::string_view bytes) { gateway70.on_bytes(makerbasic70_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic70.read([&](std::string_view bytes) { gateway70.on_bytes(takerbasic70_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway70_order_entry) worked = gateway70_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway70.on_bytes(gateway70_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway70_sessions.find(fd); gone != gateway70_sessions.end()) {
                    gateway70.disconnect(gone->second);
                    gateway70_sessions.erase(gone);
                }
            }, [&](int fd) { gateway70_sessions.emplace(fd, gateway70.connect([server = gateway70_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway70.tick();
            if (gateway70.ended(makerbasic70_client)) {
                gateway70.disconnect(makerbasic70_client);
                makerbasic70_client = gateway70.connect(makerbasic70_reply);
                worked = true;
            }
            if (gateway70.ended(takerbasic70_client)) {
                gateway70.disconnect(takerbasic70_client);
                takerbasic70_client = gateway70.connect(takerbasic70_reply);
                worked = true;
            }
            for (auto session = gateway70_sessions.begin(); session != gateway70_sessions.end(); ) {
                if (!gateway70.ended(session->second)) { ++session; continue; }
                if (gateway70_order_entry) gateway70_order_entry->close(session->first);
                gateway70.disconnect(session->second);
                session = gateway70_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway71_thread("gateway71", [&] {
            bool worked = to_clients71_gateway71.read([&](std::string_view message) { gateway71_events.on_message(message); });
            if (gateway71_order_entry) worked = gateway71_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway71.on_bytes(gateway71_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway71_sessions.find(fd); gone != gateway71_sessions.end()) {
                    gateway71.disconnect(gone->second);
                    gateway71_sessions.erase(gone);
                }
            }, [&](int fd) { gateway71_sessions.emplace(fd, gateway71.connect([server = gateway71_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway71.tick();
            for (auto session = gateway71_sessions.begin(); session != gateway71_sessions.end(); ) {
                if (!gateway71.ended(session->second)) { ++session; continue; }
                if (gateway71_order_entry) gateway71_order_entry->close(session->first);
                gateway71.disconnect(session->second);
                session = gateway71_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway72_thread("gateway72", [&] {
            bool worked = to_clients72_gateway72.read([&](std::string_view message) { gateway72_events.on_message(message); });
            worked = from_makerbasic72.read([&](std::string_view bytes) { gateway72.on_bytes(makerbasic72_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic72.read([&](std::string_view bytes) { gateway72.on_bytes(takerbasic72_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway72_order_entry) worked = gateway72_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway72.on_bytes(gateway72_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway72_sessions.find(fd); gone != gateway72_sessions.end()) {
                    gateway72.disconnect(gone->second);
                    gateway72_sessions.erase(gone);
                }
            }, [&](int fd) { gateway72_sessions.emplace(fd, gateway72.connect([server = gateway72_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway72.tick();
            if (gateway72.ended(makerbasic72_client)) {
                gateway72.disconnect(makerbasic72_client);
                makerbasic72_client = gateway72.connect(makerbasic72_reply);
                worked = true;
            }
            if (gateway72.ended(takerbasic72_client)) {
                gateway72.disconnect(takerbasic72_client);
                takerbasic72_client = gateway72.connect(takerbasic72_reply);
                worked = true;
            }
            for (auto session = gateway72_sessions.begin(); session != gateway72_sessions.end(); ) {
                if (!gateway72.ended(session->second)) { ++session; continue; }
                if (gateway72_order_entry) gateway72_order_entry->close(session->first);
                gateway72.disconnect(session->second);
                session = gateway72_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway74_thread("gateway74", [&] {
            bool worked = to_clients74_gateway74.read([&](std::string_view message) { gateway74_events.on_message(message); });
            worked = from_makerbasic74.read([&](std::string_view bytes) { gateway74.on_bytes(makerbasic74_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic74.read([&](std::string_view bytes) { gateway74.on_bytes(takerbasic74_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway74_order_entry) worked = gateway74_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway74.on_bytes(gateway74_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway74_sessions.find(fd); gone != gateway74_sessions.end()) {
                    gateway74.disconnect(gone->second);
                    gateway74_sessions.erase(gone);
                }
            }, [&](int fd) { gateway74_sessions.emplace(fd, gateway74.connect([server = gateway74_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway74.tick();
            if (gateway74.ended(makerbasic74_client)) {
                gateway74.disconnect(makerbasic74_client);
                makerbasic74_client = gateway74.connect(makerbasic74_reply);
                worked = true;
            }
            if (gateway74.ended(takerbasic74_client)) {
                gateway74.disconnect(takerbasic74_client);
                takerbasic74_client = gateway74.connect(takerbasic74_reply);
                worked = true;
            }
            for (auto session = gateway74_sessions.begin(); session != gateway74_sessions.end(); ) {
                if (!gateway74.ended(session->second)) { ++session; continue; }
                if (gateway74_order_entry) gateway74_order_entry->close(session->first);
                gateway74.disconnect(session->second);
                session = gateway74_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway76_thread("gateway76", [&] {
            bool worked = to_clients76_gateway76.read([&](std::string_view message) { gateway76_events.on_message(message); });
            worked = from_makerbasic76.read([&](std::string_view bytes) { gateway76.on_bytes(makerbasic76_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic76.read([&](std::string_view bytes) { gateway76.on_bytes(takerbasic76_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway76_order_entry) worked = gateway76_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway76.on_bytes(gateway76_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway76_sessions.find(fd); gone != gateway76_sessions.end()) {
                    gateway76.disconnect(gone->second);
                    gateway76_sessions.erase(gone);
                }
            }, [&](int fd) { gateway76_sessions.emplace(fd, gateway76.connect([server = gateway76_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway76.tick();
            if (gateway76.ended(makerbasic76_client)) {
                gateway76.disconnect(makerbasic76_client);
                makerbasic76_client = gateway76.connect(makerbasic76_reply);
                worked = true;
            }
            if (gateway76.ended(takerbasic76_client)) {
                gateway76.disconnect(takerbasic76_client);
                takerbasic76_client = gateway76.connect(takerbasic76_reply);
                worked = true;
            }
            for (auto session = gateway76_sessions.begin(); session != gateway76_sessions.end(); ) {
                if (!gateway76.ended(session->second)) { ++session; continue; }
                if (gateway76_order_entry) gateway76_order_entry->close(session->first);
                gateway76.disconnect(session->second);
                session = gateway76_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway78_thread("gateway78", [&] {
            bool worked = to_clients78_gateway78.read([&](std::string_view message) { gateway78_events.on_message(message); });
            worked = from_makerbasic78.read([&](std::string_view bytes) { gateway78.on_bytes(makerbasic78_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic78.read([&](std::string_view bytes) { gateway78.on_bytes(takerbasic78_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway78_order_entry) worked = gateway78_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway78.on_bytes(gateway78_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway78_sessions.find(fd); gone != gateway78_sessions.end()) {
                    gateway78.disconnect(gone->second);
                    gateway78_sessions.erase(gone);
                }
            }, [&](int fd) { gateway78_sessions.emplace(fd, gateway78.connect([server = gateway78_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway78.tick();
            if (gateway78.ended(makerbasic78_client)) {
                gateway78.disconnect(makerbasic78_client);
                makerbasic78_client = gateway78.connect(makerbasic78_reply);
                worked = true;
            }
            if (gateway78.ended(takerbasic78_client)) {
                gateway78.disconnect(takerbasic78_client);
                takerbasic78_client = gateway78.connect(takerbasic78_reply);
                worked = true;
            }
            for (auto session = gateway78_sessions.begin(); session != gateway78_sessions.end(); ) {
                if (!gateway78.ended(session->second)) { ++session; continue; }
                if (gateway78_order_entry) gateway78_order_entry->close(session->first);
                gateway78.disconnect(session->second);
                session = gateway78_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway80_thread("gateway80", [&] {
            bool worked = to_clients80_gateway80.read([&](std::string_view message) { gateway80_events.on_message(message); });
            worked = from_makerbasic80.read([&](std::string_view bytes) { gateway80.on_bytes(makerbasic80_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic80.read([&](std::string_view bytes) { gateway80.on_bytes(takerbasic80_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway80_order_entry) worked = gateway80_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway80.on_bytes(gateway80_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway80_sessions.find(fd); gone != gateway80_sessions.end()) {
                    gateway80.disconnect(gone->second);
                    gateway80_sessions.erase(gone);
                }
            }, [&](int fd) { gateway80_sessions.emplace(fd, gateway80.connect([server = gateway80_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway80.tick();
            if (gateway80.ended(makerbasic80_client)) {
                gateway80.disconnect(makerbasic80_client);
                makerbasic80_client = gateway80.connect(makerbasic80_reply);
                worked = true;
            }
            if (gateway80.ended(takerbasic80_client)) {
                gateway80.disconnect(takerbasic80_client);
                takerbasic80_client = gateway80.connect(takerbasic80_reply);
                worked = true;
            }
            for (auto session = gateway80_sessions.begin(); session != gateway80_sessions.end(); ) {
                if (!gateway80.ended(session->second)) { ++session; continue; }
                if (gateway80_order_entry) gateway80_order_entry->close(session->first);
                gateway80.disconnect(session->second);
                session = gateway80_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway84_thread("gateway84", [&] {
            bool worked = to_clients84_gateway84.read([&](std::string_view message) { gateway84_events.on_message(message); });
            worked = from_makerbasic84.read([&](std::string_view bytes) { gateway84.on_bytes(makerbasic84_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic84.read([&](std::string_view bytes) { gateway84.on_bytes(takerbasic84_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway84_order_entry) worked = gateway84_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway84.on_bytes(gateway84_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway84_sessions.find(fd); gone != gateway84_sessions.end()) {
                    gateway84.disconnect(gone->second);
                    gateway84_sessions.erase(gone);
                }
            }, [&](int fd) { gateway84_sessions.emplace(fd, gateway84.connect([server = gateway84_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway84.tick();
            if (gateway84.ended(makerbasic84_client)) {
                gateway84.disconnect(makerbasic84_client);
                makerbasic84_client = gateway84.connect(makerbasic84_reply);
                worked = true;
            }
            if (gateway84.ended(takerbasic84_client)) {
                gateway84.disconnect(takerbasic84_client);
                takerbasic84_client = gateway84.connect(takerbasic84_reply);
                worked = true;
            }
            for (auto session = gateway84_sessions.begin(); session != gateway84_sessions.end(); ) {
                if (!gateway84.ended(session->second)) { ++session; continue; }
                if (gateway84_order_entry) gateway84_order_entry->close(session->first);
                gateway84.disconnect(session->second);
                session = gateway84_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway88_thread("gateway88", [&] {
            bool worked = to_clients88_gateway88.read([&](std::string_view message) { gateway88_events.on_message(message); });
            worked = from_makerbasic88.read([&](std::string_view bytes) { gateway88.on_bytes(makerbasic88_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic88.read([&](std::string_view bytes) { gateway88.on_bytes(takerbasic88_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway88_order_entry) worked = gateway88_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway88.on_bytes(gateway88_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway88_sessions.find(fd); gone != gateway88_sessions.end()) {
                    gateway88.disconnect(gone->second);
                    gateway88_sessions.erase(gone);
                }
            }, [&](int fd) { gateway88_sessions.emplace(fd, gateway88.connect([server = gateway88_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway88.tick();
            if (gateway88.ended(makerbasic88_client)) {
                gateway88.disconnect(makerbasic88_client);
                makerbasic88_client = gateway88.connect(makerbasic88_reply);
                worked = true;
            }
            if (gateway88.ended(takerbasic88_client)) {
                gateway88.disconnect(takerbasic88_client);
                takerbasic88_client = gateway88.connect(takerbasic88_reply);
                worked = true;
            }
            for (auto session = gateway88_sessions.begin(); session != gateway88_sessions.end(); ) {
                if (!gateway88.ended(session->second)) { ++session; continue; }
                if (gateway88_order_entry) gateway88_order_entry->close(session->first);
                gateway88.disconnect(session->second);
                session = gateway88_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway90_thread("gateway90", [&] {
            bool worked = to_clients90_gateway90.read([&](std::string_view message) { gateway90_events.on_message(message); });
            worked = from_makerbasic90.read([&](std::string_view bytes) { gateway90.on_bytes(makerbasic90_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic90.read([&](std::string_view bytes) { gateway90.on_bytes(takerbasic90_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway90_order_entry) worked = gateway90_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway90.on_bytes(gateway90_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway90_sessions.find(fd); gone != gateway90_sessions.end()) {
                    gateway90.disconnect(gone->second);
                    gateway90_sessions.erase(gone);
                }
            }, [&](int fd) { gateway90_sessions.emplace(fd, gateway90.connect([server = gateway90_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway90.tick();
            if (gateway90.ended(makerbasic90_client)) {
                gateway90.disconnect(makerbasic90_client);
                makerbasic90_client = gateway90.connect(makerbasic90_reply);
                worked = true;
            }
            if (gateway90.ended(takerbasic90_client)) {
                gateway90.disconnect(takerbasic90_client);
                takerbasic90_client = gateway90.connect(takerbasic90_reply);
                worked = true;
            }
            for (auto session = gateway90_sessions.begin(); session != gateway90_sessions.end(); ) {
                if (!gateway90.ended(session->second)) { ++session; continue; }
                if (gateway90_order_entry) gateway90_order_entry->close(session->first);
                gateway90.disconnect(session->second);
                session = gateway90_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayconvenience_thread("gatewayconvenience", [&] {
            bool worked = to_clients64_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); });
            worked = to_clients54_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients50_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients82_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients52_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients56_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients58_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients60_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients61_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients62_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients68_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients70_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients71_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients72_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients74_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients76_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients78_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients80_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients84_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients88_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients90_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            if (gatewayconvenience_order_entry) worked = gatewayconvenience_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayconvenience.on_bytes(gatewayconvenience_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayconvenience_sessions.find(fd); gone != gatewayconvenience_sessions.end()) {
                    gatewayconvenience.disconnect(gone->second);
                    gatewayconvenience_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayconvenience_sessions.emplace(fd, gatewayconvenience.connect([server = gatewayconvenience_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayconvenience.tick();
            for (auto session = gatewayconvenience_sessions.begin(); session != gatewayconvenience_sessions.end(); ) {
                if (!gatewayconvenience.ended(session->second)) { ++session; continue; }
                if (gatewayconvenience_order_entry) gatewayconvenience_order_entry->close(session->first);
                gatewayconvenience.disconnect(session->second);
                session = gatewayconvenience_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component makerbasic64_thread("makerbasic64", [&] {
            bool worked = to_makerbasic64.read([&](std::string_view bytes) { makerbasic64.on_bytes(bytes.data(), bytes.size()); });
            makerbasic64.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic64.logged_in() && sim::clock::paced() >= makerbasic64_paced) {
                    makerbasic64_strategy.step(makerbasic64.orders());
                    ++makerbasic64_ticks;
                    makerbasic64_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic64_turn.asked()) return worked;
            if (makerbasic64.logged_in()) { makerbasic64_strategy.step(makerbasic64.orders()); ++makerbasic64_ticks; }
            makerbasic64_turn.taken();
            return true;
        });
        sim::Component takerbasic64_thread("takerbasic64", [&] {
            bool worked = to_takerbasic64.read([&](std::string_view bytes) { takerbasic64.on_bytes(bytes.data(), bytes.size()); });
            takerbasic64.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic64.logged_in() && sim::clock::paced() >= takerbasic64_paced) {
                    takerbasic64_strategy.step(takerbasic64.orders());
                    ++takerbasic64_ticks;
                    takerbasic64_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic64_turn.asked()) return worked;
            if (takerbasic64.logged_in()) { takerbasic64_strategy.step(takerbasic64.orders()); ++takerbasic64_ticks; }
            takerbasic64_turn.taken();
            return true;
        });
        sim::Component makerbasic54_thread("makerbasic54", [&] {
            bool worked = to_makerbasic54.read([&](std::string_view bytes) { makerbasic54.on_bytes(bytes.data(), bytes.size()); });
            makerbasic54.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic54.logged_in() && sim::clock::paced() >= makerbasic54_paced) {
                    makerbasic54_strategy.step(makerbasic54.orders());
                    ++makerbasic54_ticks;
                    makerbasic54_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic54_turn.asked()) return worked;
            if (makerbasic54.logged_in()) { makerbasic54_strategy.step(makerbasic54.orders()); ++makerbasic54_ticks; }
            makerbasic54_turn.taken();
            return true;
        });
        sim::Component takerbasic54_thread("takerbasic54", [&] {
            bool worked = to_takerbasic54.read([&](std::string_view bytes) { takerbasic54.on_bytes(bytes.data(), bytes.size()); });
            takerbasic54.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic54.logged_in() && sim::clock::paced() >= takerbasic54_paced) {
                    takerbasic54_strategy.step(takerbasic54.orders());
                    ++takerbasic54_ticks;
                    takerbasic54_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic54_turn.asked()) return worked;
            if (takerbasic54.logged_in()) { takerbasic54_strategy.step(takerbasic54.orders()); ++takerbasic54_ticks; }
            takerbasic54_turn.taken();
            return true;
        });
        sim::Component makerbasic50_thread("makerbasic50", [&] {
            bool worked = to_makerbasic50.read([&](std::string_view bytes) { makerbasic50.on_bytes(bytes.data(), bytes.size()); });
            makerbasic50.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic50.logged_in() && sim::clock::paced() >= makerbasic50_paced) {
                    makerbasic50_strategy.step(makerbasic50.orders());
                    ++makerbasic50_ticks;
                    makerbasic50_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic50_turn.asked()) return worked;
            if (makerbasic50.logged_in()) { makerbasic50_strategy.step(makerbasic50.orders()); ++makerbasic50_ticks; }
            makerbasic50_turn.taken();
            return true;
        });
        sim::Component takerbasic50_thread("takerbasic50", [&] {
            bool worked = to_takerbasic50.read([&](std::string_view bytes) { takerbasic50.on_bytes(bytes.data(), bytes.size()); });
            takerbasic50.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic50.logged_in() && sim::clock::paced() >= takerbasic50_paced) {
                    takerbasic50_strategy.step(takerbasic50.orders());
                    ++takerbasic50_ticks;
                    takerbasic50_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic50_turn.asked()) return worked;
            if (takerbasic50.logged_in()) { takerbasic50_strategy.step(takerbasic50.orders()); ++takerbasic50_ticks; }
            takerbasic50_turn.taken();
            return true;
        });
        sim::Component makerbasic82_thread("makerbasic82", [&] {
            bool worked = to_makerbasic82.read([&](std::string_view bytes) { makerbasic82.on_bytes(bytes.data(), bytes.size()); });
            makerbasic82.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic82.logged_in() && sim::clock::paced() >= makerbasic82_paced) {
                    makerbasic82_strategy.step(makerbasic82.orders());
                    ++makerbasic82_ticks;
                    makerbasic82_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic82_turn.asked()) return worked;
            if (makerbasic82.logged_in()) { makerbasic82_strategy.step(makerbasic82.orders()); ++makerbasic82_ticks; }
            makerbasic82_turn.taken();
            return true;
        });
        sim::Component takerbasic82_thread("takerbasic82", [&] {
            bool worked = to_takerbasic82.read([&](std::string_view bytes) { takerbasic82.on_bytes(bytes.data(), bytes.size()); });
            takerbasic82.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic82.logged_in() && sim::clock::paced() >= takerbasic82_paced) {
                    takerbasic82_strategy.step(takerbasic82.orders());
                    ++takerbasic82_ticks;
                    takerbasic82_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic82_turn.asked()) return worked;
            if (takerbasic82.logged_in()) { takerbasic82_strategy.step(takerbasic82.orders()); ++takerbasic82_ticks; }
            takerbasic82_turn.taken();
            return true;
        });
        sim::Component makerbasic52_thread("makerbasic52", [&] {
            bool worked = to_makerbasic52.read([&](std::string_view bytes) { makerbasic52.on_bytes(bytes.data(), bytes.size()); });
            makerbasic52.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic52.logged_in() && sim::clock::paced() >= makerbasic52_paced) {
                    makerbasic52_strategy.step(makerbasic52.orders());
                    ++makerbasic52_ticks;
                    makerbasic52_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic52_turn.asked()) return worked;
            if (makerbasic52.logged_in()) { makerbasic52_strategy.step(makerbasic52.orders()); ++makerbasic52_ticks; }
            makerbasic52_turn.taken();
            return true;
        });
        sim::Component takerbasic52_thread("takerbasic52", [&] {
            bool worked = to_takerbasic52.read([&](std::string_view bytes) { takerbasic52.on_bytes(bytes.data(), bytes.size()); });
            takerbasic52.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic52.logged_in() && sim::clock::paced() >= takerbasic52_paced) {
                    takerbasic52_strategy.step(takerbasic52.orders());
                    ++takerbasic52_ticks;
                    takerbasic52_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic52_turn.asked()) return worked;
            if (takerbasic52.logged_in()) { takerbasic52_strategy.step(takerbasic52.orders()); ++takerbasic52_ticks; }
            takerbasic52_turn.taken();
            return true;
        });
        sim::Component makerbasic56_thread("makerbasic56", [&] {
            bool worked = to_makerbasic56.read([&](std::string_view bytes) { makerbasic56.on_bytes(bytes.data(), bytes.size()); });
            makerbasic56.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic56.logged_in() && sim::clock::paced() >= makerbasic56_paced) {
                    makerbasic56_strategy.step(makerbasic56.orders());
                    ++makerbasic56_ticks;
                    makerbasic56_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic56_turn.asked()) return worked;
            if (makerbasic56.logged_in()) { makerbasic56_strategy.step(makerbasic56.orders()); ++makerbasic56_ticks; }
            makerbasic56_turn.taken();
            return true;
        });
        sim::Component takerbasic56_thread("takerbasic56", [&] {
            bool worked = to_takerbasic56.read([&](std::string_view bytes) { takerbasic56.on_bytes(bytes.data(), bytes.size()); });
            takerbasic56.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic56.logged_in() && sim::clock::paced() >= takerbasic56_paced) {
                    takerbasic56_strategy.step(takerbasic56.orders());
                    ++takerbasic56_ticks;
                    takerbasic56_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic56_turn.asked()) return worked;
            if (takerbasic56.logged_in()) { takerbasic56_strategy.step(takerbasic56.orders()); ++takerbasic56_ticks; }
            takerbasic56_turn.taken();
            return true;
        });
        sim::Component makerbasic58_thread("makerbasic58", [&] {
            bool worked = to_makerbasic58.read([&](std::string_view bytes) { makerbasic58.on_bytes(bytes.data(), bytes.size()); });
            makerbasic58.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic58.logged_in() && sim::clock::paced() >= makerbasic58_paced) {
                    makerbasic58_strategy.step(makerbasic58.orders());
                    ++makerbasic58_ticks;
                    makerbasic58_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic58_turn.asked()) return worked;
            if (makerbasic58.logged_in()) { makerbasic58_strategy.step(makerbasic58.orders()); ++makerbasic58_ticks; }
            makerbasic58_turn.taken();
            return true;
        });
        sim::Component takerbasic58_thread("takerbasic58", [&] {
            bool worked = to_takerbasic58.read([&](std::string_view bytes) { takerbasic58.on_bytes(bytes.data(), bytes.size()); });
            takerbasic58.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic58.logged_in() && sim::clock::paced() >= takerbasic58_paced) {
                    takerbasic58_strategy.step(takerbasic58.orders());
                    ++takerbasic58_ticks;
                    takerbasic58_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic58_turn.asked()) return worked;
            if (takerbasic58.logged_in()) { takerbasic58_strategy.step(takerbasic58.orders()); ++takerbasic58_ticks; }
            takerbasic58_turn.taken();
            return true;
        });
        sim::Component makerbasic60_thread("makerbasic60", [&] {
            bool worked = to_makerbasic60.read([&](std::string_view bytes) { makerbasic60.on_bytes(bytes.data(), bytes.size()); });
            makerbasic60.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic60.logged_in() && sim::clock::paced() >= makerbasic60_paced) {
                    makerbasic60_strategy.step(makerbasic60.orders());
                    ++makerbasic60_ticks;
                    makerbasic60_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic60_turn.asked()) return worked;
            if (makerbasic60.logged_in()) { makerbasic60_strategy.step(makerbasic60.orders()); ++makerbasic60_ticks; }
            makerbasic60_turn.taken();
            return true;
        });
        sim::Component takerbasic60_thread("takerbasic60", [&] {
            bool worked = to_takerbasic60.read([&](std::string_view bytes) { takerbasic60.on_bytes(bytes.data(), bytes.size()); });
            takerbasic60.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic60.logged_in() && sim::clock::paced() >= takerbasic60_paced) {
                    takerbasic60_strategy.step(takerbasic60.orders());
                    ++takerbasic60_ticks;
                    takerbasic60_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic60_turn.asked()) return worked;
            if (takerbasic60.logged_in()) { takerbasic60_strategy.step(takerbasic60.orders()); ++takerbasic60_ticks; }
            takerbasic60_turn.taken();
            return true;
        });
        sim::Component makerbasic62_thread("makerbasic62", [&] {
            bool worked = to_makerbasic62.read([&](std::string_view bytes) { makerbasic62.on_bytes(bytes.data(), bytes.size()); });
            makerbasic62.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic62.logged_in() && sim::clock::paced() >= makerbasic62_paced) {
                    makerbasic62_strategy.step(makerbasic62.orders());
                    ++makerbasic62_ticks;
                    makerbasic62_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic62_turn.asked()) return worked;
            if (makerbasic62.logged_in()) { makerbasic62_strategy.step(makerbasic62.orders()); ++makerbasic62_ticks; }
            makerbasic62_turn.taken();
            return true;
        });
        sim::Component takerbasic62_thread("takerbasic62", [&] {
            bool worked = to_takerbasic62.read([&](std::string_view bytes) { takerbasic62.on_bytes(bytes.data(), bytes.size()); });
            takerbasic62.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic62.logged_in() && sim::clock::paced() >= takerbasic62_paced) {
                    takerbasic62_strategy.step(takerbasic62.orders());
                    ++takerbasic62_ticks;
                    takerbasic62_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic62_turn.asked()) return worked;
            if (takerbasic62.logged_in()) { takerbasic62_strategy.step(takerbasic62.orders()); ++takerbasic62_ticks; }
            takerbasic62_turn.taken();
            return true;
        });
        sim::Component makerbasic68_thread("makerbasic68", [&] {
            bool worked = to_makerbasic68.read([&](std::string_view bytes) { makerbasic68.on_bytes(bytes.data(), bytes.size()); });
            makerbasic68.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic68.logged_in() && sim::clock::paced() >= makerbasic68_paced) {
                    makerbasic68_strategy.step(makerbasic68.orders());
                    ++makerbasic68_ticks;
                    makerbasic68_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic68_turn.asked()) return worked;
            if (makerbasic68.logged_in()) { makerbasic68_strategy.step(makerbasic68.orders()); ++makerbasic68_ticks; }
            makerbasic68_turn.taken();
            return true;
        });
        sim::Component takerbasic68_thread("takerbasic68", [&] {
            bool worked = to_takerbasic68.read([&](std::string_view bytes) { takerbasic68.on_bytes(bytes.data(), bytes.size()); });
            takerbasic68.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic68.logged_in() && sim::clock::paced() >= takerbasic68_paced) {
                    takerbasic68_strategy.step(takerbasic68.orders());
                    ++takerbasic68_ticks;
                    takerbasic68_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic68_turn.asked()) return worked;
            if (takerbasic68.logged_in()) { takerbasic68_strategy.step(takerbasic68.orders()); ++takerbasic68_ticks; }
            takerbasic68_turn.taken();
            return true;
        });
        sim::Component makerbasic70_thread("makerbasic70", [&] {
            bool worked = to_makerbasic70.read([&](std::string_view bytes) { makerbasic70.on_bytes(bytes.data(), bytes.size()); });
            makerbasic70.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic70.logged_in() && sim::clock::paced() >= makerbasic70_paced) {
                    makerbasic70_strategy.step(makerbasic70.orders());
                    ++makerbasic70_ticks;
                    makerbasic70_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic70_turn.asked()) return worked;
            if (makerbasic70.logged_in()) { makerbasic70_strategy.step(makerbasic70.orders()); ++makerbasic70_ticks; }
            makerbasic70_turn.taken();
            return true;
        });
        sim::Component takerbasic70_thread("takerbasic70", [&] {
            bool worked = to_takerbasic70.read([&](std::string_view bytes) { takerbasic70.on_bytes(bytes.data(), bytes.size()); });
            takerbasic70.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic70.logged_in() && sim::clock::paced() >= takerbasic70_paced) {
                    takerbasic70_strategy.step(takerbasic70.orders());
                    ++takerbasic70_ticks;
                    takerbasic70_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic70_turn.asked()) return worked;
            if (takerbasic70.logged_in()) { takerbasic70_strategy.step(takerbasic70.orders()); ++takerbasic70_ticks; }
            takerbasic70_turn.taken();
            return true;
        });
        sim::Component makerbasic72_thread("makerbasic72", [&] {
            bool worked = to_makerbasic72.read([&](std::string_view bytes) { makerbasic72.on_bytes(bytes.data(), bytes.size()); });
            makerbasic72.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic72.logged_in() && sim::clock::paced() >= makerbasic72_paced) {
                    makerbasic72_strategy.step(makerbasic72.orders());
                    ++makerbasic72_ticks;
                    makerbasic72_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic72_turn.asked()) return worked;
            if (makerbasic72.logged_in()) { makerbasic72_strategy.step(makerbasic72.orders()); ++makerbasic72_ticks; }
            makerbasic72_turn.taken();
            return true;
        });
        sim::Component takerbasic72_thread("takerbasic72", [&] {
            bool worked = to_takerbasic72.read([&](std::string_view bytes) { takerbasic72.on_bytes(bytes.data(), bytes.size()); });
            takerbasic72.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic72.logged_in() && sim::clock::paced() >= takerbasic72_paced) {
                    takerbasic72_strategy.step(takerbasic72.orders());
                    ++takerbasic72_ticks;
                    takerbasic72_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic72_turn.asked()) return worked;
            if (takerbasic72.logged_in()) { takerbasic72_strategy.step(takerbasic72.orders()); ++takerbasic72_ticks; }
            takerbasic72_turn.taken();
            return true;
        });
        sim::Component makerbasic74_thread("makerbasic74", [&] {
            bool worked = to_makerbasic74.read([&](std::string_view bytes) { makerbasic74.on_bytes(bytes.data(), bytes.size()); });
            makerbasic74.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic74.logged_in() && sim::clock::paced() >= makerbasic74_paced) {
                    makerbasic74_strategy.step(makerbasic74.orders());
                    ++makerbasic74_ticks;
                    makerbasic74_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic74_turn.asked()) return worked;
            if (makerbasic74.logged_in()) { makerbasic74_strategy.step(makerbasic74.orders()); ++makerbasic74_ticks; }
            makerbasic74_turn.taken();
            return true;
        });
        sim::Component takerbasic74_thread("takerbasic74", [&] {
            bool worked = to_takerbasic74.read([&](std::string_view bytes) { takerbasic74.on_bytes(bytes.data(), bytes.size()); });
            takerbasic74.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic74.logged_in() && sim::clock::paced() >= takerbasic74_paced) {
                    takerbasic74_strategy.step(takerbasic74.orders());
                    ++takerbasic74_ticks;
                    takerbasic74_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic74_turn.asked()) return worked;
            if (takerbasic74.logged_in()) { takerbasic74_strategy.step(takerbasic74.orders()); ++takerbasic74_ticks; }
            takerbasic74_turn.taken();
            return true;
        });
        sim::Component makerbasic76_thread("makerbasic76", [&] {
            bool worked = to_makerbasic76.read([&](std::string_view bytes) { makerbasic76.on_bytes(bytes.data(), bytes.size()); });
            makerbasic76.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic76.logged_in() && sim::clock::paced() >= makerbasic76_paced) {
                    makerbasic76_strategy.step(makerbasic76.orders());
                    ++makerbasic76_ticks;
                    makerbasic76_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic76_turn.asked()) return worked;
            if (makerbasic76.logged_in()) { makerbasic76_strategy.step(makerbasic76.orders()); ++makerbasic76_ticks; }
            makerbasic76_turn.taken();
            return true;
        });
        sim::Component takerbasic76_thread("takerbasic76", [&] {
            bool worked = to_takerbasic76.read([&](std::string_view bytes) { takerbasic76.on_bytes(bytes.data(), bytes.size()); });
            takerbasic76.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic76.logged_in() && sim::clock::paced() >= takerbasic76_paced) {
                    takerbasic76_strategy.step(takerbasic76.orders());
                    ++takerbasic76_ticks;
                    takerbasic76_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic76_turn.asked()) return worked;
            if (takerbasic76.logged_in()) { takerbasic76_strategy.step(takerbasic76.orders()); ++takerbasic76_ticks; }
            takerbasic76_turn.taken();
            return true;
        });
        sim::Component makerbasic78_thread("makerbasic78", [&] {
            bool worked = to_makerbasic78.read([&](std::string_view bytes) { makerbasic78.on_bytes(bytes.data(), bytes.size()); });
            makerbasic78.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic78.logged_in() && sim::clock::paced() >= makerbasic78_paced) {
                    makerbasic78_strategy.step(makerbasic78.orders());
                    ++makerbasic78_ticks;
                    makerbasic78_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic78_turn.asked()) return worked;
            if (makerbasic78.logged_in()) { makerbasic78_strategy.step(makerbasic78.orders()); ++makerbasic78_ticks; }
            makerbasic78_turn.taken();
            return true;
        });
        sim::Component takerbasic78_thread("takerbasic78", [&] {
            bool worked = to_takerbasic78.read([&](std::string_view bytes) { takerbasic78.on_bytes(bytes.data(), bytes.size()); });
            takerbasic78.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic78.logged_in() && sim::clock::paced() >= takerbasic78_paced) {
                    takerbasic78_strategy.step(takerbasic78.orders());
                    ++takerbasic78_ticks;
                    takerbasic78_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic78_turn.asked()) return worked;
            if (takerbasic78.logged_in()) { takerbasic78_strategy.step(takerbasic78.orders()); ++takerbasic78_ticks; }
            takerbasic78_turn.taken();
            return true;
        });
        sim::Component makerbasic80_thread("makerbasic80", [&] {
            bool worked = to_makerbasic80.read([&](std::string_view bytes) { makerbasic80.on_bytes(bytes.data(), bytes.size()); });
            makerbasic80.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic80.logged_in() && sim::clock::paced() >= makerbasic80_paced) {
                    makerbasic80_strategy.step(makerbasic80.orders());
                    ++makerbasic80_ticks;
                    makerbasic80_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic80_turn.asked()) return worked;
            if (makerbasic80.logged_in()) { makerbasic80_strategy.step(makerbasic80.orders()); ++makerbasic80_ticks; }
            makerbasic80_turn.taken();
            return true;
        });
        sim::Component takerbasic80_thread("takerbasic80", [&] {
            bool worked = to_takerbasic80.read([&](std::string_view bytes) { takerbasic80.on_bytes(bytes.data(), bytes.size()); });
            takerbasic80.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic80.logged_in() && sim::clock::paced() >= takerbasic80_paced) {
                    takerbasic80_strategy.step(takerbasic80.orders());
                    ++takerbasic80_ticks;
                    takerbasic80_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic80_turn.asked()) return worked;
            if (takerbasic80.logged_in()) { takerbasic80_strategy.step(takerbasic80.orders()); ++takerbasic80_ticks; }
            takerbasic80_turn.taken();
            return true;
        });
        sim::Component makerbasic84_thread("makerbasic84", [&] {
            bool worked = to_makerbasic84.read([&](std::string_view bytes) { makerbasic84.on_bytes(bytes.data(), bytes.size()); });
            makerbasic84.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic84.logged_in() && sim::clock::paced() >= makerbasic84_paced) {
                    makerbasic84_strategy.step(makerbasic84.orders());
                    ++makerbasic84_ticks;
                    makerbasic84_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic84_turn.asked()) return worked;
            if (makerbasic84.logged_in()) { makerbasic84_strategy.step(makerbasic84.orders()); ++makerbasic84_ticks; }
            makerbasic84_turn.taken();
            return true;
        });
        sim::Component takerbasic84_thread("takerbasic84", [&] {
            bool worked = to_takerbasic84.read([&](std::string_view bytes) { takerbasic84.on_bytes(bytes.data(), bytes.size()); });
            takerbasic84.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic84.logged_in() && sim::clock::paced() >= takerbasic84_paced) {
                    takerbasic84_strategy.step(takerbasic84.orders());
                    ++takerbasic84_ticks;
                    takerbasic84_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic84_turn.asked()) return worked;
            if (takerbasic84.logged_in()) { takerbasic84_strategy.step(takerbasic84.orders()); ++takerbasic84_ticks; }
            takerbasic84_turn.taken();
            return true;
        });
        sim::Component makerbasic88_thread("makerbasic88", [&] {
            bool worked = to_makerbasic88.read([&](std::string_view bytes) { makerbasic88.on_bytes(bytes.data(), bytes.size()); });
            makerbasic88.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic88.logged_in() && sim::clock::paced() >= makerbasic88_paced) {
                    makerbasic88_strategy.step(makerbasic88.orders());
                    ++makerbasic88_ticks;
                    makerbasic88_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic88_turn.asked()) return worked;
            if (makerbasic88.logged_in()) { makerbasic88_strategy.step(makerbasic88.orders()); ++makerbasic88_ticks; }
            makerbasic88_turn.taken();
            return true;
        });
        sim::Component takerbasic88_thread("takerbasic88", [&] {
            bool worked = to_takerbasic88.read([&](std::string_view bytes) { takerbasic88.on_bytes(bytes.data(), bytes.size()); });
            takerbasic88.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic88.logged_in() && sim::clock::paced() >= takerbasic88_paced) {
                    takerbasic88_strategy.step(takerbasic88.orders());
                    ++takerbasic88_ticks;
                    takerbasic88_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic88_turn.asked()) return worked;
            if (takerbasic88.logged_in()) { takerbasic88_strategy.step(takerbasic88.orders()); ++takerbasic88_ticks; }
            takerbasic88_turn.taken();
            return true;
        });
        sim::Component makerbasic90_thread("makerbasic90", [&] {
            bool worked = to_makerbasic90.read([&](std::string_view bytes) { makerbasic90.on_bytes(bytes.data(), bytes.size()); });
            makerbasic90.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic90.logged_in() && sim::clock::paced() >= makerbasic90_paced) {
                    makerbasic90_strategy.step(makerbasic90.orders());
                    ++makerbasic90_ticks;
                    makerbasic90_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic90_turn.asked()) return worked;
            if (makerbasic90.logged_in()) { makerbasic90_strategy.step(makerbasic90.orders()); ++makerbasic90_ticks; }
            makerbasic90_turn.taken();
            return true;
        });
        sim::Component takerbasic90_thread("takerbasic90", [&] {
            bool worked = to_takerbasic90.read([&](std::string_view bytes) { takerbasic90.on_bytes(bytes.data(), bytes.size()); });
            takerbasic90.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic90.logged_in() && sim::clock::paced() >= takerbasic90_paced) {
                    takerbasic90_strategy.step(takerbasic90.orders());
                    ++takerbasic90_ticks;
                    takerbasic90_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic90_turn.asked()) return worked;
            if (takerbasic90.logged_in()) { takerbasic90_strategy.step(takerbasic90.orders()); ++takerbasic90_ticks; }
            takerbasic90_turn.taken();
            return true;
        });

        board64_thread.start();
        board54_thread.start();
        board50_thread.start();
        board82_thread.start();
        board52_thread.start();
        board56_thread.start();
        board58_thread.start();
        board60_thread.start();
        board61_thread.start();
        board62_thread.start();
        board68_thread.start();
        board70_thread.start();
        board71_thread.start();
        board72_thread.start();
        board74_thread.start();
        board76_thread.start();
        board78_thread.start();
        board80_thread.start();
        board84_thread.start();
        board88_thread.start();
        board90_thread.start();
        sequencer64_thread.start();
        sequencer54_thread.start();
        sequencer50_thread.start();
        sequencer82_thread.start();
        sequencer52_thread.start();
        sequencer56_thread.start();
        sequencer58_thread.start();
        sequencer60_thread.start();
        sequencer61_thread.start();
        sequencer62_thread.start();
        sequencer68_thread.start();
        sequencer70_thread.start();
        sequencer71_thread.start();
        sequencer72_thread.start();
        sequencer74_thread.start();
        sequencer76_thread.start();
        sequencer78_thread.start();
        sequencer80_thread.start();
        sequencer84_thread.start();
        sequencer88_thread.start();
        sequencer90_thread.start();
        day_thread.start();
        equity_thread.start();
        equityoptions_thread.start();
        rates_thread.start();
        rateoptions_thread.start();
        fxfutures_thread.start();
        commodityfutures_thread.start();
        equityfutures318_thread.start();
        equityoptions319_thread.start();
        fxoptions_thread.start();
        channel324_thread.start();
        eventbasedcontracts_thread.start();
        eventcontractsii_thread.start();
        cbotcommodityfutures_thread.start();
        cbotcommodityoptions_thread.start();
        cbotinterestratefutures_thread.start();
        cbotinterestrateoptions_thread.start();
        cbotinterestratefuturesii_thread.start();
        channel352_thread.start();
        channel353_thread.start();
        comexoptions_thread.start();
        nymexcrudeandcruderefinedfutures_thread.start();
        nymexcrudeandcruderefinedoptions_thread.start();
        nymexnatgasandothernoncrudeenergyfutures_thread.start();
        bmdfutures_thread.start();
        equityoptions323_thread.start();
        cbotequityindexfutures_thread.start();
        gateway64_thread.start();
        gateway54_thread.start();
        gateway50_thread.start();
        gateway82_thread.start();
        gateway52_thread.start();
        gateway56_thread.start();
        gateway58_thread.start();
        gateway60_thread.start();
        gateway61_thread.start();
        gateway62_thread.start();
        gateway68_thread.start();
        gateway70_thread.start();
        gateway71_thread.start();
        gateway72_thread.start();
        gateway74_thread.start();
        gateway76_thread.start();
        gateway78_thread.start();
        gateway80_thread.start();
        gateway84_thread.start();
        gateway88_thread.start();
        gateway90_thread.start();
        gatewayconvenience_thread.start();
        makerbasic64_thread.start();
        takerbasic64_thread.start();
        makerbasic54_thread.start();
        takerbasic54_thread.start();
        makerbasic50_thread.start();
        takerbasic50_thread.start();
        makerbasic82_thread.start();
        takerbasic82_thread.start();
        makerbasic52_thread.start();
        takerbasic52_thread.start();
        makerbasic56_thread.start();
        takerbasic56_thread.start();
        makerbasic58_thread.start();
        takerbasic58_thread.start();
        makerbasic60_thread.start();
        takerbasic60_thread.start();
        makerbasic62_thread.start();
        takerbasic62_thread.start();
        makerbasic68_thread.start();
        takerbasic68_thread.start();
        makerbasic70_thread.start();
        takerbasic70_thread.start();
        makerbasic72_thread.start();
        takerbasic72_thread.start();
        makerbasic74_thread.start();
        takerbasic74_thread.start();
        makerbasic76_thread.start();
        takerbasic76_thread.start();
        makerbasic78_thread.start();
        takerbasic78_thread.start();
        makerbasic80_thread.start();
        takerbasic80_thread.start();
        makerbasic84_thread.start();
        takerbasic84_thread.start();
        makerbasic88_thread.start();
        takerbasic88_thread.start();
        makerbasic90_thread.start();
        takerbasic90_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                for (const auto& scheduled : decltype(day_component)::schedule) {
                    if (!(tick == scheduled.tick)) continue;
                    day_component.request(scheduled);
                    settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                }
                makerbasic64_turn.ask();
                settled = makerbasic64_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic64_turn.ask();
                settled = takerbasic64_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic54_turn.ask();
                settled = makerbasic54_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic54_turn.ask();
                settled = takerbasic54_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic50_turn.ask();
                settled = makerbasic50_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic50_turn.ask();
                settled = takerbasic50_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic82_turn.ask();
                settled = makerbasic82_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic82_turn.ask();
                settled = takerbasic82_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic52_turn.ask();
                settled = makerbasic52_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic52_turn.ask();
                settled = takerbasic52_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic56_turn.ask();
                settled = makerbasic56_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic56_turn.ask();
                settled = takerbasic56_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic58_turn.ask();
                settled = makerbasic58_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic58_turn.ask();
                settled = takerbasic58_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic60_turn.ask();
                settled = makerbasic60_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic60_turn.ask();
                settled = takerbasic60_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic62_turn.ask();
                settled = makerbasic62_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic62_turn.ask();
                settled = takerbasic62_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic68_turn.ask();
                settled = makerbasic68_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic68_turn.ask();
                settled = takerbasic68_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic70_turn.ask();
                settled = makerbasic70_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic70_turn.ask();
                settled = takerbasic70_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic72_turn.ask();
                settled = makerbasic72_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic72_turn.ask();
                settled = takerbasic72_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic74_turn.ask();
                settled = makerbasic74_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic74_turn.ask();
                settled = takerbasic74_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic76_turn.ask();
                settled = makerbasic76_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic76_turn.ask();
                settled = takerbasic76_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic78_turn.ask();
                settled = makerbasic78_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic78_turn.ask();
                settled = takerbasic78_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic80_turn.ask();
                settled = makerbasic80_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic80_turn.ask();
                settled = takerbasic80_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic84_turn.ask();
                settled = makerbasic84_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic84_turn.ask();
                settled = takerbasic84_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic88_turn.ask();
                settled = makerbasic88_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic88_turn.ask();
                settled = takerbasic88_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic90_turn.ask();
                settled = makerbasic90_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic90_turn.ask();
                settled = takerbasic90_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            for (const auto& scheduled : decltype(day_component)::schedule) {
                if (!(scheduled.tick >= 20)) continue;
                day_component.request(scheduled);
                settled = sim::quiesce({ &to_sequencer64_gateway64, &to_sequencer54_gateway54, &to_sequencer50_gateway50, &to_sequencer82_gateway82, &to_sequencer52_gateway52, &to_sequencer56_gateway56, &to_sequencer58_gateway58, &to_sequencer60_gateway60, &to_sequencer61_gateway61, &to_sequencer62_gateway62, &to_sequencer68_gateway68, &to_sequencer70_gateway70, &to_sequencer71_gateway71, &to_sequencer72_gateway72, &to_sequencer74_gateway74, &to_sequencer76_gateway76, &to_sequencer78_gateway78, &to_sequencer80_gateway80, &to_sequencer84_gateway84, &to_sequencer88_gateway88, &to_sequencer90_gateway90, &to_sequencer64_gatewayconvenience, &to_sequencer54_gatewayconvenience, &to_sequencer50_gatewayconvenience, &to_sequencer82_gatewayconvenience, &to_sequencer52_gatewayconvenience, &to_sequencer56_gatewayconvenience, &to_sequencer58_gatewayconvenience, &to_sequencer60_gatewayconvenience, &to_sequencer61_gatewayconvenience, &to_sequencer62_gatewayconvenience, &to_sequencer68_gatewayconvenience, &to_sequencer70_gatewayconvenience, &to_sequencer71_gatewayconvenience, &to_sequencer72_gatewayconvenience, &to_sequencer74_gatewayconvenience, &to_sequencer76_gatewayconvenience, &to_sequencer78_gatewayconvenience, &to_sequencer80_gatewayconvenience, &to_sequencer84_gatewayconvenience, &to_sequencer88_gatewayconvenience, &to_sequencer90_gatewayconvenience, &sequenced64, &sequenced54, &sequenced50, &sequenced82, &sequenced52, &sequenced56, &sequenced58, &sequenced60, &sequenced61, &sequenced62, &sequenced68, &sequenced70, &sequenced71, &sequenced72, &sequenced74, &sequenced76, &sequenced78, &sequenced80, &sequenced84, &sequenced88, &sequenced90, &to_clients64_gateway64, &to_clients64_gatewayconvenience, &to_clients54_gateway54, &to_clients54_gatewayconvenience, &to_clients50_gateway50, &to_clients50_gatewayconvenience, &to_clients82_gateway82, &to_clients82_gatewayconvenience, &to_clients52_gateway52, &to_clients52_gatewayconvenience, &to_clients56_gateway56, &to_clients56_gatewayconvenience, &to_clients58_gateway58, &to_clients58_gatewayconvenience, &to_clients60_gateway60, &to_clients60_gatewayconvenience, &to_clients61_gateway61, &to_clients61_gatewayconvenience, &to_clients62_gateway62, &to_clients62_gatewayconvenience, &to_clients68_gateway68, &to_clients68_gatewayconvenience, &to_clients70_gateway70, &to_clients70_gatewayconvenience, &to_clients71_gateway71, &to_clients71_gatewayconvenience, &to_clients72_gateway72, &to_clients72_gatewayconvenience, &to_clients74_gateway74, &to_clients74_gatewayconvenience, &to_clients76_gateway76, &to_clients76_gatewayconvenience, &to_clients78_gateway78, &to_clients78_gatewayconvenience, &to_clients80_gateway80, &to_clients80_gatewayconvenience, &to_clients84_gateway84, &to_clients84_gatewayconvenience, &to_clients88_gateway88, &to_clients88_gatewayconvenience, &to_clients90_gateway90, &to_clients90_gatewayconvenience, &from_day64, &from_day54, &from_day50, &from_day82, &from_day52, &from_day56, &from_day58, &from_day60, &from_day61, &from_day62, &from_day68, &from_day70, &from_day71, &from_day72, &from_day74, &from_day76, &from_day78, &from_day80, &from_day84, &from_day88, &from_day90, &to_equity, &to_equityoptions, &to_rates, &to_rateoptions, &to_fxfutures, &to_commodityfutures, &to_equityfutures318, &to_equityoptions319, &to_fxoptions, &to_channel324, &to_eventbasedcontracts, &to_eventcontractsii, &to_cbotcommodityfutures, &to_cbotcommodityoptions, &to_cbotinterestratefutures, &to_cbotinterestrateoptions, &to_cbotinterestratefuturesii, &to_channel352, &to_channel353, &to_comexoptions, &to_nymexcrudeandcruderefinedfutures, &to_nymexcrudeandcruderefinedoptions, &to_nymexnatgasandothernoncrudeenergyfutures, &to_bmdfutures, &to_equityoptions323, &to_cbotequityindexfutures, &to_makerbasic64, &from_makerbasic64, &to_takerbasic64, &from_takerbasic64, &to_makerbasic54, &from_makerbasic54, &to_takerbasic54, &from_takerbasic54, &to_makerbasic50, &from_makerbasic50, &to_takerbasic50, &from_takerbasic50, &to_makerbasic82, &from_makerbasic82, &to_takerbasic82, &from_takerbasic82, &to_makerbasic52, &from_makerbasic52, &to_takerbasic52, &from_takerbasic52, &to_makerbasic56, &from_makerbasic56, &to_takerbasic56, &from_takerbasic56, &to_makerbasic58, &from_makerbasic58, &to_takerbasic58, &from_takerbasic58, &to_makerbasic60, &from_makerbasic60, &to_takerbasic60, &from_takerbasic60, &to_makerbasic62, &from_makerbasic62, &to_takerbasic62, &from_takerbasic62, &to_makerbasic68, &from_makerbasic68, &to_takerbasic68, &from_takerbasic68, &to_makerbasic70, &from_makerbasic70, &to_takerbasic70, &from_takerbasic70, &to_makerbasic72, &from_makerbasic72, &to_takerbasic72, &from_takerbasic72, &to_makerbasic74, &from_makerbasic74, &to_takerbasic74, &from_takerbasic74, &to_makerbasic76, &from_makerbasic76, &to_takerbasic76, &from_takerbasic76, &to_makerbasic78, &from_makerbasic78, &to_takerbasic78, &from_takerbasic78, &to_makerbasic80, &from_makerbasic80, &to_takerbasic80, &from_takerbasic80, &to_makerbasic84, &from_makerbasic84, &to_takerbasic84, &from_takerbasic84, &to_makerbasic88, &from_makerbasic88, &to_takerbasic88, &from_takerbasic88, &to_makerbasic90, &from_makerbasic90, &to_takerbasic90, &from_takerbasic90 }, { &board64_thread, &board54_thread, &board50_thread, &board82_thread, &board52_thread, &board56_thread, &board58_thread, &board60_thread, &board61_thread, &board62_thread, &board68_thread, &board70_thread, &board71_thread, &board72_thread, &board74_thread, &board76_thread, &board78_thread, &board80_thread, &board84_thread, &board88_thread, &board90_thread, &sequencer64_thread, &sequencer54_thread, &sequencer50_thread, &sequencer82_thread, &sequencer52_thread, &sequencer56_thread, &sequencer58_thread, &sequencer60_thread, &sequencer61_thread, &sequencer62_thread, &sequencer68_thread, &sequencer70_thread, &sequencer71_thread, &sequencer72_thread, &sequencer74_thread, &sequencer76_thread, &sequencer78_thread, &sequencer80_thread, &sequencer84_thread, &sequencer88_thread, &sequencer90_thread, &gateway64_thread, &gateway54_thread, &gateway50_thread, &gateway82_thread, &gateway52_thread, &gateway56_thread, &gateway58_thread, &gateway60_thread, &gateway61_thread, &gateway62_thread, &gateway68_thread, &gateway70_thread, &gateway71_thread, &gateway72_thread, &gateway74_thread, &gateway76_thread, &gateway78_thread, &gateway80_thread, &gateway84_thread, &gateway88_thread, &gateway90_thread, &gatewayconvenience_thread, &day_thread, &equity_thread, &equityoptions_thread, &rates_thread, &rateoptions_thread, &fxfutures_thread, &commodityfutures_thread, &equityfutures318_thread, &equityoptions319_thread, &fxoptions_thread, &channel324_thread, &eventbasedcontracts_thread, &eventcontractsii_thread, &cbotcommodityfutures_thread, &cbotcommodityoptions_thread, &cbotinterestratefutures_thread, &cbotinterestrateoptions_thread, &cbotinterestratefuturesii_thread, &channel352_thread, &channel353_thread, &comexoptions_thread, &nymexcrudeandcruderefinedfutures_thread, &nymexcrudeandcruderefinedoptions_thread, &nymexnatgasandothernoncrudeenergyfutures_thread, &bmdfutures_thread, &equityoptions323_thread, &cbotequityindexfutures_thread, &makerbasic64_thread, &takerbasic64_thread, &makerbasic54_thread, &takerbasic54_thread, &makerbasic50_thread, &takerbasic50_thread, &makerbasic82_thread, &takerbasic82_thread, &makerbasic52_thread, &takerbasic52_thread, &makerbasic56_thread, &takerbasic56_thread, &makerbasic58_thread, &takerbasic58_thread, &makerbasic60_thread, &takerbasic60_thread, &makerbasic62_thread, &takerbasic62_thread, &makerbasic68_thread, &takerbasic68_thread, &makerbasic70_thread, &takerbasic70_thread, &makerbasic72_thread, &takerbasic72_thread, &makerbasic74_thread, &takerbasic74_thread, &makerbasic76_thread, &takerbasic76_thread, &makerbasic78_thread, &takerbasic78_thread, &makerbasic80_thread, &takerbasic80_thread, &makerbasic84_thread, &takerbasic84_thread, &makerbasic88_thread, &takerbasic88_thread, &makerbasic90_thread, &takerbasic90_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("cme-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("cme-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            // The instrument definition loops come round on this thread, which publishes nothing else.
            while (serving.load(std::memory_order_acquire)) {
                // Awake when the next round is due, at the rate Cme states, and at least every 200 ms to see the stop.
                std::this_thread::sleep_until(std::min({ std::chrono::steady_clock::now() + std::chrono::milliseconds(200), equity_definitions_due, equityoptions_definitions_due, rates_definitions_due, rateoptions_definitions_due, fxfutures_definitions_due, commodityfutures_definitions_due, equityfutures318_definitions_due, equityoptions319_definitions_due, fxoptions_definitions_due, channel324_definitions_due, eventbasedcontracts_definitions_due, eventcontractsii_definitions_due, cbotcommodityfutures_definitions_due, cbotcommodityoptions_definitions_due, cbotinterestratefutures_definitions_due, cbotinterestrateoptions_definitions_due, cbotinterestratefuturesii_definitions_due, channel352_definitions_due, channel353_definitions_due, comexoptions_definitions_due, nymexcrudeandcruderefinedfutures_definitions_due, nymexcrudeandcruderefinedoptions_definitions_due, nymexnatgasandothernoncrudeenergyfutures_definitions_due, bmdfutures_definitions_due, equityoptions323_definitions_due, cbotequityindexfutures_definitions_due }));
                if (std::chrono::steady_clock::now() >= equity_definitions_due) {
                    equity_definitions.replay();
                    equity_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equity_looped.last_packet() / 20);
                }
                if (std::chrono::steady_clock::now() >= equityoptions_definitions_due) {
                    equityoptions_definitions.replay();
                    equityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions_looped.last_packet() / 500);
                }
                if (std::chrono::steady_clock::now() >= rates_definitions_due) {
                    rates_definitions.replay();
                    rates_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rates_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= rateoptions_definitions_due) {
                    rateoptions_definitions.replay();
                    rateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rateoptions_looped.last_packet() / 500);
                }
                if (std::chrono::steady_clock::now() >= fxfutures_definitions_due) {
                    fxfutures_definitions.replay();
                    fxfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxfutures_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= commodityfutures_definitions_due) {
                    commodityfutures_definitions.replay();
                    commodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * commodityfutures_looped.last_packet() / 250);
                }
                if (std::chrono::steady_clock::now() >= equityfutures318_definitions_due) {
                    equityfutures318_definitions.replay();
                    equityfutures318_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityfutures318_looped.last_packet() / 25);
                }
                if (std::chrono::steady_clock::now() >= equityoptions319_definitions_due) {
                    equityoptions319_definitions.replay();
                    equityoptions319_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions319_looped.last_packet() / 600);
                }
                if (std::chrono::steady_clock::now() >= fxoptions_definitions_due) {
                    fxoptions_definitions.replay();
                    fxoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxoptions_looped.last_packet() / 600);
                }
                if (std::chrono::steady_clock::now() >= channel324_definitions_due) {
                    channel324_definitions.replay();
                    channel324_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel324_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= eventbasedcontracts_definitions_due) {
                    eventbasedcontracts_definitions.replay();
                    eventbasedcontracts_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventbasedcontracts_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= eventcontractsii_definitions_due) {
                    eventcontractsii_definitions.replay();
                    eventcontractsii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventcontractsii_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= cbotcommodityfutures_definitions_due) {
                    cbotcommodityfutures_definitions.replay();
                    cbotcommodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityfutures_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= cbotcommodityoptions_definitions_due) {
                    cbotcommodityoptions_definitions.replay();
                    cbotcommodityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityoptions_looped.last_packet() / 400);
                }
                if (std::chrono::steady_clock::now() >= cbotinterestratefutures_definitions_due) {
                    cbotinterestratefutures_definitions.replay();
                    cbotinterestratefutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefutures_looped.last_packet() / 50);
                }
                if (std::chrono::steady_clock::now() >= cbotinterestrateoptions_definitions_due) {
                    cbotinterestrateoptions_definitions.replay();
                    cbotinterestrateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestrateoptions_looped.last_packet() / 500);
                }
                if (std::chrono::steady_clock::now() >= cbotinterestratefuturesii_definitions_due) {
                    cbotinterestratefuturesii_definitions.replay();
                    cbotinterestratefuturesii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefuturesii_looped.last_packet() / 50);
                }
                if (std::chrono::steady_clock::now() >= channel352_definitions_due) {
                    channel352_definitions.replay();
                    channel352_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel352_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= channel353_definitions_due) {
                    channel353_definitions.replay();
                    channel353_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel353_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= comexoptions_definitions_due) {
                    comexoptions_definitions.replay();
                    comexoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * comexoptions_looped.last_packet() / 2000);
                }
                if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedfutures_definitions_due) {
                    nymexcrudeandcruderefinedfutures_definitions.replay();
                    nymexcrudeandcruderefinedfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedfutures_looped.last_packet() / 800);
                }
                if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedoptions_definitions_due) {
                    nymexcrudeandcruderefinedoptions_definitions.replay();
                    nymexcrudeandcruderefinedoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedoptions_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= nymexnatgasandothernoncrudeenergyfutures_definitions_due) {
                    nymexnatgasandothernoncrudeenergyfutures_definitions.replay();
                    nymexnatgasandothernoncrudeenergyfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexnatgasandothernoncrudeenergyfutures_looped.last_packet() / 100);
                }
                if (std::chrono::steady_clock::now() >= bmdfutures_definitions_due) {
                    bmdfutures_definitions.replay();
                    bmdfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * bmdfutures_looped.last_packet() / 50);
                }
                if (std::chrono::steady_clock::now() >= equityoptions323_definitions_due) {
                    equityoptions323_definitions.replay();
                    equityoptions323_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions323_looped.last_packet() / 900);
                }
                if (std::chrono::steady_clock::now() >= cbotequityindexfutures_definitions_due) {
                    cbotequityindexfutures_definitions.replay();
                    cbotequityindexfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotequityindexfutures_looped.last_packet() / 20);
                }
            }
            std::puts("cme-simulator: stopping");
        }

        // Stop in producer order. Each link a component reads is closed once it has stopped: nothing
        // reads it again, so a component still writing to it - the gateway answering a trader that
        // has gone - stops waiting for room, and is free to stop in its turn.
        makerbasic64_thread.stop();
        to_makerbasic64.close();
        takerbasic64_thread.stop();
        to_takerbasic64.close();
        makerbasic54_thread.stop();
        to_makerbasic54.close();
        takerbasic54_thread.stop();
        to_takerbasic54.close();
        makerbasic50_thread.stop();
        to_makerbasic50.close();
        takerbasic50_thread.stop();
        to_takerbasic50.close();
        makerbasic82_thread.stop();
        to_makerbasic82.close();
        takerbasic82_thread.stop();
        to_takerbasic82.close();
        makerbasic52_thread.stop();
        to_makerbasic52.close();
        takerbasic52_thread.stop();
        to_takerbasic52.close();
        makerbasic56_thread.stop();
        to_makerbasic56.close();
        takerbasic56_thread.stop();
        to_takerbasic56.close();
        makerbasic58_thread.stop();
        to_makerbasic58.close();
        takerbasic58_thread.stop();
        to_takerbasic58.close();
        makerbasic60_thread.stop();
        to_makerbasic60.close();
        takerbasic60_thread.stop();
        to_takerbasic60.close();
        makerbasic62_thread.stop();
        to_makerbasic62.close();
        takerbasic62_thread.stop();
        to_takerbasic62.close();
        makerbasic68_thread.stop();
        to_makerbasic68.close();
        takerbasic68_thread.stop();
        to_takerbasic68.close();
        makerbasic70_thread.stop();
        to_makerbasic70.close();
        takerbasic70_thread.stop();
        to_takerbasic70.close();
        makerbasic72_thread.stop();
        to_makerbasic72.close();
        takerbasic72_thread.stop();
        to_takerbasic72.close();
        makerbasic74_thread.stop();
        to_makerbasic74.close();
        takerbasic74_thread.stop();
        to_takerbasic74.close();
        makerbasic76_thread.stop();
        to_makerbasic76.close();
        takerbasic76_thread.stop();
        to_takerbasic76.close();
        makerbasic78_thread.stop();
        to_makerbasic78.close();
        takerbasic78_thread.stop();
        to_takerbasic78.close();
        makerbasic80_thread.stop();
        to_makerbasic80.close();
        takerbasic80_thread.stop();
        to_takerbasic80.close();
        makerbasic84_thread.stop();
        to_makerbasic84.close();
        takerbasic84_thread.stop();
        to_takerbasic84.close();
        makerbasic88_thread.stop();
        to_makerbasic88.close();
        takerbasic88_thread.stop();
        to_takerbasic88.close();
        makerbasic90_thread.stop();
        to_makerbasic90.close();
        takerbasic90_thread.stop();
        to_takerbasic90.close();
        gateway64_thread.stop();
        to_clients64_gateway64.close();
        from_makerbasic64.close();
        from_takerbasic64.close();
        gateway54_thread.stop();
        to_clients54_gateway54.close();
        from_makerbasic54.close();
        from_takerbasic54.close();
        gateway50_thread.stop();
        to_clients50_gateway50.close();
        from_makerbasic50.close();
        from_takerbasic50.close();
        gateway82_thread.stop();
        to_clients82_gateway82.close();
        from_makerbasic82.close();
        from_takerbasic82.close();
        gateway52_thread.stop();
        to_clients52_gateway52.close();
        from_makerbasic52.close();
        from_takerbasic52.close();
        gateway56_thread.stop();
        to_clients56_gateway56.close();
        from_makerbasic56.close();
        from_takerbasic56.close();
        gateway58_thread.stop();
        to_clients58_gateway58.close();
        from_makerbasic58.close();
        from_takerbasic58.close();
        gateway60_thread.stop();
        to_clients60_gateway60.close();
        from_makerbasic60.close();
        from_takerbasic60.close();
        gateway61_thread.stop();
        to_clients61_gateway61.close();
        gateway62_thread.stop();
        to_clients62_gateway62.close();
        from_makerbasic62.close();
        from_takerbasic62.close();
        gateway68_thread.stop();
        to_clients68_gateway68.close();
        from_makerbasic68.close();
        from_takerbasic68.close();
        gateway70_thread.stop();
        to_clients70_gateway70.close();
        from_makerbasic70.close();
        from_takerbasic70.close();
        gateway71_thread.stop();
        to_clients71_gateway71.close();
        gateway72_thread.stop();
        to_clients72_gateway72.close();
        from_makerbasic72.close();
        from_takerbasic72.close();
        gateway74_thread.stop();
        to_clients74_gateway74.close();
        from_makerbasic74.close();
        from_takerbasic74.close();
        gateway76_thread.stop();
        to_clients76_gateway76.close();
        from_makerbasic76.close();
        from_takerbasic76.close();
        gateway78_thread.stop();
        to_clients78_gateway78.close();
        from_makerbasic78.close();
        from_takerbasic78.close();
        gateway80_thread.stop();
        to_clients80_gateway80.close();
        from_makerbasic80.close();
        from_takerbasic80.close();
        gateway84_thread.stop();
        to_clients84_gateway84.close();
        from_makerbasic84.close();
        from_takerbasic84.close();
        gateway88_thread.stop();
        to_clients88_gateway88.close();
        from_makerbasic88.close();
        from_takerbasic88.close();
        gateway90_thread.stop();
        to_clients90_gateway90.close();
        from_makerbasic90.close();
        from_takerbasic90.close();
        gatewayconvenience_thread.stop();
        to_clients64_gatewayconvenience.close();
        to_clients54_gatewayconvenience.close();
        to_clients50_gatewayconvenience.close();
        to_clients82_gatewayconvenience.close();
        to_clients52_gatewayconvenience.close();
        to_clients56_gatewayconvenience.close();
        to_clients58_gatewayconvenience.close();
        to_clients60_gatewayconvenience.close();
        to_clients61_gatewayconvenience.close();
        to_clients62_gatewayconvenience.close();
        to_clients68_gatewayconvenience.close();
        to_clients70_gatewayconvenience.close();
        to_clients71_gatewayconvenience.close();
        to_clients72_gatewayconvenience.close();
        to_clients74_gatewayconvenience.close();
        to_clients76_gatewayconvenience.close();
        to_clients78_gatewayconvenience.close();
        to_clients80_gatewayconvenience.close();
        to_clients84_gatewayconvenience.close();
        to_clients88_gatewayconvenience.close();
        to_clients90_gatewayconvenience.close();
        day_thread.stop();
        sequencer64_thread.stop();
        to_sequencer64_gateway64.close();
        to_sequencer64_gatewayconvenience.close();
        from_day64.close();
        sequencer54_thread.stop();
        to_sequencer54_gateway54.close();
        to_sequencer54_gatewayconvenience.close();
        from_day54.close();
        sequencer50_thread.stop();
        to_sequencer50_gateway50.close();
        to_sequencer50_gatewayconvenience.close();
        from_day50.close();
        sequencer82_thread.stop();
        to_sequencer82_gateway82.close();
        to_sequencer82_gatewayconvenience.close();
        from_day82.close();
        sequencer52_thread.stop();
        to_sequencer52_gateway52.close();
        to_sequencer52_gatewayconvenience.close();
        from_day52.close();
        sequencer56_thread.stop();
        to_sequencer56_gateway56.close();
        to_sequencer56_gatewayconvenience.close();
        from_day56.close();
        sequencer58_thread.stop();
        to_sequencer58_gateway58.close();
        to_sequencer58_gatewayconvenience.close();
        from_day58.close();
        sequencer60_thread.stop();
        to_sequencer60_gateway60.close();
        to_sequencer60_gatewayconvenience.close();
        from_day60.close();
        sequencer61_thread.stop();
        to_sequencer61_gateway61.close();
        to_sequencer61_gatewayconvenience.close();
        from_day61.close();
        sequencer62_thread.stop();
        to_sequencer62_gateway62.close();
        to_sequencer62_gatewayconvenience.close();
        from_day62.close();
        sequencer68_thread.stop();
        to_sequencer68_gateway68.close();
        to_sequencer68_gatewayconvenience.close();
        from_day68.close();
        sequencer70_thread.stop();
        to_sequencer70_gateway70.close();
        to_sequencer70_gatewayconvenience.close();
        from_day70.close();
        sequencer71_thread.stop();
        to_sequencer71_gateway71.close();
        to_sequencer71_gatewayconvenience.close();
        from_day71.close();
        sequencer72_thread.stop();
        to_sequencer72_gateway72.close();
        to_sequencer72_gatewayconvenience.close();
        from_day72.close();
        sequencer74_thread.stop();
        to_sequencer74_gateway74.close();
        to_sequencer74_gatewayconvenience.close();
        from_day74.close();
        sequencer76_thread.stop();
        to_sequencer76_gateway76.close();
        to_sequencer76_gatewayconvenience.close();
        from_day76.close();
        sequencer78_thread.stop();
        to_sequencer78_gateway78.close();
        to_sequencer78_gatewayconvenience.close();
        from_day78.close();
        sequencer80_thread.stop();
        to_sequencer80_gateway80.close();
        to_sequencer80_gatewayconvenience.close();
        from_day80.close();
        sequencer84_thread.stop();
        to_sequencer84_gateway84.close();
        to_sequencer84_gatewayconvenience.close();
        from_day84.close();
        sequencer88_thread.stop();
        to_sequencer88_gateway88.close();
        to_sequencer88_gatewayconvenience.close();
        from_day88.close();
        sequencer90_thread.stop();
        to_sequencer90_gateway90.close();
        to_sequencer90_gatewayconvenience.close();
        from_day90.close();
        board64_thread.stop();
        sequenced64.close();
        board54_thread.stop();
        sequenced54.close();
        board50_thread.stop();
        sequenced50.close();
        board82_thread.stop();
        sequenced82.close();
        board52_thread.stop();
        sequenced52.close();
        board56_thread.stop();
        sequenced56.close();
        board58_thread.stop();
        sequenced58.close();
        board60_thread.stop();
        sequenced60.close();
        board61_thread.stop();
        sequenced61.close();
        board62_thread.stop();
        sequenced62.close();
        board68_thread.stop();
        sequenced68.close();
        board70_thread.stop();
        sequenced70.close();
        board71_thread.stop();
        sequenced71.close();
        board72_thread.stop();
        sequenced72.close();
        board74_thread.stop();
        sequenced74.close();
        board76_thread.stop();
        sequenced76.close();
        board78_thread.stop();
        sequenced78.close();
        board80_thread.stop();
        sequenced80.close();
        board84_thread.stop();
        sequenced84.close();
        board88_thread.stop();
        sequenced88.close();
        board90_thread.stop();
        sequenced90.close();
        equity_thread.stop();
        to_equity.close();
        equityoptions_thread.stop();
        to_equityoptions.close();
        rates_thread.stop();
        to_rates.close();
        rateoptions_thread.stop();
        to_rateoptions.close();
        fxfutures_thread.stop();
        to_fxfutures.close();
        commodityfutures_thread.stop();
        to_commodityfutures.close();
        equityfutures318_thread.stop();
        to_equityfutures318.close();
        equityoptions319_thread.stop();
        to_equityoptions319.close();
        fxoptions_thread.stop();
        to_fxoptions.close();
        channel324_thread.stop();
        to_channel324.close();
        eventbasedcontracts_thread.stop();
        to_eventbasedcontracts.close();
        eventcontractsii_thread.stop();
        to_eventcontractsii.close();
        cbotcommodityfutures_thread.stop();
        to_cbotcommodityfutures.close();
        cbotcommodityoptions_thread.stop();
        to_cbotcommodityoptions.close();
        cbotinterestratefutures_thread.stop();
        to_cbotinterestratefutures.close();
        cbotinterestrateoptions_thread.stop();
        to_cbotinterestrateoptions.close();
        cbotinterestratefuturesii_thread.stop();
        to_cbotinterestratefuturesii.close();
        channel352_thread.stop();
        to_channel352.close();
        channel353_thread.stop();
        to_channel353.close();
        comexoptions_thread.stop();
        to_comexoptions.close();
        nymexcrudeandcruderefinedfutures_thread.stop();
        to_nymexcrudeandcruderefinedfutures.close();
        nymexcrudeandcruderefinedoptions_thread.stop();
        to_nymexcrudeandcruderefinedoptions.close();
        nymexnatgasandothernoncrudeenergyfutures_thread.stop();
        to_nymexnatgasandothernoncrudeenergyfutures.close();
        bmdfutures_thread.stop();
        to_bmdfutures.close();
        equityoptions323_thread.stop();
        to_equityoptions323.close();
        cbotequityindexfutures_thread.stop();
        to_cbotequityindexfutures.close();

        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic64.name().c_str(), makerbasic64.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic64.entered(), (unsigned long long)makerbasic64.canceled(),
            (unsigned long long)makerbasic64.answers().execution_report_new,
            (unsigned long long)makerbasic64.answers().execution_report_cancel,
            (unsigned long long)makerbasic64.answers().execution_report_elimination,
            (unsigned long long)makerbasic64.answers().execution_report_reject,
            (unsigned long long)makerbasic64.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic64.name().c_str(), takerbasic64.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic64.entered(), (unsigned long long)takerbasic64.canceled(),
            (unsigned long long)takerbasic64.answers().execution_report_new,
            (unsigned long long)takerbasic64.answers().execution_report_cancel,
            (unsigned long long)takerbasic64.answers().execution_report_elimination,
            (unsigned long long)takerbasic64.answers().execution_report_reject,
            (unsigned long long)takerbasic64.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic54.name().c_str(), makerbasic54.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic54.entered(), (unsigned long long)makerbasic54.canceled(),
            (unsigned long long)makerbasic54.answers().execution_report_new,
            (unsigned long long)makerbasic54.answers().execution_report_cancel,
            (unsigned long long)makerbasic54.answers().execution_report_elimination,
            (unsigned long long)makerbasic54.answers().execution_report_reject,
            (unsigned long long)makerbasic54.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic54.name().c_str(), takerbasic54.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic54.entered(), (unsigned long long)takerbasic54.canceled(),
            (unsigned long long)takerbasic54.answers().execution_report_new,
            (unsigned long long)takerbasic54.answers().execution_report_cancel,
            (unsigned long long)takerbasic54.answers().execution_report_elimination,
            (unsigned long long)takerbasic54.answers().execution_report_reject,
            (unsigned long long)takerbasic54.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic50.name().c_str(), makerbasic50.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic50.entered(), (unsigned long long)makerbasic50.canceled(),
            (unsigned long long)makerbasic50.answers().execution_report_new,
            (unsigned long long)makerbasic50.answers().execution_report_cancel,
            (unsigned long long)makerbasic50.answers().execution_report_elimination,
            (unsigned long long)makerbasic50.answers().execution_report_reject,
            (unsigned long long)makerbasic50.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic50.name().c_str(), takerbasic50.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic50.entered(), (unsigned long long)takerbasic50.canceled(),
            (unsigned long long)takerbasic50.answers().execution_report_new,
            (unsigned long long)takerbasic50.answers().execution_report_cancel,
            (unsigned long long)takerbasic50.answers().execution_report_elimination,
            (unsigned long long)takerbasic50.answers().execution_report_reject,
            (unsigned long long)takerbasic50.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic82.name().c_str(), makerbasic82.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic82.entered(), (unsigned long long)makerbasic82.canceled(),
            (unsigned long long)makerbasic82.answers().execution_report_new,
            (unsigned long long)makerbasic82.answers().execution_report_cancel,
            (unsigned long long)makerbasic82.answers().execution_report_elimination,
            (unsigned long long)makerbasic82.answers().execution_report_reject,
            (unsigned long long)makerbasic82.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic82.name().c_str(), takerbasic82.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic82.entered(), (unsigned long long)takerbasic82.canceled(),
            (unsigned long long)takerbasic82.answers().execution_report_new,
            (unsigned long long)takerbasic82.answers().execution_report_cancel,
            (unsigned long long)takerbasic82.answers().execution_report_elimination,
            (unsigned long long)takerbasic82.answers().execution_report_reject,
            (unsigned long long)takerbasic82.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic52.name().c_str(), makerbasic52.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic52.entered(), (unsigned long long)makerbasic52.canceled(),
            (unsigned long long)makerbasic52.answers().execution_report_new,
            (unsigned long long)makerbasic52.answers().execution_report_cancel,
            (unsigned long long)makerbasic52.answers().execution_report_elimination,
            (unsigned long long)makerbasic52.answers().execution_report_reject,
            (unsigned long long)makerbasic52.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic52.name().c_str(), takerbasic52.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic52.entered(), (unsigned long long)takerbasic52.canceled(),
            (unsigned long long)takerbasic52.answers().execution_report_new,
            (unsigned long long)takerbasic52.answers().execution_report_cancel,
            (unsigned long long)takerbasic52.answers().execution_report_elimination,
            (unsigned long long)takerbasic52.answers().execution_report_reject,
            (unsigned long long)takerbasic52.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic56.name().c_str(), makerbasic56.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic56.entered(), (unsigned long long)makerbasic56.canceled(),
            (unsigned long long)makerbasic56.answers().execution_report_new,
            (unsigned long long)makerbasic56.answers().execution_report_cancel,
            (unsigned long long)makerbasic56.answers().execution_report_elimination,
            (unsigned long long)makerbasic56.answers().execution_report_reject,
            (unsigned long long)makerbasic56.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic56.name().c_str(), takerbasic56.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic56.entered(), (unsigned long long)takerbasic56.canceled(),
            (unsigned long long)takerbasic56.answers().execution_report_new,
            (unsigned long long)takerbasic56.answers().execution_report_cancel,
            (unsigned long long)takerbasic56.answers().execution_report_elimination,
            (unsigned long long)takerbasic56.answers().execution_report_reject,
            (unsigned long long)takerbasic56.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic58.name().c_str(), makerbasic58.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic58.entered(), (unsigned long long)makerbasic58.canceled(),
            (unsigned long long)makerbasic58.answers().execution_report_new,
            (unsigned long long)makerbasic58.answers().execution_report_cancel,
            (unsigned long long)makerbasic58.answers().execution_report_elimination,
            (unsigned long long)makerbasic58.answers().execution_report_reject,
            (unsigned long long)makerbasic58.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic58.name().c_str(), takerbasic58.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic58.entered(), (unsigned long long)takerbasic58.canceled(),
            (unsigned long long)takerbasic58.answers().execution_report_new,
            (unsigned long long)takerbasic58.answers().execution_report_cancel,
            (unsigned long long)takerbasic58.answers().execution_report_elimination,
            (unsigned long long)takerbasic58.answers().execution_report_reject,
            (unsigned long long)takerbasic58.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic60.name().c_str(), makerbasic60.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic60.entered(), (unsigned long long)makerbasic60.canceled(),
            (unsigned long long)makerbasic60.answers().execution_report_new,
            (unsigned long long)makerbasic60.answers().execution_report_cancel,
            (unsigned long long)makerbasic60.answers().execution_report_elimination,
            (unsigned long long)makerbasic60.answers().execution_report_reject,
            (unsigned long long)makerbasic60.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic60.name().c_str(), takerbasic60.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic60.entered(), (unsigned long long)takerbasic60.canceled(),
            (unsigned long long)takerbasic60.answers().execution_report_new,
            (unsigned long long)takerbasic60.answers().execution_report_cancel,
            (unsigned long long)takerbasic60.answers().execution_report_elimination,
            (unsigned long long)takerbasic60.answers().execution_report_reject,
            (unsigned long long)takerbasic60.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic62.name().c_str(), makerbasic62.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic62.entered(), (unsigned long long)makerbasic62.canceled(),
            (unsigned long long)makerbasic62.answers().execution_report_new,
            (unsigned long long)makerbasic62.answers().execution_report_cancel,
            (unsigned long long)makerbasic62.answers().execution_report_elimination,
            (unsigned long long)makerbasic62.answers().execution_report_reject,
            (unsigned long long)makerbasic62.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic62.name().c_str(), takerbasic62.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic62.entered(), (unsigned long long)takerbasic62.canceled(),
            (unsigned long long)takerbasic62.answers().execution_report_new,
            (unsigned long long)takerbasic62.answers().execution_report_cancel,
            (unsigned long long)takerbasic62.answers().execution_report_elimination,
            (unsigned long long)takerbasic62.answers().execution_report_reject,
            (unsigned long long)takerbasic62.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic68.name().c_str(), makerbasic68.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic68.entered(), (unsigned long long)makerbasic68.canceled(),
            (unsigned long long)makerbasic68.answers().execution_report_new,
            (unsigned long long)makerbasic68.answers().execution_report_cancel,
            (unsigned long long)makerbasic68.answers().execution_report_elimination,
            (unsigned long long)makerbasic68.answers().execution_report_reject,
            (unsigned long long)makerbasic68.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic68.name().c_str(), takerbasic68.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic68.entered(), (unsigned long long)takerbasic68.canceled(),
            (unsigned long long)takerbasic68.answers().execution_report_new,
            (unsigned long long)takerbasic68.answers().execution_report_cancel,
            (unsigned long long)takerbasic68.answers().execution_report_elimination,
            (unsigned long long)takerbasic68.answers().execution_report_reject,
            (unsigned long long)takerbasic68.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic70.name().c_str(), makerbasic70.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic70.entered(), (unsigned long long)makerbasic70.canceled(),
            (unsigned long long)makerbasic70.answers().execution_report_new,
            (unsigned long long)makerbasic70.answers().execution_report_cancel,
            (unsigned long long)makerbasic70.answers().execution_report_elimination,
            (unsigned long long)makerbasic70.answers().execution_report_reject,
            (unsigned long long)makerbasic70.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic70.name().c_str(), takerbasic70.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic70.entered(), (unsigned long long)takerbasic70.canceled(),
            (unsigned long long)takerbasic70.answers().execution_report_new,
            (unsigned long long)takerbasic70.answers().execution_report_cancel,
            (unsigned long long)takerbasic70.answers().execution_report_elimination,
            (unsigned long long)takerbasic70.answers().execution_report_reject,
            (unsigned long long)takerbasic70.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic72.name().c_str(), makerbasic72.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic72.entered(), (unsigned long long)makerbasic72.canceled(),
            (unsigned long long)makerbasic72.answers().execution_report_new,
            (unsigned long long)makerbasic72.answers().execution_report_cancel,
            (unsigned long long)makerbasic72.answers().execution_report_elimination,
            (unsigned long long)makerbasic72.answers().execution_report_reject,
            (unsigned long long)makerbasic72.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic72.name().c_str(), takerbasic72.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic72.entered(), (unsigned long long)takerbasic72.canceled(),
            (unsigned long long)takerbasic72.answers().execution_report_new,
            (unsigned long long)takerbasic72.answers().execution_report_cancel,
            (unsigned long long)takerbasic72.answers().execution_report_elimination,
            (unsigned long long)takerbasic72.answers().execution_report_reject,
            (unsigned long long)takerbasic72.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic74.name().c_str(), makerbasic74.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic74.entered(), (unsigned long long)makerbasic74.canceled(),
            (unsigned long long)makerbasic74.answers().execution_report_new,
            (unsigned long long)makerbasic74.answers().execution_report_cancel,
            (unsigned long long)makerbasic74.answers().execution_report_elimination,
            (unsigned long long)makerbasic74.answers().execution_report_reject,
            (unsigned long long)makerbasic74.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic74.name().c_str(), takerbasic74.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic74.entered(), (unsigned long long)takerbasic74.canceled(),
            (unsigned long long)takerbasic74.answers().execution_report_new,
            (unsigned long long)takerbasic74.answers().execution_report_cancel,
            (unsigned long long)takerbasic74.answers().execution_report_elimination,
            (unsigned long long)takerbasic74.answers().execution_report_reject,
            (unsigned long long)takerbasic74.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic76.name().c_str(), makerbasic76.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic76.entered(), (unsigned long long)makerbasic76.canceled(),
            (unsigned long long)makerbasic76.answers().execution_report_new,
            (unsigned long long)makerbasic76.answers().execution_report_cancel,
            (unsigned long long)makerbasic76.answers().execution_report_elimination,
            (unsigned long long)makerbasic76.answers().execution_report_reject,
            (unsigned long long)makerbasic76.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic76.name().c_str(), takerbasic76.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic76.entered(), (unsigned long long)takerbasic76.canceled(),
            (unsigned long long)takerbasic76.answers().execution_report_new,
            (unsigned long long)takerbasic76.answers().execution_report_cancel,
            (unsigned long long)takerbasic76.answers().execution_report_elimination,
            (unsigned long long)takerbasic76.answers().execution_report_reject,
            (unsigned long long)takerbasic76.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic78.name().c_str(), makerbasic78.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic78.entered(), (unsigned long long)makerbasic78.canceled(),
            (unsigned long long)makerbasic78.answers().execution_report_new,
            (unsigned long long)makerbasic78.answers().execution_report_cancel,
            (unsigned long long)makerbasic78.answers().execution_report_elimination,
            (unsigned long long)makerbasic78.answers().execution_report_reject,
            (unsigned long long)makerbasic78.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic78.name().c_str(), takerbasic78.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic78.entered(), (unsigned long long)takerbasic78.canceled(),
            (unsigned long long)takerbasic78.answers().execution_report_new,
            (unsigned long long)takerbasic78.answers().execution_report_cancel,
            (unsigned long long)takerbasic78.answers().execution_report_elimination,
            (unsigned long long)takerbasic78.answers().execution_report_reject,
            (unsigned long long)takerbasic78.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic80.name().c_str(), makerbasic80.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic80.entered(), (unsigned long long)makerbasic80.canceled(),
            (unsigned long long)makerbasic80.answers().execution_report_new,
            (unsigned long long)makerbasic80.answers().execution_report_cancel,
            (unsigned long long)makerbasic80.answers().execution_report_elimination,
            (unsigned long long)makerbasic80.answers().execution_report_reject,
            (unsigned long long)makerbasic80.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic80.name().c_str(), takerbasic80.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic80.entered(), (unsigned long long)takerbasic80.canceled(),
            (unsigned long long)takerbasic80.answers().execution_report_new,
            (unsigned long long)takerbasic80.answers().execution_report_cancel,
            (unsigned long long)takerbasic80.answers().execution_report_elimination,
            (unsigned long long)takerbasic80.answers().execution_report_reject,
            (unsigned long long)takerbasic80.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic84.name().c_str(), makerbasic84.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic84.entered(), (unsigned long long)makerbasic84.canceled(),
            (unsigned long long)makerbasic84.answers().execution_report_new,
            (unsigned long long)makerbasic84.answers().execution_report_cancel,
            (unsigned long long)makerbasic84.answers().execution_report_elimination,
            (unsigned long long)makerbasic84.answers().execution_report_reject,
            (unsigned long long)makerbasic84.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic84.name().c_str(), takerbasic84.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic84.entered(), (unsigned long long)takerbasic84.canceled(),
            (unsigned long long)takerbasic84.answers().execution_report_new,
            (unsigned long long)takerbasic84.answers().execution_report_cancel,
            (unsigned long long)takerbasic84.answers().execution_report_elimination,
            (unsigned long long)takerbasic84.answers().execution_report_reject,
            (unsigned long long)takerbasic84.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic88.name().c_str(), makerbasic88.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic88.entered(), (unsigned long long)makerbasic88.canceled(),
            (unsigned long long)makerbasic88.answers().execution_report_new,
            (unsigned long long)makerbasic88.answers().execution_report_cancel,
            (unsigned long long)makerbasic88.answers().execution_report_elimination,
            (unsigned long long)makerbasic88.answers().execution_report_reject,
            (unsigned long long)makerbasic88.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic88.name().c_str(), takerbasic88.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic88.entered(), (unsigned long long)takerbasic88.canceled(),
            (unsigned long long)takerbasic88.answers().execution_report_new,
            (unsigned long long)takerbasic88.answers().execution_report_cancel,
            (unsigned long long)takerbasic88.answers().execution_report_elimination,
            (unsigned long long)takerbasic88.answers().execution_report_reject,
            (unsigned long long)takerbasic88.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    makerbasic90.name().c_str(), makerbasic90.logged_in() ? "established" : "not established",
                    (unsigned long long)makerbasic90.entered(), (unsigned long long)makerbasic90.canceled(),
            (unsigned long long)makerbasic90.answers().execution_report_new,
            (unsigned long long)makerbasic90.answers().execution_report_cancel,
            (unsigned long long)makerbasic90.answers().execution_report_elimination,
            (unsigned long long)makerbasic90.answers().execution_report_reject,
            (unsigned long long)makerbasic90.answers().execution_report_trade_outright);
        std::printf("cme-simulator: trader %s (%s) entered %llu, canceled %llu, execution_report_new=%llu, execution_report_cancel=%llu, execution_report_elimination=%llu, execution_report_reject=%llu, execution_report_trade_outright=%llu\n",
                    takerbasic90.name().c_str(), takerbasic90.logged_in() ? "established" : "not established",
                    (unsigned long long)takerbasic90.entered(), (unsigned long long)takerbasic90.canceled(),
            (unsigned long long)takerbasic90.answers().execution_report_new,
            (unsigned long long)takerbasic90.answers().execution_report_cancel,
            (unsigned long long)takerbasic90.answers().execution_report_elimination,
            (unsigned long long)takerbasic90.answers().execution_report_reject,
            (unsigned long long)takerbasic90.answers().execution_report_trade_outright);
        std::printf("cme-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
