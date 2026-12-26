cmake_minimum_required(VERSION 3.20)
project(nakhla_football CXX C)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(raylib QUIET)
if(NOT raylib_FOUND)
  include(FetchContent)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  # A plain download, so players who took the ZIP do not need Git.
  FetchContent_Declare(raylib URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz
    URL_HASH SHA256=df7a13129b1bec9e73a6962efff170beba310ee6eab8f94cd000b7316b4db5ee)
  FetchContent_MakeAvailable(raylib)
endif()

add_executable(nakhla src/main.cpp)
target_link_libraries(nakhla PRIVATE raylib)
if(APPLE)
  target_link_libraries(nakhla PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()

enable_testing()
add_executable(sim_test tests/sim_test.cpp)
target_include_directories(sim_test PRIVATE src)
add_test(NAME sim COMMAND sim_test)
