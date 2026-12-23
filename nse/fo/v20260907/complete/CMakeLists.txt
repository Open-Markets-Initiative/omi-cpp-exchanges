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
add_subdirectory(${NSE_PROTOCOLS}/external/orderentry-nnfdirect/v9.50 protocols/external/orderentry-nnfdirect/v9.50)
add_subdirectory(${NSE_PROTOCOLS}/external/mtbt-tbt/v7.1 protocols/external/mtbt-tbt/v7.1)
add_subdirectory(${NSE_PROTOCOLS}/external/recovery-tbt/v7.1 protocols/external/recovery-tbt/v7.1)
add_subdirectory(${NSE_PROTOCOLS}/external/snapshot-tbt/v7.1 protocols/external/snapshot-tbt/v7.1)
add_subdirectory(${NSE_PROTOCOLS}/internal/matchingengine-ipc/v2026.session protocols/internal/matchingengine-ipc/v2026.session)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-nnfgatewayinboundsequencer-ipc/v2026 protocols/internal/complete-nnfgatewayinboundsequencer-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-nnfdirectgatewayinboundsequencer-ipc/v2026 protocols/internal/complete-nnfdirectgatewayinboundsequencer-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-tradingdayinboundsequencer-ipc/v2026 protocols/internal/complete-tradingdayinboundsequencer-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-marketoperationsinboundsequencer-ipc/v2026 protocols/internal/complete-marketoperationsinboundsequencer-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-marketoperationstradingday-ipc/v2026 protocols/internal/complete-marketoperationstradingday-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-tradingdaymarketoperations-ipc/v2026 protocols/internal/complete-tradingdaymarketoperations-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-inboundsequencermatchingengine-ipc/v2026 protocols/internal/complete-inboundsequencermatchingengine-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-matchingenginennfgateway-ipc/v2026 protocols/internal/complete-matchingenginennfgateway-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-matchingenginennfdirectgateway-ipc/v2026 protocols/internal/complete-matchingenginennfdirectgateway-ipc/v2026)
add_subdirectory(${NSE_PROTOCOLS}/internal/complete-matchingenginemtbtfeed-ipc/v2026 protocols/internal/complete-matchingenginemtbtfeed-ipc/v2026)
link_libraries(nse_fo_v20260907_orderentry_nnf_v9_50 nse_fo_v20260907_orderentry_nnfdirect_v9_50 nse_fo_v20260907_mtbt_tbt_v7_1 nse_fo_v20260907_recovery_tbt_v7_1 nse_fo_v20260907_snapshot_tbt_v7_1 nse_fo_v20260907_matchingengine_ipc_v2026_session nse_fo_v20260907_complete_nnfgatewayinboundsequencer_ipc_v2026 nse_fo_v20260907_complete_nnfdirectgatewayinboundsequencer_ipc_v2026 nse_fo_v20260907_complete_tradingdayinboundsequencer_ipc_v2026 nse_fo_v20260907_complete_marketoperationsinboundsequencer_ipc_v2026 nse_fo_v20260907_complete_marketoperationstradingday_ipc_v2026 nse_fo_v20260907_complete_tradingdaymarketoperations_ipc_v2026 nse_fo_v20260907_complete_inboundsequencermatchingengine_ipc_v2026 nse_fo_v20260907_complete_matchingenginennfgateway_ipc_v2026 nse_fo_v20260907_complete_matchingenginennfdirectgateway_ipc_v2026 nse_fo_v20260907_complete_matchingenginemtbtfeed_ipc_v2026)

# Its order entry seals each message (Envelope.hpp): Md5 and Aes 256 Gcm from OpenSSL's libcrypto,
# linked for every target below, as any of them may hold the session.
# Its gateway router listens over Tls (net/Tls.hpp): OpenSSL's libssl, linked for every target below,
# as any of them may hold the gateway.
find_package(OpenSSL REQUIRED)
link_libraries(OpenSSL::Crypto OpenSSL::SSL)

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

# The exchange tests of the venue's engine: the tests its rules were set from, run on the venue in process.
add_executable(exchange_tests
    common/tests/exchange/Fixture.cpp
    common/tests/exchange/FuturesAndOptionsMatchingEngine1.cpp
    common/tests/exchange/FuturesAndOptionsMatchingEngine2.cpp
    common/tests/exchange/FuturesAndOptionsMatchingEngine3.cpp
    common/tests/exchange/FuturesAndOptionsMatchingEngine4.cpp
    common/tests/exchange/FuturesAndOptionsMatchingEngine5.cpp
    common/tests/exchange/FuturesAndOptionsMatchingEngine6.cpp
)
target_include_directories(exchange_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(exchange_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME exchange_tests COMMAND exchange_tests)

# The tests of the links inside a cycle of the single process: listed, and taken off while their reader waits to write.
add_executable(cycle_tests common/tests/CycleTests.cpp)
target_include_directories(cycle_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(cycle_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME cycle_tests COMMAND cycle_tests)

# What decides an order keeps it before it says it: each sequencer killed at each message it says, and started again.
add_executable(kept_tests common/tests/KeptTests.cpp)
target_include_directories(kept_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(kept_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME kept_tests COMMAND kept_tests)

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

add_executable(nse_system_gatewaynnfdirect system/gateways/gatewaynnfdirect/Main.cpp)
target_include_directories(nse_system_gatewaynnfdirect PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_gatewaynnfdirect PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_engine system/boards/engine/Main.cpp)
target_include_directories(nse_system_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_sequencer system/operations/sequencer/Main.cpp)
target_include_directories(nse_system_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_operations system/operations/control/Main.cpp)
target_include_directories(nse_system_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_scheduler system/operations/scheduler/Main.cpp)
target_include_directories(nse_system_scheduler PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_scheduler PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_mtbt system/operations/mtbt/Main.cpp)
target_include_directories(nse_system_mtbt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_mtbt PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_recovery system/operations/recovery/Main.cpp)
target_include_directories(nse_system_recovery PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_recovery PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_snapshot system/operations/snapshot/Main.cpp)
target_include_directories(nse_system_snapshot PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_snapshot PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_makerbasic system/participants/makerbasic/Main.cpp)
target_include_directories(nse_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_takerbasic system/participants/takerbasic/Main.cpp)
target_include_directories(nse_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_directmaker system/participants/directmaker/Main.cpp)
target_include_directories(nse_system_directmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_directmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_gateway distributed/gateways/gateway/Main.cpp)
target_include_directories(nse_distributed_gateway PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_gateway PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_gatewaynnfdirect distributed/gateways/gatewaynnfdirect/Main.cpp)
target_include_directories(nse_distributed_gatewaynnfdirect PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_gatewaynnfdirect PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_engine distributed/boards/engine/Main.cpp)
target_include_directories(nse_distributed_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_sequencer distributed/operations/sequencer/Main.cpp)
target_include_directories(nse_distributed_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_operations distributed/operations/control/Main.cpp)
target_include_directories(nse_distributed_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_scheduler distributed/operations/scheduler/Main.cpp)
target_include_directories(nse_distributed_scheduler PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_scheduler PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_mtbt distributed/operations/mtbt/Main.cpp)
target_include_directories(nse_distributed_mtbt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_mtbt PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_recovery distributed/operations/recovery/Main.cpp)
target_include_directories(nse_distributed_recovery PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_recovery PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_snapshot distributed/operations/snapshot/Main.cpp)
target_include_directories(nse_distributed_snapshot PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_snapshot PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_makerbasic distributed/participants/makerbasic/Main.cpp)
target_include_directories(nse_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_takerbasic distributed/participants/takerbasic/Main.cpp)
target_include_directories(nse_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_directmaker distributed/participants/directmaker/Main.cpp)
target_include_directories(nse_distributed_directmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_directmaker PRIVATE Boost::program_options Threads::Threads)

# What the way from a sequencer to its engine costs, over the journal a run kept.
add_executable(nse_timing system/operations/timing/Main.cpp)
target_include_directories(nse_timing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_timing PRIVATE Boost::program_options Threads::Threads)
