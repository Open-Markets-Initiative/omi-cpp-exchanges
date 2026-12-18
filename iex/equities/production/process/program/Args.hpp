#pragma once

// Generated Investors Exchange Equities Production simulator — entry point.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

#include <string_view>

namespace program {

inline Options args(int argc, char** argv) {
    Options options{ sim::load_config(argc, argv) };
    for (int i = 1; i < argc; ++i) if (std::string_view(argv[i]) == "--serve") options.serve = true;
    return options;
}

}  // namespace program
