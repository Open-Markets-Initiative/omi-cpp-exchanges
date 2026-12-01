# Builds every exchange and replay here, each the standalone project it is, in a build of its own
# where the checks look for it: an exchange in build/<its directory>, a replay in <its directory>/build.
# They are not one build: every exchange defines the same targets (simulator_tests among them), and
# CMake refuses two targets of one name. Configure this with the generator the checks use, or a
# build they already configured is refused for its generator.
cmake_minimum_required(VERSION 3.28)
project(exchanges NONE)

include(ExternalProject)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

ExternalProject_Add(iex_equities_basic
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/iex/equities/basic
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/iex/equities/basic
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(iex_equities_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/iex/equities/open
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/iex/equities/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(iex_equities_session
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/iex/equities/session
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/iex/equities/session
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nse_fo_20260907_basic
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/nse/fo/20260907/basic
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/nse/fo/20260907/basic
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nse_fo_20260907_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/nse/fo/20260907/open
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/nse/fo/20260907/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nse_fo_20260907_session
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/nse/fo/20260907/session
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/nse/fo/20260907/session
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nasdaq_equities_basic
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/nasdaq/equities/basic
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/nasdaq/equities/basic
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_CXX_COMPILER=g++-14
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nasdaq_equities_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/nasdaq/equities/open
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/nasdaq/equities/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_CXX_COMPILER=g++-14
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nasdaq_equities_session
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/nasdaq/equities/session
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/nasdaq/equities/session
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_CXX_COMPILER=g++-14
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(odx_equities_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/odx/equities/open
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/odx/equities/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_CXX_COMPILER=g++-14
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(odx_equities_session
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/odx/equities/session
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/odx/equities/session
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_CXX_COMPILER=g++-14
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(odx_securitytoken_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/odx/securitytoken/open
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/odx/securitytoken/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_CXX_COMPILER=g++-14
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(odx_securitytoken_session
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/odx/securitytoken/session
  BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/odx/securitytoken/session
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_CXX_COMPILER=g++-14
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")
