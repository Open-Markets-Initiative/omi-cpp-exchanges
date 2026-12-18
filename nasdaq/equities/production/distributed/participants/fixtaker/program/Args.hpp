#pragma once

// Generated Nasdaq Stock Market Production trader FixTaker — one component, one process.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

namespace program {

inline Options args(int argc, char** argv) {
    return Options{ sim::load_config(argc, argv) };
}

}  // namespace program
