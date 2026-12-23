cmake_minimum_required(VERSION 3.28)
project(exchanges NONE)

include(ExternalProject)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_subdirectory(cme)

add_subdirectory(iex)

add_subdirectory(lseg)

add_subdirectory(nasdaq)

add_subdirectory(nse)

add_subdirectory(odx)
