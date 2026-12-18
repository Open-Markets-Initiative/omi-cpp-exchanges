#pragma once

// Generated Nasdaq Stock Market Complete flow client: each path of Nasdaq.NsmEquities.Equities.Complete.Exchange's published flows, taken against the running venue.
// 
// Its options: program::Options, each default its initializer, read from its command line by program::args (Args.hpp).

#include "SimulatorConfiguration.hpp"

namespace program {

struct Options {
    sim::RuntimeConfig config;   // the venue's settings: the file --config names, or simulator.ini beside the process
};

}  // namespace program
