cmake_minimum_required(VERSION 3.28)
project(nse_simulator CXX)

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
set(NSE_PROTOCOLS ${CMAKE_CURRENT_SOURCE_DIR}/../protocols CACHE PATH "The nse protocols")
add_subdirectory(${NSE_PROTOCOLS}/external/orderentry-nnf/v9.50 protocols/external/orderentry-nnf/v9.50)
add_subdirectory(${NSE_PROTOCOLS}/external/mtbt-tbt/v7.1 protocols/external/mtbt-tbt/v7.1)
add_subdirectory(${NSE_PROTOCOLS}/internal/matchingengine-ipc/v2026.open protocols/internal/matchingengine-ipc/v2026.open)
add_subdirectory(${NSE_PROTOCOLS}/internal/open-nnfgatewaymatchingengine-ipc/v2026 protocols/internal/open-nnfgatewaymatchingengine-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/open-matchingenginennfgateway-ipc/v2026 protocols/internal/open-matchingenginennfgateway-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/open-matchingenginemtbtfeed-ipc/v2026 protocols/internal/open-matchingenginemtbtfeed-ipc/v2026)
link_libraries(nse_fo_v20260907_orderentry_nnf_v9_50 nse_fo_v20260907_mtbt_tbt_v7_1 nse_fo_v20260907_matchingengine_ipc_v2026_open nse_fo_v20260907_open_nnfgatewaymatchingengine_ipc_v2026 nse_fo_v20260907_open_matchingenginennfgateway_ipc_v2026 nse_fo_v20260907_open_matchingenginemtbtfeed_ipc_v2026)

add_executable(nse_simulator process/main.cpp)
target_include_directories(nse_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})

# Runtime endpoint configuration (config/SimulatorConfiguration.hpp) parses simulator.ini at process start.
find_package(Boost CONFIG REQUIRED COMPONENTS program_options)
target_link_libraries(nse_simulator PRIVATE Boost::program_options)

# One thread per component (run/Components.hpp): the gateway, the engine and each feed.
find_package(Threads REQUIRED)
target_link_libraries(nse_simulator PRIVATE Threads::Threads)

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
add_test(NAME startup_run COMMAND nse_simulator --config ${CMAKE_CURRENT_SOURCE_DIR}/simulator.ini)
set_tests_properties(startup_run PROPERTIES TIMEOUT 120
    PASS_REGULAR_EXPRESSION "nse-simulator: [0-9]+ trades matched"
    FAIL_REGULAR_EXPRESSION "did not settle;nse-simulator: 0 trades matched")

# The per-component version (system/): every component is its own process, and the links between
# them are rings in shared memory rather than queues in one process's own. The rings have to exist
# before any component attaches - the links are a cycle, so there is no start order that would let
# each component make its own - which is what this binary is for.
add_executable(nse_rings system/operations/rings/Main.cpp)
target_include_directories(nse_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(nse_system_gateway system/gateways/gateway/Main.cpp)
target_include_directories(nse_system_gateway PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_gateway PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_engine system/boards/engine/Main.cpp)
target_include_directories(nse_system_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_mtbt system/operations/mtbt/Main.cpp)
target_include_directories(nse_system_mtbt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_mtbt PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_makerbasic system/participants/makerbasic/Main.cpp)
target_include_directories(nse_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_takerbasic system/participants/takerbasic/Main.cpp)
target_include_directories(nse_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_gateway distributed/gateways/gateway/Main.cpp)
target_include_directories(nse_distributed_gateway PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_gateway PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_engine distributed/boards/engine/Main.cpp)
target_include_directories(nse_distributed_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_mtbt distributed/operations/mtbt/Main.cpp)
target_include_directories(nse_distributed_mtbt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_mtbt PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_makerbasic distributed/participants/makerbasic/Main.cpp)
target_include_directories(nse_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_takerbasic distributed/participants/takerbasic/Main.cpp)
target_include_directories(nse_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)
