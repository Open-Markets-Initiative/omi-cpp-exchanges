cmake_minimum_required(VERSION 3.28)
project(cme_simulator CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The venue's date and times of day are kept by the C++20 time zone database, looked for by compiling
# what is called of it: GCC 13 has it without saying so in __cpp_lib_chrono.
include(CheckCXXSourceCompiles)
check_cxx_source_compiles("
#include <chrono>
#include <string_view>
int main() { return std::chrono::locate_zone(std::string_view())->name().empty(); }" HAS_TIME_ZONE_DATABASE)
if(NOT HAS_TIME_ZONE_DATABASE)
    message(FATAL_ERROR "${CMAKE_CXX_COMPILER} (${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}) has no C++20 time zone database (std::chrono::locate_zone), which the venue's date and times of day are kept by. GCC 13 or newer has it: name one with -DCMAKE_CXX_COMPILER=<compiler>.")
endif()

# Header-only components live in subdirectories (fix/ matching/ feed/) alongside the
# Advanced write-path headers (structs/ types/ messages/) and the per-feed dirs. Put the
# project root and every subdirectory on the include path so headers resolve however
# they're spelled (bare "FixWire.hpp" or "deep/messages/...").
file(GLOB SIM_ENTRIES LIST_DIRECTORIES true ${CMAKE_CURRENT_SOURCE_DIR}/common/*)
set(SIM_INCLUDE_DIRS "")
foreach(entry ${SIM_ENTRIES})
    if(IS_DIRECTORY ${entry} AND NOT entry MATCHES "/build$")
        list(APPEND SIM_INCLUDE_DIRS ${entry})
    endif()
endforeach()

# The venue's protocols, written once for every simulator of the venue: each protocol version an INTERFACE
# library, included from the protocols root ("external/genium-fix/v1.26/...").
set(CME_PROTOCOLS ${CMAKE_CURRENT_SOURCE_DIR}/../protocols CACHE PATH "The cme protocols")
add_subdirectory(${CME_PROTOCOLS}/external/ilink3-sbe/v8.9 protocols/external/ilink3-sbe/v8.9)
add_subdirectory(${CME_PROTOCOLS}/external/mdp3-sbe/v1.13 protocols/external/mdp3-sbe/v1.13)
add_subdirectory(${CME_PROTOCOLS}/internal/matchingengine-ipc/v1.0 protocols/internal/matchingengine-ipc/v1.0)
link_libraries(cme_globex_20261101_ilink3_sbe_v8_9 cme_globex_20261101_mdp3_sbe_v1_13 cme_globex_20261101_matchingengine_ipc_v1_0)

add_executable(cme_simulator process/main.cpp)
target_include_directories(cme_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})

# Runtime endpoint configuration (config/SimulatorConfiguration.hpp) parses simulator.ini at process start.
find_package(Boost CONFIG REQUIRED COMPONENTS program_options)
target_link_libraries(cme_simulator PRIVATE Boost::program_options)

# One thread per component (run/Components.hpp): the gateway, the engine and each feed.
find_package(Threads REQUIRED)
target_link_libraries(cme_simulator PRIVATE Threads::Threads)

# Boost.Test suite over the generated components (matching / wire / session replay / feeds).
# Header-only variant (boost/test/included/unit_test.hpp provides main + framework), so we
# only need the Boost headers on the include path — no unit_test_framework lib to link.
# Boost is found by its own BoostConfig.cmake: CMake's FindBoost module is deprecated (policy CMP0167).
find_package(Boost CONFIG REQUIRED)
enable_testing()
add_executable(simulator_tests common/tests/SimulatorTests.cpp)
target_include_directories(simulator_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(simulator_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME simulator_tests COMMAND simulator_tests)

# The tests of the links inside a cycle of the single process: listed, and taken off while their reader waits to write.
add_executable(cycle_tests common/tests/CycleTests.cpp)
target_include_directories(cycle_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cycle_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME cycle_tests COMMAND cycle_tests)

# The startup run of the single process, as it is shipped: it has to end within its time with its report, settle, and -
# where the venue's traders pair a maker with a taker - trade. A component left unstarted hangs it, which only this would see.
add_test(NAME startup_run COMMAND cme_simulator --config ${CMAKE_CURRENT_SOURCE_DIR}/simulator.ini)
set_tests_properties(startup_run PROPERTIES TIMEOUT 120
    PASS_REGULAR_EXPRESSION "cme-simulator: [0-9]+ trades matched"
    FAIL_REGULAR_EXPRESSION "did not settle;cme-simulator: 0 trades matched")

# The per-component version (system/): every component is its own process, and the links between
# them are rings in shared memory rather than queues in one process's own. The rings have to exist
# before any component attaches - the links are a cycle, so there is no start order that would let
# each component make its own - which is what this binary is for.
add_executable(cme_rings system/operations/rings/Main.cpp)
target_include_directories(cme_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(cme_system_gateway64 system/gateways/gateway64/Main.cpp)
target_include_directories(cme_system_gateway64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway54 system/gateways/gateway54/Main.cpp)
target_include_directories(cme_system_gateway54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway50 system/gateways/gateway50/Main.cpp)
target_include_directories(cme_system_gateway50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway82 system/gateways/gateway82/Main.cpp)
target_include_directories(cme_system_gateway82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway52 system/gateways/gateway52/Main.cpp)
target_include_directories(cme_system_gateway52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway56 system/gateways/gateway56/Main.cpp)
target_include_directories(cme_system_gateway56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway58 system/gateways/gateway58/Main.cpp)
target_include_directories(cme_system_gateway58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway60 system/gateways/gateway60/Main.cpp)
target_include_directories(cme_system_gateway60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway61 system/gateways/gateway61/Main.cpp)
target_include_directories(cme_system_gateway61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway62 system/gateways/gateway62/Main.cpp)
target_include_directories(cme_system_gateway62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway68 system/gateways/gateway68/Main.cpp)
target_include_directories(cme_system_gateway68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway70 system/gateways/gateway70/Main.cpp)
target_include_directories(cme_system_gateway70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway71 system/gateways/gateway71/Main.cpp)
target_include_directories(cme_system_gateway71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway72 system/gateways/gateway72/Main.cpp)
target_include_directories(cme_system_gateway72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway74 system/gateways/gateway74/Main.cpp)
target_include_directories(cme_system_gateway74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway76 system/gateways/gateway76/Main.cpp)
target_include_directories(cme_system_gateway76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway78 system/gateways/gateway78/Main.cpp)
target_include_directories(cme_system_gateway78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway80 system/gateways/gateway80/Main.cpp)
target_include_directories(cme_system_gateway80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway84 system/gateways/gateway84/Main.cpp)
target_include_directories(cme_system_gateway84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway88 system/gateways/gateway88/Main.cpp)
target_include_directories(cme_system_gateway88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gateway90 system/gateways/gateway90/Main.cpp)
target_include_directories(cme_system_gateway90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gateway90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_gatewayconvenience system/gateways/gatewayconvenience/Main.cpp)
target_include_directories(cme_system_gatewayconvenience PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_gatewayconvenience PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board64 system/boards/64/Main.cpp)
target_include_directories(cme_system_board64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board54 system/boards/54/Main.cpp)
target_include_directories(cme_system_board54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board50 system/boards/50/Main.cpp)
target_include_directories(cme_system_board50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board82 system/boards/82/Main.cpp)
target_include_directories(cme_system_board82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board52 system/boards/52/Main.cpp)
target_include_directories(cme_system_board52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board56 system/boards/56/Main.cpp)
target_include_directories(cme_system_board56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board58 system/boards/58/Main.cpp)
target_include_directories(cme_system_board58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board60 system/boards/60/Main.cpp)
target_include_directories(cme_system_board60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board61 system/boards/61/Main.cpp)
target_include_directories(cme_system_board61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board62 system/boards/62/Main.cpp)
target_include_directories(cme_system_board62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board68 system/boards/68/Main.cpp)
target_include_directories(cme_system_board68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board70 system/boards/70/Main.cpp)
target_include_directories(cme_system_board70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board71 system/boards/71/Main.cpp)
target_include_directories(cme_system_board71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board72 system/boards/72/Main.cpp)
target_include_directories(cme_system_board72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board74 system/boards/74/Main.cpp)
target_include_directories(cme_system_board74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board76 system/boards/76/Main.cpp)
target_include_directories(cme_system_board76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board78 system/boards/78/Main.cpp)
target_include_directories(cme_system_board78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board80 system/boards/80/Main.cpp)
target_include_directories(cme_system_board80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board84 system/boards/84/Main.cpp)
target_include_directories(cme_system_board84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board88 system/boards/88/Main.cpp)
target_include_directories(cme_system_board88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_board90 system/boards/90/Main.cpp)
target_include_directories(cme_system_board90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_board90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer64 system/operations/sequencer64/Main.cpp)
target_include_directories(cme_system_sequencer64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer54 system/operations/sequencer54/Main.cpp)
target_include_directories(cme_system_sequencer54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer50 system/operations/sequencer50/Main.cpp)
target_include_directories(cme_system_sequencer50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer82 system/operations/sequencer82/Main.cpp)
target_include_directories(cme_system_sequencer82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer52 system/operations/sequencer52/Main.cpp)
target_include_directories(cme_system_sequencer52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer56 system/operations/sequencer56/Main.cpp)
target_include_directories(cme_system_sequencer56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer58 system/operations/sequencer58/Main.cpp)
target_include_directories(cme_system_sequencer58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer60 system/operations/sequencer60/Main.cpp)
target_include_directories(cme_system_sequencer60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer61 system/operations/sequencer61/Main.cpp)
target_include_directories(cme_system_sequencer61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer62 system/operations/sequencer62/Main.cpp)
target_include_directories(cme_system_sequencer62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer68 system/operations/sequencer68/Main.cpp)
target_include_directories(cme_system_sequencer68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer70 system/operations/sequencer70/Main.cpp)
target_include_directories(cme_system_sequencer70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer71 system/operations/sequencer71/Main.cpp)
target_include_directories(cme_system_sequencer71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer72 system/operations/sequencer72/Main.cpp)
target_include_directories(cme_system_sequencer72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer74 system/operations/sequencer74/Main.cpp)
target_include_directories(cme_system_sequencer74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer76 system/operations/sequencer76/Main.cpp)
target_include_directories(cme_system_sequencer76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer78 system/operations/sequencer78/Main.cpp)
target_include_directories(cme_system_sequencer78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer80 system/operations/sequencer80/Main.cpp)
target_include_directories(cme_system_sequencer80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer84 system/operations/sequencer84/Main.cpp)
target_include_directories(cme_system_sequencer84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer88 system/operations/sequencer88/Main.cpp)
target_include_directories(cme_system_sequencer88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_sequencer90 system/operations/sequencer90/Main.cpp)
target_include_directories(cme_system_sequencer90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_sequencer90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_equity system/operations/equity/Main.cpp)
target_include_directories(cme_system_equity PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_equity PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_equityoptions system/operations/equityoptions/Main.cpp)
target_include_directories(cme_system_equityoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_equityoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_rates system/operations/rates/Main.cpp)
target_include_directories(cme_system_rates PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_rates PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_rateoptions system/operations/rateoptions/Main.cpp)
target_include_directories(cme_system_rateoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_rateoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_fxfutures system/operations/fxfutures/Main.cpp)
target_include_directories(cme_system_fxfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_fxfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_commodityfutures system/operations/commodityfutures/Main.cpp)
target_include_directories(cme_system_commodityfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_commodityfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_equityfutures318 system/operations/equityfutures318/Main.cpp)
target_include_directories(cme_system_equityfutures318 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_equityfutures318 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_equityoptions319 system/operations/equityoptions319/Main.cpp)
target_include_directories(cme_system_equityoptions319 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_equityoptions319 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_fxoptions system/operations/fxoptions/Main.cpp)
target_include_directories(cme_system_fxoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_fxoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_channel324 system/operations/channel324/Main.cpp)
target_include_directories(cme_system_channel324 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_channel324 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_eventbasedcontracts system/operations/eventbasedcontracts/Main.cpp)
target_include_directories(cme_system_eventbasedcontracts PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_eventbasedcontracts PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_eventcontractsii system/operations/eventcontractsii/Main.cpp)
target_include_directories(cme_system_eventcontractsii PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_eventcontractsii PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_cbotcommodityfutures system/operations/cbotcommodityfutures/Main.cpp)
target_include_directories(cme_system_cbotcommodityfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_cbotcommodityfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_cbotcommodityoptions system/operations/cbotcommodityoptions/Main.cpp)
target_include_directories(cme_system_cbotcommodityoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_cbotcommodityoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_cbotinterestratefutures system/operations/cbotinterestratefutures/Main.cpp)
target_include_directories(cme_system_cbotinterestratefutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_cbotinterestratefutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_cbotinterestrateoptions system/operations/cbotinterestrateoptions/Main.cpp)
target_include_directories(cme_system_cbotinterestrateoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_cbotinterestrateoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_cbotinterestratefuturesii system/operations/cbotinterestratefuturesii/Main.cpp)
target_include_directories(cme_system_cbotinterestratefuturesii PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_cbotinterestratefuturesii PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_channel352 system/operations/channel352/Main.cpp)
target_include_directories(cme_system_channel352 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_channel352 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_channel353 system/operations/channel353/Main.cpp)
target_include_directories(cme_system_channel353 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_channel353 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_comexoptions system/operations/comexoptions/Main.cpp)
target_include_directories(cme_system_comexoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_comexoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_nymexcrudeandcruderefinedfutures system/operations/nymexcrudeandcruderefinedfutures/Main.cpp)
target_include_directories(cme_system_nymexcrudeandcruderefinedfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_nymexcrudeandcruderefinedfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_nymexcrudeandcruderefinedoptions system/operations/nymexcrudeandcruderefinedoptions/Main.cpp)
target_include_directories(cme_system_nymexcrudeandcruderefinedoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_nymexcrudeandcruderefinedoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_nymexnatgasandothernoncrudeenergyfutures system/operations/nymexnatgasandothernoncrudeenergyfutures/Main.cpp)
target_include_directories(cme_system_nymexnatgasandothernoncrudeenergyfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_nymexnatgasandothernoncrudeenergyfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_bmdfutures system/operations/bmdfutures/Main.cpp)
target_include_directories(cme_system_bmdfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_bmdfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic64 system/participants/makerbasic64/Main.cpp)
target_include_directories(cme_system_makerbasic64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic64 system/participants/takerbasic64/Main.cpp)
target_include_directories(cme_system_takerbasic64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic54 system/participants/makerbasic54/Main.cpp)
target_include_directories(cme_system_makerbasic54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic54 system/participants/takerbasic54/Main.cpp)
target_include_directories(cme_system_takerbasic54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic50 system/participants/makerbasic50/Main.cpp)
target_include_directories(cme_system_makerbasic50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic50 system/participants/takerbasic50/Main.cpp)
target_include_directories(cme_system_takerbasic50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic82 system/participants/makerbasic82/Main.cpp)
target_include_directories(cme_system_makerbasic82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic82 system/participants/takerbasic82/Main.cpp)
target_include_directories(cme_system_takerbasic82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic52 system/participants/makerbasic52/Main.cpp)
target_include_directories(cme_system_makerbasic52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic52 system/participants/takerbasic52/Main.cpp)
target_include_directories(cme_system_takerbasic52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic56 system/participants/makerbasic56/Main.cpp)
target_include_directories(cme_system_makerbasic56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic56 system/participants/takerbasic56/Main.cpp)
target_include_directories(cme_system_takerbasic56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic58 system/participants/makerbasic58/Main.cpp)
target_include_directories(cme_system_makerbasic58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic58 system/participants/takerbasic58/Main.cpp)
target_include_directories(cme_system_takerbasic58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic60 system/participants/makerbasic60/Main.cpp)
target_include_directories(cme_system_makerbasic60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic60 system/participants/takerbasic60/Main.cpp)
target_include_directories(cme_system_takerbasic60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic61 system/participants/makerbasic61/Main.cpp)
target_include_directories(cme_system_makerbasic61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic61 system/participants/takerbasic61/Main.cpp)
target_include_directories(cme_system_takerbasic61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic62 system/participants/makerbasic62/Main.cpp)
target_include_directories(cme_system_makerbasic62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic62 system/participants/takerbasic62/Main.cpp)
target_include_directories(cme_system_takerbasic62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic68 system/participants/makerbasic68/Main.cpp)
target_include_directories(cme_system_makerbasic68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic68 system/participants/takerbasic68/Main.cpp)
target_include_directories(cme_system_takerbasic68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic70 system/participants/makerbasic70/Main.cpp)
target_include_directories(cme_system_makerbasic70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic70 system/participants/takerbasic70/Main.cpp)
target_include_directories(cme_system_takerbasic70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic71 system/participants/makerbasic71/Main.cpp)
target_include_directories(cme_system_makerbasic71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic71 system/participants/takerbasic71/Main.cpp)
target_include_directories(cme_system_takerbasic71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic72 system/participants/makerbasic72/Main.cpp)
target_include_directories(cme_system_makerbasic72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic72 system/participants/takerbasic72/Main.cpp)
target_include_directories(cme_system_takerbasic72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic74 system/participants/makerbasic74/Main.cpp)
target_include_directories(cme_system_makerbasic74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic74 system/participants/takerbasic74/Main.cpp)
target_include_directories(cme_system_takerbasic74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic76 system/participants/makerbasic76/Main.cpp)
target_include_directories(cme_system_makerbasic76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic76 system/participants/takerbasic76/Main.cpp)
target_include_directories(cme_system_takerbasic76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic78 system/participants/makerbasic78/Main.cpp)
target_include_directories(cme_system_makerbasic78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic78 system/participants/takerbasic78/Main.cpp)
target_include_directories(cme_system_takerbasic78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic80 system/participants/makerbasic80/Main.cpp)
target_include_directories(cme_system_makerbasic80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic80 system/participants/takerbasic80/Main.cpp)
target_include_directories(cme_system_takerbasic80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic84 system/participants/makerbasic84/Main.cpp)
target_include_directories(cme_system_makerbasic84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic84 system/participants/takerbasic84/Main.cpp)
target_include_directories(cme_system_takerbasic84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic88 system/participants/makerbasic88/Main.cpp)
target_include_directories(cme_system_makerbasic88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic88 system/participants/takerbasic88/Main.cpp)
target_include_directories(cme_system_takerbasic88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_makerbasic90 system/participants/makerbasic90/Main.cpp)
target_include_directories(cme_system_makerbasic90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_makerbasic90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_system_takerbasic90 system/participants/takerbasic90/Main.cpp)
target_include_directories(cme_system_takerbasic90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_system_takerbasic90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway64 distributed/gateways/gateway64/Main.cpp)
target_include_directories(cme_distributed_gateway64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway54 distributed/gateways/gateway54/Main.cpp)
target_include_directories(cme_distributed_gateway54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway50 distributed/gateways/gateway50/Main.cpp)
target_include_directories(cme_distributed_gateway50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway82 distributed/gateways/gateway82/Main.cpp)
target_include_directories(cme_distributed_gateway82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway52 distributed/gateways/gateway52/Main.cpp)
target_include_directories(cme_distributed_gateway52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway56 distributed/gateways/gateway56/Main.cpp)
target_include_directories(cme_distributed_gateway56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway58 distributed/gateways/gateway58/Main.cpp)
target_include_directories(cme_distributed_gateway58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway60 distributed/gateways/gateway60/Main.cpp)
target_include_directories(cme_distributed_gateway60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway61 distributed/gateways/gateway61/Main.cpp)
target_include_directories(cme_distributed_gateway61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway62 distributed/gateways/gateway62/Main.cpp)
target_include_directories(cme_distributed_gateway62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway68 distributed/gateways/gateway68/Main.cpp)
target_include_directories(cme_distributed_gateway68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway70 distributed/gateways/gateway70/Main.cpp)
target_include_directories(cme_distributed_gateway70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway71 distributed/gateways/gateway71/Main.cpp)
target_include_directories(cme_distributed_gateway71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway72 distributed/gateways/gateway72/Main.cpp)
target_include_directories(cme_distributed_gateway72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway74 distributed/gateways/gateway74/Main.cpp)
target_include_directories(cme_distributed_gateway74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway76 distributed/gateways/gateway76/Main.cpp)
target_include_directories(cme_distributed_gateway76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway78 distributed/gateways/gateway78/Main.cpp)
target_include_directories(cme_distributed_gateway78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway80 distributed/gateways/gateway80/Main.cpp)
target_include_directories(cme_distributed_gateway80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway84 distributed/gateways/gateway84/Main.cpp)
target_include_directories(cme_distributed_gateway84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway88 distributed/gateways/gateway88/Main.cpp)
target_include_directories(cme_distributed_gateway88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gateway90 distributed/gateways/gateway90/Main.cpp)
target_include_directories(cme_distributed_gateway90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gateway90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_gatewayconvenience distributed/gateways/gatewayconvenience/Main.cpp)
target_include_directories(cme_distributed_gatewayconvenience PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_gatewayconvenience PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board64 distributed/boards/64/Main.cpp)
target_include_directories(cme_distributed_board64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer64 distributed/operations/sequencer64/Main.cpp)
target_include_directories(cme_distributed_sequencer64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board54 distributed/boards/54/Main.cpp)
target_include_directories(cme_distributed_board54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer54 distributed/operations/sequencer54/Main.cpp)
target_include_directories(cme_distributed_sequencer54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board50 distributed/boards/50/Main.cpp)
target_include_directories(cme_distributed_board50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer50 distributed/operations/sequencer50/Main.cpp)
target_include_directories(cme_distributed_sequencer50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board82 distributed/boards/82/Main.cpp)
target_include_directories(cme_distributed_board82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer82 distributed/operations/sequencer82/Main.cpp)
target_include_directories(cme_distributed_sequencer82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board52 distributed/boards/52/Main.cpp)
target_include_directories(cme_distributed_board52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer52 distributed/operations/sequencer52/Main.cpp)
target_include_directories(cme_distributed_sequencer52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board56 distributed/boards/56/Main.cpp)
target_include_directories(cme_distributed_board56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer56 distributed/operations/sequencer56/Main.cpp)
target_include_directories(cme_distributed_sequencer56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board58 distributed/boards/58/Main.cpp)
target_include_directories(cme_distributed_board58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer58 distributed/operations/sequencer58/Main.cpp)
target_include_directories(cme_distributed_sequencer58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board60 distributed/boards/60/Main.cpp)
target_include_directories(cme_distributed_board60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer60 distributed/operations/sequencer60/Main.cpp)
target_include_directories(cme_distributed_sequencer60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board61 distributed/boards/61/Main.cpp)
target_include_directories(cme_distributed_board61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer61 distributed/operations/sequencer61/Main.cpp)
target_include_directories(cme_distributed_sequencer61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board62 distributed/boards/62/Main.cpp)
target_include_directories(cme_distributed_board62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer62 distributed/operations/sequencer62/Main.cpp)
target_include_directories(cme_distributed_sequencer62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board68 distributed/boards/68/Main.cpp)
target_include_directories(cme_distributed_board68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer68 distributed/operations/sequencer68/Main.cpp)
target_include_directories(cme_distributed_sequencer68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board70 distributed/boards/70/Main.cpp)
target_include_directories(cme_distributed_board70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer70 distributed/operations/sequencer70/Main.cpp)
target_include_directories(cme_distributed_sequencer70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board71 distributed/boards/71/Main.cpp)
target_include_directories(cme_distributed_board71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer71 distributed/operations/sequencer71/Main.cpp)
target_include_directories(cme_distributed_sequencer71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board72 distributed/boards/72/Main.cpp)
target_include_directories(cme_distributed_board72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer72 distributed/operations/sequencer72/Main.cpp)
target_include_directories(cme_distributed_sequencer72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board74 distributed/boards/74/Main.cpp)
target_include_directories(cme_distributed_board74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer74 distributed/operations/sequencer74/Main.cpp)
target_include_directories(cme_distributed_sequencer74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board76 distributed/boards/76/Main.cpp)
target_include_directories(cme_distributed_board76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer76 distributed/operations/sequencer76/Main.cpp)
target_include_directories(cme_distributed_sequencer76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board78 distributed/boards/78/Main.cpp)
target_include_directories(cme_distributed_board78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer78 distributed/operations/sequencer78/Main.cpp)
target_include_directories(cme_distributed_sequencer78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board80 distributed/boards/80/Main.cpp)
target_include_directories(cme_distributed_board80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer80 distributed/operations/sequencer80/Main.cpp)
target_include_directories(cme_distributed_sequencer80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board84 distributed/boards/84/Main.cpp)
target_include_directories(cme_distributed_board84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer84 distributed/operations/sequencer84/Main.cpp)
target_include_directories(cme_distributed_sequencer84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board88 distributed/boards/88/Main.cpp)
target_include_directories(cme_distributed_board88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer88 distributed/operations/sequencer88/Main.cpp)
target_include_directories(cme_distributed_sequencer88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_board90 distributed/boards/90/Main.cpp)
target_include_directories(cme_distributed_board90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_board90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_sequencer90 distributed/operations/sequencer90/Main.cpp)
target_include_directories(cme_distributed_sequencer90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_sequencer90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_equity distributed/operations/equity/Main.cpp)
target_include_directories(cme_distributed_equity PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_equity PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_equityoptions distributed/operations/equityoptions/Main.cpp)
target_include_directories(cme_distributed_equityoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_equityoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_rates distributed/operations/rates/Main.cpp)
target_include_directories(cme_distributed_rates PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_rates PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_rateoptions distributed/operations/rateoptions/Main.cpp)
target_include_directories(cme_distributed_rateoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_rateoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_fxfutures distributed/operations/fxfutures/Main.cpp)
target_include_directories(cme_distributed_fxfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_fxfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_commodityfutures distributed/operations/commodityfutures/Main.cpp)
target_include_directories(cme_distributed_commodityfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_commodityfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_equityfutures318 distributed/operations/equityfutures318/Main.cpp)
target_include_directories(cme_distributed_equityfutures318 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_equityfutures318 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_equityoptions319 distributed/operations/equityoptions319/Main.cpp)
target_include_directories(cme_distributed_equityoptions319 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_equityoptions319 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_fxoptions distributed/operations/fxoptions/Main.cpp)
target_include_directories(cme_distributed_fxoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_fxoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_channel324 distributed/operations/channel324/Main.cpp)
target_include_directories(cme_distributed_channel324 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_channel324 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_eventbasedcontracts distributed/operations/eventbasedcontracts/Main.cpp)
target_include_directories(cme_distributed_eventbasedcontracts PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_eventbasedcontracts PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_eventcontractsii distributed/operations/eventcontractsii/Main.cpp)
target_include_directories(cme_distributed_eventcontractsii PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_eventcontractsii PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_cbotcommodityfutures distributed/operations/cbotcommodityfutures/Main.cpp)
target_include_directories(cme_distributed_cbotcommodityfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_cbotcommodityfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_cbotcommodityoptions distributed/operations/cbotcommodityoptions/Main.cpp)
target_include_directories(cme_distributed_cbotcommodityoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_cbotcommodityoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_cbotinterestratefutures distributed/operations/cbotinterestratefutures/Main.cpp)
target_include_directories(cme_distributed_cbotinterestratefutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_cbotinterestratefutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_cbotinterestrateoptions distributed/operations/cbotinterestrateoptions/Main.cpp)
target_include_directories(cme_distributed_cbotinterestrateoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_cbotinterestrateoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_cbotinterestratefuturesii distributed/operations/cbotinterestratefuturesii/Main.cpp)
target_include_directories(cme_distributed_cbotinterestratefuturesii PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_cbotinterestratefuturesii PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_channel352 distributed/operations/channel352/Main.cpp)
target_include_directories(cme_distributed_channel352 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_channel352 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_channel353 distributed/operations/channel353/Main.cpp)
target_include_directories(cme_distributed_channel353 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_channel353 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_comexoptions distributed/operations/comexoptions/Main.cpp)
target_include_directories(cme_distributed_comexoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_comexoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_nymexcrudeandcruderefinedfutures distributed/operations/nymexcrudeandcruderefinedfutures/Main.cpp)
target_include_directories(cme_distributed_nymexcrudeandcruderefinedfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_nymexcrudeandcruderefinedfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_nymexcrudeandcruderefinedoptions distributed/operations/nymexcrudeandcruderefinedoptions/Main.cpp)
target_include_directories(cme_distributed_nymexcrudeandcruderefinedoptions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_nymexcrudeandcruderefinedoptions PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_nymexnatgasandothernoncrudeenergyfutures distributed/operations/nymexnatgasandothernoncrudeenergyfutures/Main.cpp)
target_include_directories(cme_distributed_nymexnatgasandothernoncrudeenergyfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_nymexnatgasandothernoncrudeenergyfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_bmdfutures distributed/operations/bmdfutures/Main.cpp)
target_include_directories(cme_distributed_bmdfutures PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_bmdfutures PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic64 distributed/participants/makerbasic64/Main.cpp)
target_include_directories(cme_distributed_makerbasic64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic64 distributed/participants/takerbasic64/Main.cpp)
target_include_directories(cme_distributed_takerbasic64 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic64 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic54 distributed/participants/makerbasic54/Main.cpp)
target_include_directories(cme_distributed_makerbasic54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic54 distributed/participants/takerbasic54/Main.cpp)
target_include_directories(cme_distributed_takerbasic54 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic54 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic50 distributed/participants/makerbasic50/Main.cpp)
target_include_directories(cme_distributed_makerbasic50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic50 distributed/participants/takerbasic50/Main.cpp)
target_include_directories(cme_distributed_takerbasic50 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic50 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic82 distributed/participants/makerbasic82/Main.cpp)
target_include_directories(cme_distributed_makerbasic82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic82 distributed/participants/takerbasic82/Main.cpp)
target_include_directories(cme_distributed_takerbasic82 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic82 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic52 distributed/participants/makerbasic52/Main.cpp)
target_include_directories(cme_distributed_makerbasic52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic52 distributed/participants/takerbasic52/Main.cpp)
target_include_directories(cme_distributed_takerbasic52 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic52 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic56 distributed/participants/makerbasic56/Main.cpp)
target_include_directories(cme_distributed_makerbasic56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic56 distributed/participants/takerbasic56/Main.cpp)
target_include_directories(cme_distributed_takerbasic56 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic56 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic58 distributed/participants/makerbasic58/Main.cpp)
target_include_directories(cme_distributed_makerbasic58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic58 distributed/participants/takerbasic58/Main.cpp)
target_include_directories(cme_distributed_takerbasic58 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic58 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic60 distributed/participants/makerbasic60/Main.cpp)
target_include_directories(cme_distributed_makerbasic60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic60 distributed/participants/takerbasic60/Main.cpp)
target_include_directories(cme_distributed_takerbasic60 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic60 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic61 distributed/participants/makerbasic61/Main.cpp)
target_include_directories(cme_distributed_makerbasic61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic61 distributed/participants/takerbasic61/Main.cpp)
target_include_directories(cme_distributed_takerbasic61 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic61 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic62 distributed/participants/makerbasic62/Main.cpp)
target_include_directories(cme_distributed_makerbasic62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic62 distributed/participants/takerbasic62/Main.cpp)
target_include_directories(cme_distributed_takerbasic62 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic62 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic68 distributed/participants/makerbasic68/Main.cpp)
target_include_directories(cme_distributed_makerbasic68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic68 distributed/participants/takerbasic68/Main.cpp)
target_include_directories(cme_distributed_takerbasic68 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic68 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic70 distributed/participants/makerbasic70/Main.cpp)
target_include_directories(cme_distributed_makerbasic70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic70 distributed/participants/takerbasic70/Main.cpp)
target_include_directories(cme_distributed_takerbasic70 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic70 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic71 distributed/participants/makerbasic71/Main.cpp)
target_include_directories(cme_distributed_makerbasic71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic71 distributed/participants/takerbasic71/Main.cpp)
target_include_directories(cme_distributed_takerbasic71 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic71 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic72 distributed/participants/makerbasic72/Main.cpp)
target_include_directories(cme_distributed_makerbasic72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic72 distributed/participants/takerbasic72/Main.cpp)
target_include_directories(cme_distributed_takerbasic72 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic72 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic74 distributed/participants/makerbasic74/Main.cpp)
target_include_directories(cme_distributed_makerbasic74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic74 distributed/participants/takerbasic74/Main.cpp)
target_include_directories(cme_distributed_takerbasic74 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic74 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic76 distributed/participants/makerbasic76/Main.cpp)
target_include_directories(cme_distributed_makerbasic76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic76 distributed/participants/takerbasic76/Main.cpp)
target_include_directories(cme_distributed_takerbasic76 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic76 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic78 distributed/participants/makerbasic78/Main.cpp)
target_include_directories(cme_distributed_makerbasic78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic78 distributed/participants/takerbasic78/Main.cpp)
target_include_directories(cme_distributed_takerbasic78 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic78 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic80 distributed/participants/makerbasic80/Main.cpp)
target_include_directories(cme_distributed_makerbasic80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic80 distributed/participants/takerbasic80/Main.cpp)
target_include_directories(cme_distributed_takerbasic80 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic80 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic84 distributed/participants/makerbasic84/Main.cpp)
target_include_directories(cme_distributed_makerbasic84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic84 distributed/participants/takerbasic84/Main.cpp)
target_include_directories(cme_distributed_takerbasic84 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic84 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic88 distributed/participants/makerbasic88/Main.cpp)
target_include_directories(cme_distributed_makerbasic88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic88 distributed/participants/takerbasic88/Main.cpp)
target_include_directories(cme_distributed_takerbasic88 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic88 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_makerbasic90 distributed/participants/makerbasic90/Main.cpp)
target_include_directories(cme_distributed_makerbasic90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_makerbasic90 PRIVATE Boost::program_options Threads::Threads)

add_executable(cme_distributed_takerbasic90 distributed/participants/takerbasic90/Main.cpp)
target_include_directories(cme_distributed_takerbasic90 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cme_distributed_takerbasic90 PRIVATE Boost::program_options Threads::Threads)
