Installation {#setup}
============

# Prerequisites {#setup-requirements}

**TTS** is a header-only C++20 library. The compilers that build a test written with it are the
following:

- g++ 11.1 or newer
- clang 13 or newer
- Visual Studio 2022, MSVC 19.30.30709.0
- clang-CL 15.0.1 or newer
- Emscripten 3.1.14

The **TTS** macros need MSVC's conforming preprocessor, which the option
[`/Zc:preprocessor`](https://learn.microsoft.com/en-us/cpp/build/reference/zc-preprocessor)
enables. The `tts::tts` target passes this option to MSVC, while a project built without that
target adds it to its compiler flags. clang-CL needs no such option.

The **TTS** dependencies are:

- CMake 3.28 or newer, to install **TTS** or to fetch it into a CMake project.
- [copacabana](https://github.com/jfalcou/copacabana), for the CMake modules that build **TTS**.
  **TTS** fetches copacabana through CPM at configure time.
- [nanobench](https://nanobench.ankerl.com) v4.6.0, for the
  [benchmark utilities](@ref tools-benchmarks) only.

A project that uses **TTS** needs only the **TTS** include directory, as **TTS** is header-only
and has no library to build.

# Installation {#setup-install}

A CMake project links the `tts::tts` target, while a project built without CMake adds the
**TTS** include directory to its include path itself. The target puts that directory on the
include path, and sets C++20 as the minimum standard of the target that links it.

The option `TTS_BUILD_TEST` is on by default when **TTS** is the top-level project and off
otherwise, so the **TTS** tests are not built in a project that fetches **TTS**.

## CPM {#setup-cpm}

Add **TTS** as a [CPM](https://github.com/cpm-cmake/CPM.cmake) package:

```cmake
cmake_minimum_required(VERSION 3.28)
project(tts-cpm LANGUAGES CXX)

# cmake/CPM.cmake comes from https://github.com/cpm-cmake/CPM.cmake#adding-cpm
include(cmake/CPM.cmake)

CPMAddPackage ( NAME tts
                GIT_REPOSITORY "https://github.com/jfalcou/tts.git"
                GIT_TAG main
              )

add_executable(test_tts main.cpp)
target_link_libraries(test_tts PUBLIC tts::tts)
```

## FetchContent {#setup-fetchcontent}

Add **TTS** with `FetchContent`:

```cmake
cmake_minimum_required(VERSION 3.28)
project(tts-fetch LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(tts GIT_REPOSITORY "https://github.com/jfalcou/tts.git" GIT_TAG main)
FetchContent_MakeAvailable(tts)

add_executable(test_tts main.cpp)
target_link_libraries(test_tts PUBLIC tts::tts)
```

## Git clone {#setup-git-clone}

Clone **TTS**, then configure it without its tests and install it under a prefix:

```bash
$ git clone https://github.com/jfalcou/tts.git
$ cmake -S tts -B build -DTTS_BUILD_TEST=OFF -DCMAKE_INSTALL_PREFIX=path/to/install
$ cmake --install build
```

A CMake project then finds the installed **TTS** by `find_package` when the prefix is in
`CMAKE_PREFIX_PATH`:

```cmake
find_package(tts CONFIG REQUIRED)
add_executable(test_tts main.cpp)
target_link_libraries(test_tts PUBLIC tts::tts)
```

Other projects add the prefix's `include` directory to their include path.

## Standalone files {#setup-standalone}

The `standalone` branch has **TTS** as two files, `tts.hpp` and `benchmarks.hpp`. These files
are copied into a project's tree. Extract the branch archive, and rename the extracted directory
`tts`:

```bash
$ wget https://github.com/jfalcou/tts/archive/refs/heads/standalone.tar.gz
$ tar xzf standalone.tar.gz
$ mv tts-standalone tts
```

The parent directory of `tts` is then added to the include path, as `#include <tts/tts.hpp>`
searches the include path for `tts/tts.hpp`.

# Benchmark utilities {#setup-benchmarks}

The [benchmark utilities](@ref tools-benchmarks) are in `tts/benchmarks.hpp`, which needs
`nanobench.h` in the executable's include path.

When the CMake option `TTS_BENCHMARKS` is on, **TTS** fetches nanobench v4.6.0 through CPM and
defines the `tts::benchmarks` target, with nothing for the project to install. This target links
`tts::tts` and also puts the directory of `nanobench.h` on the include path. The option is `OFF` by
default, and goes in the `OPTIONS` of `CPMAddPackage`:

```cmake
cmake_minimum_required(VERSION 3.28)
project(tts-bench LANGUAGES CXX)

include(cmake/CPM.cmake)

CPMAddPackage ( NAME tts
                GIT_REPOSITORY "https://github.com/jfalcou/tts.git"
                GIT_TAG main
                OPTIONS "TTS_BENCHMARKS ON"
              )

add_executable(my_bench my_bench.cpp)
target_link_libraries(my_bench PRIVATE tts::benchmarks)
```

As `FetchContent` takes no option per package, `set(TTS_BENCHMARKS ON CACHE BOOL "" FORCE)` is
placed before `FetchContent_MakeAvailable(tts)`.

With the CMake option `TTS_EXTERNAL_DEPENDENCIES` on, **TTS** fetches nothing. It requires
`COPACABANA_SOURCE_DIR` to name the directory of a copacabana source tree, and looks for
`nanobench.h` in the paths CMake searches, or in the directory that `TTS_NANOBENCH_INCLUDE_DIR`
names.

An installed **TTS** has `tts/benchmarks.hpp`, and the standalone files also have
`benchmarks.hpp`, but neither of them defines the `tts::benchmarks` target. A benchmark built
against them needs [nanobench](https://nanobench.ankerl.com/tutorial.html#installation) v4.6.0
installed, with the directory of `nanobench.h` on the include path.

# First program {#setup-first}

`tts/tts.hpp` declares the macros and the functions of **TTS**, the benchmark utilities aside.
The `main` function of a test executable is generated in the one translation unit that defines
@ref TTS_MAIN before that include:

@godbolt{doc/case.cpp,snippet}

<div class="section_buttons">

| Previous |                      Next |
|:---------|--------------------------:|
|          | [Tutorial](@ref tutorial) |

</div>
