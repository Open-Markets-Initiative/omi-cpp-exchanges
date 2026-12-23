cmake_minimum_required(VERSION 3.28)
project(iex_simulator CXX)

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
set(IEX_PROTOCOLS ${CMAKE_CURRENT_SOURCE_DIR}/../protocols CACHE PATH "The iex protocols")
add_subdirectory(${IEX_PROTOCOLS}/external/orderentry-fix/v3.12 protocols/external/orderentry-fix/v3.12)
add_subdirectory(${IEX_PROTOCOLS}/external/tops-iextp/v1.66 protocols/external/tops-iextp/v1.66)
add_subdirectory(${IEX_PROTOCOLS}/external/deep-iextp/v1.08 protocols/external/deep-iextp/v1.08)
add_subdirectory(${IEX_PROTOCOLS}/external/deepplus-iextp/v1.05 protocols/external/deepplus-iextp/v1.05)
add_subdirectory(${IEX_PROTOCOLS}/external/deep-snap/v1.6 protocols/external/deep-snap/v1.6)
add_subdirectory(${IEX_PROTOCOLS}/external/tops-snap/v1.6 protocols/external/tops-snap/v1.6)
add_subdirectory(${IEX_PROTOCOLS}/external/deepplus-snap/v1.06 protocols/external/deepplus-snap/v1.06)
add_subdirectory(${IEX_PROTOCOLS}/external/iextpgapfill-tcp/v1.26 protocols/external/iextpgapfill-tcp/v1.26)
add_subdirectory(${IEX_PROTOCOLS}/internal/matchingengine-ipc/v2026 protocols/internal/matchingengine-ipc/v2026)
link_libraries(iex_equities_orderentry_fix_v3_12 iex_equities_tops_iextp_v1_66 iex_equities_deep_iextp_v1_08 iex_equities_deepplus_iextp_v1_05 iex_equities_deep_snap_v1_6 iex_equities_tops_snap_v1_6 iex_equities_deepplus_snap_v1_06 iex_equities_iextpgapfill_tcp_v1_26 iex_equities_matchingengine_ipc_v2026)

# Its book is held in boost::unordered_node_map, which Boost has from 1.82: the headers alone, for every target
# below, as any of them may hold the book.
find_package(Boost 1.82 CONFIG REQUIRED)
link_libraries(Boost::headers)

add_executable(iex_simulator process/main.cpp)
target_include_directories(iex_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})

# Runtime endpoint configuration (config/SimulatorConfiguration.hpp) parses simulator.ini at process start.
find_package(Boost 1.82 CONFIG REQUIRED COMPONENTS program_options)
target_link_libraries(iex_simulator PRIVATE Boost::program_options)

# One thread per component (run/Components.hpp): the gateway, the engine and each feed.
find_package(Threads REQUIRED)
target_link_libraries(iex_simulator PRIVATE Threads::Threads)

# Boost.Test suite over the generated components (matching / wire / session replay / feeds).
# Header-only variant (boost/test/included/unit_test.hpp provides main + framework), so we
# only need the Boost headers on the include path — no unit_test_framework lib to link.
# Boost is found by its own BoostConfig.cmake: CMake's FindBoost module is deprecated (policy CMP0167).
find_package(Boost 1.82 CONFIG REQUIRED)
enable_testing()
add_executable(simulator_tests common/tests/SimulatorTests.cpp)
target_include_directories(simulator_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(simulator_tests PRIVATE Boost::headers Boost::program_options Threads::Threads)
# A relative path to the venue's instruments file is relative to this directory, wherever a component runs.
add_compile_definitions(SIM_EXCHANGE_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME simulator_tests COMMAND simulator_tests)

# The exchange tests of the venue's engine: the tests its rules were set from, run on the venue in process.
add_executable(exchange_tests
    common/tests/exchange/Fixture.cpp
    common/tests/exchange/EquitiesMatchingEngine1.cpp
    common/tests/exchange/EquitiesMatchingEngine2.cpp
    common/tests/exchange/EquitiesMatchingEngine3.cpp
    common/tests/exchange/EquitiesMatchingEngine4.cpp
    common/tests/exchange/EquitiesMatchingEngine5.cpp
    common/tests/exchange/EquitiesMatchingEngine6.cpp
    common/tests/exchange/FixGateway1.cpp
    common/tests/exchange/FixGateway2.cpp
    common/tests/exchange/FixGateway3.cpp
    common/tests/exchange/TopsFeed.cpp
    common/tests/exchange/DeepFeed.cpp
)
target_include_directories(exchange_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(exchange_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME exchange_tests COMMAND exchange_tests)

# The session tests of the venue's parts: each a test of a rule a part's session states, run on the part in process.
add_executable(session_tests common/tests/SessionTests.cpp)
target_include_directories(session_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(session_tests PRIVATE Boost::headers Boost::program_options Threads::Threads)
add_test(NAME session_tests COMMAND session_tests)

# The tests of the links inside a cycle of the single process: listed, and taken off while their reader waits to write.
add_executable(cycle_tests common/tests/CycleTests.cpp)
target_include_directories(cycle_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cycle_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME cycle_tests COMMAND cycle_tests)

# The startup run of the single process, as it is shipped: it has to end within its time with its report, settle, and -
# where the venue's traders pair a maker with a taker - trade. A component left unstarted hangs it, which only this would see.
add_test(NAME startup_run COMMAND iex_simulator --config ${CMAKE_CURRENT_SOURCE_DIR}/simulator.ini)
set_tests_properties(startup_run PROPERTIES TIMEOUT 120
    PASS_REGULAR_EXPRESSION "iex-simulator: [0-9]+ trades matched"
    FAIL_REGULAR_EXPRESSION "did not settle;iex-simulator: 0 trades matched")

# The per-component version (system/): every component is its own process, and the links between
# them are rings in shared memory rather than queues in one process's own. The rings have to exist
# before any component attaches - the links are a cycle, so there is no start order that would let
# each component make its own - which is what this binary is for.
add_executable(iex_rings system/operations/rings/Main.cpp)
target_include_directories(iex_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(iex_system_gatewaymakerbasic system/gateways/gatewaymakerbasic/Main.cpp)
target_include_directories(iex_system_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_gatewaytakerbasic system/gateways/gatewaytakerbasic/Main.cpp)
target_include_directories(iex_system_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_engine system/boards/engine/Main.cpp)
target_include_directories(iex_system_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_sequencer system/operations/sequencer/Main.cpp)
target_include_directories(iex_system_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_store system/operations/store/Main.cpp)
target_include_directories(iex_system_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_store PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_exchangestate system/operations/exchangestate/Main.cpp)
target_include_directories(iex_system_exchangestate PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_exchangestate PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_operations system/operations/control/Main.cpp)
target_include_directories(iex_system_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_listing system/operations/listing/Main.cpp)
target_include_directories(iex_system_listing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_listing PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_tops system/operations/tops/Main.cpp)
target_include_directories(iex_system_tops PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_tops PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deep system/operations/deep/Main.cpp)
target_include_directories(iex_system_deep PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deep PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepplus system/operations/deepplus/Main.cpp)
target_include_directories(iex_system_deepplus PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepplus PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_topssnap system/operations/topssnap/Main.cpp)
target_include_directories(iex_system_topssnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_topssnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepsnap system/operations/deepsnap/Main.cpp)
target_include_directories(iex_system_deepsnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepsnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepplussnap system/operations/deepplussnap/Main.cpp)
target_include_directories(iex_system_deepplussnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepplussnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepgapfill system/operations/deepgapfill/Main.cpp)
target_include_directories(iex_system_deepgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_topsgapfill system/operations/topsgapfill/Main.cpp)
target_include_directories(iex_system_topsgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_topsgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepplusgapfill system/operations/deepplusgapfill/Main.cpp)
target_include_directories(iex_system_deepplusgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepplusgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_makerbasic system/participants/makerbasic/Main.cpp)
target_include_directories(iex_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_takerbasic system/participants/takerbasic/Main.cpp)
target_include_directories(iex_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_gatewaymakerbasic distributed/gateways/gatewaymakerbasic/Main.cpp)
target_include_directories(iex_distributed_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_gatewaytakerbasic distributed/gateways/gatewaytakerbasic/Main.cpp)
target_include_directories(iex_distributed_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_engine distributed/boards/engine/Main.cpp)
target_include_directories(iex_distributed_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_sequencer distributed/operations/sequencer/Main.cpp)
target_include_directories(iex_distributed_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_store distributed/operations/store/Main.cpp)
target_include_directories(iex_distributed_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_store PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_exchangestate distributed/operations/exchangestate/Main.cpp)
target_include_directories(iex_distributed_exchangestate PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_exchangestate PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_operations distributed/operations/control/Main.cpp)
target_include_directories(iex_distributed_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_listing distributed/operations/listing/Main.cpp)
target_include_directories(iex_distributed_listing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_listing PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_tops distributed/operations/tops/Main.cpp)
target_include_directories(iex_distributed_tops PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_tops PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deep distributed/operations/deep/Main.cpp)
target_include_directories(iex_distributed_deep PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deep PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepplus distributed/operations/deepplus/Main.cpp)
target_include_directories(iex_distributed_deepplus PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepplus PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_topssnap distributed/operations/topssnap/Main.cpp)
target_include_directories(iex_distributed_topssnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_topssnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepsnap distributed/operations/deepsnap/Main.cpp)
target_include_directories(iex_distributed_deepsnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepsnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepplussnap distributed/operations/deepplussnap/Main.cpp)
target_include_directories(iex_distributed_deepplussnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepplussnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepgapfill distributed/operations/deepgapfill/Main.cpp)
target_include_directories(iex_distributed_deepgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_topsgapfill distributed/operations/topsgapfill/Main.cpp)
target_include_directories(iex_distributed_topsgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_topsgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepplusgapfill distributed/operations/deepplusgapfill/Main.cpp)
target_include_directories(iex_distributed_deepplusgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepplusgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_makerbasic distributed/participants/makerbasic/Main.cpp)
target_include_directories(iex_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_takerbasic distributed/participants/takerbasic/Main.cpp)
target_include_directories(iex_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)
