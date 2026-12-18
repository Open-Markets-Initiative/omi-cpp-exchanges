ExternalProject_Add(iex_equities_basic
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/basic
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/iex/equities/basic
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(iex_equities_complete
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/complete
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/iex/equities/complete
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(iex_equities_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/open
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/iex/equities/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(iex_equities_production
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/production
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/iex/equities/production
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")
