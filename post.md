# Making Sure Your Code Coverage Report Is Complete

## Essential Summary

Source files that are not compiled into an instrumented binary are missing from a gcov-based coverage report and do not lower the total. This post shows how that happens in a CMake/C++ project and two ways to fix it: instrument the application as well, or add a baseline test that compiles every source file.

---

Midway through a C++ project, a developer opened the code coverage report to check a newly added translation unit and could not find it. The file was not listed at 0%; it was missing from the report entirely, and the overall coverage percentage had not moved. Only after it was finally included in the coverage build by writing a test for it, did the QA checks start failing because the project no longer met its required coverage threshold. This behavior is logical but somewhat unintuitive.

A coverage report can only show files the coverage tooling knows about. A source file it never saw is silently omitted and does not lower the total.

If you are introducing coverage, this matters right from the start: the first number becomes the reference everyone compares against. If you already have coverage, it is worth checking whether your report really contains all of your code.

In this post we show how files go missing from coverage metrics in a typical CMake/C++ project and two ways to get them back. The examples use GCC, gcov and [gcovr](https://gcovr.com); the code is in `code/`.

## Example Project

`ShapeCalculator` is a small command-line tool that calculates area and perimeter of a circle, rectangle or triangle.

```
├── include/
│  ├── Circle.h
│  ├── InputParser.h
│  ├── IShape.h
│  ├── OutputFormatter.h
│  ├── Rectangle.h
│  ├── ShapeFactory.h
│  └── Triangle.h
├── src/
│  ├── Circle.cpp
│  ├── InputParser.cpp
│  ├── main.cpp
│  ├── OutputFormatter.cpp
│  ├── Rectangle.cpp
│  ├── ShapeFactory.cpp
│  └── Triangle.cpp
└── tests/
   ├── CMakeLists.txt
   ├── test_circle.cpp
   ├── test_factory.cpp
   ├── test_io.cpp
   ├── test_rectangle.cpp
   └── test_triangle.cpp
```

`InputParser` splits the input, `ShapeFactory` creates a `Circle`, `Rectangle` or `Triangle`, and `OutputFormatter` prints the result.

The unit tests in `tests/` use GoogleTest. Each test file becomes its own test binary, which compiles the production sources it needs directly. Only the test binaries are built with `--coverage`:

```cmake
add_unit_test(circle_unittest
    test_circle.cpp
    ${CMAKE_SOURCE_DIR}/src/Circle.cpp
)
```

A common setup. After running all tests, gcovr reports:

```
File                                       Lines    Exec  Cover   Missing
------------------------------------------------------------------------------
include/IShape.h                               1       1   100%
src/Circle.cpp                                 5       5   100%
src/InputParser.cpp                            7       7   100%
src/OutputFormatter.cpp                        5       5   100%
src/Rectangle.cpp                              5       5   100%
src/Triangle.cpp                               7       7   100%
------------------------------------------------------------------------------
TOTAL                                         30      30   100%
```

`src/main.cpp` is not in the list, which is expected: no unit test compiles the application's `main()`. But `src/ShapeFactory.cpp` is missing as well. There is a `tests/test_factory.cpp`, but it dropped out of `tests/CMakeLists.txt` at some point, so no test compiles the factory. With seven files this is easy to spot; with seven hundred, nobody notices.

## Why Files Go Missing From a Code Coverage Report

gcov works with two kinds of files:

* `.gcno` is written by the **compiler** for every translation unit compiled with `--coverage`. It stands for GCOV notes and describes which lines and branches exist.
* `.gcda` is written by the **instrumented program** when it runs. It stands for GCOC data and holds the execution counts.

`ShapeFactory.cpp` is only compiled into the application, and the application is not instrumented. So there is no `.gcno` and no `.gcda`, and for the coverage tooling the file does not exist.

![Only the test binaries are instrumented](diagrams/none.svg)

In this article we demonstrate two solutions to avoid such pitfalls. Both solutions below make sure every source file is compiled with coverage at least once. The example project switches between them with `-DCOVERAGE_SOLUTION=instrument-all` or `baseline-test`; the helper functions are in `cmake/coverage.cmake`.

## Solution 1: Instrument Everything

Compile the application with coverage as well, not just the tests:

```cmake
function(coverage_instrument)
    foreach(target IN LISTS ARGN)
        target_compile_options(${target} PRIVATE $<$<CXX_COMPILER_ID:GNU>:-O0;-g;--coverage>)
        target_link_options(${target} PRIVATE $<$<CXX_COMPILER_ID:GNU>:--coverage>)
    endforeach()
endfunction()

coverage_instrument(ShapeCalculator)
```

Now every source file has a `.gcno`. The application is never run by the tests, so there is no `.gcda` for `ShapeFactory.cpp` and `main.cpp`, but gcovr reports such files at 0%:

![Solution 1: the application is instrumented as well](diagrams/instrument-all.svg)

```
File                                       Lines    Exec  Cover   Missing
------------------------------------------------------------------------------
include/IShape.h                               1       1   100%
src/Circle.cpp                                 5       5   100%
src/InputParser.cpp                            7       7   100%
src/main.cpp                                  16       0     0%   7-8,10-11,13-17,20-23,26-28
src/OutputFormatter.cpp                        5       5   100%
src/Rectangle.cpp                              5       5   100%
src/ShapeFactory.cpp                           8       0     0%   7-9,11-12,14-15,17
src/Triangle.cpp                               7       7   100%
------------------------------------------------------------------------------
TOTAL                                         54      30    55%
```

From 100% to 55%, without touching a single test.

Only instrument the application in a dedicated coverage build: `-O0` and `--coverage` add runtime and binary-size overhead, so the resulting binary is strictly for generating coverage data and should never be shipped.

## Solution 2: A Baseline Test

Build one extra test binary that contains every source file of the application and does nothing:

```cmake
coverage_add_baseline_test(baseline_unittest
    APP_TARGET ShapeCalculator
    EXCLUDE src/main.cpp
)
```

The function takes the `SOURCES` of the application target, removes the excluded files, and adds a generated `int main() { return 0; }`:

```cmake
get_target_property(app_sources ${ARG_APP_TARGET} SOURCES)
# ... make paths absolute, remove EXCLUDE ...
add_executable(${NAME} "${main_file}" ${sources})
coverage_instrument(${NAME})
add_test(NAME ${NAME} COMMAND ${NAME})
```

`main.cpp` has to be excluded, otherwise there would be two `main()` functions. Compiling the binary creates a `.gcno` for every other file, and running it writes the corresponding `.gcda`:

![Solution 2: a baseline test compiles every source file](diagrams/baseline-test.svg)

```
File                                       Lines    Exec  Cover   Missing
------------------------------------------------------------------------------
include/IShape.h                               1       1   100%
src/Circle.cpp                                 5       5   100%
src/InputParser.cpp                            7       7   100%
src/OutputFormatter.cpp                        5       5   100%
src/Rectangle.cpp                              5       5   100%
src/ShapeFactory.cpp                           8       0     0%   7-9,11-12,14-15,17
src/Triangle.cpp                               7       7   100%
------------------------------------------------------------------------------
TOTAL                                         38      30    78%
```

Notice that the total here is 78% rather than 55%. The entire difference is `src/main.cpp` (16 lines), which Solution 1 includes at 0% and Solution 2 excludes. Passing `--exclude src/main.cpp` to gcovr makes Solution 1 report the same 78%.

New source files are picked up automatically as long as they are added to the application target. Two caveats are worth keeping in mind for larger projects:

* The helper shown here only forwards `INCLUDE_DIRECTORIES` from the application target; real projects usually also need to forward `LINK_LIBRARIES`, `COMPILE_DEFINITIONS`, `COMPILE_OPTIONS`, and code-generation settings such as Qt's `AUTOMOC`.
* Executing the baseline binary still runs namespace-scope static initializers in every linked translation unit. That can record non-zero hits for untested files or fail if an initializer expects runtime state.

## Comparison

|                     | Solution 1: Instrument Everything | Solution 2: Baseline Test |
| ------------------- | --------------------------------- | ------------------------- |
| Build change        | coverage flags on the application | one extra test target |
| Extra compile time  | none                              | every source compiled once more |
| Files in the report | everything compiled into an instrumented target, including `main.cpp` | all application sources except the excluded ones |
| Report tool         | must list files that have a `.gcno` but no `.gcda` (gcovr does) | any gcov-based tool |

Neither solution sees code that no translation unit compiles, such as logic in an unincluded header or an uninstantiated template. The same principle applies to Clang (`-fprofile-instr-generate -fcoverage-mapping` with `llvm-cov`): any source file not compiled into an instrumented target is invisible to the report.

If you can restructure the build, the cleanest long-term setup is to compile the production code once into a library that both the application and the tests link against. When that library is built with `--coverage`, every source file in it gets a `.gcno` automatically, even if no test calls into it, and you avoid compiling the same sources multiple times across test binaries. Solutions 1 and 2 are the practical alternatives when a legacy or tightly coupled build cannot be split into libraries right away.

## Bonus: Catching Missing Files in CI

Even after fixing the build, a coverage setup can silently regress as the project grows: someone might add a new target without instrumenting it, or change a `--filter` rule and drop a directory without noticing. To catch this automatically in CI, enable `CMAKE_EXPORT_COMPILE_COMMANDS` so CMake writes `compile_commands.json`, which lists every translation unit actually compiled for the current build configuration and avoids false positives from unused or platform-specific files. Comparing those production sources against the file list from `gcovr --json-summary` (minus any intentional excludes such as `src/main.cpp`) lets the pipeline fail the moment a compiled file disappears from the report.

## Reproducing

Get the example project from the [public GitHub repository](https://github.com/basysKom/demo_cover-coverage). From the repository root, build and start the Docker image:

```sh
cd code
docker build -t coverage-example .
docker run --rm -it --user "$(id -u):$(id -g)" \
    --mount "type=bind,source=$PWD,target=/src" coverage-example bash
```

Inside the container, run:

```sh
for solution in none instrument-all baseline-test; do
    cmake --preset="coverage-$solution" &&
    cmake --build --preset="coverage-$solution" &&
    ctest --preset="coverage-$solution" &&
    cmake --build --preset="coverage-$solution" --target generate-coverage-report || break
done
```

The report target prints a text summary and writes an HTML report to `code/build/coverage-<solution>/coverage/index.html` on the host. Compare the `none`, `instrument-all` and `baseline-test` reports to see which files appear in each. The exact counts can vary with compiler and tool versions. 

## Conclusion

A coverage report is only complete if every source file is compiled with coverage at least once. If you can modify the build flags of the whole project, instrumenting the application target is the easiest option and the one we recommend as the default. If you cannot or do not want to touch the application target's build flags, or if your report tool ignores files without `.gcda` execution data, adding a baseline test is the best alternative. Either way, the number will probably drop, but it is one you can trust.
