# Every unit test compiles the production sources it needs directly into its own
# test binary. A source file that no test lists is never compiled with coverage
# (unless COVERAGE_SOLUTION is instrument-all), so it never gets a .gcno file and
# is missing from the coverage report.
function(add_unit_test NAME)
    add_executable(${NAME} ${ARGN})
    target_include_directories(${NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(${NAME} PRIVATE gtest gtest_main)
    if(COVERAGE)
        coverage_instrument(${NAME})
    endif()
    add_test(NAME ${NAME} COMMAND ${NAME})
endfunction()

add_unit_test(circle_unittest
    test_circle.cpp
    ${CMAKE_SOURCE_DIR}/src/Circle.cpp
)

add_unit_test(rectangle_unittest
    test_rectangle.cpp
    ${CMAKE_SOURCE_DIR}/src/Rectangle.cpp
)

add_unit_test(triangle_unittest
    test_triangle.cpp
    ${CMAKE_SOURCE_DIR}/src/Triangle.cpp
)

add_unit_test(io_unittest
    test_io.cpp
    ${CMAKE_SOURCE_DIR}/src/Circle.cpp
    ${CMAKE_SOURCE_DIR}/src/InputParser.cpp
    ${CMAKE_SOURCE_DIR}/src/OutputFormatter.cpp
)

# NOTE: test_factory.cpp deliberately is not added to any target. It is the bug
# the blog post is about: a test that fell out of the build, taking
# src/ShapeFactory.cpp out of the coverage report with it.

if(COVERAGE AND COVERAGE_SOLUTION STREQUAL "baseline-test")
    coverage_add_baseline_test(baseline_unittest
        APP_TARGET ${PROJECT_NAME}
        EXCLUDE src/main.cpp
    )
endif()
