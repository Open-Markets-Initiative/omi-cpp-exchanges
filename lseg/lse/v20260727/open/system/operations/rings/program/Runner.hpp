#pragma once

// Generated London Stock Exchange Open links — created before the components start, removed after they stop.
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

        if (create) sim::MessageRing::create("gateway1 -> ordercache");
        else        sim::MessageRing::discard("gateway1 -> ordercache");
        if (create) sim::MessageRing::create("gateway2 -> ordercache");
        else        sim::MessageRing::discard("gateway2 -> ordercache");
        if (create) sim::IpcRing::create("ordercache -> sequencer");
        else        sim::IpcRing::discard("ordercache -> sequencer");
        if (create) sim::IpcRing::create("scheduler -> sequencer");
        else        sim::IpcRing::discard("scheduler -> sequencer");
        if (create) sim::IpcRing::create("sequencer -> engine");
        else        sim::IpcRing::discard("sequencer -> engine");
        if (create) sim::IpcRing::create("engine -> ordercache");
        else        sim::IpcRing::discard("engine -> ordercache");
        if (create) sim::MessageRing::create("ordercache -> gateway1");
        else        sim::MessageRing::discard("ordercache -> gateway1");
        if (create) sim::MessageRing::create("ordercache -> gateway2");
        else        sim::MessageRing::discard("ordercache -> gateway2");
        if (create) sim::IpcRing::create("engine -> gtp");
        else        sim::IpcRing::discard("engine -> gtp");
        if (create) sim::MessageRing::create("ordercache -> ntgirecovery");
        else        sim::MessageRing::discard("ordercache -> ntgirecovery");
        if (create) sim::MessageRing::create("gateway1 -> makerbasic");
        else        sim::MessageRing::discard("gateway1 -> makerbasic");
        if (create) sim::MessageRing::create("makerbasic -> gateway1");
        else        sim::MessageRing::discard("makerbasic -> gateway1");
        if (create) sim::MessageRing::create("gateway2 -> takerbasic");
        else        sim::MessageRing::discard("gateway2 -> takerbasic");
        if (create) sim::MessageRing::create("takerbasic -> gateway2");
        else        sim::MessageRing::discard("takerbasic -> gateway2");

        std::printf("lseg-rings: %s 14 links\n", create ? "created" : "discarded");
        return 0;
    }
};

}  // namespace program
