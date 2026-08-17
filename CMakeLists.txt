cmake_minimum_required(VERSION 3.15)

project(
    CppPrimerPlus
    VERSION 1.0.0
    DESCRIPTION "C++ Primer Plus Practice Projects"
    LANGUAGES CXX
)

# set c++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # don't use extension builder for keeping moveable

# set output directory for executables
set(EXECUTABLE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/execute_files)

# set optimization options
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra" CACHE STRING "Debug mode flags")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG" CACHE STRING "Release mode flags")

# add_subdirectory(Chapter_01)
add_subdirectory(Chapter_02)
add_subdirectory(Chapter_03)
add_subdirectory(Chapter_04)
add_subdirectory(Chapter_05)
add_subdirectory(Chapter_06)
add_subdirectory(Chapter_07)
add_subdirectory(Chapter_08)
add_subdirectory(Chapter_09)
add_subdirectory(Chapter_10)
add_subdirectory(Chapter_11)
add_subdirectory(Chapter_12)
add_subdirectory(Chapter_13)
add_subdirectory(Chapter_14)
add_subdirectory(Chapter_15)
add_subdirectory(Chapter_16)
add_subdirectory(Chapter_17)
add_subdirectory(Chapter_18)
