// Generated Nasdaq Stock Market Production reference replay: the day a run's journals hold, made again offline.
// 
// Its options are program::Options (program/Settings.hpp), read from its command line by program::args
// (program/Args.hpp); what it does is program::Runner's run() (program/Runner.hpp).

#include "program/Runner.hpp"
#include "program/Args.hpp"

#include <cstdio>
#include <exception>

int main(int argc, char** argv) {
    try {
        const program::Options options = program::args(argc, argv);
        program::Runner runner{ options };
        return runner.run();
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-reference: %s\n", problem.what());
        return 1;
    }
}
