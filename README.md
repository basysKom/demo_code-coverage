# Coverage

Material for the blog post in [post.md](post.md): Making Sure Your Code Coverage Report Is Complete

`code/` contains a small CMake/C++20 project (GoogleTest, gcov, gcovr) that
reproduces the problem and both solutions. The coverage helpers are in
`code/cmake/coverage.cmake`.

## Presets

| preset | `COVERAGE_SOLUTION` | what it shows |
| --- | --- | --- |
| `coverage-none` | `none` | only the test binaries are instrumented, `ShapeFactory.cpp` and `main.cpp` are missing from the report |
| `coverage-instrument-all` | `instrument-all` | solution 1: the application is instrumented as well |
| `coverage-baseline-test` | `baseline-test` | solution 2: an extra test binary compiles every source file |

## Reproducing

Use a fresh checkout, as an existing `code/build/` directory may contain paths
or settings from a different environment. From the repository root, build and
start the Docker image:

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

Each report target prints a text summary and writes an HTML report to
`code/build/coverage-<solution>/coverage/index.html` on the host. Compare the
reports to see which files appear in each. The exact counts can vary with
compiler and tool versions. Run `exit` to leave the container.
