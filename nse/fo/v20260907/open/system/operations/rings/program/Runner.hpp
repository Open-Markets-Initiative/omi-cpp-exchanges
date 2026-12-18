#pragma once

// Generated Nse Futures and Options links — created before the components start, removed after they stop.
// 
// The names are the ones the single binary calls its queues by, so both versions of the
// venue talk about the same link in the same words.

#include "run/SharedRing.hpp"

#include <cstdio>

#include "Settings.hpp"

namespace program {

// The links made or removed, as the options ask: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const bool create = options.create;

        if (create) sim::IpcRing::create("gateway -> engine");
        else        sim::IpcRing::discard("gateway -> engine");
        if (create) sim::IpcRing::create("engine -> gateway");
        else        sim::IpcRing::discard("engine -> gateway");
        if (create) sim::IpcRing::create("engine -> mtbt");
        else        sim::IpcRing::discard("engine -> mtbt");
        if (create) sim::MessageRing::create("gateway -> makerbasic");
        else        sim::MessageRing::discard("gateway -> makerbasic");
        if (create) sim::MessageRing::create("makerbasic -> gateway");
        else        sim::MessageRing::discard("makerbasic -> gateway");
        if (create) sim::MessageRing::create("gateway -> takerbasic");
        else        sim::MessageRing::discard("gateway -> takerbasic");
        if (create) sim::MessageRing::create("takerbasic -> gateway");
        else        sim::MessageRing::discard("takerbasic -> gateway");

        std::printf("nse-rings: %s 7 links\n", create ? "created" : "discarded");
        return 0;
    }
};

}  // namespace program
