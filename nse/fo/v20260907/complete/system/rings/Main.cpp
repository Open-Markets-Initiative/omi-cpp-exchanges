// Generated Nse Futures and Options Complete links — created before the components start, removed after they stop.
// 
// The names are the ones the single binary calls its queues by, so both versions of the
// venue talk about the same link in the same words.

#include "run/SharedRing.hpp"

#include <cstdio>
#include <cstring>
#include <exception>

int main(int argc, char** argv) {
    const char* asked = argc > 1 ? argv[1] : "";
    const bool create  = std::strcmp(asked, "create")  == 0;
    const bool discard = std::strcmp(asked, "discard") == 0;

    if (!create && !discard) {
        std::fputs("usage: nse_rings create | discard\n", stderr);
        return 2;
    }

    try {
        if (create) sim::IpcRing::create("gateway -> sequencer");
        else        sim::IpcRing::discard("gateway -> sequencer");
        if (create) sim::IpcRing::create("gatewaynnfdirect -> sequencer");
        else        sim::IpcRing::discard("gatewaynnfdirect -> sequencer");
        if (create) sim::IpcRing::create("day -> sequencer");
        else        sim::IpcRing::discard("day -> sequencer");
        if (create) sim::IpcRing::create("sequencer -> engine");
        else        sim::IpcRing::discard("sequencer -> engine");
        if (create) sim::IpcRing::create("engine -> gateway");
        else        sim::IpcRing::discard("engine -> gateway");
        if (create) sim::IpcRing::create("engine -> gatewaynnfdirect");
        else        sim::IpcRing::discard("engine -> gatewaynnfdirect");
        if (create) sim::IpcRing::create("engine -> mtbt");
        else        sim::IpcRing::discard("engine -> mtbt");
        if (create) sim::MessageRing::create("mtbt -> recovery");
        else        sim::MessageRing::discard("mtbt -> recovery");
        if (create) sim::MessageRing::create("mtbt -> snapshot");
        else        sim::MessageRing::discard("mtbt -> snapshot");
        if (create) sim::MessageRing::create("gateway -> makerbasic");
        else        sim::MessageRing::discard("gateway -> makerbasic");
        if (create) sim::MessageRing::create("makerbasic -> gateway");
        else        sim::MessageRing::discard("makerbasic -> gateway");
        if (create) sim::MessageRing::create("gateway -> takerbasic");
        else        sim::MessageRing::discard("gateway -> takerbasic");
        if (create) sim::MessageRing::create("takerbasic -> gateway");
        else        sim::MessageRing::discard("takerbasic -> gateway");
        if (create) sim::MessageRing::create("gatewaynnfdirect -> directmaker");
        else        sim::MessageRing::discard("gatewaynnfdirect -> directmaker");
        if (create) sim::MessageRing::create("directmaker -> gatewaynnfdirect");
        else        sim::MessageRing::discard("directmaker -> gatewaynnfdirect");
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nse-rings: %s\n", problem.what());
        return 1;
    }

    std::printf("nse-rings: %s 15 links\n", create ? "created" : "discarded");
    return 0;
}
