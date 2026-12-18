#pragma once

// Generated Nasdaq Stock Market Production book check: the book Nasdaq.NsmEquities.Equities states, built from a recording of the venue's TotalView feed, held against the engine's own book.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace program {

inline Options args(int argc, char** argv) {
    if (argc < 4) {
        std::fprintf(stderr, "usage: %s <the TotalView recording> <each engine's book, as its [book] dump wrote it, the first declared engine's first>\n", argv[0]);
        std::exit(2);
    }
    return Options{ argv[1], std::vector<std::string>(argv + 2, argv + argc) };
}

}  // namespace program
