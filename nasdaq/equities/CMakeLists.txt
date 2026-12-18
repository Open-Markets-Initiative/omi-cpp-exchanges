ExternalProject_Add(nasdaq_equities_basic
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/basic
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/nasdaq/equities/basic
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nasdaq_equities_complete
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/complete
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/nasdaq/equities/complete
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nasdaq_equities_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/open
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/nasdaq/equities/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(nasdaq_equities_production
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/production
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/nasdaq/equities/production
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")
