<img src="doc/logo.svg" alt="TTS logo: check" width="8%" align="left"/>

# TTS - The Tiny Test System

[![Integration](https://github.com/jfalcou/tts/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/tts/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/tts/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/tts/coverage/)
[![CI](https://github.com/jfalcou/tts/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/tts/actions/workflows/ci.yml?query=event%3Aschedule)

[![Release](https://img.shields.io/github/v/release/jfalcou/tts?style=plastic&label=release)](https://github.com/jfalcou/tts/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![DOI](https://img.shields.io/badge/DOI-10.5281%2Fzenodo.18281821-blue?style=plastic)](https://doi.org/10.5281/zenodo.18281821)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.gg/8A4Q4HkhcW)

<br clear="left"/>

**TTS** is a header-only C++20 unit test library, built with the [COPACABANA](https://jfalcou.github.io/copacabana/)
CMake functions. Its design follows Catch and lest, and its data sets and precision checks target numerical code.

## Features

- **Header-only**: the header `<tts/tts.hpp>` contains the whole library except the benchmark runner. The CMake target
  `tts::tts` sets the include path and the C++ standard.
- **Data sets**: a range check runs a function over generated data.
- **Template test cases**: `TTS_CASE_TPL` generates a test case for each type in a list.
- **Precision checks**: ULP, absolute, and relative errors, and IEEE equality.
- **Customization points**: the display, the comparison, and the precision of a third-party type.
- **Reports for scripts**: the output sinks write a run as JSON, JUnit, or TAP.
- **Benchmarks**: the benchmark runner of `tts/benchmarks.hpp` measures functions and prints their times as a Markdown table.
- **Version**: `tts::version` gives the major and minor version numbers, and `tts::codename` the release name.

## Example

A test executable defines `TTS_MAIN` in one translation unit, and each `TTS_CASE` performs checks:

```cpp
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

#include <stdexcept>
#include <type_traits>
#include <utility>

TTS_CASE("TTS_EXPECT passes on a true expression and TTS_EXPECT_NOT on a false one")
{
  TTS_EXPECT(true == true);
  TTS_EXPECT_NOT(1 + 1 == 3);
};

TTS_CASE("The relation checks compare two values")
{
  double x = 12.34;
  TTS_EQUAL(12.34, x);
  TTS_NOT_EQUAL(17.65, x);
  TTS_LESS(1.95f, x);
  TTS_GREATER(2 * x, x);
  TTS_LESS_EQUAL(x, 12.35);
  TTS_GREATER_EQUAL(x, 3.5f);
};

void foo(bool x)
{
  if(x) throw std::runtime_error {"THIS IS AN ERROR"};
}

TTS_CASE("TTS_THROW catches an exception and TTS_NO_THROW passes on a call that throws none")
{
  TTS_THROW(foo(true), std::runtime_error);
  TTS_NO_THROW(foo(false));
};

TTS_CASE("The precision checks compare floating-point values")
{
  double x = 1.;

  TTS_ABSOLUTE_EQUAL(x, 1.001, 1e-3);
  TTS_RELATIVE_EQUAL(1., 1.1, 0.1);
  TTS_ULP_EQUAL(1. + 1e-16, x, 0.5);
  TTS_IEEE_EQUAL(1., x);
};

TTS_CASE("The type checks compare types and test whether code compiles")
{
  double d = 1., e = 2.;
  TTS_EXPR_IS(d + 5, double);
  TTS_EXPR_IS(std::swap(d, e), void);

  TTS_TYPE_IS(std::add_pointer<float const>::type, float const*);

  TTS_EXPECT_COMPILES(d, e, { d += e; });
  TTS_EXPECT_NOT_COMPILES(e, { e.foo(); });
};
```

Run this program on [Compiler Explorer](https://godbolt.org/z/536YoeK4e).

## Installation

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake):

```cmake
CPMAddPackage(NAME tts GIT_REPOSITORY "https://github.com/jfalcou/tts.git" GIT_TAG main)
add_executable(my_test main.cpp)
target_link_libraries(my_test PRIVATE tts::tts)
```

**TTS** can also be fetched by [FetchContent](https://jfalcou.github.io/tts/setup.html#setup-fetchcontent),
[cloned with Git](https://jfalcou.github.io/tts/setup.html#setup-git-clone), or copied as
[standalone files](https://jfalcou.github.io/tts/setup.html#setup-standalone).

## Supported Compilers

**TTS** compiles as C++20 with one of these compilers:

| Compiler | Minimum version |
|---|---|
| GCC | 11.1 |
| Clang | 13 |
| MSVC | Visual Studio 2022, 19.30.30709.0 |
| clang-cl | 15.0.1 |
| Emscripten | 3.1.14 |

## Documentation

The **TTS** documentation is online at [https://jfalcou.github.io/tts](https://jfalcou.github.io/tts).

## Building and Testing

```bash
cmake -S . -B build -G Ninja
cmake --build build --target tts-test
ctest --test-dir build
```

`cmake --list-presets` lists the presets in `CMakePresets.json`, one per compiler and configuration.

| Option | Default | Effect |
|---|---|---|
| `TTS_BUILD_TEST` | `ON` in the top-level project, `OFF` in a subproject | builds the tests |
| `TTS_BUILD_DOCUMENTATION` | `OFF` | adds the target `tts-doxygen` |
| `TTS_BENCHMARK_DOCUMENTATION` | `OFF` | makes the target `tts-doxygen` first measure the compile times of other test libraries against **TTS** |
| `TTS_ENABLE_SANITIZERS` | `OFF` | builds the tests with ASan and UBSan |
| `TTS_ENABLE_COVERAGE` | `OFF` | adds the target `tts-coverage-report` |
| `TTS_COMPILE_COST` | `OFF` | measures the peak memory and the CPU time that each test takes to compile |
| `TTS_BENCHMARKS` | `OFF` | adds the target `tts::benchmarks` and builds the benchmark utility tests |
| `TTS_EXTERNAL_DEPENDENCIES` | `OFF` | takes nanobench from the environment, and **COPACABANA** from `COPACABANA_SOURCE_DIR`, without fetching them |

## Contributing

Bug reports and feature requests are filed as [issues](https://github.com/jfalcou/tts/issues), and changes are
submitted as pull requests. A pull request follows the [contribution guide](CONTRIBUTING.md).

The project's [pre-commit](https://pre-commit.com/) hooks format the code before each commit, once
`cmake --build build --target tts-setup-hooks` installs them.

Every participant follows the [code of conduct](CODE_OF_CONDUCT.md).

## License

**TTS** is distributed under the [Boost Software License, Version 1.0](https://opensource.org/licenses/BSL-1.0):

```text
Boost Software License - Version 1.0 - August 17th, 2003

Copyright : TTS Project Contributors

Permission is hereby granted, free of charge, to any person or organization obtaining a copy of the
software and accompanying documentation covered by this license (the "Software") to use, reproduce,
display, distribute, execute, and transmit the Software, and to prepare derivative works of the
Software, and to permit third-parties to whom the Software is furnished to do so, all subject to the
following:

The copyright notices in the Software and this entire statement, including the above license grant,
this restriction and the following disclaimer, must be included in all copies of the Software, in
whole or in part, and all derivative works of the Software, unless such copies or derivative works
are solely in the form of machine-executable object code generated by a source language processor.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, TITLE AND
NON-INFRINGEMENT. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE
BE LIABLE FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```
