// Generated Nasdaq Stock Market Session links — created before the components start, removed after they stop.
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
        std::fputs("usage: nasdaq_rings create | discard\n", stderr);
        return 2;
    }

    try {
        if (create) sim::IpcRing::create("gatewaymakerbasic -> sequencera");
        else        sim::IpcRing::discard("gatewaymakerbasic -> sequencera");
        if (create) sim::IpcRing::create("gatewaymakerbasic -> sequencerb");
        else        sim::IpcRing::discard("gatewaymakerbasic -> sequencerb");
        if (create) sim::IpcRing::create("gatewaytakerbasic -> sequencera");
        else        sim::IpcRing::discard("gatewaytakerbasic -> sequencera");
        if (create) sim::IpcRing::create("gatewaytakerbasic -> sequencerb");
        else        sim::IpcRing::discard("gatewaytakerbasic -> sequencerb");
        if (create) sim::IpcRing::create("gatewayreplay -> sequencera");
        else        sim::IpcRing::discard("gatewayreplay -> sequencera");
        if (create) sim::IpcRing::create("gatewayreplay -> sequencerb");
        else        sim::IpcRing::discard("gatewayreplay -> sequencerb");
        if (create) sim::IpcRing::create("gatewayrequests -> sequencera");
        else        sim::IpcRing::discard("gatewayrequests -> sequencera");
        if (create) sim::IpcRing::create("gatewayrequests -> sequencerb");
        else        sim::IpcRing::discard("gatewayrequests -> sequencerb");
        if (create) sim::IpcRing::create("gatewaymakersecond -> sequencera");
        else        sim::IpcRing::discard("gatewaymakersecond -> sequencera");
        if (create) sim::IpcRing::create("gatewaymakersecond -> sequencerb");
        else        sim::IpcRing::discard("gatewaymakersecond -> sequencerb");
        if (create) sim::IpcRing::create("gatewaytakersecond -> sequencera");
        else        sim::IpcRing::discard("gatewaytakersecond -> sequencera");
        if (create) sim::IpcRing::create("gatewaytakersecond -> sequencerb");
        else        sim::IpcRing::discard("gatewaytakersecond -> sequencerb");
        if (create) sim::IpcRing::create("gatewayfixmaker -> sequencera");
        else        sim::IpcRing::discard("gatewayfixmaker -> sequencera");
        if (create) sim::IpcRing::create("gatewayfixmaker -> sequencerb");
        else        sim::IpcRing::discard("gatewayfixmaker -> sequencerb");
        if (create) sim::IpcRing::create("gatewayfixtaker -> sequencera");
        else        sim::IpcRing::discard("gatewayfixtaker -> sequencera");
        if (create) sim::IpcRing::create("gatewayfixtaker -> sequencerb");
        else        sim::IpcRing::discard("gatewayfixtaker -> sequencerb");
        if (create) sim::IpcRing::create("day -> sequencera");
        else        sim::IpcRing::discard("day -> sequencera");
        if (create) sim::IpcRing::create("day -> sequencerb");
        else        sim::IpcRing::discard("day -> sequencerb");
        if (create) sim::IpcRing::create("day -> outbound");
        else        sim::IpcRing::discard("day -> outbound");
        if (create) sim::IpcRing::create("store -> sequencera");
        else        sim::IpcRing::discard("store -> sequencera");
        if (create) sim::IpcRing::create("store -> sequencerb");
        else        sim::IpcRing::discard("store -> sequencerb");
        if (create) sim::IpcRing::create("sequencera -> enginea");
        else        sim::IpcRing::discard("sequencera -> enginea");
        if (create) sim::IpcRing::create("sequencerb -> engineb");
        else        sim::IpcRing::discard("sequencerb -> engineb");
        if (create) sim::IpcRing::create("enginea -> outbound");
        else        sim::IpcRing::discard("enginea -> outbound");
        if (create) sim::IpcRing::create("engineb -> outbound");
        else        sim::IpcRing::discard("engineb -> outbound");
        if (create) sim::IpcRing::create("outbound -> sequencera");
        else        sim::IpcRing::discard("outbound -> sequencera");
        if (create) sim::IpcRing::create("outbound -> sequencerb");
        else        sim::IpcRing::discard("outbound -> sequencerb");
        if (create) sim::IpcRing::create("outbound -> gatewaymakerbasic");
        else        sim::IpcRing::discard("outbound -> gatewaymakerbasic");
        if (create) sim::IpcRing::create("outbound -> gatewaytakerbasic");
        else        sim::IpcRing::discard("outbound -> gatewaytakerbasic");
        if (create) sim::IpcRing::create("outbound -> gatewayreplay");
        else        sim::IpcRing::discard("outbound -> gatewayreplay");
        if (create) sim::IpcRing::create("outbound -> gatewayrequests");
        else        sim::IpcRing::discard("outbound -> gatewayrequests");
        if (create) sim::IpcRing::create("outbound -> gatewaymakersecond");
        else        sim::IpcRing::discard("outbound -> gatewaymakersecond");
        if (create) sim::IpcRing::create("outbound -> gatewaytakersecond");
        else        sim::IpcRing::discard("outbound -> gatewaytakersecond");
        if (create) sim::IpcRing::create("outbound -> gatewayfixmaker");
        else        sim::IpcRing::discard("outbound -> gatewayfixmaker");
        if (create) sim::IpcRing::create("outbound -> gatewayfixtaker");
        else        sim::IpcRing::discard("outbound -> gatewayfixtaker");
        if (create) sim::IpcRing::create("outbound -> totalview");
        else        sim::IpcRing::discard("outbound -> totalview");
        if (create) sim::MessageRing::create("totalview -> glimpse");
        else        sim::MessageRing::discard("totalview -> glimpse");
        if (create) sim::MessageRing::create("totalview -> totalviewtcp");
        else        sim::MessageRing::discard("totalview -> totalviewtcp");
        if (create) sim::MessageRing::create("gatewaymakerbasic -> makerbasic");
        else        sim::MessageRing::discard("gatewaymakerbasic -> makerbasic");
        if (create) sim::MessageRing::create("makerbasic -> gatewaymakerbasic");
        else        sim::MessageRing::discard("makerbasic -> gatewaymakerbasic");
        if (create) sim::MessageRing::create("gatewaytakerbasic -> takerbasic");
        else        sim::MessageRing::discard("gatewaytakerbasic -> takerbasic");
        if (create) sim::MessageRing::create("takerbasic -> gatewaytakerbasic");
        else        sim::MessageRing::discard("takerbasic -> gatewaytakerbasic");
        if (create) sim::MessageRing::create("gatewayreplay -> replay");
        else        sim::MessageRing::discard("gatewayreplay -> replay");
        if (create) sim::MessageRing::create("replay -> gatewayreplay");
        else        sim::MessageRing::discard("replay -> gatewayreplay");
        if (create) sim::MessageRing::create("gatewayrequests -> requests");
        else        sim::MessageRing::discard("gatewayrequests -> requests");
        if (create) sim::MessageRing::create("requests -> gatewayrequests");
        else        sim::MessageRing::discard("requests -> gatewayrequests");
        if (create) sim::MessageRing::create("gatewaymakersecond -> makersecond");
        else        sim::MessageRing::discard("gatewaymakersecond -> makersecond");
        if (create) sim::MessageRing::create("makersecond -> gatewaymakersecond");
        else        sim::MessageRing::discard("makersecond -> gatewaymakersecond");
        if (create) sim::MessageRing::create("gatewaytakersecond -> takersecond");
        else        sim::MessageRing::discard("gatewaytakersecond -> takersecond");
        if (create) sim::MessageRing::create("takersecond -> gatewaytakersecond");
        else        sim::MessageRing::discard("takersecond -> gatewaytakersecond");
        if (create) sim::MessageRing::create("gatewayfixmaker -> fixmaker");
        else        sim::MessageRing::discard("gatewayfixmaker -> fixmaker");
        if (create) sim::MessageRing::create("fixmaker -> gatewayfixmaker");
        else        sim::MessageRing::discard("fixmaker -> gatewayfixmaker");
        if (create) sim::MessageRing::create("gatewayfixtaker -> fixtaker");
        else        sim::MessageRing::discard("gatewayfixtaker -> fixtaker");
        if (create) sim::MessageRing::create("fixtaker -> gatewayfixtaker");
        else        sim::MessageRing::discard("fixtaker -> gatewayfixtaker");
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-rings: %s\n", problem.what());
        return 1;
    }

    std::printf("nasdaq-rings: %s 54 links\n", create ? "created" : "discarded");
    return 0;
}
