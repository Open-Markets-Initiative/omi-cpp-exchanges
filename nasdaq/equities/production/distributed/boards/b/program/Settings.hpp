#pragma once

// Generated Nasdaq Stock Market Production board B, the exchange's matching engine for its market — one component, one process.
// 
// Its options: program::Options, each default its initializer, read from its command line by program::args (Args.hpp).

#include "SimulatorConfiguration.hpp"

namespace program {

struct Options {
    sim::RuntimeConfig config;   // the venue's settings: the file --config names, or simulator.ini beside the process
};

}  // namespace program
