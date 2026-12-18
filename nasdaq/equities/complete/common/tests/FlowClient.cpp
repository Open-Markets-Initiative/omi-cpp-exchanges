// Generated Nasdaq Stock Market Complete flow client: each path of Nasdaq.NsmEquities.Equities.Complete.Exchange's published flows, taken against the running venue.
// 
// Its options are program::Options (program/Settings.hpp), read from its command line by program::args
// (program/Args.hpp); what it does is program::Runner's run() (program/Runner.hpp).

#include "program/Runner.hpp"
#include "program/Args.hpp"

int main(int argc, char** argv) {
    const program::Options options = program::args(argc, argv);
    program::Runner runner{ options };
    return runner.run();
}
