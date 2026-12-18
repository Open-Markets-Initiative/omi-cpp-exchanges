ExternalProject_Add(odx_securitytoken_complete
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/complete
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/odx/securitytoken/complete
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")

ExternalProject_Add(odx_securitytoken_open
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/open
  BINARY_DIR ${CMAKE_SOURCE_DIR}/build/odx/securitytoken/open
  CMAKE_ARGS -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
  BUILD_ALWAYS ON
  INSTALL_COMMAND "")
