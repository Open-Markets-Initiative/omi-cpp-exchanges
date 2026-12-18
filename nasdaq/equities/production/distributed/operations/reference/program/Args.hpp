#pragma once

// Generated Nasdaq Stock Market Production reference replay: the day a run's journals hold, made again offline.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

#include <cstdio>
#include <cstdlib>

namespace program {

inline Options args(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s <run directory> [--config simulator.ini]\n", argv[0]);
        std::exit(2);
    }
    return Options{ argv[1], sim::load_config(argc - 1, argv + 1) };
}

}  // namespace program
