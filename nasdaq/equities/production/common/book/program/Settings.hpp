#pragma once

// Generated Nasdaq Stock Market Production book check: the book Nasdaq.NsmEquities.Equities states, built from a recording of the venue's TotalView feed, held against the engine's own book.
// 
// Its options: program::Options, each default its initializer, read from its command line by program::args (Args.hpp).

#include <string>
#include <vector>

namespace program {

struct Options {
    std::string recorded;   // the TotalView recording
    std::vector<std::string> books;   // each engine's book, as its [book] dump wrote it, the first declared engine's first
};

}  // namespace program
