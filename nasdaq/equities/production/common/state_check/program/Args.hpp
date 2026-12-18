#pragma once

// Generated Nasdaq Stock Market Production priority check: captures of the venue's TotalView feed, held to the engine's priority.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>

namespace program {

inline const char* const usage =
    "usage: %s [--port <udp port>] <capture.pcap | -> ...\n"
    "       a pcap of the feed as it was sent, Ethernet frames (a VLAN tag allowed) of IPv4 Udp; '-' reads\n"
    "       standard input, where several captures may follow one another (zstd -dc day/*.pcap.zst | ...)\n";

inline Options args(int argc, char** argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string_view given = argv[i];
        if (given == "--port" && i + 1 < argc) { options.port = std::stoi(argv[++i]); continue; }
        options.captures.emplace_back(given);
    }
    if (options.captures.empty()) {
        std::fprintf(stderr, usage, argv[0]);
        std::exit(2);
    }
    return options;
}

}  // namespace program
