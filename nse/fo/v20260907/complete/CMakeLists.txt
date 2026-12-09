cmake_minimum_required(VERSION 3.28)
project(nse_simulator CXX)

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
add_executable(exchange_tests common/tests/ExchangeTests.cpp)
target_include_directories(exchange_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(exchange_tests PRIVATE Boost::headers Threads::Threads)
add_test(NAME exchange_tests COMMAND exchange_tests)

# The per-component version (system/): every component is its own process, and the links between
# them are rings in shared memory rather than queues in one process's own. The rings have to exist
# before any component attaches - the links are a cycle, so there is no start order that would let
# each component make its own - which is what this binary is for.
add_executable(nse_rings system/rings/Main.cpp)
target_include_directories(nse_rings PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_rings PRIVATE Threads::Threads)


# A target per component, from the venue's own list - naming them here as well is how one gets
# left out, which is what happened to the recovery services.

add_executable(nse_system_gateway system/gateway/Main.cpp)
target_include_directories(nse_system_gateway PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_gateway PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_gatewaynnfdirect system/gatewaynnfdirect/Main.cpp)
target_include_directories(nse_system_gatewaynnfdirect PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_gatewaynnfdirect PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_engine system/engine/Main.cpp)
target_include_directories(nse_system_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_sequencer system/sequencer/Main.cpp)
target_include_directories(nse_system_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_day system/day/Main.cpp)
target_include_directories(nse_system_day PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_day PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_mtbt system/mtbt/Main.cpp)
target_include_directories(nse_system_mtbt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_mtbt PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_recovery system/recovery/Main.cpp)
target_include_directories(nse_system_recovery PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_recovery PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_snapshot system/snapshot/Main.cpp)
target_include_directories(nse_system_snapshot PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_snapshot PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_makerbasic system/makerbasic/Main.cpp)
target_include_directories(nse_system_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_takerbasic system/takerbasic/Main.cpp)
target_include_directories(nse_system_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_system_directmaker system/directmaker/Main.cpp)
target_include_directories(nse_system_directmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_system_directmaker PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_gateway distributed/gateway/Main.cpp)
target_include_directories(nse_distributed_gateway PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_gateway PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_gatewaynnfdirect distributed/gatewaynnfdirect/Main.cpp)
target_include_directories(nse_distributed_gatewaynnfdirect PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_gatewaynnfdirect PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_engine distributed/engine/Main.cpp)
target_include_directories(nse_distributed_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_engine PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_sequencer distributed/sequencer/Main.cpp)
target_include_directories(nse_distributed_sequencer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_sequencer PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_day distributed/day/Main.cpp)
target_include_directories(nse_distributed_day PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_day PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_mtbt distributed/mtbt/Main.cpp)
target_include_directories(nse_distributed_mtbt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_mtbt PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_recovery distributed/recovery/Main.cpp)
target_include_directories(nse_distributed_recovery PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_recovery PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_snapshot distributed/snapshot/Main.cpp)
target_include_directories(nse_distributed_snapshot PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_snapshot PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_makerbasic distributed/makerbasic/Main.cpp)
target_include_directories(nse_distributed_makerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_makerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_takerbasic distributed/takerbasic/Main.cpp)
target_include_directories(nse_distributed_takerbasic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_takerbasic PRIVATE Boost::program_options Threads::Threads)

add_executable(nse_distributed_directmaker distributed/directmaker/Main.cpp)
target_include_directories(nse_distributed_directmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common ${SIM_INCLUDE_DIRS})
target_link_libraries(nse_distributed_directmaker PRIVATE Boost::program_options Threads::Threads)
