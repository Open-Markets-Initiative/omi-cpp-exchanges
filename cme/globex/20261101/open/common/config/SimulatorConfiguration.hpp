#pragma once

#include <boost/program_options.hpp>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../run/Clock.hpp"

namespace sim {

struct Endpoint { std::string host; unsigned short port; };

struct RuntimeConfig {
    Endpoint order_entry;
    // Each engine's gateway listens on a port of its own, on the order entry's host.
    unsigned short gateway64_port;
    unsigned short gateway54_port;
    unsigned short gateway50_port;
    unsigned short gateway82_port;
    unsigned short gateway52_port;
    unsigned short gateway56_port;
    unsigned short gateway58_port;
    unsigned short gateway60_port;
    unsigned short gateway61_port;
    unsigned short gateway62_port;
    unsigned short gateway68_port;
    unsigned short gateway70_port;
    unsigned short gateway71_port;
    unsigned short gateway72_port;
    unsigned short gateway74_port;
    unsigned short gateway76_port;
    unsigned short gateway78_port;
    unsigned short gateway80_port;
    unsigned short gateway84_port;
    unsigned short gateway88_port;
    unsigned short gateway90_port;
    unsigned short gatewayconvenience_port;
    Endpoint equity_feed;
    Endpoint equityoptions_feed;
    Endpoint rates_feed;
    Endpoint rateoptions_feed;
    Endpoint fxfutures_feed;
    Endpoint commodityfutures_feed;
    Endpoint equityfutures318_feed;
    Endpoint equityoptions319_feed;
    Endpoint fxoptions_feed;
    Endpoint channel324_feed;
    Endpoint eventbasedcontracts_feed;
    Endpoint eventcontractsii_feed;
    Endpoint cbotcommodityfutures_feed;
    Endpoint cbotcommodityoptions_feed;
    Endpoint cbotinterestratefutures_feed;
    Endpoint cbotinterestrateoptions_feed;
    Endpoint cbotinterestratefuturesii_feed;
    Endpoint channel352_feed;
    Endpoint channel353_feed;
    Endpoint comexoptions_feed;
    Endpoint nymexcrudeandcruderefinedfutures_feed;
    Endpoint nymexcrudeandcruderefinedoptions_feed;
    Endpoint nymexnatgasandothernoncrudeenergyfutures_feed;
    Endpoint bmdfutures_feed;
    Endpoint equity_definitions;
    Endpoint equityoptions_definitions;
    Endpoint rates_definitions;
    Endpoint rateoptions_definitions;
    Endpoint fxfutures_definitions;
    Endpoint commodityfutures_definitions;
    Endpoint equityfutures318_definitions;
    Endpoint equityoptions319_definitions;
    Endpoint fxoptions_definitions;
    Endpoint channel324_definitions;
    Endpoint eventbasedcontracts_definitions;
    Endpoint eventcontractsii_definitions;
    Endpoint cbotcommodityfutures_definitions;
    Endpoint cbotcommodityoptions_definitions;
    Endpoint cbotinterestratefutures_definitions;
    Endpoint cbotinterestrateoptions_definitions;
    Endpoint cbotinterestratefuturesii_definitions;
    Endpoint channel352_definitions;
    Endpoint channel353_definitions;
    Endpoint comexoptions_definitions;
    Endpoint nymexcrudeandcruderefinedfutures_definitions;
    Endpoint nymexcrudeandcruderefinedoptions_definitions;
    Endpoint nymexnatgasandothernoncrudeenergyfutures_definitions;
    Endpoint bmdfutures_definitions;
    Endpoint equity_recovery;
    Endpoint equityoptions_recovery;
    Endpoint rates_recovery;
    Endpoint rateoptions_recovery;
    Endpoint fxfutures_recovery;
    Endpoint commodityfutures_recovery;
    Endpoint equityfutures318_recovery;
    Endpoint equityoptions319_recovery;
    Endpoint fxoptions_recovery;
    Endpoint channel324_recovery;
    Endpoint eventbasedcontracts_recovery;
    Endpoint eventcontractsii_recovery;
    Endpoint cbotcommodityfutures_recovery;
    Endpoint cbotcommodityoptions_recovery;
    Endpoint cbotinterestratefutures_recovery;
    Endpoint cbotinterestrateoptions_recovery;
    Endpoint cbotinterestratefuturesii_recovery;
    Endpoint channel352_recovery;
    Endpoint channel353_recovery;
    Endpoint comexoptions_recovery;
    Endpoint nymexcrudeandcruderefinedfutures_recovery;
    Endpoint nymexcrudeandcruderefinedoptions_recovery;
    Endpoint nymexnatgasandothernoncrudeenergyfutures_recovery;
    Endpoint bmdfutures_recovery;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_sequencer64_gateway64_link;
    Endpoint to_sequencer54_gateway54_link;
    Endpoint to_sequencer50_gateway50_link;
    Endpoint to_sequencer82_gateway82_link;
    Endpoint to_sequencer52_gateway52_link;
    Endpoint to_sequencer56_gateway56_link;
    Endpoint to_sequencer58_gateway58_link;
    Endpoint to_sequencer60_gateway60_link;
    Endpoint to_sequencer61_gateway61_link;
    Endpoint to_sequencer62_gateway62_link;
    Endpoint to_sequencer68_gateway68_link;
    Endpoint to_sequencer70_gateway70_link;
    Endpoint to_sequencer71_gateway71_link;
    Endpoint to_sequencer72_gateway72_link;
    Endpoint to_sequencer74_gateway74_link;
    Endpoint to_sequencer76_gateway76_link;
    Endpoint to_sequencer78_gateway78_link;
    Endpoint to_sequencer80_gateway80_link;
    Endpoint to_sequencer84_gateway84_link;
    Endpoint to_sequencer88_gateway88_link;
    Endpoint to_sequencer90_gateway90_link;
    Endpoint to_sequencer64_gatewayconvenience_link;
    Endpoint to_sequencer54_gatewayconvenience_link;
    Endpoint to_sequencer50_gatewayconvenience_link;
    Endpoint to_sequencer82_gatewayconvenience_link;
    Endpoint to_sequencer52_gatewayconvenience_link;
    Endpoint to_sequencer56_gatewayconvenience_link;
    Endpoint to_sequencer58_gatewayconvenience_link;
    Endpoint to_sequencer60_gatewayconvenience_link;
    Endpoint to_sequencer61_gatewayconvenience_link;
    Endpoint to_sequencer62_gatewayconvenience_link;
    Endpoint to_sequencer68_gatewayconvenience_link;
    Endpoint to_sequencer70_gatewayconvenience_link;
    Endpoint to_sequencer71_gatewayconvenience_link;
    Endpoint to_sequencer72_gatewayconvenience_link;
    Endpoint to_sequencer74_gatewayconvenience_link;
    Endpoint to_sequencer76_gatewayconvenience_link;
    Endpoint to_sequencer78_gatewayconvenience_link;
    Endpoint to_sequencer80_gatewayconvenience_link;
    Endpoint to_sequencer84_gatewayconvenience_link;
    Endpoint to_sequencer88_gatewayconvenience_link;
    Endpoint to_sequencer90_gatewayconvenience_link;
    Endpoint sequenced64_link;
    Endpoint sequenced54_link;
    Endpoint sequenced50_link;
    Endpoint sequenced82_link;
    Endpoint sequenced52_link;
    Endpoint sequenced56_link;
    Endpoint sequenced58_link;
    Endpoint sequenced60_link;
    Endpoint sequenced61_link;
    Endpoint sequenced62_link;
    Endpoint sequenced68_link;
    Endpoint sequenced70_link;
    Endpoint sequenced71_link;
    Endpoint sequenced72_link;
    Endpoint sequenced74_link;
    Endpoint sequenced76_link;
    Endpoint sequenced78_link;
    Endpoint sequenced80_link;
    Endpoint sequenced84_link;
    Endpoint sequenced88_link;
    Endpoint sequenced90_link;
    Endpoint to_clients64_gateway64_link;
    Endpoint to_clients64_gatewayconvenience_link;
    Endpoint to_clients54_gateway54_link;
    Endpoint to_clients54_gatewayconvenience_link;
    Endpoint to_clients50_gateway50_link;
    Endpoint to_clients50_gatewayconvenience_link;
    Endpoint to_clients82_gateway82_link;
    Endpoint to_clients82_gatewayconvenience_link;
    Endpoint to_clients52_gateway52_link;
    Endpoint to_clients52_gatewayconvenience_link;
    Endpoint to_clients56_gateway56_link;
    Endpoint to_clients56_gatewayconvenience_link;
    Endpoint to_clients58_gateway58_link;
    Endpoint to_clients58_gatewayconvenience_link;
    Endpoint to_clients60_gateway60_link;
    Endpoint to_clients60_gatewayconvenience_link;
    Endpoint to_clients61_gateway61_link;
    Endpoint to_clients61_gatewayconvenience_link;
    Endpoint to_clients62_gateway62_link;
    Endpoint to_clients62_gatewayconvenience_link;
    Endpoint to_clients68_gateway68_link;
    Endpoint to_clients68_gatewayconvenience_link;
    Endpoint to_clients70_gateway70_link;
    Endpoint to_clients70_gatewayconvenience_link;
    Endpoint to_clients71_gateway71_link;
    Endpoint to_clients71_gatewayconvenience_link;
    Endpoint to_clients72_gateway72_link;
    Endpoint to_clients72_gatewayconvenience_link;
    Endpoint to_clients74_gateway74_link;
    Endpoint to_clients74_gatewayconvenience_link;
    Endpoint to_clients76_gateway76_link;
    Endpoint to_clients76_gatewayconvenience_link;
    Endpoint to_clients78_gateway78_link;
    Endpoint to_clients78_gatewayconvenience_link;
    Endpoint to_clients80_gateway80_link;
    Endpoint to_clients80_gatewayconvenience_link;
    Endpoint to_clients84_gateway84_link;
    Endpoint to_clients84_gatewayconvenience_link;
    Endpoint to_clients88_gateway88_link;
    Endpoint to_clients88_gatewayconvenience_link;
    Endpoint to_clients90_gateway90_link;
    Endpoint to_clients90_gatewayconvenience_link;
    Endpoint to_equity_link;
    Endpoint to_equityoptions_link;
    Endpoint to_rates_link;
    Endpoint to_rateoptions_link;
    Endpoint to_fxfutures_link;
    Endpoint to_commodityfutures_link;
    Endpoint to_equityfutures318_link;
    Endpoint to_equityoptions319_link;
    Endpoint to_fxoptions_link;
    Endpoint to_channel324_link;
    Endpoint to_eventbasedcontracts_link;
    Endpoint to_eventcontractsii_link;
    Endpoint to_cbotcommodityfutures_link;
    Endpoint to_cbotcommodityoptions_link;
    Endpoint to_cbotinterestratefutures_link;
    Endpoint to_cbotinterestrateoptions_link;
    Endpoint to_cbotinterestratefuturesii_link;
    Endpoint to_channel352_link;
    Endpoint to_channel353_link;
    Endpoint to_comexoptions_link;
    Endpoint to_nymexcrudeandcruderefinedfutures_link;
    Endpoint to_nymexcrudeandcruderefinedoptions_link;
    Endpoint to_nymexnatgasandothernoncrudeenergyfutures_link;
    Endpoint to_bmdfutures_link;
    Endpoint to_makerbasic64_link;
    Endpoint from_makerbasic64_link;
    Endpoint to_takerbasic64_link;
    Endpoint from_takerbasic64_link;
    Endpoint to_makerbasic54_link;
    Endpoint from_makerbasic54_link;
    Endpoint to_takerbasic54_link;
    Endpoint from_takerbasic54_link;
    Endpoint to_makerbasic50_link;
    Endpoint from_makerbasic50_link;
    Endpoint to_takerbasic50_link;
    Endpoint from_takerbasic50_link;
    Endpoint to_makerbasic82_link;
    Endpoint from_makerbasic82_link;
    Endpoint to_takerbasic82_link;
    Endpoint from_takerbasic82_link;
    Endpoint to_makerbasic52_link;
    Endpoint from_makerbasic52_link;
    Endpoint to_takerbasic52_link;
    Endpoint from_takerbasic52_link;
    Endpoint to_makerbasic56_link;
    Endpoint from_makerbasic56_link;
    Endpoint to_takerbasic56_link;
    Endpoint from_takerbasic56_link;
    Endpoint to_makerbasic58_link;
    Endpoint from_makerbasic58_link;
    Endpoint to_takerbasic58_link;
    Endpoint from_takerbasic58_link;
    Endpoint to_makerbasic60_link;
    Endpoint from_makerbasic60_link;
    Endpoint to_takerbasic60_link;
    Endpoint from_takerbasic60_link;
    Endpoint to_makerbasic61_link;
    Endpoint from_makerbasic61_link;
    Endpoint to_takerbasic61_link;
    Endpoint from_takerbasic61_link;
    Endpoint to_makerbasic62_link;
    Endpoint from_makerbasic62_link;
    Endpoint to_takerbasic62_link;
    Endpoint from_takerbasic62_link;
    Endpoint to_makerbasic68_link;
    Endpoint from_makerbasic68_link;
    Endpoint to_takerbasic68_link;
    Endpoint from_takerbasic68_link;
    Endpoint to_makerbasic70_link;
    Endpoint from_makerbasic70_link;
    Endpoint to_takerbasic70_link;
    Endpoint from_takerbasic70_link;
    Endpoint to_makerbasic71_link;
    Endpoint from_makerbasic71_link;
    Endpoint to_takerbasic71_link;
    Endpoint from_takerbasic71_link;
    Endpoint to_makerbasic72_link;
    Endpoint from_makerbasic72_link;
    Endpoint to_takerbasic72_link;
    Endpoint from_takerbasic72_link;
    Endpoint to_makerbasic74_link;
    Endpoint from_makerbasic74_link;
    Endpoint to_takerbasic74_link;
    Endpoint from_takerbasic74_link;
    Endpoint to_makerbasic76_link;
    Endpoint from_makerbasic76_link;
    Endpoint to_takerbasic76_link;
    Endpoint from_takerbasic76_link;
    Endpoint to_makerbasic78_link;
    Endpoint from_makerbasic78_link;
    Endpoint to_takerbasic78_link;
    Endpoint from_takerbasic78_link;
    Endpoint to_makerbasic80_link;
    Endpoint from_makerbasic80_link;
    Endpoint to_takerbasic80_link;
    Endpoint from_takerbasic80_link;
    Endpoint to_makerbasic84_link;
    Endpoint from_makerbasic84_link;
    Endpoint to_takerbasic84_link;
    Endpoint from_takerbasic84_link;
    Endpoint to_makerbasic88_link;
    Endpoint from_makerbasic88_link;
    Endpoint to_takerbasic88_link;
    Endpoint from_takerbasic88_link;
    Endpoint to_makerbasic90_link;
    Endpoint from_makerbasic90_link;
    Endpoint to_takerbasic90_link;
    Endpoint from_takerbasic90_link;
    std::string recording_directory;
    // How the venue keeps time: its mode, the time of day its day starts at, the zone that is in, and its speed.
    std::string clock_mode;
    std::string clock_start;
    std::string clock_zone;
    int clock_speed;   // how many times as fast as the wall clock the venue's time runs
};

// Parse [--config <file>] (default simulator.ini); missing file / keys keep the generated defaults.
inline RuntimeConfig load_config(int argc, char** argv) {
    namespace po = boost::program_options;
    RuntimeConfig c;

    po::options_description options("simulator");
    options.add_options()
        ("order-entry.host", po::value<std::string>(&c.order_entry.host)->default_value("127.0.0.1"))
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(11000))
        ("gateway-64.port", po::value<unsigned short>(&c.gateway64_port)->default_value(11010))
        ("gateway-54.port", po::value<unsigned short>(&c.gateway54_port)->default_value(11011))
        ("gateway-50.port", po::value<unsigned short>(&c.gateway50_port)->default_value(11012))
        ("gateway-82.port", po::value<unsigned short>(&c.gateway82_port)->default_value(11013))
        ("gateway-52.port", po::value<unsigned short>(&c.gateway52_port)->default_value(11014))
        ("gateway-56.port", po::value<unsigned short>(&c.gateway56_port)->default_value(11015))
        ("gateway-58.port", po::value<unsigned short>(&c.gateway58_port)->default_value(11016))
        ("gateway-60.port", po::value<unsigned short>(&c.gateway60_port)->default_value(11017))
        ("gateway-61.port", po::value<unsigned short>(&c.gateway61_port)->default_value(11018))
        ("gateway-62.port", po::value<unsigned short>(&c.gateway62_port)->default_value(11019))
        ("gateway-68.port", po::value<unsigned short>(&c.gateway68_port)->default_value(11020))
        ("gateway-70.port", po::value<unsigned short>(&c.gateway70_port)->default_value(11021))
        ("gateway-71.port", po::value<unsigned short>(&c.gateway71_port)->default_value(11022))
        ("gateway-72.port", po::value<unsigned short>(&c.gateway72_port)->default_value(11023))
        ("gateway-74.port", po::value<unsigned short>(&c.gateway74_port)->default_value(11024))
        ("gateway-76.port", po::value<unsigned short>(&c.gateway76_port)->default_value(11025))
        ("gateway-78.port", po::value<unsigned short>(&c.gateway78_port)->default_value(11026))
        ("gateway-80.port", po::value<unsigned short>(&c.gateway80_port)->default_value(11027))
        ("gateway-84.port", po::value<unsigned short>(&c.gateway84_port)->default_value(11028))
        ("gateway-88.port", po::value<unsigned short>(&c.gateway88_port)->default_value(11029))
        ("gateway-90.port", po::value<unsigned short>(&c.gateway90_port)->default_value(11030))
        ("gateway-convenience.port", po::value<unsigned short>(&c.gatewayconvenience_port)->default_value(11031))
        ("feed-equity.group", po::value<std::string>(&c.equity_feed.host)->default_value("239.255.31.10"))
        ("feed-equity.port", po::value<unsigned short>(&c.equity_feed.port)->default_value(14310))
        ("feed-equityoptions.group", po::value<std::string>(&c.equityoptions_feed.host)->default_value("239.255.31.11"))
        ("feed-equityoptions.port", po::value<unsigned short>(&c.equityoptions_feed.port)->default_value(14311))
        ("feed-rates.group", po::value<std::string>(&c.rates_feed.host)->default_value("239.255.31.12"))
        ("feed-rates.port", po::value<unsigned short>(&c.rates_feed.port)->default_value(14312))
        ("feed-rateoptions.group", po::value<std::string>(&c.rateoptions_feed.host)->default_value("239.255.31.13"))
        ("feed-rateoptions.port", po::value<unsigned short>(&c.rateoptions_feed.port)->default_value(14313))
        ("feed-fxfutures.group", po::value<std::string>(&c.fxfutures_feed.host)->default_value("239.255.31.14"))
        ("feed-fxfutures.port", po::value<unsigned short>(&c.fxfutures_feed.port)->default_value(14314))
        ("feed-commodityfutures.group", po::value<std::string>(&c.commodityfutures_feed.host)->default_value("239.255.31.16"))
        ("feed-commodityfutures.port", po::value<unsigned short>(&c.commodityfutures_feed.port)->default_value(14316))
        ("feed-equityfutures318.group", po::value<std::string>(&c.equityfutures318_feed.host)->default_value("239.255.31.18"))
        ("feed-equityfutures318.port", po::value<unsigned short>(&c.equityfutures318_feed.port)->default_value(14318))
        ("feed-equityoptions319.group", po::value<std::string>(&c.equityoptions319_feed.host)->default_value("239.255.31.19"))
        ("feed-equityoptions319.port", po::value<unsigned short>(&c.equityoptions319_feed.port)->default_value(14319))
        ("feed-fxoptions.group", po::value<std::string>(&c.fxoptions_feed.host)->default_value("239.255.31.21"))
        ("feed-fxoptions.port", po::value<unsigned short>(&c.fxoptions_feed.port)->default_value(14321))
        ("feed-channel324.group", po::value<std::string>(&c.channel324_feed.host)->default_value("239.255.31.24"))
        ("feed-channel324.port", po::value<unsigned short>(&c.channel324_feed.port)->default_value(14324))
        ("feed-eventbasedcontracts.group", po::value<std::string>(&c.eventbasedcontracts_feed.host)->default_value("239.255.31.29"))
        ("feed-eventbasedcontracts.port", po::value<unsigned short>(&c.eventbasedcontracts_feed.port)->default_value(14329))
        ("feed-eventcontractsii.group", po::value<std::string>(&c.eventcontractsii_feed.host)->default_value("239.255.31.33"))
        ("feed-eventcontractsii.port", po::value<unsigned short>(&c.eventcontractsii_feed.port)->default_value(14333))
        ("feed-cbotcommodityfutures.group", po::value<std::string>(&c.cbotcommodityfutures_feed.host)->default_value("239.255.31.40"))
        ("feed-cbotcommodityfutures.port", po::value<unsigned short>(&c.cbotcommodityfutures_feed.port)->default_value(14340))
        ("feed-cbotcommodityoptions.group", po::value<std::string>(&c.cbotcommodityoptions_feed.host)->default_value("239.255.31.41"))
        ("feed-cbotcommodityoptions.port", po::value<unsigned short>(&c.cbotcommodityoptions_feed.port)->default_value(14341))
        ("feed-cbotinterestratefutures.group", po::value<std::string>(&c.cbotinterestratefutures_feed.host)->default_value("239.255.31.44"))
        ("feed-cbotinterestratefutures.port", po::value<unsigned short>(&c.cbotinterestratefutures_feed.port)->default_value(14344))
        ("feed-cbotinterestrateoptions.group", po::value<std::string>(&c.cbotinterestrateoptions_feed.host)->default_value("239.255.31.45"))
        ("feed-cbotinterestrateoptions.port", po::value<unsigned short>(&c.cbotinterestrateoptions_feed.port)->default_value(14345))
        ("feed-cbotinterestratefuturesii.group", po::value<std::string>(&c.cbotinterestratefuturesii_feed.host)->default_value("239.255.31.48"))
        ("feed-cbotinterestratefuturesii.port", po::value<unsigned short>(&c.cbotinterestratefuturesii_feed.port)->default_value(14348))
        ("feed-channel352.group", po::value<std::string>(&c.channel352_feed.host)->default_value("239.255.31.52"))
        ("feed-channel352.port", po::value<unsigned short>(&c.channel352_feed.port)->default_value(14352))
        ("feed-channel353.group", po::value<std::string>(&c.channel353_feed.host)->default_value("239.255.31.53"))
        ("feed-channel353.port", po::value<unsigned short>(&c.channel353_feed.port)->default_value(14353))
        ("feed-comexoptions.group", po::value<std::string>(&c.comexoptions_feed.host)->default_value("239.255.31.61"))
        ("feed-comexoptions.port", po::value<unsigned short>(&c.comexoptions_feed.port)->default_value(14361))
        ("feed-nymexcrudeandcruderefinedfutures.group", po::value<std::string>(&c.nymexcrudeandcruderefinedfutures_feed.host)->default_value("239.255.31.82"))
        ("feed-nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedfutures_feed.port)->default_value(14382))
        ("feed-nymexcrudeandcruderefinedoptions.group", po::value<std::string>(&c.nymexcrudeandcruderefinedoptions_feed.host)->default_value("239.255.31.83"))
        ("feed-nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedoptions_feed.port)->default_value(14383))
        ("feed-nymexnatgasandothernoncrudeenergyfutures.group", po::value<std::string>(&c.nymexnatgasandothernoncrudeenergyfutures_feed.host)->default_value("239.255.31.86"))
        ("feed-nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.nymexnatgasandothernoncrudeenergyfutures_feed.port)->default_value(14386))
        ("feed-bmdfutures.group", po::value<std::string>(&c.bmdfutures_feed.host)->default_value("239.255.31.130"))
        ("feed-bmdfutures.port", po::value<unsigned short>(&c.bmdfutures_feed.port)->default_value(14430))
        ("definitions-equity.group", po::value<std::string>(&c.equity_definitions.host)->default_value("239.255.41.10"))
        ("definitions-equity.port", po::value<unsigned short>(&c.equity_definitions.port)->default_value(15310))
        ("definitions-equityoptions.group", po::value<std::string>(&c.equityoptions_definitions.host)->default_value("239.255.41.11"))
        ("definitions-equityoptions.port", po::value<unsigned short>(&c.equityoptions_definitions.port)->default_value(15311))
        ("definitions-rates.group", po::value<std::string>(&c.rates_definitions.host)->default_value("239.255.41.12"))
        ("definitions-rates.port", po::value<unsigned short>(&c.rates_definitions.port)->default_value(15312))
        ("definitions-rateoptions.group", po::value<std::string>(&c.rateoptions_definitions.host)->default_value("239.255.41.13"))
        ("definitions-rateoptions.port", po::value<unsigned short>(&c.rateoptions_definitions.port)->default_value(15313))
        ("definitions-fxfutures.group", po::value<std::string>(&c.fxfutures_definitions.host)->default_value("239.255.41.14"))
        ("definitions-fxfutures.port", po::value<unsigned short>(&c.fxfutures_definitions.port)->default_value(15314))
        ("definitions-commodityfutures.group", po::value<std::string>(&c.commodityfutures_definitions.host)->default_value("239.255.41.16"))
        ("definitions-commodityfutures.port", po::value<unsigned short>(&c.commodityfutures_definitions.port)->default_value(15316))
        ("definitions-equityfutures318.group", po::value<std::string>(&c.equityfutures318_definitions.host)->default_value("239.255.41.18"))
        ("definitions-equityfutures318.port", po::value<unsigned short>(&c.equityfutures318_definitions.port)->default_value(15318))
        ("definitions-equityoptions319.group", po::value<std::string>(&c.equityoptions319_definitions.host)->default_value("239.255.41.19"))
        ("definitions-equityoptions319.port", po::value<unsigned short>(&c.equityoptions319_definitions.port)->default_value(15319))
        ("definitions-fxoptions.group", po::value<std::string>(&c.fxoptions_definitions.host)->default_value("239.255.41.21"))
        ("definitions-fxoptions.port", po::value<unsigned short>(&c.fxoptions_definitions.port)->default_value(15321))
        ("definitions-channel324.group", po::value<std::string>(&c.channel324_definitions.host)->default_value("239.255.41.24"))
        ("definitions-channel324.port", po::value<unsigned short>(&c.channel324_definitions.port)->default_value(15324))
        ("definitions-eventbasedcontracts.group", po::value<std::string>(&c.eventbasedcontracts_definitions.host)->default_value("239.255.41.29"))
        ("definitions-eventbasedcontracts.port", po::value<unsigned short>(&c.eventbasedcontracts_definitions.port)->default_value(15329))
        ("definitions-eventcontractsii.group", po::value<std::string>(&c.eventcontractsii_definitions.host)->default_value("239.255.41.33"))
        ("definitions-eventcontractsii.port", po::value<unsigned short>(&c.eventcontractsii_definitions.port)->default_value(15333))
        ("definitions-cbotcommodityfutures.group", po::value<std::string>(&c.cbotcommodityfutures_definitions.host)->default_value("239.255.41.40"))
        ("definitions-cbotcommodityfutures.port", po::value<unsigned short>(&c.cbotcommodityfutures_definitions.port)->default_value(15340))
        ("definitions-cbotcommodityoptions.group", po::value<std::string>(&c.cbotcommodityoptions_definitions.host)->default_value("239.255.41.41"))
        ("definitions-cbotcommodityoptions.port", po::value<unsigned short>(&c.cbotcommodityoptions_definitions.port)->default_value(15341))
        ("definitions-cbotinterestratefutures.group", po::value<std::string>(&c.cbotinterestratefutures_definitions.host)->default_value("239.255.41.44"))
        ("definitions-cbotinterestratefutures.port", po::value<unsigned short>(&c.cbotinterestratefutures_definitions.port)->default_value(15344))
        ("definitions-cbotinterestrateoptions.group", po::value<std::string>(&c.cbotinterestrateoptions_definitions.host)->default_value("239.255.41.45"))
        ("definitions-cbotinterestrateoptions.port", po::value<unsigned short>(&c.cbotinterestrateoptions_definitions.port)->default_value(15345))
        ("definitions-cbotinterestratefuturesii.group", po::value<std::string>(&c.cbotinterestratefuturesii_definitions.host)->default_value("239.255.41.48"))
        ("definitions-cbotinterestratefuturesii.port", po::value<unsigned short>(&c.cbotinterestratefuturesii_definitions.port)->default_value(15348))
        ("definitions-channel352.group", po::value<std::string>(&c.channel352_definitions.host)->default_value("239.255.41.52"))
        ("definitions-channel352.port", po::value<unsigned short>(&c.channel352_definitions.port)->default_value(15352))
        ("definitions-channel353.group", po::value<std::string>(&c.channel353_definitions.host)->default_value("239.255.41.53"))
        ("definitions-channel353.port", po::value<unsigned short>(&c.channel353_definitions.port)->default_value(15353))
        ("definitions-comexoptions.group", po::value<std::string>(&c.comexoptions_definitions.host)->default_value("239.255.41.61"))
        ("definitions-comexoptions.port", po::value<unsigned short>(&c.comexoptions_definitions.port)->default_value(15361))
        ("definitions-nymexcrudeandcruderefinedfutures.group", po::value<std::string>(&c.nymexcrudeandcruderefinedfutures_definitions.host)->default_value("239.255.41.82"))
        ("definitions-nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedfutures_definitions.port)->default_value(15382))
        ("definitions-nymexcrudeandcruderefinedoptions.group", po::value<std::string>(&c.nymexcrudeandcruderefinedoptions_definitions.host)->default_value("239.255.41.83"))
        ("definitions-nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedoptions_definitions.port)->default_value(15383))
        ("definitions-nymexnatgasandothernoncrudeenergyfutures.group", po::value<std::string>(&c.nymexnatgasandothernoncrudeenergyfutures_definitions.host)->default_value("239.255.41.86"))
        ("definitions-nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.nymexnatgasandothernoncrudeenergyfutures_definitions.port)->default_value(15386))
        ("definitions-bmdfutures.group", po::value<std::string>(&c.bmdfutures_definitions.host)->default_value("239.255.41.130"))
        ("definitions-bmdfutures.port", po::value<unsigned short>(&c.bmdfutures_definitions.port)->default_value(15430))
        ("recovery-equity.group", po::value<std::string>(&c.equity_recovery.host)->default_value("239.255.51.10"))
        ("recovery-equity.port", po::value<unsigned short>(&c.equity_recovery.port)->default_value(16310))
        ("recovery-equityoptions.group", po::value<std::string>(&c.equityoptions_recovery.host)->default_value("239.255.51.11"))
        ("recovery-equityoptions.port", po::value<unsigned short>(&c.equityoptions_recovery.port)->default_value(16311))
        ("recovery-rates.group", po::value<std::string>(&c.rates_recovery.host)->default_value("239.255.51.12"))
        ("recovery-rates.port", po::value<unsigned short>(&c.rates_recovery.port)->default_value(16312))
        ("recovery-rateoptions.group", po::value<std::string>(&c.rateoptions_recovery.host)->default_value("239.255.51.13"))
        ("recovery-rateoptions.port", po::value<unsigned short>(&c.rateoptions_recovery.port)->default_value(16313))
        ("recovery-fxfutures.group", po::value<std::string>(&c.fxfutures_recovery.host)->default_value("239.255.51.14"))
        ("recovery-fxfutures.port", po::value<unsigned short>(&c.fxfutures_recovery.port)->default_value(16314))
        ("recovery-commodityfutures.group", po::value<std::string>(&c.commodityfutures_recovery.host)->default_value("239.255.51.16"))
        ("recovery-commodityfutures.port", po::value<unsigned short>(&c.commodityfutures_recovery.port)->default_value(16316))
        ("recovery-equityfutures318.group", po::value<std::string>(&c.equityfutures318_recovery.host)->default_value("239.255.51.18"))
        ("recovery-equityfutures318.port", po::value<unsigned short>(&c.equityfutures318_recovery.port)->default_value(16318))
        ("recovery-equityoptions319.group", po::value<std::string>(&c.equityoptions319_recovery.host)->default_value("239.255.51.19"))
        ("recovery-equityoptions319.port", po::value<unsigned short>(&c.equityoptions319_recovery.port)->default_value(16319))
        ("recovery-fxoptions.group", po::value<std::string>(&c.fxoptions_recovery.host)->default_value("239.255.51.21"))
        ("recovery-fxoptions.port", po::value<unsigned short>(&c.fxoptions_recovery.port)->default_value(16321))
        ("recovery-channel324.group", po::value<std::string>(&c.channel324_recovery.host)->default_value("239.255.51.24"))
        ("recovery-channel324.port", po::value<unsigned short>(&c.channel324_recovery.port)->default_value(16324))
        ("recovery-eventbasedcontracts.group", po::value<std::string>(&c.eventbasedcontracts_recovery.host)->default_value("239.255.51.29"))
        ("recovery-eventbasedcontracts.port", po::value<unsigned short>(&c.eventbasedcontracts_recovery.port)->default_value(16329))
        ("recovery-eventcontractsii.group", po::value<std::string>(&c.eventcontractsii_recovery.host)->default_value("239.255.51.33"))
        ("recovery-eventcontractsii.port", po::value<unsigned short>(&c.eventcontractsii_recovery.port)->default_value(16333))
        ("recovery-cbotcommodityfutures.group", po::value<std::string>(&c.cbotcommodityfutures_recovery.host)->default_value("239.255.51.40"))
        ("recovery-cbotcommodityfutures.port", po::value<unsigned short>(&c.cbotcommodityfutures_recovery.port)->default_value(16340))
        ("recovery-cbotcommodityoptions.group", po::value<std::string>(&c.cbotcommodityoptions_recovery.host)->default_value("239.255.51.41"))
        ("recovery-cbotcommodityoptions.port", po::value<unsigned short>(&c.cbotcommodityoptions_recovery.port)->default_value(16341))
        ("recovery-cbotinterestratefutures.group", po::value<std::string>(&c.cbotinterestratefutures_recovery.host)->default_value("239.255.51.44"))
        ("recovery-cbotinterestratefutures.port", po::value<unsigned short>(&c.cbotinterestratefutures_recovery.port)->default_value(16344))
        ("recovery-cbotinterestrateoptions.group", po::value<std::string>(&c.cbotinterestrateoptions_recovery.host)->default_value("239.255.51.45"))
        ("recovery-cbotinterestrateoptions.port", po::value<unsigned short>(&c.cbotinterestrateoptions_recovery.port)->default_value(16345))
        ("recovery-cbotinterestratefuturesii.group", po::value<std::string>(&c.cbotinterestratefuturesii_recovery.host)->default_value("239.255.51.48"))
        ("recovery-cbotinterestratefuturesii.port", po::value<unsigned short>(&c.cbotinterestratefuturesii_recovery.port)->default_value(16348))
        ("recovery-channel352.group", po::value<std::string>(&c.channel352_recovery.host)->default_value("239.255.51.52"))
        ("recovery-channel352.port", po::value<unsigned short>(&c.channel352_recovery.port)->default_value(16352))
        ("recovery-channel353.group", po::value<std::string>(&c.channel353_recovery.host)->default_value("239.255.51.53"))
        ("recovery-channel353.port", po::value<unsigned short>(&c.channel353_recovery.port)->default_value(16353))
        ("recovery-comexoptions.group", po::value<std::string>(&c.comexoptions_recovery.host)->default_value("239.255.51.61"))
        ("recovery-comexoptions.port", po::value<unsigned short>(&c.comexoptions_recovery.port)->default_value(16361))
        ("recovery-nymexcrudeandcruderefinedfutures.group", po::value<std::string>(&c.nymexcrudeandcruderefinedfutures_recovery.host)->default_value("239.255.51.82"))
        ("recovery-nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedfutures_recovery.port)->default_value(16382))
        ("recovery-nymexcrudeandcruderefinedoptions.group", po::value<std::string>(&c.nymexcrudeandcruderefinedoptions_recovery.host)->default_value("239.255.51.83"))
        ("recovery-nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedoptions_recovery.port)->default_value(16383))
        ("recovery-nymexnatgasandothernoncrudeenergyfutures.group", po::value<std::string>(&c.nymexnatgasandothernoncrudeenergyfutures_recovery.host)->default_value("239.255.51.86"))
        ("recovery-nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.nymexnatgasandothernoncrudeenergyfutures_recovery.port)->default_value(16386))
        ("recovery-bmdfutures.group", po::value<std::string>(&c.bmdfutures_recovery.host)->default_value("239.255.51.130"))
        ("recovery-bmdfutures.port", po::value<unsigned short>(&c.bmdfutures_recovery.port)->default_value(16430))
        ("link-to_sequencer64_gateway64.host", po::value<std::string>(&c.to_sequencer64_gateway64_link.host)->default_value("sequencer64"))
        ("link-to_sequencer64_gateway64.port", po::value<unsigned short>(&c.to_sequencer64_gateway64_link.port)->default_value(19000))
        ("link-to_sequencer54_gateway54.host", po::value<std::string>(&c.to_sequencer54_gateway54_link.host)->default_value("sequencer54"))
        ("link-to_sequencer54_gateway54.port", po::value<unsigned short>(&c.to_sequencer54_gateway54_link.port)->default_value(19001))
        ("link-to_sequencer50_gateway50.host", po::value<std::string>(&c.to_sequencer50_gateway50_link.host)->default_value("sequencer50"))
        ("link-to_sequencer50_gateway50.port", po::value<unsigned short>(&c.to_sequencer50_gateway50_link.port)->default_value(19002))
        ("link-to_sequencer82_gateway82.host", po::value<std::string>(&c.to_sequencer82_gateway82_link.host)->default_value("sequencer82"))
        ("link-to_sequencer82_gateway82.port", po::value<unsigned short>(&c.to_sequencer82_gateway82_link.port)->default_value(19003))
        ("link-to_sequencer52_gateway52.host", po::value<std::string>(&c.to_sequencer52_gateway52_link.host)->default_value("sequencer52"))
        ("link-to_sequencer52_gateway52.port", po::value<unsigned short>(&c.to_sequencer52_gateway52_link.port)->default_value(19004))
        ("link-to_sequencer56_gateway56.host", po::value<std::string>(&c.to_sequencer56_gateway56_link.host)->default_value("sequencer56"))
        ("link-to_sequencer56_gateway56.port", po::value<unsigned short>(&c.to_sequencer56_gateway56_link.port)->default_value(19005))
        ("link-to_sequencer58_gateway58.host", po::value<std::string>(&c.to_sequencer58_gateway58_link.host)->default_value("sequencer58"))
        ("link-to_sequencer58_gateway58.port", po::value<unsigned short>(&c.to_sequencer58_gateway58_link.port)->default_value(19006))
        ("link-to_sequencer60_gateway60.host", po::value<std::string>(&c.to_sequencer60_gateway60_link.host)->default_value("sequencer60"))
        ("link-to_sequencer60_gateway60.port", po::value<unsigned short>(&c.to_sequencer60_gateway60_link.port)->default_value(19007))
        ("link-to_sequencer61_gateway61.host", po::value<std::string>(&c.to_sequencer61_gateway61_link.host)->default_value("sequencer61"))
        ("link-to_sequencer61_gateway61.port", po::value<unsigned short>(&c.to_sequencer61_gateway61_link.port)->default_value(19008))
        ("link-to_sequencer62_gateway62.host", po::value<std::string>(&c.to_sequencer62_gateway62_link.host)->default_value("sequencer62"))
        ("link-to_sequencer62_gateway62.port", po::value<unsigned short>(&c.to_sequencer62_gateway62_link.port)->default_value(19009))
        ("link-to_sequencer68_gateway68.host", po::value<std::string>(&c.to_sequencer68_gateway68_link.host)->default_value("sequencer68"))
        ("link-to_sequencer68_gateway68.port", po::value<unsigned short>(&c.to_sequencer68_gateway68_link.port)->default_value(19010))
        ("link-to_sequencer70_gateway70.host", po::value<std::string>(&c.to_sequencer70_gateway70_link.host)->default_value("sequencer70"))
        ("link-to_sequencer70_gateway70.port", po::value<unsigned short>(&c.to_sequencer70_gateway70_link.port)->default_value(19011))
        ("link-to_sequencer71_gateway71.host", po::value<std::string>(&c.to_sequencer71_gateway71_link.host)->default_value("sequencer71"))
        ("link-to_sequencer71_gateway71.port", po::value<unsigned short>(&c.to_sequencer71_gateway71_link.port)->default_value(19012))
        ("link-to_sequencer72_gateway72.host", po::value<std::string>(&c.to_sequencer72_gateway72_link.host)->default_value("sequencer72"))
        ("link-to_sequencer72_gateway72.port", po::value<unsigned short>(&c.to_sequencer72_gateway72_link.port)->default_value(19013))
        ("link-to_sequencer74_gateway74.host", po::value<std::string>(&c.to_sequencer74_gateway74_link.host)->default_value("sequencer74"))
        ("link-to_sequencer74_gateway74.port", po::value<unsigned short>(&c.to_sequencer74_gateway74_link.port)->default_value(19014))
        ("link-to_sequencer76_gateway76.host", po::value<std::string>(&c.to_sequencer76_gateway76_link.host)->default_value("sequencer76"))
        ("link-to_sequencer76_gateway76.port", po::value<unsigned short>(&c.to_sequencer76_gateway76_link.port)->default_value(19015))
        ("link-to_sequencer78_gateway78.host", po::value<std::string>(&c.to_sequencer78_gateway78_link.host)->default_value("sequencer78"))
        ("link-to_sequencer78_gateway78.port", po::value<unsigned short>(&c.to_sequencer78_gateway78_link.port)->default_value(19016))
        ("link-to_sequencer80_gateway80.host", po::value<std::string>(&c.to_sequencer80_gateway80_link.host)->default_value("sequencer80"))
        ("link-to_sequencer80_gateway80.port", po::value<unsigned short>(&c.to_sequencer80_gateway80_link.port)->default_value(19017))
        ("link-to_sequencer84_gateway84.host", po::value<std::string>(&c.to_sequencer84_gateway84_link.host)->default_value("sequencer84"))
        ("link-to_sequencer84_gateway84.port", po::value<unsigned short>(&c.to_sequencer84_gateway84_link.port)->default_value(19018))
        ("link-to_sequencer88_gateway88.host", po::value<std::string>(&c.to_sequencer88_gateway88_link.host)->default_value("sequencer88"))
        ("link-to_sequencer88_gateway88.port", po::value<unsigned short>(&c.to_sequencer88_gateway88_link.port)->default_value(19019))
        ("link-to_sequencer90_gateway90.host", po::value<std::string>(&c.to_sequencer90_gateway90_link.host)->default_value("sequencer90"))
        ("link-to_sequencer90_gateway90.port", po::value<unsigned short>(&c.to_sequencer90_gateway90_link.port)->default_value(19020))
        ("link-to_sequencer64_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer64_gatewayconvenience_link.host)->default_value("sequencer64"))
        ("link-to_sequencer64_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer64_gatewayconvenience_link.port)->default_value(19021))
        ("link-to_sequencer54_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer54_gatewayconvenience_link.host)->default_value("sequencer54"))
        ("link-to_sequencer54_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer54_gatewayconvenience_link.port)->default_value(19022))
        ("link-to_sequencer50_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer50_gatewayconvenience_link.host)->default_value("sequencer50"))
        ("link-to_sequencer50_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer50_gatewayconvenience_link.port)->default_value(19023))
        ("link-to_sequencer82_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer82_gatewayconvenience_link.host)->default_value("sequencer82"))
        ("link-to_sequencer82_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer82_gatewayconvenience_link.port)->default_value(19024))
        ("link-to_sequencer52_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer52_gatewayconvenience_link.host)->default_value("sequencer52"))
        ("link-to_sequencer52_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer52_gatewayconvenience_link.port)->default_value(19025))
        ("link-to_sequencer56_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer56_gatewayconvenience_link.host)->default_value("sequencer56"))
        ("link-to_sequencer56_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer56_gatewayconvenience_link.port)->default_value(19026))
        ("link-to_sequencer58_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer58_gatewayconvenience_link.host)->default_value("sequencer58"))
        ("link-to_sequencer58_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer58_gatewayconvenience_link.port)->default_value(19027))
        ("link-to_sequencer60_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer60_gatewayconvenience_link.host)->default_value("sequencer60"))
        ("link-to_sequencer60_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer60_gatewayconvenience_link.port)->default_value(19028))
        ("link-to_sequencer61_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer61_gatewayconvenience_link.host)->default_value("sequencer61"))
        ("link-to_sequencer61_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer61_gatewayconvenience_link.port)->default_value(19029))
        ("link-to_sequencer62_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer62_gatewayconvenience_link.host)->default_value("sequencer62"))
        ("link-to_sequencer62_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer62_gatewayconvenience_link.port)->default_value(19030))
        ("link-to_sequencer68_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer68_gatewayconvenience_link.host)->default_value("sequencer68"))
        ("link-to_sequencer68_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer68_gatewayconvenience_link.port)->default_value(19031))
        ("link-to_sequencer70_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer70_gatewayconvenience_link.host)->default_value("sequencer70"))
        ("link-to_sequencer70_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer70_gatewayconvenience_link.port)->default_value(19032))
        ("link-to_sequencer71_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer71_gatewayconvenience_link.host)->default_value("sequencer71"))
        ("link-to_sequencer71_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer71_gatewayconvenience_link.port)->default_value(19033))
        ("link-to_sequencer72_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer72_gatewayconvenience_link.host)->default_value("sequencer72"))
        ("link-to_sequencer72_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer72_gatewayconvenience_link.port)->default_value(19034))
        ("link-to_sequencer74_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer74_gatewayconvenience_link.host)->default_value("sequencer74"))
        ("link-to_sequencer74_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer74_gatewayconvenience_link.port)->default_value(19035))
        ("link-to_sequencer76_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer76_gatewayconvenience_link.host)->default_value("sequencer76"))
        ("link-to_sequencer76_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer76_gatewayconvenience_link.port)->default_value(19036))
        ("link-to_sequencer78_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer78_gatewayconvenience_link.host)->default_value("sequencer78"))
        ("link-to_sequencer78_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer78_gatewayconvenience_link.port)->default_value(19037))
        ("link-to_sequencer80_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer80_gatewayconvenience_link.host)->default_value("sequencer80"))
        ("link-to_sequencer80_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer80_gatewayconvenience_link.port)->default_value(19038))
        ("link-to_sequencer84_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer84_gatewayconvenience_link.host)->default_value("sequencer84"))
        ("link-to_sequencer84_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer84_gatewayconvenience_link.port)->default_value(19039))
        ("link-to_sequencer88_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer88_gatewayconvenience_link.host)->default_value("sequencer88"))
        ("link-to_sequencer88_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer88_gatewayconvenience_link.port)->default_value(19040))
        ("link-to_sequencer90_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer90_gatewayconvenience_link.host)->default_value("sequencer90"))
        ("link-to_sequencer90_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer90_gatewayconvenience_link.port)->default_value(19041))
        ("link-sequenced64.host", po::value<std::string>(&c.sequenced64_link.host)->default_value("board64"))
        ("link-sequenced64.port", po::value<unsigned short>(&c.sequenced64_link.port)->default_value(19042))
        ("link-sequenced54.host", po::value<std::string>(&c.sequenced54_link.host)->default_value("board54"))
        ("link-sequenced54.port", po::value<unsigned short>(&c.sequenced54_link.port)->default_value(19043))
        ("link-sequenced50.host", po::value<std::string>(&c.sequenced50_link.host)->default_value("board50"))
        ("link-sequenced50.port", po::value<unsigned short>(&c.sequenced50_link.port)->default_value(19044))
        ("link-sequenced82.host", po::value<std::string>(&c.sequenced82_link.host)->default_value("board82"))
        ("link-sequenced82.port", po::value<unsigned short>(&c.sequenced82_link.port)->default_value(19045))
        ("link-sequenced52.host", po::value<std::string>(&c.sequenced52_link.host)->default_value("board52"))
        ("link-sequenced52.port", po::value<unsigned short>(&c.sequenced52_link.port)->default_value(19046))
        ("link-sequenced56.host", po::value<std::string>(&c.sequenced56_link.host)->default_value("board56"))
        ("link-sequenced56.port", po::value<unsigned short>(&c.sequenced56_link.port)->default_value(19047))
        ("link-sequenced58.host", po::value<std::string>(&c.sequenced58_link.host)->default_value("board58"))
        ("link-sequenced58.port", po::value<unsigned short>(&c.sequenced58_link.port)->default_value(19048))
        ("link-sequenced60.host", po::value<std::string>(&c.sequenced60_link.host)->default_value("board60"))
        ("link-sequenced60.port", po::value<unsigned short>(&c.sequenced60_link.port)->default_value(19049))
        ("link-sequenced61.host", po::value<std::string>(&c.sequenced61_link.host)->default_value("board61"))
        ("link-sequenced61.port", po::value<unsigned short>(&c.sequenced61_link.port)->default_value(19050))
        ("link-sequenced62.host", po::value<std::string>(&c.sequenced62_link.host)->default_value("board62"))
        ("link-sequenced62.port", po::value<unsigned short>(&c.sequenced62_link.port)->default_value(19051))
        ("link-sequenced68.host", po::value<std::string>(&c.sequenced68_link.host)->default_value("board68"))
        ("link-sequenced68.port", po::value<unsigned short>(&c.sequenced68_link.port)->default_value(19052))
        ("link-sequenced70.host", po::value<std::string>(&c.sequenced70_link.host)->default_value("board70"))
        ("link-sequenced70.port", po::value<unsigned short>(&c.sequenced70_link.port)->default_value(19053))
        ("link-sequenced71.host", po::value<std::string>(&c.sequenced71_link.host)->default_value("board71"))
        ("link-sequenced71.port", po::value<unsigned short>(&c.sequenced71_link.port)->default_value(19054))
        ("link-sequenced72.host", po::value<std::string>(&c.sequenced72_link.host)->default_value("board72"))
        ("link-sequenced72.port", po::value<unsigned short>(&c.sequenced72_link.port)->default_value(19055))
        ("link-sequenced74.host", po::value<std::string>(&c.sequenced74_link.host)->default_value("board74"))
        ("link-sequenced74.port", po::value<unsigned short>(&c.sequenced74_link.port)->default_value(19056))
        ("link-sequenced76.host", po::value<std::string>(&c.sequenced76_link.host)->default_value("board76"))
        ("link-sequenced76.port", po::value<unsigned short>(&c.sequenced76_link.port)->default_value(19057))
        ("link-sequenced78.host", po::value<std::string>(&c.sequenced78_link.host)->default_value("board78"))
        ("link-sequenced78.port", po::value<unsigned short>(&c.sequenced78_link.port)->default_value(19058))
        ("link-sequenced80.host", po::value<std::string>(&c.sequenced80_link.host)->default_value("board80"))
        ("link-sequenced80.port", po::value<unsigned short>(&c.sequenced80_link.port)->default_value(19059))
        ("link-sequenced84.host", po::value<std::string>(&c.sequenced84_link.host)->default_value("board84"))
        ("link-sequenced84.port", po::value<unsigned short>(&c.sequenced84_link.port)->default_value(19060))
        ("link-sequenced88.host", po::value<std::string>(&c.sequenced88_link.host)->default_value("board88"))
        ("link-sequenced88.port", po::value<unsigned short>(&c.sequenced88_link.port)->default_value(19061))
        ("link-sequenced90.host", po::value<std::string>(&c.sequenced90_link.host)->default_value("board90"))
        ("link-sequenced90.port", po::value<unsigned short>(&c.sequenced90_link.port)->default_value(19062))
        ("link-to_clients64_gateway64.host", po::value<std::string>(&c.to_clients64_gateway64_link.host)->default_value("gateway64"))
        ("link-to_clients64_gateway64.port", po::value<unsigned short>(&c.to_clients64_gateway64_link.port)->default_value(19063))
        ("link-to_clients64_gatewayconvenience.host", po::value<std::string>(&c.to_clients64_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients64_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients64_gatewayconvenience_link.port)->default_value(19064))
        ("link-to_clients54_gateway54.host", po::value<std::string>(&c.to_clients54_gateway54_link.host)->default_value("gateway54"))
        ("link-to_clients54_gateway54.port", po::value<unsigned short>(&c.to_clients54_gateway54_link.port)->default_value(19065))
        ("link-to_clients54_gatewayconvenience.host", po::value<std::string>(&c.to_clients54_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients54_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients54_gatewayconvenience_link.port)->default_value(19066))
        ("link-to_clients50_gateway50.host", po::value<std::string>(&c.to_clients50_gateway50_link.host)->default_value("gateway50"))
        ("link-to_clients50_gateway50.port", po::value<unsigned short>(&c.to_clients50_gateway50_link.port)->default_value(19067))
        ("link-to_clients50_gatewayconvenience.host", po::value<std::string>(&c.to_clients50_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients50_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients50_gatewayconvenience_link.port)->default_value(19068))
        ("link-to_clients82_gateway82.host", po::value<std::string>(&c.to_clients82_gateway82_link.host)->default_value("gateway82"))
        ("link-to_clients82_gateway82.port", po::value<unsigned short>(&c.to_clients82_gateway82_link.port)->default_value(19069))
        ("link-to_clients82_gatewayconvenience.host", po::value<std::string>(&c.to_clients82_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients82_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients82_gatewayconvenience_link.port)->default_value(19070))
        ("link-to_clients52_gateway52.host", po::value<std::string>(&c.to_clients52_gateway52_link.host)->default_value("gateway52"))
        ("link-to_clients52_gateway52.port", po::value<unsigned short>(&c.to_clients52_gateway52_link.port)->default_value(19071))
        ("link-to_clients52_gatewayconvenience.host", po::value<std::string>(&c.to_clients52_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients52_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients52_gatewayconvenience_link.port)->default_value(19072))
        ("link-to_clients56_gateway56.host", po::value<std::string>(&c.to_clients56_gateway56_link.host)->default_value("gateway56"))
        ("link-to_clients56_gateway56.port", po::value<unsigned short>(&c.to_clients56_gateway56_link.port)->default_value(19073))
        ("link-to_clients56_gatewayconvenience.host", po::value<std::string>(&c.to_clients56_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients56_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients56_gatewayconvenience_link.port)->default_value(19074))
        ("link-to_clients58_gateway58.host", po::value<std::string>(&c.to_clients58_gateway58_link.host)->default_value("gateway58"))
        ("link-to_clients58_gateway58.port", po::value<unsigned short>(&c.to_clients58_gateway58_link.port)->default_value(19075))
        ("link-to_clients58_gatewayconvenience.host", po::value<std::string>(&c.to_clients58_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients58_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients58_gatewayconvenience_link.port)->default_value(19076))
        ("link-to_clients60_gateway60.host", po::value<std::string>(&c.to_clients60_gateway60_link.host)->default_value("gateway60"))
        ("link-to_clients60_gateway60.port", po::value<unsigned short>(&c.to_clients60_gateway60_link.port)->default_value(19077))
        ("link-to_clients60_gatewayconvenience.host", po::value<std::string>(&c.to_clients60_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients60_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients60_gatewayconvenience_link.port)->default_value(19078))
        ("link-to_clients61_gateway61.host", po::value<std::string>(&c.to_clients61_gateway61_link.host)->default_value("gateway61"))
        ("link-to_clients61_gateway61.port", po::value<unsigned short>(&c.to_clients61_gateway61_link.port)->default_value(19079))
        ("link-to_clients61_gatewayconvenience.host", po::value<std::string>(&c.to_clients61_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients61_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients61_gatewayconvenience_link.port)->default_value(19080))
        ("link-to_clients62_gateway62.host", po::value<std::string>(&c.to_clients62_gateway62_link.host)->default_value("gateway62"))
        ("link-to_clients62_gateway62.port", po::value<unsigned short>(&c.to_clients62_gateway62_link.port)->default_value(19081))
        ("link-to_clients62_gatewayconvenience.host", po::value<std::string>(&c.to_clients62_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients62_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients62_gatewayconvenience_link.port)->default_value(19082))
        ("link-to_clients68_gateway68.host", po::value<std::string>(&c.to_clients68_gateway68_link.host)->default_value("gateway68"))
        ("link-to_clients68_gateway68.port", po::value<unsigned short>(&c.to_clients68_gateway68_link.port)->default_value(19083))
        ("link-to_clients68_gatewayconvenience.host", po::value<std::string>(&c.to_clients68_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients68_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients68_gatewayconvenience_link.port)->default_value(19084))
        ("link-to_clients70_gateway70.host", po::value<std::string>(&c.to_clients70_gateway70_link.host)->default_value("gateway70"))
        ("link-to_clients70_gateway70.port", po::value<unsigned short>(&c.to_clients70_gateway70_link.port)->default_value(19085))
        ("link-to_clients70_gatewayconvenience.host", po::value<std::string>(&c.to_clients70_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients70_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients70_gatewayconvenience_link.port)->default_value(19086))
        ("link-to_clients71_gateway71.host", po::value<std::string>(&c.to_clients71_gateway71_link.host)->default_value("gateway71"))
        ("link-to_clients71_gateway71.port", po::value<unsigned short>(&c.to_clients71_gateway71_link.port)->default_value(19087))
        ("link-to_clients71_gatewayconvenience.host", po::value<std::string>(&c.to_clients71_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients71_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients71_gatewayconvenience_link.port)->default_value(19088))
        ("link-to_clients72_gateway72.host", po::value<std::string>(&c.to_clients72_gateway72_link.host)->default_value("gateway72"))
        ("link-to_clients72_gateway72.port", po::value<unsigned short>(&c.to_clients72_gateway72_link.port)->default_value(19089))
        ("link-to_clients72_gatewayconvenience.host", po::value<std::string>(&c.to_clients72_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients72_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients72_gatewayconvenience_link.port)->default_value(19090))
        ("link-to_clients74_gateway74.host", po::value<std::string>(&c.to_clients74_gateway74_link.host)->default_value("gateway74"))
        ("link-to_clients74_gateway74.port", po::value<unsigned short>(&c.to_clients74_gateway74_link.port)->default_value(19091))
        ("link-to_clients74_gatewayconvenience.host", po::value<std::string>(&c.to_clients74_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients74_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients74_gatewayconvenience_link.port)->default_value(19092))
        ("link-to_clients76_gateway76.host", po::value<std::string>(&c.to_clients76_gateway76_link.host)->default_value("gateway76"))
        ("link-to_clients76_gateway76.port", po::value<unsigned short>(&c.to_clients76_gateway76_link.port)->default_value(19093))
        ("link-to_clients76_gatewayconvenience.host", po::value<std::string>(&c.to_clients76_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients76_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients76_gatewayconvenience_link.port)->default_value(19094))
        ("link-to_clients78_gateway78.host", po::value<std::string>(&c.to_clients78_gateway78_link.host)->default_value("gateway78"))
        ("link-to_clients78_gateway78.port", po::value<unsigned short>(&c.to_clients78_gateway78_link.port)->default_value(19095))
        ("link-to_clients78_gatewayconvenience.host", po::value<std::string>(&c.to_clients78_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients78_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients78_gatewayconvenience_link.port)->default_value(19096))
        ("link-to_clients80_gateway80.host", po::value<std::string>(&c.to_clients80_gateway80_link.host)->default_value("gateway80"))
        ("link-to_clients80_gateway80.port", po::value<unsigned short>(&c.to_clients80_gateway80_link.port)->default_value(19097))
        ("link-to_clients80_gatewayconvenience.host", po::value<std::string>(&c.to_clients80_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients80_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients80_gatewayconvenience_link.port)->default_value(19098))
        ("link-to_clients84_gateway84.host", po::value<std::string>(&c.to_clients84_gateway84_link.host)->default_value("gateway84"))
        ("link-to_clients84_gateway84.port", po::value<unsigned short>(&c.to_clients84_gateway84_link.port)->default_value(19099))
        ("link-to_clients84_gatewayconvenience.host", po::value<std::string>(&c.to_clients84_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients84_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients84_gatewayconvenience_link.port)->default_value(19100))
        ("link-to_clients88_gateway88.host", po::value<std::string>(&c.to_clients88_gateway88_link.host)->default_value("gateway88"))
        ("link-to_clients88_gateway88.port", po::value<unsigned short>(&c.to_clients88_gateway88_link.port)->default_value(19101))
        ("link-to_clients88_gatewayconvenience.host", po::value<std::string>(&c.to_clients88_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients88_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients88_gatewayconvenience_link.port)->default_value(19102))
        ("link-to_clients90_gateway90.host", po::value<std::string>(&c.to_clients90_gateway90_link.host)->default_value("gateway90"))
        ("link-to_clients90_gateway90.port", po::value<unsigned short>(&c.to_clients90_gateway90_link.port)->default_value(19103))
        ("link-to_clients90_gatewayconvenience.host", po::value<std::string>(&c.to_clients90_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients90_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients90_gatewayconvenience_link.port)->default_value(19104))
        ("link-to_equity.host", po::value<std::string>(&c.to_equity_link.host)->default_value("equity"))
        ("link-to_equity.port", po::value<unsigned short>(&c.to_equity_link.port)->default_value(19105))
        ("link-to_equityoptions.host", po::value<std::string>(&c.to_equityoptions_link.host)->default_value("equityoptions"))
        ("link-to_equityoptions.port", po::value<unsigned short>(&c.to_equityoptions_link.port)->default_value(19106))
        ("link-to_rates.host", po::value<std::string>(&c.to_rates_link.host)->default_value("rates"))
        ("link-to_rates.port", po::value<unsigned short>(&c.to_rates_link.port)->default_value(19107))
        ("link-to_rateoptions.host", po::value<std::string>(&c.to_rateoptions_link.host)->default_value("rateoptions"))
        ("link-to_rateoptions.port", po::value<unsigned short>(&c.to_rateoptions_link.port)->default_value(19108))
        ("link-to_fxfutures.host", po::value<std::string>(&c.to_fxfutures_link.host)->default_value("fxfutures"))
        ("link-to_fxfutures.port", po::value<unsigned short>(&c.to_fxfutures_link.port)->default_value(19109))
        ("link-to_commodityfutures.host", po::value<std::string>(&c.to_commodityfutures_link.host)->default_value("commodityfutures"))
        ("link-to_commodityfutures.port", po::value<unsigned short>(&c.to_commodityfutures_link.port)->default_value(19110))
        ("link-to_equityfutures318.host", po::value<std::string>(&c.to_equityfutures318_link.host)->default_value("equityfutures318"))
        ("link-to_equityfutures318.port", po::value<unsigned short>(&c.to_equityfutures318_link.port)->default_value(19111))
        ("link-to_equityoptions319.host", po::value<std::string>(&c.to_equityoptions319_link.host)->default_value("equityoptions319"))
        ("link-to_equityoptions319.port", po::value<unsigned short>(&c.to_equityoptions319_link.port)->default_value(19112))
        ("link-to_fxoptions.host", po::value<std::string>(&c.to_fxoptions_link.host)->default_value("fxoptions"))
        ("link-to_fxoptions.port", po::value<unsigned short>(&c.to_fxoptions_link.port)->default_value(19113))
        ("link-to_channel324.host", po::value<std::string>(&c.to_channel324_link.host)->default_value("channel324"))
        ("link-to_channel324.port", po::value<unsigned short>(&c.to_channel324_link.port)->default_value(19114))
        ("link-to_eventbasedcontracts.host", po::value<std::string>(&c.to_eventbasedcontracts_link.host)->default_value("eventbasedcontracts"))
        ("link-to_eventbasedcontracts.port", po::value<unsigned short>(&c.to_eventbasedcontracts_link.port)->default_value(19115))
        ("link-to_eventcontractsii.host", po::value<std::string>(&c.to_eventcontractsii_link.host)->default_value("eventcontractsii"))
        ("link-to_eventcontractsii.port", po::value<unsigned short>(&c.to_eventcontractsii_link.port)->default_value(19116))
        ("link-to_cbotcommodityfutures.host", po::value<std::string>(&c.to_cbotcommodityfutures_link.host)->default_value("cbotcommodityfutures"))
        ("link-to_cbotcommodityfutures.port", po::value<unsigned short>(&c.to_cbotcommodityfutures_link.port)->default_value(19117))
        ("link-to_cbotcommodityoptions.host", po::value<std::string>(&c.to_cbotcommodityoptions_link.host)->default_value("cbotcommodityoptions"))
        ("link-to_cbotcommodityoptions.port", po::value<unsigned short>(&c.to_cbotcommodityoptions_link.port)->default_value(19118))
        ("link-to_cbotinterestratefutures.host", po::value<std::string>(&c.to_cbotinterestratefutures_link.host)->default_value("cbotinterestratefutures"))
        ("link-to_cbotinterestratefutures.port", po::value<unsigned short>(&c.to_cbotinterestratefutures_link.port)->default_value(19119))
        ("link-to_cbotinterestrateoptions.host", po::value<std::string>(&c.to_cbotinterestrateoptions_link.host)->default_value("cbotinterestrateoptions"))
        ("link-to_cbotinterestrateoptions.port", po::value<unsigned short>(&c.to_cbotinterestrateoptions_link.port)->default_value(19120))
        ("link-to_cbotinterestratefuturesii.host", po::value<std::string>(&c.to_cbotinterestratefuturesii_link.host)->default_value("cbotinterestratefuturesii"))
        ("link-to_cbotinterestratefuturesii.port", po::value<unsigned short>(&c.to_cbotinterestratefuturesii_link.port)->default_value(19121))
        ("link-to_channel352.host", po::value<std::string>(&c.to_channel352_link.host)->default_value("channel352"))
        ("link-to_channel352.port", po::value<unsigned short>(&c.to_channel352_link.port)->default_value(19122))
        ("link-to_channel353.host", po::value<std::string>(&c.to_channel353_link.host)->default_value("channel353"))
        ("link-to_channel353.port", po::value<unsigned short>(&c.to_channel353_link.port)->default_value(19123))
        ("link-to_comexoptions.host", po::value<std::string>(&c.to_comexoptions_link.host)->default_value("comexoptions"))
        ("link-to_comexoptions.port", po::value<unsigned short>(&c.to_comexoptions_link.port)->default_value(19124))
        ("link-to_nymexcrudeandcruderefinedfutures.host", po::value<std::string>(&c.to_nymexcrudeandcruderefinedfutures_link.host)->default_value("nymexcrudeandcruderefinedfutures"))
        ("link-to_nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.to_nymexcrudeandcruderefinedfutures_link.port)->default_value(19125))
        ("link-to_nymexcrudeandcruderefinedoptions.host", po::value<std::string>(&c.to_nymexcrudeandcruderefinedoptions_link.host)->default_value("nymexcrudeandcruderefinedoptions"))
        ("link-to_nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.to_nymexcrudeandcruderefinedoptions_link.port)->default_value(19126))
        ("link-to_nymexnatgasandothernoncrudeenergyfutures.host", po::value<std::string>(&c.to_nymexnatgasandothernoncrudeenergyfutures_link.host)->default_value("nymexnatgasandothernoncrudeenergyfutures"))
        ("link-to_nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.to_nymexnatgasandothernoncrudeenergyfutures_link.port)->default_value(19127))
        ("link-to_bmdfutures.host", po::value<std::string>(&c.to_bmdfutures_link.host)->default_value("bmdfutures"))
        ("link-to_bmdfutures.port", po::value<unsigned short>(&c.to_bmdfutures_link.port)->default_value(19128))
        ("link-to_makerbasic64.host", po::value<std::string>(&c.to_makerbasic64_link.host)->default_value("makerbasic64"))
        ("link-to_makerbasic64.port", po::value<unsigned short>(&c.to_makerbasic64_link.port)->default_value(19129))
        ("link-from_makerbasic64.host", po::value<std::string>(&c.from_makerbasic64_link.host)->default_value("gateway64"))
        ("link-from_makerbasic64.port", po::value<unsigned short>(&c.from_makerbasic64_link.port)->default_value(19130))
        ("link-to_takerbasic64.host", po::value<std::string>(&c.to_takerbasic64_link.host)->default_value("takerbasic64"))
        ("link-to_takerbasic64.port", po::value<unsigned short>(&c.to_takerbasic64_link.port)->default_value(19131))
        ("link-from_takerbasic64.host", po::value<std::string>(&c.from_takerbasic64_link.host)->default_value("gateway64"))
        ("link-from_takerbasic64.port", po::value<unsigned short>(&c.from_takerbasic64_link.port)->default_value(19132))
        ("link-to_makerbasic54.host", po::value<std::string>(&c.to_makerbasic54_link.host)->default_value("makerbasic54"))
        ("link-to_makerbasic54.port", po::value<unsigned short>(&c.to_makerbasic54_link.port)->default_value(19133))
        ("link-from_makerbasic54.host", po::value<std::string>(&c.from_makerbasic54_link.host)->default_value("gateway54"))
        ("link-from_makerbasic54.port", po::value<unsigned short>(&c.from_makerbasic54_link.port)->default_value(19134))
        ("link-to_takerbasic54.host", po::value<std::string>(&c.to_takerbasic54_link.host)->default_value("takerbasic54"))
        ("link-to_takerbasic54.port", po::value<unsigned short>(&c.to_takerbasic54_link.port)->default_value(19135))
        ("link-from_takerbasic54.host", po::value<std::string>(&c.from_takerbasic54_link.host)->default_value("gateway54"))
        ("link-from_takerbasic54.port", po::value<unsigned short>(&c.from_takerbasic54_link.port)->default_value(19136))
        ("link-to_makerbasic50.host", po::value<std::string>(&c.to_makerbasic50_link.host)->default_value("makerbasic50"))
        ("link-to_makerbasic50.port", po::value<unsigned short>(&c.to_makerbasic50_link.port)->default_value(19137))
        ("link-from_makerbasic50.host", po::value<std::string>(&c.from_makerbasic50_link.host)->default_value("gateway50"))
        ("link-from_makerbasic50.port", po::value<unsigned short>(&c.from_makerbasic50_link.port)->default_value(19138))
        ("link-to_takerbasic50.host", po::value<std::string>(&c.to_takerbasic50_link.host)->default_value("takerbasic50"))
        ("link-to_takerbasic50.port", po::value<unsigned short>(&c.to_takerbasic50_link.port)->default_value(19139))
        ("link-from_takerbasic50.host", po::value<std::string>(&c.from_takerbasic50_link.host)->default_value("gateway50"))
        ("link-from_takerbasic50.port", po::value<unsigned short>(&c.from_takerbasic50_link.port)->default_value(19140))
        ("link-to_makerbasic82.host", po::value<std::string>(&c.to_makerbasic82_link.host)->default_value("makerbasic82"))
        ("link-to_makerbasic82.port", po::value<unsigned short>(&c.to_makerbasic82_link.port)->default_value(19141))
        ("link-from_makerbasic82.host", po::value<std::string>(&c.from_makerbasic82_link.host)->default_value("gateway82"))
        ("link-from_makerbasic82.port", po::value<unsigned short>(&c.from_makerbasic82_link.port)->default_value(19142))
        ("link-to_takerbasic82.host", po::value<std::string>(&c.to_takerbasic82_link.host)->default_value("takerbasic82"))
        ("link-to_takerbasic82.port", po::value<unsigned short>(&c.to_takerbasic82_link.port)->default_value(19143))
        ("link-from_takerbasic82.host", po::value<std::string>(&c.from_takerbasic82_link.host)->default_value("gateway82"))
        ("link-from_takerbasic82.port", po::value<unsigned short>(&c.from_takerbasic82_link.port)->default_value(19144))
        ("link-to_makerbasic52.host", po::value<std::string>(&c.to_makerbasic52_link.host)->default_value("makerbasic52"))
        ("link-to_makerbasic52.port", po::value<unsigned short>(&c.to_makerbasic52_link.port)->default_value(19145))
        ("link-from_makerbasic52.host", po::value<std::string>(&c.from_makerbasic52_link.host)->default_value("gateway52"))
        ("link-from_makerbasic52.port", po::value<unsigned short>(&c.from_makerbasic52_link.port)->default_value(19146))
        ("link-to_takerbasic52.host", po::value<std::string>(&c.to_takerbasic52_link.host)->default_value("takerbasic52"))
        ("link-to_takerbasic52.port", po::value<unsigned short>(&c.to_takerbasic52_link.port)->default_value(19147))
        ("link-from_takerbasic52.host", po::value<std::string>(&c.from_takerbasic52_link.host)->default_value("gateway52"))
        ("link-from_takerbasic52.port", po::value<unsigned short>(&c.from_takerbasic52_link.port)->default_value(19148))
        ("link-to_makerbasic56.host", po::value<std::string>(&c.to_makerbasic56_link.host)->default_value("makerbasic56"))
        ("link-to_makerbasic56.port", po::value<unsigned short>(&c.to_makerbasic56_link.port)->default_value(19149))
        ("link-from_makerbasic56.host", po::value<std::string>(&c.from_makerbasic56_link.host)->default_value("gateway56"))
        ("link-from_makerbasic56.port", po::value<unsigned short>(&c.from_makerbasic56_link.port)->default_value(19150))
        ("link-to_takerbasic56.host", po::value<std::string>(&c.to_takerbasic56_link.host)->default_value("takerbasic56"))
        ("link-to_takerbasic56.port", po::value<unsigned short>(&c.to_takerbasic56_link.port)->default_value(19151))
        ("link-from_takerbasic56.host", po::value<std::string>(&c.from_takerbasic56_link.host)->default_value("gateway56"))
        ("link-from_takerbasic56.port", po::value<unsigned short>(&c.from_takerbasic56_link.port)->default_value(19152))
        ("link-to_makerbasic58.host", po::value<std::string>(&c.to_makerbasic58_link.host)->default_value("makerbasic58"))
        ("link-to_makerbasic58.port", po::value<unsigned short>(&c.to_makerbasic58_link.port)->default_value(19153))
        ("link-from_makerbasic58.host", po::value<std::string>(&c.from_makerbasic58_link.host)->default_value("gateway58"))
        ("link-from_makerbasic58.port", po::value<unsigned short>(&c.from_makerbasic58_link.port)->default_value(19154))
        ("link-to_takerbasic58.host", po::value<std::string>(&c.to_takerbasic58_link.host)->default_value("takerbasic58"))
        ("link-to_takerbasic58.port", po::value<unsigned short>(&c.to_takerbasic58_link.port)->default_value(19155))
        ("link-from_takerbasic58.host", po::value<std::string>(&c.from_takerbasic58_link.host)->default_value("gateway58"))
        ("link-from_takerbasic58.port", po::value<unsigned short>(&c.from_takerbasic58_link.port)->default_value(19156))
        ("link-to_makerbasic60.host", po::value<std::string>(&c.to_makerbasic60_link.host)->default_value("makerbasic60"))
        ("link-to_makerbasic60.port", po::value<unsigned short>(&c.to_makerbasic60_link.port)->default_value(19157))
        ("link-from_makerbasic60.host", po::value<std::string>(&c.from_makerbasic60_link.host)->default_value("gateway60"))
        ("link-from_makerbasic60.port", po::value<unsigned short>(&c.from_makerbasic60_link.port)->default_value(19158))
        ("link-to_takerbasic60.host", po::value<std::string>(&c.to_takerbasic60_link.host)->default_value("takerbasic60"))
        ("link-to_takerbasic60.port", po::value<unsigned short>(&c.to_takerbasic60_link.port)->default_value(19159))
        ("link-from_takerbasic60.host", po::value<std::string>(&c.from_takerbasic60_link.host)->default_value("gateway60"))
        ("link-from_takerbasic60.port", po::value<unsigned short>(&c.from_takerbasic60_link.port)->default_value(19160))
        ("link-to_makerbasic61.host", po::value<std::string>(&c.to_makerbasic61_link.host)->default_value("makerbasic61"))
        ("link-to_makerbasic61.port", po::value<unsigned short>(&c.to_makerbasic61_link.port)->default_value(19161))
        ("link-from_makerbasic61.host", po::value<std::string>(&c.from_makerbasic61_link.host)->default_value("gateway61"))
        ("link-from_makerbasic61.port", po::value<unsigned short>(&c.from_makerbasic61_link.port)->default_value(19162))
        ("link-to_takerbasic61.host", po::value<std::string>(&c.to_takerbasic61_link.host)->default_value("takerbasic61"))
        ("link-to_takerbasic61.port", po::value<unsigned short>(&c.to_takerbasic61_link.port)->default_value(19163))
        ("link-from_takerbasic61.host", po::value<std::string>(&c.from_takerbasic61_link.host)->default_value("gateway61"))
        ("link-from_takerbasic61.port", po::value<unsigned short>(&c.from_takerbasic61_link.port)->default_value(19164))
        ("link-to_makerbasic62.host", po::value<std::string>(&c.to_makerbasic62_link.host)->default_value("makerbasic62"))
        ("link-to_makerbasic62.port", po::value<unsigned short>(&c.to_makerbasic62_link.port)->default_value(19165))
        ("link-from_makerbasic62.host", po::value<std::string>(&c.from_makerbasic62_link.host)->default_value("gateway62"))
        ("link-from_makerbasic62.port", po::value<unsigned short>(&c.from_makerbasic62_link.port)->default_value(19166))
        ("link-to_takerbasic62.host", po::value<std::string>(&c.to_takerbasic62_link.host)->default_value("takerbasic62"))
        ("link-to_takerbasic62.port", po::value<unsigned short>(&c.to_takerbasic62_link.port)->default_value(19167))
        ("link-from_takerbasic62.host", po::value<std::string>(&c.from_takerbasic62_link.host)->default_value("gateway62"))
        ("link-from_takerbasic62.port", po::value<unsigned short>(&c.from_takerbasic62_link.port)->default_value(19168))
        ("link-to_makerbasic68.host", po::value<std::string>(&c.to_makerbasic68_link.host)->default_value("makerbasic68"))
        ("link-to_makerbasic68.port", po::value<unsigned short>(&c.to_makerbasic68_link.port)->default_value(19169))
        ("link-from_makerbasic68.host", po::value<std::string>(&c.from_makerbasic68_link.host)->default_value("gateway68"))
        ("link-from_makerbasic68.port", po::value<unsigned short>(&c.from_makerbasic68_link.port)->default_value(19170))
        ("link-to_takerbasic68.host", po::value<std::string>(&c.to_takerbasic68_link.host)->default_value("takerbasic68"))
        ("link-to_takerbasic68.port", po::value<unsigned short>(&c.to_takerbasic68_link.port)->default_value(19171))
        ("link-from_takerbasic68.host", po::value<std::string>(&c.from_takerbasic68_link.host)->default_value("gateway68"))
        ("link-from_takerbasic68.port", po::value<unsigned short>(&c.from_takerbasic68_link.port)->default_value(19172))
        ("link-to_makerbasic70.host", po::value<std::string>(&c.to_makerbasic70_link.host)->default_value("makerbasic70"))
        ("link-to_makerbasic70.port", po::value<unsigned short>(&c.to_makerbasic70_link.port)->default_value(19173))
        ("link-from_makerbasic70.host", po::value<std::string>(&c.from_makerbasic70_link.host)->default_value("gateway70"))
        ("link-from_makerbasic70.port", po::value<unsigned short>(&c.from_makerbasic70_link.port)->default_value(19174))
        ("link-to_takerbasic70.host", po::value<std::string>(&c.to_takerbasic70_link.host)->default_value("takerbasic70"))
        ("link-to_takerbasic70.port", po::value<unsigned short>(&c.to_takerbasic70_link.port)->default_value(19175))
        ("link-from_takerbasic70.host", po::value<std::string>(&c.from_takerbasic70_link.host)->default_value("gateway70"))
        ("link-from_takerbasic70.port", po::value<unsigned short>(&c.from_takerbasic70_link.port)->default_value(19176))
        ("link-to_makerbasic71.host", po::value<std::string>(&c.to_makerbasic71_link.host)->default_value("makerbasic71"))
        ("link-to_makerbasic71.port", po::value<unsigned short>(&c.to_makerbasic71_link.port)->default_value(19177))
        ("link-from_makerbasic71.host", po::value<std::string>(&c.from_makerbasic71_link.host)->default_value("gateway71"))
        ("link-from_makerbasic71.port", po::value<unsigned short>(&c.from_makerbasic71_link.port)->default_value(19178))
        ("link-to_takerbasic71.host", po::value<std::string>(&c.to_takerbasic71_link.host)->default_value("takerbasic71"))
        ("link-to_takerbasic71.port", po::value<unsigned short>(&c.to_takerbasic71_link.port)->default_value(19179))
        ("link-from_takerbasic71.host", po::value<std::string>(&c.from_takerbasic71_link.host)->default_value("gateway71"))
        ("link-from_takerbasic71.port", po::value<unsigned short>(&c.from_takerbasic71_link.port)->default_value(19180))
        ("link-to_makerbasic72.host", po::value<std::string>(&c.to_makerbasic72_link.host)->default_value("makerbasic72"))
        ("link-to_makerbasic72.port", po::value<unsigned short>(&c.to_makerbasic72_link.port)->default_value(19181))
        ("link-from_makerbasic72.host", po::value<std::string>(&c.from_makerbasic72_link.host)->default_value("gateway72"))
        ("link-from_makerbasic72.port", po::value<unsigned short>(&c.from_makerbasic72_link.port)->default_value(19182))
        ("link-to_takerbasic72.host", po::value<std::string>(&c.to_takerbasic72_link.host)->default_value("takerbasic72"))
        ("link-to_takerbasic72.port", po::value<unsigned short>(&c.to_takerbasic72_link.port)->default_value(19183))
        ("link-from_takerbasic72.host", po::value<std::string>(&c.from_takerbasic72_link.host)->default_value("gateway72"))
        ("link-from_takerbasic72.port", po::value<unsigned short>(&c.from_takerbasic72_link.port)->default_value(19184))
        ("link-to_makerbasic74.host", po::value<std::string>(&c.to_makerbasic74_link.host)->default_value("makerbasic74"))
        ("link-to_makerbasic74.port", po::value<unsigned short>(&c.to_makerbasic74_link.port)->default_value(19185))
        ("link-from_makerbasic74.host", po::value<std::string>(&c.from_makerbasic74_link.host)->default_value("gateway74"))
        ("link-from_makerbasic74.port", po::value<unsigned short>(&c.from_makerbasic74_link.port)->default_value(19186))
        ("link-to_takerbasic74.host", po::value<std::string>(&c.to_takerbasic74_link.host)->default_value("takerbasic74"))
        ("link-to_takerbasic74.port", po::value<unsigned short>(&c.to_takerbasic74_link.port)->default_value(19187))
        ("link-from_takerbasic74.host", po::value<std::string>(&c.from_takerbasic74_link.host)->default_value("gateway74"))
        ("link-from_takerbasic74.port", po::value<unsigned short>(&c.from_takerbasic74_link.port)->default_value(19188))
        ("link-to_makerbasic76.host", po::value<std::string>(&c.to_makerbasic76_link.host)->default_value("makerbasic76"))
        ("link-to_makerbasic76.port", po::value<unsigned short>(&c.to_makerbasic76_link.port)->default_value(19189))
        ("link-from_makerbasic76.host", po::value<std::string>(&c.from_makerbasic76_link.host)->default_value("gateway76"))
        ("link-from_makerbasic76.port", po::value<unsigned short>(&c.from_makerbasic76_link.port)->default_value(19190))
        ("link-to_takerbasic76.host", po::value<std::string>(&c.to_takerbasic76_link.host)->default_value("takerbasic76"))
        ("link-to_takerbasic76.port", po::value<unsigned short>(&c.to_takerbasic76_link.port)->default_value(19191))
        ("link-from_takerbasic76.host", po::value<std::string>(&c.from_takerbasic76_link.host)->default_value("gateway76"))
        ("link-from_takerbasic76.port", po::value<unsigned short>(&c.from_takerbasic76_link.port)->default_value(19192))
        ("link-to_makerbasic78.host", po::value<std::string>(&c.to_makerbasic78_link.host)->default_value("makerbasic78"))
        ("link-to_makerbasic78.port", po::value<unsigned short>(&c.to_makerbasic78_link.port)->default_value(19193))
        ("link-from_makerbasic78.host", po::value<std::string>(&c.from_makerbasic78_link.host)->default_value("gateway78"))
        ("link-from_makerbasic78.port", po::value<unsigned short>(&c.from_makerbasic78_link.port)->default_value(19194))
        ("link-to_takerbasic78.host", po::value<std::string>(&c.to_takerbasic78_link.host)->default_value("takerbasic78"))
        ("link-to_takerbasic78.port", po::value<unsigned short>(&c.to_takerbasic78_link.port)->default_value(19195))
        ("link-from_takerbasic78.host", po::value<std::string>(&c.from_takerbasic78_link.host)->default_value("gateway78"))
        ("link-from_takerbasic78.port", po::value<unsigned short>(&c.from_takerbasic78_link.port)->default_value(19196))
        ("link-to_makerbasic80.host", po::value<std::string>(&c.to_makerbasic80_link.host)->default_value("makerbasic80"))
        ("link-to_makerbasic80.port", po::value<unsigned short>(&c.to_makerbasic80_link.port)->default_value(19197))
        ("link-from_makerbasic80.host", po::value<std::string>(&c.from_makerbasic80_link.host)->default_value("gateway80"))
        ("link-from_makerbasic80.port", po::value<unsigned short>(&c.from_makerbasic80_link.port)->default_value(19198))
        ("link-to_takerbasic80.host", po::value<std::string>(&c.to_takerbasic80_link.host)->default_value("takerbasic80"))
        ("link-to_takerbasic80.port", po::value<unsigned short>(&c.to_takerbasic80_link.port)->default_value(19199))
        ("link-from_takerbasic80.host", po::value<std::string>(&c.from_takerbasic80_link.host)->default_value("gateway80"))
        ("link-from_takerbasic80.port", po::value<unsigned short>(&c.from_takerbasic80_link.port)->default_value(19200))
        ("link-to_makerbasic84.host", po::value<std::string>(&c.to_makerbasic84_link.host)->default_value("makerbasic84"))
        ("link-to_makerbasic84.port", po::value<unsigned short>(&c.to_makerbasic84_link.port)->default_value(19201))
        ("link-from_makerbasic84.host", po::value<std::string>(&c.from_makerbasic84_link.host)->default_value("gateway84"))
        ("link-from_makerbasic84.port", po::value<unsigned short>(&c.from_makerbasic84_link.port)->default_value(19202))
        ("link-to_takerbasic84.host", po::value<std::string>(&c.to_takerbasic84_link.host)->default_value("takerbasic84"))
        ("link-to_takerbasic84.port", po::value<unsigned short>(&c.to_takerbasic84_link.port)->default_value(19203))
        ("link-from_takerbasic84.host", po::value<std::string>(&c.from_takerbasic84_link.host)->default_value("gateway84"))
        ("link-from_takerbasic84.port", po::value<unsigned short>(&c.from_takerbasic84_link.port)->default_value(19204))
        ("link-to_makerbasic88.host", po::value<std::string>(&c.to_makerbasic88_link.host)->default_value("makerbasic88"))
        ("link-to_makerbasic88.port", po::value<unsigned short>(&c.to_makerbasic88_link.port)->default_value(19205))
        ("link-from_makerbasic88.host", po::value<std::string>(&c.from_makerbasic88_link.host)->default_value("gateway88"))
        ("link-from_makerbasic88.port", po::value<unsigned short>(&c.from_makerbasic88_link.port)->default_value(19206))
        ("link-to_takerbasic88.host", po::value<std::string>(&c.to_takerbasic88_link.host)->default_value("takerbasic88"))
        ("link-to_takerbasic88.port", po::value<unsigned short>(&c.to_takerbasic88_link.port)->default_value(19207))
        ("link-from_takerbasic88.host", po::value<std::string>(&c.from_takerbasic88_link.host)->default_value("gateway88"))
        ("link-from_takerbasic88.port", po::value<unsigned short>(&c.from_takerbasic88_link.port)->default_value(19208))
        ("link-to_makerbasic90.host", po::value<std::string>(&c.to_makerbasic90_link.host)->default_value("makerbasic90"))
        ("link-to_makerbasic90.port", po::value<unsigned short>(&c.to_makerbasic90_link.port)->default_value(19209))
        ("link-from_makerbasic90.host", po::value<std::string>(&c.from_makerbasic90_link.host)->default_value("gateway90"))
        ("link-from_makerbasic90.port", po::value<unsigned short>(&c.from_makerbasic90_link.port)->default_value(19210))
        ("link-to_takerbasic90.host", po::value<std::string>(&c.to_takerbasic90_link.host)->default_value("takerbasic90"))
        ("link-to_takerbasic90.port", po::value<unsigned short>(&c.to_takerbasic90_link.port)->default_value(19211))
        ("link-from_takerbasic90.host", po::value<std::string>(&c.from_takerbasic90_link.host)->default_value("gateway90"))
        ("link-from_takerbasic90.port", po::value<unsigned short>(&c.from_takerbasic90_link.port)->default_value(19212))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("clock.mode", po::value<std::string>(&c.clock_mode)->default_value("Elapsed"))
        ("clock.start", po::value<std::string>(&c.clock_start)->default_value("17:00"))
        ("clock.speed", po::value<int>(&c.clock_speed)->default_value(1))
        ("clock.zone", po::value<std::string>(&c.clock_zone)->default_value("America/Chicago"));

    std::string path = "simulator.ini";
    for (int i = 1; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--config") path = argv[i + 1];

    po::variables_map vm;
    std::ifstream file(path);

    // A key the file leaves out takes the default declared above, and so does every key when
    // there is no file at all: store is what writes those defaults in, so it is always called.
    std::istringstream nothing;
    po::store(file ? po::parse_config_file(file, options, /*allow_unregistered*/true)
                  : po::parse_config_file(nothing, options, /*allow_unregistered*/true), vm);
    po::notify(vm);
    // The venue's clock, as the settings say, set before anything is stamped.
    try {
        sim::clock::check_speed(path, c.clock_mode, c.clock_speed);   // refused by name: a whole number, 1 or more
        sim::clock::use(c.clock_mode, c.clock_start, c.clock_zone, c.clock_speed);
    }
    catch (const std::runtime_error& refused) {
        std::fprintf(stderr, "%s: %s\n", argc > 0 ? argv[0] : "simulator", refused.what());
        std::exit(1);
    }
    return c;
}

}
