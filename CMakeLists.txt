cmake_minimum_required(VERSION 3.16)

project(tinyinfer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
enable_testing()

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

FetchContent_MakeAvailable(googletest)

add_library(tinyinfer
    src/matrix.cpp
)

target_include_directories(tinyinfer
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(tinyinfer PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_executable(matrix_tests
    tests/matrix_tests.cpp
)

target_link_libraries(matrix_tests
    PRIVATE
        tinyinfer
        GTest::gtest_main
)

target_compile_options(matrix_tests PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

include(GoogleTest)
gtest_discover_tests(matrix_tests)
