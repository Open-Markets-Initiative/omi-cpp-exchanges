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

// The tests of Cme Globex Complete's links inside a cycle, as its single process declares them (process/program/Runner.hpp):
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

const std::array<Joined, 228> links{
    Joined{ "gateway64 -> sequencer64", "gateway64", "sequencer64" },
    Joined{ "gateway54 -> sequencer54", "gateway54", "sequencer54" },
    Joined{ "gateway50 -> sequencer50", "gateway50", "sequencer50" },
    Joined{ "gateway82 -> sequencer82", "gateway82", "sequencer82" },
    Joined{ "gateway52 -> sequencer52", "gateway52", "sequencer52" },
    Joined{ "gateway56 -> sequencer56", "gateway56", "sequencer56" },
    Joined{ "gateway58 -> sequencer58", "gateway58", "sequencer58" },
    Joined{ "gateway60 -> sequencer60", "gateway60", "sequencer60" },
    Joined{ "gateway61 -> sequencer61", "gateway61", "sequencer61" },
    Joined{ "gateway62 -> sequencer62", "gateway62", "sequencer62" },
    Joined{ "gateway68 -> sequencer68", "gateway68", "sequencer68" },
    Joined{ "gateway70 -> sequencer70", "gateway70", "sequencer70" },
    Joined{ "gateway71 -> sequencer71", "gateway71", "sequencer71" },
    Joined{ "gateway72 -> sequencer72", "gateway72", "sequencer72" },
    Joined{ "gateway74 -> sequencer74", "gateway74", "sequencer74" },
    Joined{ "gateway76 -> sequencer76", "gateway76", "sequencer76" },
    Joined{ "gateway78 -> sequencer78", "gateway78", "sequencer78" },
    Joined{ "gateway80 -> sequencer80", "gateway80", "sequencer80" },
    Joined{ "gateway84 -> sequencer84", "gateway84", "sequencer84" },
    Joined{ "gateway88 -> sequencer88", "gateway88", "sequencer88" },
    Joined{ "gateway90 -> sequencer90", "gateway90", "sequencer90" },
    Joined{ "gatewayconvenience -> sequencer64", "gatewayconvenience", "sequencer64" },
    Joined{ "gatewayconvenience -> sequencer54", "gatewayconvenience", "sequencer54" },
    Joined{ "gatewayconvenience -> sequencer50", "gatewayconvenience", "sequencer50" },
    Joined{ "gatewayconvenience -> sequencer82", "gatewayconvenience", "sequencer82" },
    Joined{ "gatewayconvenience -> sequencer52", "gatewayconvenience", "sequencer52" },
    Joined{ "gatewayconvenience -> sequencer56", "gatewayconvenience", "sequencer56" },
    Joined{ "gatewayconvenience -> sequencer58", "gatewayconvenience", "sequencer58" },
    Joined{ "gatewayconvenience -> sequencer60", "gatewayconvenience", "sequencer60" },
    Joined{ "gatewayconvenience -> sequencer61", "gatewayconvenience", "sequencer61" },
    Joined{ "gatewayconvenience -> sequencer62", "gatewayconvenience", "sequencer62" },
    Joined{ "gatewayconvenience -> sequencer68", "gatewayconvenience", "sequencer68" },
    Joined{ "gatewayconvenience -> sequencer70", "gatewayconvenience", "sequencer70" },
    Joined{ "gatewayconvenience -> sequencer71", "gatewayconvenience", "sequencer71" },
    Joined{ "gatewayconvenience -> sequencer72", "gatewayconvenience", "sequencer72" },
    Joined{ "gatewayconvenience -> sequencer74", "gatewayconvenience", "sequencer74" },
    Joined{ "gatewayconvenience -> sequencer76", "gatewayconvenience", "sequencer76" },
    Joined{ "gatewayconvenience -> sequencer78", "gatewayconvenience", "sequencer78" },
    Joined{ "gatewayconvenience -> sequencer80", "gatewayconvenience", "sequencer80" },
    Joined{ "gatewayconvenience -> sequencer84", "gatewayconvenience", "sequencer84" },
    Joined{ "gatewayconvenience -> sequencer88", "gatewayconvenience", "sequencer88" },
    Joined{ "gatewayconvenience -> sequencer90", "gatewayconvenience", "sequencer90" },
    Joined{ "scheduler -> sequencer64", "scheduler", "sequencer64" },
    Joined{ "scheduler -> sequencer54", "scheduler", "sequencer54" },
    Joined{ "scheduler -> sequencer50", "scheduler", "sequencer50" },
    Joined{ "scheduler -> sequencer82", "scheduler", "sequencer82" },
    Joined{ "scheduler -> sequencer52", "scheduler", "sequencer52" },
    Joined{ "scheduler -> sequencer56", "scheduler", "sequencer56" },
    Joined{ "scheduler -> sequencer58", "scheduler", "sequencer58" },
    Joined{ "scheduler -> sequencer60", "scheduler", "sequencer60" },
    Joined{ "scheduler -> sequencer61", "scheduler", "sequencer61" },
    Joined{ "scheduler -> sequencer62", "scheduler", "sequencer62" },
    Joined{ "scheduler -> sequencer68", "scheduler", "sequencer68" },
    Joined{ "scheduler -> sequencer70", "scheduler", "sequencer70" },
    Joined{ "scheduler -> sequencer71", "scheduler", "sequencer71" },
    Joined{ "scheduler -> sequencer72", "scheduler", "sequencer72" },
    Joined{ "scheduler -> sequencer74", "scheduler", "sequencer74" },
    Joined{ "scheduler -> sequencer76", "scheduler", "sequencer76" },
    Joined{ "scheduler -> sequencer78", "scheduler", "sequencer78" },
    Joined{ "scheduler -> sequencer80", "scheduler", "sequencer80" },
    Joined{ "scheduler -> sequencer84", "scheduler", "sequencer84" },
    Joined{ "scheduler -> sequencer88", "scheduler", "sequencer88" },
    Joined{ "scheduler -> sequencer90", "scheduler", "sequencer90" },
    Joined{ "sequencer64 -> board64", "sequencer64", "board64" },
    Joined{ "sequencer54 -> board54", "sequencer54", "board54" },
    Joined{ "sequencer50 -> board50", "sequencer50", "board50" },
    Joined{ "sequencer82 -> board82", "sequencer82", "board82" },
    Joined{ "sequencer52 -> board52", "sequencer52", "board52" },
    Joined{ "sequencer56 -> board56", "sequencer56", "board56" },
    Joined{ "sequencer58 -> board58", "sequencer58", "board58" },
    Joined{ "sequencer60 -> board60", "sequencer60", "board60" },
    Joined{ "sequencer61 -> board61", "sequencer61", "board61" },
    Joined{ "sequencer62 -> board62", "sequencer62", "board62" },
    Joined{ "sequencer68 -> board68", "sequencer68", "board68" },
    Joined{ "sequencer70 -> board70", "sequencer70", "board70" },
    Joined{ "sequencer71 -> board71", "sequencer71", "board71" },
    Joined{ "sequencer72 -> board72", "sequencer72", "board72" },
    Joined{ "sequencer74 -> board74", "sequencer74", "board74" },
    Joined{ "sequencer76 -> board76", "sequencer76", "board76" },
    Joined{ "sequencer78 -> board78", "sequencer78", "board78" },
    Joined{ "sequencer80 -> board80", "sequencer80", "board80" },
    Joined{ "sequencer84 -> board84", "sequencer84", "board84" },
    Joined{ "sequencer88 -> board88", "sequencer88", "board88" },
    Joined{ "sequencer90 -> board90", "sequencer90", "board90" },
    Joined{ "board64 -> gateway64", "board64", "gateway64" },
    Joined{ "board64 -> gatewayconvenience", "board64", "gatewayconvenience" },
    Joined{ "board54 -> gateway54", "board54", "gateway54" },
    Joined{ "board54 -> gatewayconvenience", "board54", "gatewayconvenience" },
    Joined{ "board50 -> gateway50", "board50", "gateway50" },
    Joined{ "board50 -> gatewayconvenience", "board50", "gatewayconvenience" },
    Joined{ "board82 -> gateway82", "board82", "gateway82" },
    Joined{ "board82 -> gatewayconvenience", "board82", "gatewayconvenience" },
    Joined{ "board52 -> gateway52", "board52", "gateway52" },
    Joined{ "board52 -> gatewayconvenience", "board52", "gatewayconvenience" },
    Joined{ "board56 -> gateway56", "board56", "gateway56" },
    Joined{ "board56 -> gatewayconvenience", "board56", "gatewayconvenience" },
    Joined{ "board58 -> gateway58", "board58", "gateway58" },
    Joined{ "board58 -> gatewayconvenience", "board58", "gatewayconvenience" },
    Joined{ "board60 -> gateway60", "board60", "gateway60" },
    Joined{ "board60 -> gatewayconvenience", "board60", "gatewayconvenience" },
    Joined{ "board61 -> gateway61", "board61", "gateway61" },
    Joined{ "board61 -> gatewayconvenience", "board61", "gatewayconvenience" },
    Joined{ "board62 -> gateway62", "board62", "gateway62" },
    Joined{ "board62 -> gatewayconvenience", "board62", "gatewayconvenience" },
    Joined{ "board68 -> gateway68", "board68", "gateway68" },
    Joined{ "board68 -> gatewayconvenience", "board68", "gatewayconvenience" },
    Joined{ "board70 -> gateway70", "board70", "gateway70" },
    Joined{ "board70 -> gatewayconvenience", "board70", "gatewayconvenience" },
    Joined{ "board71 -> gateway71", "board71", "gateway71" },
    Joined{ "board71 -> gatewayconvenience", "board71", "gatewayconvenience" },
    Joined{ "board72 -> gateway72", "board72", "gateway72" },
    Joined{ "board72 -> gatewayconvenience", "board72", "gatewayconvenience" },
    Joined{ "board74 -> gateway74", "board74", "gateway74" },
    Joined{ "board74 -> gatewayconvenience", "board74", "gatewayconvenience" },
    Joined{ "board76 -> gateway76", "board76", "gateway76" },
    Joined{ "board76 -> gatewayconvenience", "board76", "gatewayconvenience" },
    Joined{ "board78 -> gateway78", "board78", "gateway78" },
    Joined{ "board78 -> gatewayconvenience", "board78", "gatewayconvenience" },
    Joined{ "board80 -> gateway80", "board80", "gateway80" },
    Joined{ "board80 -> gatewayconvenience", "board80", "gatewayconvenience" },
    Joined{ "board84 -> gateway84", "board84", "gateway84" },
    Joined{ "board84 -> gatewayconvenience", "board84", "gatewayconvenience" },
    Joined{ "board88 -> gateway88", "board88", "gateway88" },
    Joined{ "board88 -> gatewayconvenience", "board88", "gatewayconvenience" },
    Joined{ "board90 -> gateway90", "board90", "gateway90" },
    Joined{ "board90 -> gatewayconvenience", "board90", "gatewayconvenience" },
    Joined{ "board64 -> equity", "board64", "equity" },
    Joined{ "board54 -> equityoptions", "board54", "equityoptions" },
    Joined{ "board82 -> rates", "board82", "rates" },
    Joined{ "board50 -> rateoptions", "board50", "rateoptions" },
    Joined{ "board88 -> fxfutures", "board88", "fxfutures" },
    Joined{ "board70 -> commodityfutures", "board70", "commodityfutures" },
    Joined{ "board68 -> equityfutures318", "board68", "equityfutures318" },
    Joined{ "board72 -> equityoptions319", "board72", "equityoptions319" },
    Joined{ "board52 -> fxoptions", "board52", "fxoptions" },
    Joined{ "board62 -> channel324", "board62", "channel324" },
    Joined{ "board74 -> eventbasedcontracts", "board74", "eventbasedcontracts" },
    Joined{ "board90 -> eventcontractsii", "board90", "eventcontractsii" },
    Joined{ "board70 -> cbotcommodityfutures", "board70", "cbotcommodityfutures" },
    Joined{ "board60 -> cbotcommodityoptions", "board60", "cbotcommodityoptions" },
    Joined{ "board84 -> cbotinterestratefutures", "board84", "cbotinterestratefutures" },
    Joined{ "board58 -> cbotinterestrateoptions", "board58", "cbotinterestrateoptions" },
    Joined{ "board82 -> cbotinterestratefuturesii", "board82", "cbotinterestratefuturesii" },
    Joined{ "board71 -> channel352", "board71", "channel352" },
    Joined{ "board61 -> channel353", "board61", "channel353" },
    Joined{ "board76 -> comexoptions", "board76", "comexoptions" },
    Joined{ "board80 -> nymexcrudeandcruderefinedfutures", "board80", "nymexcrudeandcruderefinedfutures" },
    Joined{ "board56 -> nymexcrudeandcruderefinedoptions", "board56", "nymexcrudeandcruderefinedoptions" },
    Joined{ "board78 -> nymexnatgasandothernoncrudeenergyfutures", "board78", "nymexnatgasandothernoncrudeenergyfutures" },
    Joined{ "board60 -> bmdfutures", "board60", "bmdfutures" },
    Joined{ "board54 -> equityoptions323", "board54", "equityoptions323" },
    Joined{ "board68 -> cbotequityindexfutures", "board68", "cbotequityindexfutures" },
    Joined{ "gateway64 -> makerbasic64", "gateway64", "makerbasic64" },
    Joined{ "makerbasic64 -> gateway64", "makerbasic64", "gateway64" },
    Joined{ "gateway64 -> takerbasic64", "gateway64", "takerbasic64" },
    Joined{ "takerbasic64 -> gateway64", "takerbasic64", "gateway64" },
    Joined{ "gateway54 -> makerbasic54", "gateway54", "makerbasic54" },
    Joined{ "makerbasic54 -> gateway54", "makerbasic54", "gateway54" },
    Joined{ "gateway54 -> takerbasic54", "gateway54", "takerbasic54" },
    Joined{ "takerbasic54 -> gateway54", "takerbasic54", "gateway54" },
    Joined{ "gateway50 -> makerbasic50", "gateway50", "makerbasic50" },
    Joined{ "makerbasic50 -> gateway50", "makerbasic50", "gateway50" },
    Joined{ "gateway50 -> takerbasic50", "gateway50", "takerbasic50" },
    Joined{ "takerbasic50 -> gateway50", "takerbasic50", "gateway50" },
    Joined{ "gateway82 -> makerbasic82", "gateway82", "makerbasic82" },
    Joined{ "makerbasic82 -> gateway82", "makerbasic82", "gateway82" },
    Joined{ "gateway82 -> takerbasic82", "gateway82", "takerbasic82" },
    Joined{ "takerbasic82 -> gateway82", "takerbasic82", "gateway82" },
    Joined{ "gateway52 -> makerbasic52", "gateway52", "makerbasic52" },
    Joined{ "makerbasic52 -> gateway52", "makerbasic52", "gateway52" },
    Joined{ "gateway52 -> takerbasic52", "gateway52", "takerbasic52" },
    Joined{ "takerbasic52 -> gateway52", "takerbasic52", "gateway52" },
    Joined{ "gateway56 -> makerbasic56", "gateway56", "makerbasic56" },
    Joined{ "makerbasic56 -> gateway56", "makerbasic56", "gateway56" },
    Joined{ "gateway56 -> takerbasic56", "gateway56", "takerbasic56" },
    Joined{ "takerbasic56 -> gateway56", "takerbasic56", "gateway56" },
    Joined{ "gateway58 -> makerbasic58", "gateway58", "makerbasic58" },
    Joined{ "makerbasic58 -> gateway58", "makerbasic58", "gateway58" },
    Joined{ "gateway58 -> takerbasic58", "gateway58", "takerbasic58" },
    Joined{ "takerbasic58 -> gateway58", "takerbasic58", "gateway58" },
    Joined{ "gateway60 -> makerbasic60", "gateway60", "makerbasic60" },
    Joined{ "makerbasic60 -> gateway60", "makerbasic60", "gateway60" },
    Joined{ "gateway60 -> takerbasic60", "gateway60", "takerbasic60" },
    Joined{ "takerbasic60 -> gateway60", "takerbasic60", "gateway60" },
    Joined{ "gateway62 -> makerbasic62", "gateway62", "makerbasic62" },
    Joined{ "makerbasic62 -> gateway62", "makerbasic62", "gateway62" },
    Joined{ "gateway62 -> takerbasic62", "gateway62", "takerbasic62" },
    Joined{ "takerbasic62 -> gateway62", "takerbasic62", "gateway62" },
    Joined{ "gateway68 -> makerbasic68", "gateway68", "makerbasic68" },
    Joined{ "makerbasic68 -> gateway68", "makerbasic68", "gateway68" },
    Joined{ "gateway68 -> takerbasic68", "gateway68", "takerbasic68" },
    Joined{ "takerbasic68 -> gateway68", "takerbasic68", "gateway68" },
    Joined{ "gateway70 -> makerbasic70", "gateway70", "makerbasic70" },
    Joined{ "makerbasic70 -> gateway70", "makerbasic70", "gateway70" },
    Joined{ "gateway70 -> takerbasic70", "gateway70", "takerbasic70" },
    Joined{ "takerbasic70 -> gateway70", "takerbasic70", "gateway70" },
    Joined{ "gateway72 -> makerbasic72", "gateway72", "makerbasic72" },
    Joined{ "makerbasic72 -> gateway72", "makerbasic72", "gateway72" },
    Joined{ "gateway72 -> takerbasic72", "gateway72", "takerbasic72" },
    Joined{ "takerbasic72 -> gateway72", "takerbasic72", "gateway72" },
    Joined{ "gateway74 -> makerbasic74", "gateway74", "makerbasic74" },
    Joined{ "makerbasic74 -> gateway74", "makerbasic74", "gateway74" },
    Joined{ "gateway74 -> takerbasic74", "gateway74", "takerbasic74" },
    Joined{ "takerbasic74 -> gateway74", "takerbasic74", "gateway74" },
    Joined{ "gateway76 -> makerbasic76", "gateway76", "makerbasic76" },
    Joined{ "makerbasic76 -> gateway76", "makerbasic76", "gateway76" },
    Joined{ "gateway76 -> takerbasic76", "gateway76", "takerbasic76" },
    Joined{ "takerbasic76 -> gateway76", "takerbasic76", "gateway76" },
    Joined{ "gateway78 -> makerbasic78", "gateway78", "makerbasic78" },
    Joined{ "makerbasic78 -> gateway78", "makerbasic78", "gateway78" },
    Joined{ "gateway78 -> takerbasic78", "gateway78", "takerbasic78" },
    Joined{ "takerbasic78 -> gateway78", "takerbasic78", "gateway78" },
    Joined{ "gateway80 -> makerbasic80", "gateway80", "makerbasic80" },
    Joined{ "makerbasic80 -> gateway80", "makerbasic80", "gateway80" },
    Joined{ "gateway80 -> takerbasic80", "gateway80", "takerbasic80" },
    Joined{ "takerbasic80 -> gateway80", "takerbasic80", "gateway80" },
    Joined{ "gateway84 -> makerbasic84", "gateway84", "makerbasic84" },
    Joined{ "makerbasic84 -> gateway84", "makerbasic84", "gateway84" },
    Joined{ "gateway84 -> takerbasic84", "gateway84", "takerbasic84" },
    Joined{ "takerbasic84 -> gateway84", "takerbasic84", "gateway84" },
    Joined{ "gateway88 -> makerbasic88", "gateway88", "makerbasic88" },
    Joined{ "makerbasic88 -> gateway88", "makerbasic88", "gateway88" },
    Joined{ "gateway88 -> takerbasic88", "gateway88", "takerbasic88" },
    Joined{ "takerbasic88 -> gateway88", "takerbasic88", "gateway88" },
    Joined{ "gateway90 -> makerbasic90", "gateway90", "makerbasic90" },
    Joined{ "makerbasic90 -> gateway90", "makerbasic90", "gateway90" },
    Joined{ "gateway90 -> takerbasic90", "gateway90", "takerbasic90" },
    Joined{ "takerbasic90 -> gateway90", "takerbasic90", "gateway90" }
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