cmake_minimum_required(VERSION 3.16)
project(sunset_road_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib 4.5 QUIET)
if (NOT raylib_FOUND)
    message(FATAL_ERROR "raylib not found. Install it on macOS with: brew install raylib cmake")
endif()

add_executable(sunset_road src/main.cpp)
target_link_libraries(sunset_road PRIVATE raylib)
