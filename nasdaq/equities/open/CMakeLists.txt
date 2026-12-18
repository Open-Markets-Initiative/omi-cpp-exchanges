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
add_subdirectory(${NASDAQ_PROTOCOLS}/external/orders-ouch/v5.0 protocols/external/orders-ouch/v5.0)
add_subdirectory(${NASDAQ_PROTOCOLS}/external/totalview-itch/v5.0.2026 protocols/external/totalview-itch/v5.0.2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/external/totalview-glimpse/v5.0.2026 protocols/external/totalview-glimpse/v5.0.2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/matchingengine-ipc/v2026 protocols/internal/matchingengine-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/openouchgatewayinboundsequencer-ipc/v2026 protocols/internal/openouchgatewayinboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/openinstrumentsstoreinboundsequencer-ipc/v2026 protocols/internal/openinstrumentsstoreinboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/openinboundsequencermatchingengine-ipc/v2026 protocols/internal/openinboundsequencermatchingengine-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/openmatchingengineouchgateway-ipc/v2026 protocols/internal/openmatchingengineouchgateway-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/openmatchingenginetotalviewfeed-ipc/v2026 protocols/internal/openmatchingenginetotalviewfeed-ipc/v2026)
link_libraries(nasdaq_equities_orders_ouch_v5_0 nasdaq_equities_totalview_itch_v5_0_2026 nasdaq_equities_totalview_glimpse_v5_0_2026 nasdaq_equities_matchingengine_ipc_v2026 nasdaq_equities_openouchgatewayinboundsequencer_ipc_v2026 nasdaq_equities_openinstrumentsstoreinboundsequencer_ipc_v2026 nasdaq_equities_openinboundsequencermatchingengine_ipc_v2026 nasdaq_equities_openmatchingengineouchgateway_ipc_v2026 nasdaq_equities_openmatchingenginetotalviewfeed_ipc_v2026)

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
target_link_libraries(simulator_tests PRIVATE Boost::headers Boost::program_options Threads::Threads)
# A relative path to the venue's instruments file is relative to this directory, wherever a component runs.
add_compile_definitions(SIM_EXCHANGE_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME simulator_tests COMMAND simulator_tests)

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
add_executable(nasdaq_rings system/operations/rings/Main.cpp)
target_include_directories(nasdaq_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(nasdaq_system_gatewaymakerbasic system/gateways/gatewaymakerbasic/Main.cpp)
target_include_directories(nasdaq_system_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewaytakerbasic system/gateways/gatewaytakerbasic/Main.cpp)
target_include_directories(nasdaq_system_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayreplay system/gateways/gatewayreplay/Main.cpp)
target_include_directories(nasdaq_system_gatewayreplay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayreplay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayrequests system/gateways/gatewayrequests/Main.cpp)
target_include_directories(nasdaq_system_gatewayrequests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayrequests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_engine system/boards/engine/Main.cpp)
target_include_directories(nasdaq_system_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_sequencer system/operations/sequencer/Main.cpp)
target_include_directories(nasdaq_system_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_store system/operations/store/Main.cpp)
target_include_directories(nasdaq_system_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_store PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_totalview system/operations/totalview/Main.cpp)
target_include_directories(nasdaq_system_totalview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_totalview PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_glimpse system/operations/glimpse/Main.cpp)
target_include_directories(nasdaq_system_glimpse PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_glimpse PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_totalviewtcp system/operations/totalviewtcp/Main.cpp)
target_include_directories(nasdaq_system_totalviewtcp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_totalviewtcp PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_makerbasic system/participants/makerbasic/Main.cpp)
target_include_directories(nasdaq_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_takerbasic system/participants/takerbasic/Main.cpp)
target_include_directories(nasdaq_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_replay system/participants/replay/Main.cpp)
target_include_directories(nasdaq_system_replay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_replay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_requests system/participants/requests/Main.cpp)
target_include_directories(nasdaq_system_requests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_requests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaymakerbasic distributed/gateways/gatewaymakerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaytakerbasic distributed/gateways/gatewaytakerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayreplay distributed/gateways/gatewayreplay/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayreplay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayreplay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayrequests distributed/gateways/gatewayrequests/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayrequests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayrequests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_engine distributed/boards/engine/Main.cpp)
target_include_directories(nasdaq_distributed_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_sequencer distributed/operations/sequencer/Main.cpp)
target_include_directories(nasdaq_distributed_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_store distributed/operations/store/Main.cpp)
target_include_directories(nasdaq_distributed_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_store PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_totalview distributed/operations/totalview/Main.cpp)
target_include_directories(nasdaq_distributed_totalview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_totalview PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_glimpse distributed/operations/glimpse/Main.cpp)
target_include_directories(nasdaq_distributed_glimpse PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_glimpse PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_totalviewtcp distributed/operations/totalviewtcp/Main.cpp)
target_include_directories(nasdaq_distributed_totalviewtcp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_totalviewtcp PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_makerbasic distributed/participants/makerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_takerbasic distributed/participants/takerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_replay distributed/participants/replay/Main.cpp)
target_include_directories(nasdaq_distributed_replay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_replay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_requests distributed/participants/requests/Main.cpp)
target_include_directories(nasdaq_distributed_requests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_requests PRIVATE Boost::program_options Threads::Threads)
