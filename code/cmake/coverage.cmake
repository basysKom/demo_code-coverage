# Reusable coverage helpers for GCC/gcov + gcovr.

# Compile and link the given targets with coverage instrumentation. Every
# translation unit compiled this way gets a .gcno file, which is what makes it
# known to the coverage tooling - even if it is never executed.
function(coverage_instrument)
    foreach(target IN LISTS ARGN)
        target_compile_options(${target} PRIVATE $<$<CXX_COMPILER_ID:GNU>:-O0;-g;--coverage>)
        target_link_options(${target} PRIVATE $<$<CXX_COMPILER_ID:GNU>:--coverage>)
    endforeach()
endfunction()

# Build and register a test binary that contains every source file of
# APP_TARGET except the ones listed in EXCLUDE (at least the file with main()).
# It does not test anything; running it produces a .gcda for every source file,
# so every file shows up in the report - at 0% if no real test touches it.
# EXCLUDE paths are relative to the source directory of APP_TARGET.
#
#   coverage_add_baseline_test(<name> APP_TARGET <target> EXCLUDE <file>...)
function(coverage_add_baseline_test NAME)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "APP_TARGET" "EXCLUDE")

    get_target_property(app_dir ${ARG_APP_TARGET} SOURCE_DIR)
    get_target_property(app_sources ${ARG_APP_TARGET} SOURCES)

    # SOURCES holds the paths exactly as they were passed to the target, so
    # compare absolute paths - otherwise REMOVE_ITEM silently removes nothing.
    set(sources)
    foreach(src IN LISTS app_sources)
        cmake_path(ABSOLUTE_PATH src BASE_DIRECTORY "${app_dir}" NORMALIZE)
        list(APPEND sources "${src}")
    endforeach()
    foreach(src IN LISTS ARG_EXCLUDE)
        cmake_path(ABSOLUTE_PATH src BASE_DIRECTORY "${app_dir}" NORMALIZE)
        list(REMOVE_ITEM sources "${src}")
    endforeach()

    set(main_file "${CMAKE_CURRENT_BINARY_DIR}/${NAME}_main.cpp")
    file(CONFIGURE OUTPUT "${main_file}" CONTENT "int main() { return 0; }\n")

    add_executable(${NAME} "${main_file}" ${sources})
    target_include_directories(${NAME} PRIVATE
        $<TARGET_PROPERTY:${ARG_APP_TARGET},INCLUDE_DIRECTORIES>
    )
    coverage_instrument(${NAME})
    add_test(NAME ${NAME} COMMAND ${NAME})
endfunction()

# Add a "generate-coverage-report" target that runs gcovr over the build tree.
# FILTER lists the directories (relative to the top level source directory)
# that belong into the report - test code would inflate the total otherwise.
#
#   coverage_add_report_target(FILTER <dir>...)
function(coverage_add_report_target)
    cmake_parse_arguments(PARSE_ARGV 0 ARG "" "" "FILTER")

    # gcov has to match the compiler that produced the .gcno files.
    find_program(GCOV_CMD
        NAMES "gcov-${CMAKE_CXX_COMPILER_VERSION_MAJOR}" "gcov"
        REQUIRED
    )
    find_program(GCOVR_CMD "gcovr" REQUIRED)

    set(filters)
    foreach(dir IN LISTS ARG_FILTER)
        list(APPEND filters --filter "${CMAKE_SOURCE_DIR}/${dir}/")
    endforeach()

    set(report_dir "${CMAKE_BINARY_DIR}/coverage")
    set(gcovr ${GCOVR_CMD} -r "${CMAKE_SOURCE_DIR}" "${CMAKE_BINARY_DIR}"
              --gcov-executable "${GCOV_CMD}" ${filters})

    add_custom_target(generate-coverage-report
        COMMAND "${CMAKE_COMMAND}" -E rm -rf "${report_dir}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${report_dir}"
        COMMAND ${gcovr} --html-details "${report_dir}/index.html"
        COMMAND ${gcovr} --txt
        COMMENT "Generating coverage report (${report_dir})"
        VERBATIM
    )
endfunction()
