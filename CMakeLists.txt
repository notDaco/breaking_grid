cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_COMPILER clang++)

project(breaking_grid LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(breaking_grid breaking_grid_common/main.cpp)

add_subdirectory(gridMap)
add_subdirectory(pathPlanningAlgo)

target_include_directories(breaking_grid PRIVATE breaking_grid_common)