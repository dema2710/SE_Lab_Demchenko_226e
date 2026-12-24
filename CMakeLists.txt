cmake_minimum_required(VERSION 4.3)
project(HPI_Lab2_Melnyk)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main console application
add_executable(HPI_Lab2_Melnyk main.cpp calculator.cpp calculator.h)

# GoogleTest unit testing (Lab 5)
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(Lab5_Tests tests.cpp calculator.cpp calculator.h)
target_link_libraries(Lab5_Tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(Lab5_Tests)