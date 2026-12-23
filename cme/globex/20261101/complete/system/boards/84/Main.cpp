// Generated Cme Globex Complete market segment 84, the exchange's matching engine for its market — one component, one process.
// 
// Its options are program::Options (program/Settings.hpp), read from its command line by program::args
// (program/Args.hpp); what it does is program::Runner's run() (program/Runner.hpp).

#include "program/Runner.hpp"
#include "program/Args.hpp"

#include <cstdio>
#include <exception>

int main(int argc, char** argv) {
    program::stop_on_signals();
    try {
        const program::Options options = program::args(argc, argv);
        program::Runner runner{ options };
        return runner.run();
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "cme-board84: %s\n", problem.what());
        return 1;
    }
}
