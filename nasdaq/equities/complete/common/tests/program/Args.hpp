#pragma once

// Generated Nasdaq Stock Market Complete flow client: each path of Nasdaq.NsmEquities.Equities.Complete.Exchange's published flows, taken against the running venue.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

namespace program {

inline Options args(int argc, char** argv) {
    return Options{ sim::load_config(argc, argv) };
}

}  // namespace program
