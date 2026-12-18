cmake_minimum_required(VERSION 3.28)
project(nasdaq_simulator CXX)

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
set(NASDAQ_PROTOCOLS ${CMAKE_CURRENT_SOURCE_DIR}/../protocols CACHE PATH "The nasdaq protocols")
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/matchingengine-ipc/v2026 protocols/internal/matchingengine-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/basicouchgatewayinboundsequencer-ipc/v2026 protocols/internal/basicouchgatewayinboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/basicinboundsequencermatchingengine-ipc/v2026 protocols/internal/basicinboundsequencermatchingengine-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/basicmatchingengineouchgateway-ipc/v2026 protocols/internal/basicmatchingengineouchgateway-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/basicmatchingenginetotalviewfeed-ipc/v2026 protocols/internal/basicmatchingenginetotalviewfeed-ipc/v2026)
link_libraries(nasdaq_equities_matchingengine_ipc_v2026 nasdaq_equities_basicouchgatewayinboundsequencer_ipc_v2026 nasdaq_equities_basicinboundsequencermatchingengine_ipc_v2026 nasdaq_equities_basicmatchingengineouchgateway_ipc_v2026 nasdaq_equities_basicmatchingenginetotalviewfeed_ipc_v2026)

add_executable(nasdaq_simulator process/main.cpp)
target_include_directories(nasdaq_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})

# Runtime endpoint configuration (config/SimulatorConfiguration.hpp) parses simulator.ini at process start.
find_package(Boost CONFIG REQUIRED COMPONENTS program_options)
target_link_libraries(nasdaq_simulator PRIVATE Boost::program_options)

# One thread per component (run/Components.hpp): the gateway, the engine and each feed.
find_package(Threads REQUIRED)
target_link_libraries(nasdaq_simulator PRIVATE Threads::Threads)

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

# The exchange tests of the venue's engine: the tests its rules were set from, run on the venue in process.
add_executable(exchange_tests
    common/tests/exchange/Fixture.cpp
    common/tests/exchange/OuchGateway1.cpp
    common/tests/exchange/OuchGateway2.cpp
)
target_include_directories(exchange_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(exchange_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME exchange_tests COMMAND exchange_tests)

# The tests of the links inside a cycle of the single process: listed, and taken off while their reader waits to write.
add_executable(cycle_tests common/tests/CycleTests.cpp)
target_include_directories(cycle_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cycle_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME cycle_tests COMMAND cycle_tests)

# The startup run of the single process, as it is shipped: it has to end within its time with its report, settle, and -
# where the venue's traders pair a maker with a taker - trade. A component left unstarted hangs it, which only this would see.
add_test(NAME startup_run COMMAND nasdaq_simulator --config ${CMAKE_CURRENT_SOURCE_DIR}/simulator.ini)
set_tests_properties(startup_run PROPERTIES TIMEOUT 120
    PASS_REGULAR_EXPRESSION "nasdaq-simulator: [0-9]+ trades matched"
    FAIL_REGULAR_EXPRESSION "did not settle;nasdaq-simulator: 0 trades matched")

# The per-component version (system/): every component is its own process, and the links between
# them are rings in shared memory rather than queues in one process's own. The rings have to exist
# before any component attaches - the links are a cycle, so there is no start order that would let
# each component make its own - which is what this binary is for.


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.
