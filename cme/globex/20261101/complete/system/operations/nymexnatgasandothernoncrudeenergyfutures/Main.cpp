// Generated Cme Globex Complete NymexNatGasAndOtherNonCrudeEnergyFutures feed — one component, one process.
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
        std::fprintf(stderr, "cme-nymexnatgasandothernoncrudeenergyfutures: %s\n", problem.what());
        return 1;
    }
}
