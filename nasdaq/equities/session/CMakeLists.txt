cmake_minimum_required(VERSION 3.28)
project(nasdaq_simulator CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

add_executable(nasdaq_simulator process/main.cpp)
target_include_directories(nasdaq_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})

# Runtime endpoint configuration (config/SimulatorConfiguration.hpp) parses simulator.ini at process start.
find_package(Boost REQUIRED COMPONENTS program_options)
target_link_libraries(nasdaq_simulator PRIVATE Boost::program_options)

# One thread per component (run/Components.hpp): the gateway, the engine and each feed.
find_package(Threads REQUIRED)
target_link_libraries(nasdaq_simulator PRIVATE Threads::Threads)

# Boost.Test suite over the generated components (matching / wire / session replay / feeds).
# Header-only variant (boost/test/included/unit_test.hpp provides main + framework), so we
# only need the Boost headers on the include path — no unit_test_framework lib to link.
find_package(Boost REQUIRED)
enable_testing()
add_executable(simulator_tests common/tests/SimulatorTests.cpp)
target_include_directories(simulator_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(simulator_tests PRIVATE Boost::headers Boost::program_options Threads::Threads)
# A relative path to the venue's instruments file is relative to this directory, wherever a component runs.
add_compile_definitions(SIM_EXCHANGE_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME simulator_tests COMMAND simulator_tests)

# The Fix order entry's own suite: its wire and its session.
add_executable(simulator_tests_fix common/tests/FixSimulatorTests.cpp)
target_include_directories(simulator_tests_fix PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(simulator_tests_fix PRIVATE Boost::headers Threads::Threads)
add_test(NAME simulator_tests_fix COMMAND simulator_tests_fix)

# The exchange tests of the venue's engine: the tests its rules were set from, run on the venue in process.
add_executable(exchange_tests common/tests/ExchangeTests.cpp)
target_include_directories(exchange_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(exchange_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME exchange_tests COMMAND exchange_tests)

# The per-component version (system/): every component is its own process, and the links between
# them are rings in shared memory rather than queues in one process's own. The rings have to exist
# before any component attaches - the links are a cycle, so there is no start order that would let
# each component make its own - which is what this binary is for.
add_executable(nasdaq_rings system/rings/Main.cpp)
target_include_directories(nasdaq_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(nasdaq_system_gatewaymakerbasic system/gatewaymakerbasic/Main.cpp)
target_include_directories(nasdaq_system_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewaytakerbasic system/gatewaytakerbasic/Main.cpp)
target_include_directories(nasdaq_system_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayreplay system/gatewayreplay/Main.cpp)
target_include_directories(nasdaq_system_gatewayreplay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayreplay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayrequests system/gatewayrequests/Main.cpp)
target_include_directories(nasdaq_system_gatewayrequests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayrequests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewaymakersecond system/gatewaymakersecond/Main.cpp)
target_include_directories(nasdaq_system_gatewaymakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaymakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewaytakersecond system/gatewaytakersecond/Main.cpp)
target_include_directories(nasdaq_system_gatewaytakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewaytakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayfixmaker system/gatewayfixmaker/Main.cpp)
target_include_directories(nasdaq_system_gatewayfixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayfixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_gatewayfixtaker system/gatewayfixtaker/Main.cpp)
target_include_directories(nasdaq_system_gatewayfixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_gatewayfixtaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_enginea system/enginea/Main.cpp)
target_include_directories(nasdaq_system_enginea PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_enginea PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_engineb system/engineb/Main.cpp)
target_include_directories(nasdaq_system_engineb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_engineb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_outbound system/outbound/Main.cpp)
target_include_directories(nasdaq_system_outbound PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_outbound PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_sequencera system/sequencera/Main.cpp)
target_include_directories(nasdaq_system_sequencera PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_sequencera PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_sequencerb system/sequencerb/Main.cpp)
target_include_directories(nasdaq_system_sequencerb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_sequencerb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_store system/store/Main.cpp)
target_include_directories(nasdaq_system_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_store PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_day system/day/Main.cpp)
target_include_directories(nasdaq_system_day PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_day PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_totalview system/totalview/Main.cpp)
target_include_directories(nasdaq_system_totalview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_totalview PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_glimpse system/glimpse/Main.cpp)
target_include_directories(nasdaq_system_glimpse PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_glimpse PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_totalviewtcp system/totalviewtcp/Main.cpp)
target_include_directories(nasdaq_system_totalviewtcp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_totalviewtcp PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_makerbasic system/makerbasic/Main.cpp)
target_include_directories(nasdaq_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_takerbasic system/takerbasic/Main.cpp)
target_include_directories(nasdaq_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_replay system/replay/Main.cpp)
target_include_directories(nasdaq_system_replay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_replay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_requests system/requests/Main.cpp)
target_include_directories(nasdaq_system_requests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_requests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_makersecond system/makersecond/Main.cpp)
target_include_directories(nasdaq_system_makersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_makersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_takersecond system/takersecond/Main.cpp)
target_include_directories(nasdaq_system_takersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_takersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_fixmaker system/fixmaker/Main.cpp)
target_include_directories(nasdaq_system_fixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_fixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_system_fixtaker system/fixtaker/Main.cpp)
target_include_directories(nasdaq_system_fixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_system_fixtaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaymakerbasic distributed/gatewaymakerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaytakerbasic distributed/gatewaytakerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayreplay distributed/gatewayreplay/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayreplay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayreplay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayrequests distributed/gatewayrequests/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayrequests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayrequests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaymakersecond distributed/gatewaymakersecond/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaymakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaymakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewaytakersecond distributed/gatewaytakersecond/Main.cpp)
target_include_directories(nasdaq_distributed_gatewaytakersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewaytakersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayfixmaker distributed/gatewayfixmaker/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayfixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayfixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_gatewayfixtaker distributed/gatewayfixtaker/Main.cpp)
target_include_directories(nasdaq_distributed_gatewayfixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_gatewayfixtaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_enginea distributed/enginea/Main.cpp)
target_include_directories(nasdaq_distributed_enginea PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_enginea PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_engineb distributed/engineb/Main.cpp)
target_include_directories(nasdaq_distributed_engineb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_engineb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_outbound distributed/outbound/Main.cpp)
target_include_directories(nasdaq_distributed_outbound PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_outbound PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_sequencera distributed/sequencera/Main.cpp)
target_include_directories(nasdaq_distributed_sequencera PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_sequencera PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_sequencerb distributed/sequencerb/Main.cpp)
target_include_directories(nasdaq_distributed_sequencerb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_sequencerb PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_store distributed/store/Main.cpp)
target_include_directories(nasdaq_distributed_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_store PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_day distributed/day/Main.cpp)
target_include_directories(nasdaq_distributed_day PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_day PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_totalview distributed/totalview/Main.cpp)
target_include_directories(nasdaq_distributed_totalview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_totalview PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_glimpse distributed/glimpse/Main.cpp)
target_include_directories(nasdaq_distributed_glimpse PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_glimpse PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_totalviewtcp distributed/totalviewtcp/Main.cpp)
target_include_directories(nasdaq_distributed_totalviewtcp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_totalviewtcp PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_makerbasic distributed/makerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_takerbasic distributed/takerbasic/Main.cpp)
target_include_directories(nasdaq_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_replay distributed/replay/Main.cpp)
target_include_directories(nasdaq_distributed_replay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_replay PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_requests distributed/requests/Main.cpp)
target_include_directories(nasdaq_distributed_requests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_requests PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_makersecond distributed/makersecond/Main.cpp)
target_include_directories(nasdaq_distributed_makersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_makersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_takersecond distributed/takersecond/Main.cpp)
target_include_directories(nasdaq_distributed_takersecond PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_takersecond PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_fixmaker distributed/fixmaker/Main.cpp)
target_include_directories(nasdaq_distributed_fixmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_fixmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nasdaq_distributed_fixtaker distributed/fixtaker/Main.cpp)
target_include_directories(nasdaq_distributed_fixtaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nasdaq_distributed_fixtaker PRIVATE Boost::program_options Threads::Threads)

# The priority check: captures of the venue's feed, each order it showed held in the engine's book, and each execution set beside the order the engine would have traded first.
add_executable(nasdaq_state_check common/state_check/Main.cpp)
target_include_directories(nasdaq_state_check PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})

# The book check: the book the venue's book model states, built from a recording of its feed, held against the engine's own.
add_executable(nasdaq_book common/book/Check.cpp)
target_include_directories(nasdaq_book PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
