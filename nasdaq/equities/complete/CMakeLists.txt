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
add_subdirectory(${NASDAQ_PROTOCOLS}/external/orderentry-fix/v4.2 protocols/external/orderentry-fix/v4.2)
add_subdirectory(${NASDAQ_PROTOCOLS}/external/totalview-itch/v5.0.2026 protocols/external/totalview-itch/v5.0.2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/external/totalview-glimpse/v5.0.2026 protocols/external/totalview-glimpse/v5.0.2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/matchingengine-ipc/v2026 protocols/internal/matchingengine-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeouchgatewayinboundsequencer-ipc/v2026 protocols/internal/completeouchgatewayinboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completemarketoperationsoutboundsequencer-ipc/v2026 protocols/internal/completemarketoperationsoutboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completemarketoperationsinboundsequencer-ipc/v2026 protocols/internal/completemarketoperationsinboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeinstrumentsstoreinboundsequencer-ipc/v2026 protocols/internal/completeinstrumentsstoreinboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeinboundsequencermatchingengine-ipc/v2026 protocols/internal/completeinboundsequencermatchingengine-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completematchingengineoutboundsequencer-ipc/v2026 protocols/internal/completematchingengineoutboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeoutboundsequencerinboundsequencer-ipc/v2026 protocols/internal/completeoutboundsequencerinboundsequencer-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeoutboundsequencerouchgateway-ipc/v2026 protocols/internal/completeoutboundsequencerouchgateway-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completematchingengineouchgateway-ipc/v2026 protocols/internal/completematchingengineouchgateway-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeoutboundsequencertotalviewfeed-ipc/v2026 protocols/internal/completeoutboundsequencertotalviewfeed-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completematchingenginetotalviewfeed-ipc/v2026 protocols/internal/completematchingenginetotalviewfeed-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeinboundsequencerexchangestate-ipc/v2026 protocols/internal/completeinboundsequencerexchangestate-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completematchingengineexchangestate-ipc/v2026 protocols/internal/completematchingengineexchangestate-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeoutboundsequencerexchangestate-ipc/v2026 protocols/internal/completeoutboundsequencerexchangestate-ipc/v2026)
add_subdirectory(${NASDAQ_PROTOCOLS}/internal/completeexchangestateinboundsequencer-ipc/v2026 protocols/internal/completeexchangestateinboundsequencer-ipc/v2026)
link_libraries(nasdaq_equities_orders_ouch_v5_0 nasdaq_equities_orderentry_fix_v4_2 nasdaq_equities_totalview_itch_v5_0_2026 nasdaq_equities_totalview_glimpse_v5_0_2026 nasdaq_equities_matchingengine_ipc_v2026 nasdaq_equities_completeouchgatewayinboundsequencer_ipc_v2026 nasdaq_equities_completemarketoperationsoutboundsequencer_ipc_v2026 nasdaq_equities_completemarketoperationsinboundsequencer_ipc_v2026 nasdaq_equities_completeinstrumentsstoreinboundsequencer_ipc_v2026 nasdaq_equities_completeinboundsequencermatchingengine_ipc_v2026 nasdaq_equities_completematchingengineoutboundsequencer_ipc_v2026 nasdaq_equities_completeoutboundsequencerinboundsequencer_ipc_v2026 nasdaq_equities_completeoutboundsequencerouchgateway_ipc_v2026 nasdaq_equities_completematchingengineouchgateway_ipc_v2026 nasdaq_equities_completeoutboundsequencertotalviewfeed_ipc_v2026 nasdaq_equities_completematchingenginetotalviewfeed_ipc_v2026 nasdaq_equities_completeinboundsequencerexchangestate_ipc_v2026 nasdaq_equities_completematchingengineexchangestate_ipc_v2026 nasdaq_equities_completeoutboundsequencerexchangestate_ipc_v2026 nasdaq_equities_completeexchangestateinboundsequencer_ipc_v2026)

# Its book is held in boost::unordered_node_map, which Boost has from 1.82: the headers alone, for every target
# below, as any of them may hold the book.
find_package(Boost 1.82 CONFIG REQUIRED)
link_libraries(Boost::headers)

add_executable(nasdaq_simulator process/main.cpp)
target_include_directories(nasdaq_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})

# Runtime endpoint configuration (config/SimulatorConfiguration.hpp) parses simulator.ini at process start.
find_package(Boost 1.82 CONFIG REQUIRED COMPONENTS program_options)
target_link_libraries(nasdaq_simulator PRIVATE Boost::program_options)

# One thread per component (run/Components.hpp): the gateway, the engine and each feed.
find_package(Threads REQUIRED)
target_link_libraries(nasdaq_simulator PRIVATE Threads::Threads)

# Boost.Test suite over the generated components (matching / wire / session replay / feeds).
# Header-only variant (boost/test/included/unit_test.hpp provides main + framework), so we
# only need the Boost headers on the include path — no unit_test_framework lib to link.
# Boost is found by its own BoostConfig.cmake: CMake's FindBoost module is deprecated (policy CMP0167).
find_package(Boost 1.82 CONFIG REQUIRED)
enable_testing()
add_executable(simulator_tests common/tests/SimulatorTests.cpp)
target_include_directories(simulator_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})
target_link_libraries(simulator_tests PRIVATE Boost::headers Boost::program_options Threads::Threads)
# A relative path to the venue's instruments file is relative to this directory, wherever a component runs.
add_compile_definitions(SIM_EXCHANGE_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME simulator_tests COMMAND simulator_tests)

# The Fix order entry's own suite: its wire and its session.
add_executable(simulator_tests_fix common/tests/FixSimulatorTests.cpp)
target_include_directories(simulator_tests_fix PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})
target_link_libraries(simulator_tests_fix PRIVATE Boost::headers Threads::Threads)
add_test(NAME simulator_tests_fix COMMAND simulator_tests_fix)

# The exchange tests of the venue's engine: the tests its rules were set from, run on the venue in process.
add_executable(exchange_tests
    common/tests/exchange/Fixture.cpp
    common/tests/exchange/EquitiesMatchingEngine1.cpp
    common/tests/exchange/EquitiesMatchingEngine2.cpp
    common/tests/exchange/EquitiesMatchingEngine3.cpp
    common/tests/exchange/EquitiesMatchingEngine4.cpp
    common/tests/exchange/EquitiesMatchingEngine5.cpp
    common/tests/exchange/OuchGateway1.cpp
    common/tests/exchange/OuchGateway2.cpp
    common/tests/exchange/FixGateway1.cpp
    common/tests/exchange/FixGateway2.cpp
    common/tests/exchange/FixGateway3.cpp
    common/tests/exchange/TotalViewFeed.cpp
)
target_include_directories(exchange_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})
target_link_libraries(exchange_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME exchange_tests COMMAND exchange_tests)

# The unit tests of the venue's flows: each outcome of each hop, run on the hop's part alone.
add_executable(flow_tests
    common/tests/flows/Fixture.cpp
    common/tests/flows/Flows1.cpp
    common/tests/flows/Flows2.cpp
    common/tests/flows/Flows3.cpp
    common/tests/flows/Flows4.cpp
    common/tests/flows/Flows5.cpp
    common/tests/flows/Flows6.cpp
    common/tests/flows/Flows7.cpp
    common/tests/flows/Flows8.cpp
    common/tests/flows/Flows9.cpp
)
target_include_directories(flow_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(flow_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME flow_tests COMMAND flow_tests)

# The flow client of the venue: each path of its flows from edge to edge, taken against it running (flow_client.sh).
add_executable(flow_client common/tests/FlowClient.cpp)
target_include_directories(flow_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(flow_client PRIVATE Boost::program_options Threads::Threads)

# The session tests of the venue's parts: each a test of a rule a part's session states, run on the part in process.
add_executable(session_tests common/tests/SessionTests.cpp)
target_include_directories(session_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})
target_link_libraries(session_tests PRIVATE Boost::headers Boost::program_options Threads::Threads)
add_test(NAME session_tests COMMAND session_tests)

# The tests of the links inside a cycle of the single process: listed, and taken off while their reader waits to write.
add_executable(cycle_tests common/tests/CycleTests.cpp)
target_include_directories(cycle_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})
target_link_libraries(cycle_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME cycle_tests COMMAND cycle_tests)

# What decides an order keeps it before it says it: each sequencer killed at each message it says, and started again.
add_executable(kept_tests common/tests/KeptTests.cpp)
target_include_directories(kept_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(kept_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME kept_tests COMMAND kept_tests)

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
target_include_directories(nasdaq_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(nasdaq_system_gatewaymakerbasic system/gateways/gatewaymakerbasic/Main.cpp)
target_include_directories(nasdaq_system_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewaytakerbasic system/gateways/gatewaytakerbasic/Main.cpp)
target_include_directories(nasdaq_system_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayreplay system/gateways/gatewayreplay/Main.cpp)
target_include_directories(nasdaq_system_gatewayreplay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayreplay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayrequests system/gateways/gatewayrequests/Main.cpp)
target_include_directories(nasdaq_system_gatewayrequests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayrequests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewaymakersecond system/gateways/gatewaymakersecond/Main.cpp)
target_include_directories(nasdaq_system_gatewaymakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaymakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewaytakersecond system/gateways/gatewaytakersecond/Main.cpp)
target_include_directories(nasdaq_system_gatewaytakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaytakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayfixmaker system/gateways/gatewayfixmaker/Main.cpp)
target_include_directories(nasdaq_system_gatewayfixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayfixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayfixtaker system/gateways/gatewayfixtaker/Main.cpp)
target_include_directories(nasdaq_system_gatewayfixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayfixtaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayfixmakerorders system/gateways/gatewayfixmakerorders/Main.cpp)
target_include_directories(nasdaq_system_gatewayfixmakerorders PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayfixmakerorders PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayfixtakerorders system/gateways/gatewayfixtakerorders/Main.cpp)
target_include_directories(nasdaq_system_gatewayfixtakerorders PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayfixtakerorders PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_boarda system/boards/a/Main.cpp)
target_include_directories(nasdaq_system_boarda PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_boarda PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_boardb system/boards/b/Main.cpp)
target_include_directories(nasdaq_system_boardb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_boardb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_outbound system/operations/outbound/Main.cpp)
target_include_directories(nasdaq_system_outbound PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_outbound PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_sequencera system/operations/sequencera/Main.cpp)
target_include_directories(nasdaq_system_sequencera PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_sequencera PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_sequencerb system/operations/sequencerb/Main.cpp)
target_include_directories(nasdaq_system_sequencerb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_sequencerb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_store system/operations/store/Main.cpp)
target_include_directories(nasdaq_system_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_store PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_exchangestate system/operations/exchangestate/Main.cpp)
target_include_directories(nasdaq_system_exchangestate PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_exchangestate PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_operations system/operations/control/Main.cpp)
target_include_directories(nasdaq_system_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_totalview system/operations/totalview/Main.cpp)
target_include_directories(nasdaq_system_totalview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_totalview PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_glimpse system/operations/glimpse/Main.cpp)
target_include_directories(nasdaq_system_glimpse PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_glimpse PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_totalviewtcp system/gateways/totalviewtcp/Main.cpp)
target_include_directories(nasdaq_system_totalviewtcp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_totalviewtcp PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_makerbasic system/participants/makerbasic/Main.cpp)
target_include_directories(nasdaq_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_takerbasic system/participants/takerbasic/Main.cpp)
target_include_directories(nasdaq_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_replay system/participants/replay/Main.cpp)
target_include_directories(nasdaq_system_replay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_replay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_requests system/participants/requests/Main.cpp)
target_include_directories(nasdaq_system_requests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_requests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_makersecond system/participants/makersecond/Main.cpp)
target_include_directories(nasdaq_system_makersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_makersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_takersecond system/participants/takersecond/Main.cpp)
target_include_directories(nasdaq_system_takersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_takersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_fixmaker system/participants/fixmaker/Main.cpp)
target_include_directories(nasdaq_system_fixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_fixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_fixtaker system/participants/fixtaker/Main.cpp)
target_include_directories(nasdaq_system_fixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_fixtaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaymakerbasic distributed/gateways/gatewaymakerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaytakerbasic distributed/gateways/gatewaytakerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayreplay distributed/gateways/gatewayreplay/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayreplay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayreplay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayrequests distributed/gateways/gatewayrequests/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayrequests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayrequests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaymakersecond distributed/gateways/gatewaymakersecond/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaymakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaymakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaytakersecond distributed/gateways/gatewaytakersecond/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaytakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaytakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayfixmaker distributed/gateways/gatewayfixmaker/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayfixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayfixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayfixtaker distributed/gateways/gatewayfixtaker/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayfixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayfixtaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayfixmakerorders distributed/gateways/gatewayfixmakerorders/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayfixmakerorders PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayfixmakerorders PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayfixtakerorders distributed/gateways/gatewayfixtakerorders/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayfixtakerorders PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayfixtakerorders PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_boarda distributed/boards/a/Main.cpp)
target_include_directories(nasdaq_distributed_boarda PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_boarda PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_boardb distributed/boards/b/Main.cpp)
target_include_directories(nasdaq_distributed_boardb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_boardb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_outbound distributed/operations/outbound/Main.cpp)
target_include_directories(nasdaq_distributed_outbound PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_outbound PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_sequencera distributed/operations/sequencera/Main.cpp)
target_include_directories(nasdaq_distributed_sequencera PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_sequencera PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_sequencerb distributed/operations/sequencerb/Main.cpp)
target_include_directories(nasdaq_distributed_sequencerb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_sequencerb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_store distributed/operations/store/Main.cpp)
target_include_directories(nasdaq_distributed_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_store PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_exchangestate distributed/operations/exchangestate/Main.cpp)
target_include_directories(nasdaq_distributed_exchangestate PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_exchangestate PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_operations distributed/operations/control/Main.cpp)
target_include_directories(nasdaq_distributed_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_totalview distributed/operations/totalview/Main.cpp)
target_include_directories(nasdaq_distributed_totalview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_totalview PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_glimpse distributed/operations/glimpse/Main.cpp)
target_include_directories(nasdaq_distributed_glimpse PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_glimpse PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_totalviewtcp distributed/gateways/totalviewtcp/Main.cpp)
target_include_directories(nasdaq_distributed_totalviewtcp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_totalviewtcp PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_makerbasic distributed/participants/makerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_takerbasic distributed/participants/takerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_replay distributed/participants/replay/Main.cpp)
target_include_directories(nasdaq_distributed_replay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_replay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_requests distributed/participants/requests/Main.cpp)
target_include_directories(nasdaq_distributed_requests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_requests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_makersecond distributed/participants/makersecond/Main.cpp)
target_include_directories(nasdaq_distributed_makersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_makersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_takersecond distributed/participants/takersecond/Main.cpp)
target_include_directories(nasdaq_distributed_takersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_takersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_fixmaker distributed/participants/fixmaker/Main.cpp)
target_include_directories(nasdaq_distributed_fixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_fixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_fixtaker distributed/participants/fixtaker/Main.cpp)
target_include_directories(nasdaq_distributed_fixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/distributed ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_fixtaker PRIVATE Boost::program_options Threads::Threads)

# The priority check: captures of the venue's feed, each order it showed held in the engine's book, and each execution set beside the order the engine would have traded first.
add_executable(nasdaq_state_check common/state_check/Main.cpp)
target_include_directories(nasdaq_state_check PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})

# The book check: the book the venue's book model states, built from a recording of its feed, held against the engine's own.
add_executable(nasdaq_book common/book/Check.cpp)
target_include_directories(nasdaq_book PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/process ${SIM_INCLUDE_DIRS})

# What the way from a sequencer to its engine costs, over the journal a run kept.
add_executable(nasdaq_timing system/operations/timing/Main.cpp)
target_include_directories(nasdaq_timing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR}/system ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_timing PRIVATE Boost::program_options Threads::Threads)
