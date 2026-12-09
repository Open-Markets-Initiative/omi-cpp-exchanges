cmake_minimum_required(VERSION 3.28)
project(iex_simulator CXX)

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

add_executable(iex_simulator process/main.cpp)
target_include_directories(iex_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})

# Runtime endpoint configuration (config/SimulatorConfiguration.hpp) parses simulator.ini at process start.
find_package(Boost CONFIG REQUIRED COMPONENTS program_options)
target_link_libraries(iex_simulator PRIVATE Boost::program_options)

# One thread per component (run/Components.hpp): the gateway, the engine and each feed.
find_package(Threads REQUIRED)
target_link_libraries(iex_simulator PRIVATE Threads::Threads)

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

# The exchange tests of the venue's engine: the tests its rules were set from, run on the venue in process.
add_executable(exchange_tests common/tests/ExchangeTests.cpp)
target_include_directories(exchange_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(exchange_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME exchange_tests COMMAND exchange_tests)

# The per-component version (system/): every component is its own process, and the links between
# them are rings in shared memory rather than queues in one process's own. The rings have to exist
# before any component attaches - the links are a cycle, so there is no start order that would let
# each component make its own - which is what this binary is for.
add_executable(iex_rings system/rings/Main.cpp)
target_include_directories(iex_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(iex_system_gatewaymakerbasic system/gatewaymakerbasic/Main.cpp)
target_include_directories(iex_system_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_gatewaytakerbasic system/gatewaytakerbasic/Main.cpp)
target_include_directories(iex_system_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_engine system/engine/Main.cpp)
target_include_directories(iex_system_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_sequencer system/sequencer/Main.cpp)
target_include_directories(iex_system_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_store system/store/Main.cpp)
target_include_directories(iex_system_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_store PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_operations system/operations/Main.cpp)
target_include_directories(iex_system_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_listing system/listing/Main.cpp)
target_include_directories(iex_system_listing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_listing PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_tops system/tops/Main.cpp)
target_include_directories(iex_system_tops PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_tops PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deep system/deep/Main.cpp)
target_include_directories(iex_system_deep PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deep PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepplus system/deepplus/Main.cpp)
target_include_directories(iex_system_deepplus PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepplus PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_topssnap system/topssnap/Main.cpp)
target_include_directories(iex_system_topssnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_topssnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepsnap system/deepsnap/Main.cpp)
target_include_directories(iex_system_deepsnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepsnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepplussnap system/deepplussnap/Main.cpp)
target_include_directories(iex_system_deepplussnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepplussnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepgapfill system/deepgapfill/Main.cpp)
target_include_directories(iex_system_deepgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_topsgapfill system/topsgapfill/Main.cpp)
target_include_directories(iex_system_topsgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_topsgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_deepplusgapfill system/deepplusgapfill/Main.cpp)
target_include_directories(iex_system_deepplusgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_deepplusgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_makerbasic system/makerbasic/Main.cpp)
target_include_directories(iex_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_system_takerbasic system/takerbasic/Main.cpp)
target_include_directories(iex_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_gatewaymakerbasic distributed/gatewaymakerbasic/Main.cpp)
target_include_directories(iex_distributed_gatewaymakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_gatewaymakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_gatewaytakerbasic distributed/gatewaytakerbasic/Main.cpp)
target_include_directories(iex_distributed_gatewaytakerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_gatewaytakerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_engine distributed/engine/Main.cpp)
target_include_directories(iex_distributed_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_sequencer distributed/sequencer/Main.cpp)
target_include_directories(iex_distributed_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_store distributed/store/Main.cpp)
target_include_directories(iex_distributed_store PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_store PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_operations distributed/operations/Main.cpp)
target_include_directories(iex_distributed_operations PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_operations PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_listing distributed/listing/Main.cpp)
target_include_directories(iex_distributed_listing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_listing PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_tops distributed/tops/Main.cpp)
target_include_directories(iex_distributed_tops PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_tops PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deep distributed/deep/Main.cpp)
target_include_directories(iex_distributed_deep PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deep PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepplus distributed/deepplus/Main.cpp)
target_include_directories(iex_distributed_deepplus PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepplus PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_topssnap distributed/topssnap/Main.cpp)
target_include_directories(iex_distributed_topssnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_topssnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepsnap distributed/deepsnap/Main.cpp)
target_include_directories(iex_distributed_deepsnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepsnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepplussnap distributed/deepplussnap/Main.cpp)
target_include_directories(iex_distributed_deepplussnap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepplussnap PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepgapfill distributed/deepgapfill/Main.cpp)
target_include_directories(iex_distributed_deepgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_topsgapfill distributed/topsgapfill/Main.cpp)
target_include_directories(iex_distributed_topsgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_topsgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_deepplusgapfill distributed/deepplusgapfill/Main.cpp)
target_include_directories(iex_distributed_deepplusgapfill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_deepplusgapfill PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_makerbasic distributed/makerbasic/Main.cpp)
target_include_directories(iex_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(iex_distributed_takerbasic distributed/takerbasic/Main.cpp)
target_include_directories(iex_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(iex_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)
