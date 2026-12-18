#pragma once

// Generated Nasdaq Stock Market Production reference replay: the day a run's journals hold, made again offline.
// 
// Its options: program::Options, each default its initializer, read from its command line by program::args (Args.hpp).

#include "SimulatorConfiguration.hpp"
#include <string>

namespace program {

struct Options {
    std::string run;   // the run directory: what the run's components kept
    sim::RuntimeConfig config;   // the venue's settings: the file --config names, after the run directory
};

}  // namespace program
