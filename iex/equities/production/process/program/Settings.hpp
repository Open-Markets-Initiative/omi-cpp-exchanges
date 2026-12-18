#pragma once

// Generated Investors Exchange Equities Production simulator — entry point.
// 
// Its options: program::Options, each default its initializer, read from its command line by program::args (Args.hpp).

#include "SimulatorConfiguration.hpp"

namespace program {

struct Options {
    sim::RuntimeConfig config;   // runtime endpoints: simulator.ini (or --config <file>) decides IPs/ports at process start
    bool serve = false;   // --serve: the live venue, served until interrupted; without it, the startup run
};

}  // namespace program
