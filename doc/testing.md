Testing TTS {#testing}
===========

# Running the tests {#testing-run}

The tests build and run from the root of a [repository](https://github.com/jfalcou/tts) clone.
`-DCMAKE_CXX_COMPILER=<compiler>` in the configure command selects their compiler. Unless
`TTS_EXTERNAL_DEPENDENCIES` is set, the configure step fetches **COPACABANA**, and nanobench as well
when `TTS_BENCHMARKS` is set:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target tts-test
ctest --test-dir build
```

The tests are outside the default target, so `cmake --build build` alone builds none of them.
`ctest` runs every test of the build tree, and `ctest -R` the tests whose name matches a regular
expression, as in `ctest --test-dir build -R unit.basic.exe`. A test program is not rebuilt by
`ctest`, and its test name is also its build target, as in
`cmake --build build --target unit.basic.exe`. The test programs are written to `build/unit`, and
each can take the **TTS** [command-line options](@ref cli), as in
`./build/unit/unit.basic.exe --verbose`.

## Presets {#testing-presets}

`cmake --list-presets` lists the configure presets of `CMakePresets.json` whose generator is
available on the host. Each has a build preset and a test preset of the same name, and every preset
but `clang-compile-cost` sets `TTS_BENCHMARKS`. The presets cover:

- the native compilers, with their sanitizer, coverage, and compile cost variants.
- the cross-compiled targets, `wasm` and `android-arm64`.
- the CUDA compilers.
- MSVC and clang-cl, listed under Windows alone.

Each preset is configured in a tree of its own under `build/`, with the Ninja Multi-Config
generator:

```bash
cmake --preset gcc-sanitize
cmake --build --preset gcc-sanitize --target tts-test
ctest --preset gcc-sanitize
```

## Memcheck {#testing-memcheck}

`ctest -T memcheck` runs every test under Valgrind Memcheck, with the suppressions of
`test/valgrind.supp`.

# CMake options {#testing-options}

The build takes these CMake options:

| Option | Default | Effect |
|---|---|---|
| `TTS_BUILD_TEST` | `ON` in the top-level project, `OFF` in a subproject | builds the tests |
| `TTS_BUILD_DOCUMENTATION` | `OFF` | adds the target `tts-doxygen` |
| `TTS_BENCHMARK_DOCUMENTATION` | `OFF` | with `TTS_BUILD_DOCUMENTATION`, makes the target `tts-doxygen` first measure the [compile times](@ref compile-time-comparison) of other test libraries against **TTS** |
| `TTS_ENABLE_SANITIZERS` | `OFF` | builds the tests with ASan and UBSan |
| `TTS_ENABLE_COVERAGE` | `OFF` | adds the targets `tts-coverage` and `tts-coverage-report` |
| `TTS_COMPILE_COST` | `OFF` | measures the peak memory and the CPU time that each test takes to compile |
| `TTS_BENCHMARKS` | `OFF` | adds the target `tts::benchmarks` and builds the [benchmark utility](@ref tools-benchmarks) tests |
| `TTS_EXTERNAL_DEPENDENCIES` | `OFF` | takes nanobench from the environment, and **COPACABANA** from the clone that `COPACABANA_SOURCE_DIR` names, without fetching them |

An option is passed in the configure command, as in
`cmake -S . -B build-sanitize -G Ninja -DTTS_ENABLE_SANITIZERS=ON`.

# Test layout {#testing-layout}

The `test` directory has four kinds of tests.

A source file added to `test/doc`, `test/failure`, or `test/unit/driver` becomes a test at the next
build, which collects the `.cpp` files of these directories again. A file added to
`test/doc/benchmarks`, or to a folder of `test/unit` other than `driver`, must be listed in its
program's `FILES` in `test/CMakeLists.txt`.

## Unit tests {#testing-unit}

`test/unit` has the tests of **TTS**, written with **TTS**. A folder's files link into a test
program, `unit.<folder>.exe`, or into several, `unit.<folder>.<name>.exe`, which
`test/CMakeLists.txt` lists. `TTS_MAIN` is defined by each folder's `main.cpp`, so a file added to
the folder must not define it. Each file of `test/unit/driver` installs a driver of its own and
compiles to the test `unit.driver.<file>.exe`. Two programs build only in some configurations:

- `unit.benchmarks.runner.exe` tests the benchmark utilities, and builds under `TTS_BENCHMARKS`.
- `unit.threads.exe` compares the verbose report of swept checks on a single OpenMP thread and on
  four, and builds if CMake finds OpenMP.

## Documentation examples {#testing-doc}

Each source file of `test/doc` is a documentation example, compiled to the test `doc.<file>.exe`. A
file begins with its license banner, then has its program between two `//! [snippet]` lines. The
benchmark utility examples, in `test/doc/benchmarks`, build under `TTS_BENCHMARKS`, as the tests
`doc.benchmarks.<file>.exe`.

## Failure tests {#testing-failure}

Each source file of `test/failure` is a program that must not compile. The program is built when its
test `failure.<file>.exe` runs, since it is outside `tts-test`. The test passes if the compiler
output contains the text of each `// build error: <text>` line in the file. A `// build error-gcc:`
or `// build error-clang:` line is checked with that compiler alone.

## Integration tests {#testing-integration}

`test/integration` has the projects that the integration workflow builds. Each gets **TTS** through
CPM, through FetchContent, or as an installed package.
