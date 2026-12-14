cmake_minimum_required(VERSION 3.25)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(ShapeCalculator
    VERSION 1.0
    DESCRIPTION "Simple modular C++ shape calculator"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_TESTS "Enable build of tests" ON)
option(COVERAGE "Build with coverage instrumentation" OFF)

# How files that no test compiles end up in the coverage report:
#   none           - only the test binaries are instrumented (the problem)
#   instrument-all - the application is instrumented as well (solution 1)
#   baseline-test  - an extra test binary compiles every source file (solution 2)
set(COVERAGE_SOLUTION "none" CACHE STRING "none, instrument-all or baseline-test")
set_property(CACHE COVERAGE_SOLUTION PROPERTY STRINGS none instrument-all baseline-test)

if(COVERAGE)
    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/coverage.cmake)
endif()

set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Circle.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Rectangle.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Triangle.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ShapeFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/InputParser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/OutputFormatter.cpp
)

add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
        ${SOURCES}
)
target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wall;-Wextra;-Wpedantic>
)

if(COVERAGE AND COVERAGE_SOLUTION STREQUAL "instrument-all")
    coverage_instrument(${PROJECT_NAME})
endif()

if(ENABLE_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(COVERAGE)
    coverage_add_report_target(FILTER src include)
endif()
