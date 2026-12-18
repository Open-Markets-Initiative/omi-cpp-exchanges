#pragma once

#include <boost/program_options.hpp>
#include <array>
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
    // Each gateway the venue names listens on a port of its own, on the order entry's host.
    unsigned short gatewaymakerbasic_port;
    unsigned short gatewaytakerbasic_port;
    Endpoint tops_feed;
    Endpoint deep_feed;
    Endpoint deepplus_feed;
    std::string deepsnap_replay_host;   // the interface its clients dial
    unsigned short deepsnap_replay_port;
    std::string topssnap_replay_host;   // the interface its clients dial
    unsigned short topssnap_replay_port;
    std::string deepplussnap_replay_host;   // the interface its clients dial
    unsigned short deepplussnap_replay_port;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_sequencer_gatewaymakerbasic_link;
    Endpoint to_sequencer_gatewaytakerbasic_link;
    Endpoint from_store_link;
    Endpoint sequenced_link;
    Endpoint to_clients_gatewaymakerbasic_link;
    Endpoint to_clients_gatewaytakerbasic_link;
    Endpoint to_deep_link;
    Endpoint to_tops_link;
    Endpoint to_deepplus_link;
    Endpoint to_deepsnap_link;
    Endpoint to_topssnap_link;
    Endpoint to_deepplussnap_link;
    Endpoint to_makerbasic_link;
    Endpoint from_makerbasic_link;
    Endpoint to_takerbasic_link;
    Endpoint from_takerbasic_link;
    // The instruments the venue's store lists: the file it loads, and on each board the symbols it selects, in order.
    std::string instruments_file;
    std::array<std::string, 1> instruments_select;
    std::string recording_directory;
    // The engine's own book: the file it is also written to, none where empty, and when the day asks for it.
    std::string book_dump;
    std::string book_every;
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
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(9001))
        ("gateway-makerbasic.port", po::value<unsigned short>(&c.gatewaymakerbasic_port)->default_value(9011))
        ("gateway-takerbasic.port", po::value<unsigned short>(&c.gatewaytakerbasic_port)->default_value(9012))
        ("feed-tops.group", po::value<std::string>(&c.tops_feed.host)->default_value("233.54.12.1"))
        ("feed-tops.port", po::value<unsigned short>(&c.tops_feed.port)->default_value(10001))
        ("feed-deep.group", po::value<std::string>(&c.deep_feed.host)->default_value("233.54.12.2"))
        ("feed-deep.port", po::value<unsigned short>(&c.deep_feed.port)->default_value(10002))
        ("feed-deepplus.group", po::value<std::string>(&c.deepplus_feed.host)->default_value("233.54.12.3"))
        ("feed-deepplus.port", po::value<unsigned short>(&c.deepplus_feed.port)->default_value(10003))
        ("replay-deepsnap.host", po::value<std::string>(&c.deepsnap_replay_host)->default_value("127.0.0.1"))
        ("replay-deepsnap.port", po::value<unsigned short>(&c.deepsnap_replay_port)->default_value(11379))
        ("replay-topssnap.host", po::value<std::string>(&c.topssnap_replay_host)->default_value("127.0.0.1"))
        ("replay-topssnap.port", po::value<unsigned short>(&c.topssnap_replay_port)->default_value(11380))
        ("replay-deepplussnap.host", po::value<std::string>(&c.deepplussnap_replay_host)->default_value("127.0.0.1"))
        ("replay-deepplussnap.port", po::value<unsigned short>(&c.deepplussnap_replay_port)->default_value(11381))
        ("link-to_sequencer_gatewaymakerbasic.host", po::value<std::string>(&c.to_sequencer_gatewaymakerbasic_link.host)->default_value("sequencer"))
        ("link-to_sequencer_gatewaymakerbasic.port", po::value<unsigned short>(&c.to_sequencer_gatewaymakerbasic_link.port)->default_value(19000))
        ("link-to_sequencer_gatewaytakerbasic.host", po::value<std::string>(&c.to_sequencer_gatewaytakerbasic_link.host)->default_value("sequencer"))
        ("link-to_sequencer_gatewaytakerbasic.port", po::value<unsigned short>(&c.to_sequencer_gatewaytakerbasic_link.port)->default_value(19001))
        ("link-from_store.host", po::value<std::string>(&c.from_store_link.host)->default_value("sequencer"))
        ("link-from_store.port", po::value<unsigned short>(&c.from_store_link.port)->default_value(19002))
        ("link-sequenced.host", po::value<std::string>(&c.sequenced_link.host)->default_value("engine"))
        ("link-sequenced.port", po::value<unsigned short>(&c.sequenced_link.port)->default_value(19003))
        ("link-to_clients_gatewaymakerbasic.host", po::value<std::string>(&c.to_clients_gatewaymakerbasic_link.host)->default_value("gatewaymakerbasic"))
        ("link-to_clients_gatewaymakerbasic.port", po::value<unsigned short>(&c.to_clients_gatewaymakerbasic_link.port)->default_value(19004))
        ("link-to_clients_gatewaytakerbasic.host", po::value<std::string>(&c.to_clients_gatewaytakerbasic_link.host)->default_value("gatewaytakerbasic"))
        ("link-to_clients_gatewaytakerbasic.port", po::value<unsigned short>(&c.to_clients_gatewaytakerbasic_link.port)->default_value(19005))
        ("link-to_deep.host", po::value<std::string>(&c.to_deep_link.host)->default_value("deep"))
        ("link-to_deep.port", po::value<unsigned short>(&c.to_deep_link.port)->default_value(19006))
        ("link-to_tops.host", po::value<std::string>(&c.to_tops_link.host)->default_value("tops"))
        ("link-to_tops.port", po::value<unsigned short>(&c.to_tops_link.port)->default_value(19007))
        ("link-to_deepplus.host", po::value<std::string>(&c.to_deepplus_link.host)->default_value("deepplus"))
        ("link-to_deepplus.port", po::value<unsigned short>(&c.to_deepplus_link.port)->default_value(19008))
        ("link-to_deepsnap.host", po::value<std::string>(&c.to_deepsnap_link.host)->default_value("deepsnap"))
        ("link-to_deepsnap.port", po::value<unsigned short>(&c.to_deepsnap_link.port)->default_value(19009))
        ("link-to_topssnap.host", po::value<std::string>(&c.to_topssnap_link.host)->default_value("topssnap"))
        ("link-to_topssnap.port", po::value<unsigned short>(&c.to_topssnap_link.port)->default_value(19010))
        ("link-to_deepplussnap.host", po::value<std::string>(&c.to_deepplussnap_link.host)->default_value("deepplussnap"))
        ("link-to_deepplussnap.port", po::value<unsigned short>(&c.to_deepplussnap_link.port)->default_value(19011))
        ("link-to_makerbasic.host", po::value<std::string>(&c.to_makerbasic_link.host)->default_value("makerbasic"))
        ("link-to_makerbasic.port", po::value<unsigned short>(&c.to_makerbasic_link.port)->default_value(19012))
        ("link-from_makerbasic.host", po::value<std::string>(&c.from_makerbasic_link.host)->default_value("gatewaymakerbasic"))
        ("link-from_makerbasic.port", po::value<unsigned short>(&c.from_makerbasic_link.port)->default_value(19013))
        ("link-to_takerbasic.host", po::value<std::string>(&c.to_takerbasic_link.host)->default_value("takerbasic"))
        ("link-to_takerbasic.port", po::value<unsigned short>(&c.to_takerbasic_link.port)->default_value(19014))
        ("link-from_takerbasic.host", po::value<std::string>(&c.from_takerbasic_link.host)->default_value("gatewaytakerbasic"))
        ("link-from_takerbasic.port", po::value<unsigned short>(&c.from_takerbasic_link.port)->default_value(19015))
        ("instruments.file", po::value<std::string>(&c.instruments_file)->default_value("../../instruments/Iex.IexEquities.ini"))
        ("instruments.symbols", po::value<std::string>(&c.instruments_select[0])->default_value("ZIEXT"))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("book.dump", po::value<std::string>(&c.book_dump)->default_value(""))
        ("book.every", po::value<std::string>(&c.book_every)->default_value("none"))
        ("clock.mode", po::value<std::string>(&c.clock_mode)->default_value("Elapsed"))
        ("clock.start", po::value<std::string>(&c.clock_start)->default_value("00:00:00"))
        ("clock.speed", po::value<int>(&c.clock_speed)->default_value(1))
        ("clock.zone", po::value<std::string>(&c.clock_zone)->default_value("America/New_York"));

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
