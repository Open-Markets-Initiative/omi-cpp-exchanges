#pragma once

// Generated Nse Futures and Options Production timing: what the way from a sequencer to its engine costs.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

#include <cstdio>
#include <cstdlib>

namespace program {

inline Options args(int argc, char** argv) {
    if (argc < 6) {
        std::fprintf(stderr, "usage: %s <journal> <directory> <gap nanoseconds> <sequencer core> <engine core> [--config simulator.ini]\n", argv[0]);
        std::exit(2);
    }
    return Options{ argv[1], argv[2], std::atoll(argv[3]), std::atoi(argv[4]), std::atoi(argv[5]), sim::load_config(argc - 5, argv + 5) };
}

}  // namespace program
