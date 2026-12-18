#pragma once

// Generated Investors Exchange Equities Production links — created before the components start, removed after they stop.
// 
// Its command line, read into program::Options (Settings.hpp).

#include "Settings.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace program {

inline Options args(int argc, char** argv) {
    const char* asked = argc > 1 ? argv[1] : "";
    const bool create  = std::strcmp(asked, "create")  == 0;
    const bool discard = std::strcmp(asked, "discard") == 0;

    if (!create && !discard) {
        std::fputs("usage: iex_rings create | discard\n", stderr);
        std::exit(2);
    }
    return Options{ create };
}

}  // namespace program
