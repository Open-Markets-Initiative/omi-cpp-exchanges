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
    // The pool's 2 gateways each listen on a port of its own, on the order entry's host.
    unsigned short gateway1_port;
    unsigned short gateway2_port;
    Endpoint gtp_feed;
    std::string ntgirecovery_recovery_host;   // the interface its clients dial
    unsigned short ntgirecovery_recovery_port;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_ordercache_gateway1_link;
    Endpoint to_ordercache_gateway2_link;
    Endpoint to_sequencer_ordercache_link;
    Endpoint sequenced_link;
    Endpoint to_clients_ordercache_link;
    Endpoint from_ordercache_gateway1_link;
    Endpoint from_ordercache_gateway2_link;
    Endpoint to_gtp_link;
    Endpoint to_ntgirecovery_link;
    Endpoint to_makerbasic_link;
    Endpoint from_makerbasic_link;
    Endpoint to_takerbasic_link;
    Endpoint from_takerbasic_link;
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
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(16001))
        ("gateway-1.port", po::value<unsigned short>(&c.gateway1_port)->default_value(16011))
        ("gateway-2.port", po::value<unsigned short>(&c.gateway2_port)->default_value(16012))
        ("feed-gtp.group", po::value<std::string>(&c.gtp_feed.host)->default_value("239.70.71.11"))
        ("feed-gtp.port", po::value<unsigned short>(&c.gtp_feed.port)->default_value(26011))
        ("recovery-ntgirecovery.host", po::value<std::string>(&c.ntgirecovery_recovery_host)->default_value("127.0.0.1"))
        ("recovery-ntgirecovery.port", po::value<unsigned short>(&c.ntgirecovery_recovery_port)->default_value(16031))
        ("link-to_ordercache_gateway1.host", po::value<std::string>(&c.to_ordercache_gateway1_link.host)->default_value("ordercache"))
        ("link-to_ordercache_gateway1.port", po::value<unsigned short>(&c.to_ordercache_gateway1_link.port)->default_value(19000))
        ("link-to_ordercache_gateway2.host", po::value<std::string>(&c.to_ordercache_gateway2_link.host)->default_value("ordercache"))
        ("link-to_ordercache_gateway2.port", po::value<unsigned short>(&c.to_ordercache_gateway2_link.port)->default_value(19001))
        ("link-to_sequencer_ordercache.host", po::value<std::string>(&c.to_sequencer_ordercache_link.host)->default_value("sequencer"))
        ("link-to_sequencer_ordercache.port", po::value<unsigned short>(&c.to_sequencer_ordercache_link.port)->default_value(19002))
        ("link-sequenced.host", po::value<std::string>(&c.sequenced_link.host)->default_value("engine"))
        ("link-sequenced.port", po::value<unsigned short>(&c.sequenced_link.port)->default_value(19003))
        ("link-to_clients_ordercache.host", po::value<std::string>(&c.to_clients_ordercache_link.host)->default_value("ordercache"))
        ("link-to_clients_ordercache.port", po::value<unsigned short>(&c.to_clients_ordercache_link.port)->default_value(19004))
        ("link-from_ordercache_gateway1.host", po::value<std::string>(&c.from_ordercache_gateway1_link.host)->default_value("gateway1"))
        ("link-from_ordercache_gateway1.port", po::value<unsigned short>(&c.from_ordercache_gateway1_link.port)->default_value(19005))
        ("link-from_ordercache_gateway2.host", po::value<std::string>(&c.from_ordercache_gateway2_link.host)->default_value("gateway2"))
        ("link-from_ordercache_gateway2.port", po::value<unsigned short>(&c.from_ordercache_gateway2_link.port)->default_value(19006))
        ("link-to_gtp.host", po::value<std::string>(&c.to_gtp_link.host)->default_value("gtp"))
        ("link-to_gtp.port", po::value<unsigned short>(&c.to_gtp_link.port)->default_value(19007))
        ("link-to_ntgirecovery.host", po::value<std::string>(&c.to_ntgirecovery_link.host)->default_value("ntgirecovery"))
        ("link-to_ntgirecovery.port", po::value<unsigned short>(&c.to_ntgirecovery_link.port)->default_value(19008))
        ("link-to_makerbasic.host", po::value<std::string>(&c.to_makerbasic_link.host)->default_value("makerbasic"))
        ("link-to_makerbasic.port", po::value<unsigned short>(&c.to_makerbasic_link.port)->default_value(19009))
        ("link-from_makerbasic.host", po::value<std::string>(&c.from_makerbasic_link.host)->default_value("gateway1"))
        ("link-from_makerbasic.port", po::value<unsigned short>(&c.from_makerbasic_link.port)->default_value(19010))
        ("link-to_takerbasic.host", po::value<std::string>(&c.to_takerbasic_link.host)->default_value("takerbasic"))
        ("link-to_takerbasic.port", po::value<unsigned short>(&c.to_takerbasic_link.port)->default_value(19011))
        ("link-from_takerbasic.host", po::value<std::string>(&c.from_takerbasic_link.host)->default_value("gateway2"))
        ("link-from_takerbasic.port", po::value<unsigned short>(&c.from_takerbasic_link.port)->default_value(19012))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("clock.mode", po::value<std::string>(&c.clock_mode)->default_value("Elapsed"))
        ("clock.start", po::value<std::string>(&c.clock_start)->default_value("08:00"))
        ("clock.speed", po::value<int>(&c.clock_speed)->default_value(1))
        ("clock.zone", po::value<std::string>(&c.clock_zone)->default_value("Europe/London"));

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
