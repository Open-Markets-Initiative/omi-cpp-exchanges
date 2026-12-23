#define BOOST_TEST_MODULE cycle_tests
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include "run/Components.hpp"

// The tests of Nasdaq Stock Market Production's links inside a cycle, as its single process declares them (process/program/Runner.hpp):
// bounded links around a cycle can all be full at once, each writer waiting on the next, so a component waiting to write
// goes on taking from each link inside a cycle it reads (sim::Waiting). Which links are inside a cycle is worked out here
// from the links alone, not from run/Components.hpp's cycled_links, which is what is tested.
namespace {

// A link of the single process: its name, its writer and its reader.
struct Joined {
    std::string_view name;
    std::string_view from;
    std::string_view to;
};

const std::array<Joined, 42> links{
    Joined{ "gatewaymakerbasic -> sequencer", "gatewaymakerbasic", "sequencer" },
    Joined{ "gatewaytakerbasic -> sequencer", "gatewaytakerbasic", "sequencer" },
    Joined{ "gatewayreplay -> sequencer", "gatewayreplay", "sequencer" },
    Joined{ "gatewayrequests -> sequencer", "gatewayrequests", "sequencer" },
    Joined{ "gatewaymakersecond -> sequencer", "gatewaymakersecond", "sequencer" },
    Joined{ "gatewaytakersecond -> sequencer", "gatewaytakersecond", "sequencer" },
    Joined{ "gatewayfixmakerorders -> sequencer", "gatewayfixmakerorders", "sequencer" },
    Joined{ "gatewayfixtakerorders -> sequencer", "gatewayfixtakerorders", "sequencer" },
    Joined{ "operations -> sequencer", "operations", "sequencer" },
    Joined{ "store -> sequencer", "store", "sequencer" },
    Joined{ "sequencer -> engine", "sequencer", "engine" },
    Joined{ "engine -> gatewaymakerbasic", "engine", "gatewaymakerbasic" },
    Joined{ "engine -> gatewaytakerbasic", "engine", "gatewaytakerbasic" },
    Joined{ "engine -> gatewayreplay", "engine", "gatewayreplay" },
    Joined{ "engine -> gatewayrequests", "engine", "gatewayrequests" },
    Joined{ "engine -> gatewaymakersecond", "engine", "gatewaymakersecond" },
    Joined{ "engine -> gatewaytakersecond", "engine", "gatewaytakersecond" },
    Joined{ "engine -> gatewayfixmakerorders", "engine", "gatewayfixmakerorders" },
    Joined{ "engine -> gatewayfixtakerorders", "engine", "gatewayfixtakerorders" },
    Joined{ "engine -> totalview", "engine", "totalview" },
    Joined{ "totalview -> glimpse", "totalview", "glimpse" },
    Joined{ "totalview -> totalviewtcp", "totalview", "totalviewtcp" },
    Joined{ "totalview -> totalviewrerequest", "totalview", "totalviewrerequest" },
    Joined{ "sequencer -> exchangestate", "sequencer", "exchangestate" },
    Joined{ "engine -> exchangestate", "engine", "exchangestate" },
    Joined{ "exchangestate -> sequencer", "exchangestate", "sequencer" },
    Joined{ "gatewaymakerbasic -> makerbasic", "gatewaymakerbasic", "makerbasic" },
    Joined{ "makerbasic -> gatewaymakerbasic", "makerbasic", "gatewaymakerbasic" },
    Joined{ "gatewaytakerbasic -> takerbasic", "gatewaytakerbasic", "takerbasic" },
    Joined{ "takerbasic -> gatewaytakerbasic", "takerbasic", "gatewaytakerbasic" },
    Joined{ "gatewayreplay -> replay", "gatewayreplay", "replay" },
    Joined{ "replay -> gatewayreplay", "replay", "gatewayreplay" },
    Joined{ "gatewayrequests -> requests", "gatewayrequests", "requests" },
    Joined{ "requests -> gatewayrequests", "requests", "gatewayrequests" },
    Joined{ "gatewaymakersecond -> makersecond", "gatewaymakersecond", "makersecond" },
    Joined{ "makersecond -> gatewaymakersecond", "makersecond", "gatewaymakersecond" },
    Joined{ "gatewaytakersecond -> takersecond", "gatewaytakersecond", "takersecond" },
    Joined{ "takersecond -> gatewaytakersecond", "takersecond", "gatewaytakersecond" },
    Joined{ "gatewayfixmaker -> fixmaker", "gatewayfixmaker", "fixmaker" },
    Joined{ "fixmaker -> gatewayfixmaker", "fixmaker", "gatewayfixmaker" },
    Joined{ "gatewayfixtaker -> fixtaker", "gatewayfixtaker", "fixtaker" },
    Joined{ "fixtaker -> gatewayfixtaker", "fixtaker", "gatewayfixtaker" }
};

// Does a chain of links lead from one component to another?
bool reaches(const std::string_view from, const std::string_view to) {
    std::vector<std::string_view> seen{from};
    std::vector<std::string_view> next{from};
    while (!next.empty()) {
        const auto at = next.back();
        next.pop_back();
        for (const auto& link : links) {
            if (link.from != at) {
                continue;
            }
            if (link.to == to) {
                return true;
            }
            if (std::find(seen.begin(), seen.end(), link.to) == seen.end()) {
                seen.push_back(link.to);
                next.push_back(link.to);
            }
        }
    }
    return false;
}

// A link inside a cycle: its reader leads back to its writer.
bool cycled(const Joined& link) { return reaches(link.to, link.from); }

// What the reader of a link takes off it while waiting to write to a full link: four messages wait on the one it reads,
// it reads one, then waits to write. A link's reader inside a cycle takes all four.
std::size_t taken_while_waiting(const Joined& read, const Joined& written) {
    sim::Queue<16, 4> into(std::string(read.name));
    sim::Queue<16, 4> out(std::string(written.name));
    const char message[8] = {};
    while (out.write(message, sizeof message)) {}
    for (int i = 0; i < 4; ++i) {
        into.write(message, sizeof message);
    }
    std::thread reader([&] {
        into.read([](std::string_view) {});
        sim::write_blocking(out, message, sizeof message);
    });
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (into.read() < 4 && std::chrono::steady_clock::now() < until) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    const auto taken = static_cast<std::size_t>(into.read());
    out.read([](std::string_view) {});
    reader.join();
    return taken;
}

}  // namespace

BOOST_AUTO_TEST_CASE(VerifyCycledLinksAreTheLinksInsideACycle) {
    for (const auto& link : links) {
        BOOST_CHECK_MESSAGE(sim::in_cycle(link.name) == cycled(link), std::string(link.name) + (cycled(link) ? " is inside a cycle, and not listed" : " is listed, and inside no cycle"));
    }
}

BOOST_AUTO_TEST_CASE(VerifyReaderWaitingToWriteTakesEveryLinkInsideACycle) {
    for (const auto& link : links) {
        if (!cycled(link)) {
            continue;
        }
        const auto written = std::find_if(links.begin(), links.end(), [&](const Joined& next) { return next.from == link.to && cycled(next); });
        BOOST_REQUIRE(written != links.end());
        BOOST_CHECK_MESSAGE(taken_while_waiting(link, *written) == 4, std::string(link.to) + ", waiting to write to " + std::string(written->name) + ", took less than everything off " + std::string(link.name));
    }
}