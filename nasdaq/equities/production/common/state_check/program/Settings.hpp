#pragma once

// Generated Nasdaq Stock Market Production priority check: captures of the venue's TotalView feed, held to the engine's priority.
// 
// Its options: program::Options, each default its initializer, read from its command line by program::args (Args.hpp).

#include <string>
#include <vector>

namespace program {

struct Options {
    int port = 0;   // --port: the Udp port the feed is read from, every port where none is given
    std::vector<std::string> captures;   // each capture, - for standard input
};

}  // namespace program
