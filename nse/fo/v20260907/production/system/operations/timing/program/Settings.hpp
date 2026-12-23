#pragma once

// Generated Nse Futures and Options Production timing: what the way from a sequencer to its engine costs.
// 
// Its options: program::Options, each default its initializer, read from its command line by program::args (Args.hpp).

#include "SimulatorConfiguration.hpp"
#include <string>

namespace program {

struct Options {
    std::string journal;   // the journal of the sequencer timed, as a run kept it: read, never written
    std::string directory;   // where it keeps its own journal, and writes the engine's events
    long long gap = 0;   // nanoseconds from one message to the next; 0: each is due at once
    int sequencer = 0;   // the core the sequencer runs on
    int engine = 0;   // the core the engine runs on
    sim::RuntimeConfig config;   // the venue's settings: the file --config names, after the cores
};

}  // namespace program
