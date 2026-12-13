#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  setup  Setup
//!
//! @tableofcontents
//!
//! @section setup-requirements Requirements
//!
//! **TTS** is a header-only C++20 library. A test written with it compiles with the following
//! compilers:
//!
//! - g++ 11.1 or newer
//! - clang 13 or newer
//! - Visual Studio 2022, MSVC 19.30.30709.0
//! - clang-CL 15.0.1 or newer
//! - emscripten 3.1.14
//!
//! The macros of **TTS** need the conforming preprocessor of MSVC, which the option
//! [`/Zc:preprocessor`](https://learn.microsoft.com/en-us/cpp/build/reference/zc-preprocessor)
//! enables. The `tts::tts` target passes this option to MSVC, and a project built without that
//! target adds it to its compiler flags. clang-CL needs no option.
//!
//! **TTS** depends on:
//!
//! - CMake 3.28 or newer, for its installation and for a CMake project that fetches it.
//! - [copacabana](https://github.com/jfalcou/copacabana), for the CMake modules of its build,
//!   which **TTS** fetches through CPM when it is configured.
//! - [nanobench](https://nanobench.ankerl.com) v4.6.0, for the
//!   [benchmark utilities](@ref tools-benchmarks) only.
//!
//! A project that uses **TTS** has no library to build: the include directory of **TTS** is enough.
//!
//! @section setup-install Installation
//!
//! A CMake project links the `tts::tts` target, which puts the include directory of **TTS** on its
//! include path and compiles the target that links it in C++20 at least, while a project built
//! without CMake adds that directory itself.
//!
//! @subsection setup-cpm With CPM
//!
//! Add **TTS** as a [CPM](https://github.com/cpm-cmake/CPM.cmake) package, with its tests turned
//! off:
//!
//! @code{cmake}
//! cmake_minimum_required(VERSION 3.28)
//! project(tts-cpm LANGUAGES CXX)
//!
//! # cpm.cmake comes from https://github.com/cpm-cmake/CPM.cmake#adding-cpm
//! include(cpm.cmake)
//!
//! CPMAddPackage ( NAME tts
//!                 GIT_REPOSITORY "https://github.com/jfalcou/tts.git"
//!                 GIT_TAG main
//!                 OPTIONS "TTS_BUILD_TEST OFF"
//!               )
//!
//! add_executable(test_tts main.cpp)
//! target_link_libraries(test_tts PUBLIC tts::tts)
//! @endcode
//!
//! @subsection setup-fetchcontent With FetchContent
//!
//! `FetchContent` takes no option per package, so `TTS_BUILD_TEST` is set before
//! `FetchContent_MakeAvailable`:
//!
//! @code{cmake}
//! cmake_minimum_required(VERSION 3.28)
//! project(tts-fetch LANGUAGES CXX)
//!
//! include(FetchContent)
//! FetchContent_Declare(tts GIT_REPOSITORY "https://github.com/jfalcou/tts.git" GIT_TAG main)
//! set(TTS_BUILD_TEST OFF CACHE BOOL "" FORCE)
//! FetchContent_MakeAvailable(tts)
//!
//! add_executable(test_tts main.cpp)
//! target_link_libraries(test_tts PUBLIC tts::tts)
//! @endcode
//!
//! @subsection setup-source With a git clone
//!
//! Clone **TTS**, configure it without its tests, and install it under a prefix:
//!
//! @code
//! $ git clone https://github.com/jfalcou/tts.git
//! $ cmake -S tts -B build -DTTS_BUILD_TEST=OFF -DCMAKE_INSTALL_PREFIX=path/to/install
//! $ cmake --install build
//! @endcode
//!
//! A CMake project then finds the installed **TTS** by `find_package` when the prefix is in
//! `CMAKE_PREFIX_PATH`:
//!
//! @code{cmake}
//! find_package(tts CONFIG REQUIRED)
//! target_link_libraries(test_tts PUBLIC tts::tts)
//! @endcode
//!
//! Any other project adds the `include` directory of the prefix to its include path.
//!
//! @subsection setup-standalone With the standalone files
//!
//! The `standalone` branch has **TTS** as two files, `tts.hpp` and `benchmarks.hpp`, which are
//! copied into the tree of a project. Extract the archive of the branch, and rename the extracted
//! directory `tts`:
//!
//! @code
//! $ wget https://github.com/jfalcou/tts/archive/refs/heads/standalone.tar.gz
//! $ tar xzf standalone.tar.gz
//! $ mv tts-standalone tts
//! @endcode
//!
//! The parent of `tts` then goes in the include path, so that `#include <tts/tts.hpp>` finds
//! `tts.hpp`.
//!
//! @section setup-benchmarks Benchmark utilities
//!
//! The [benchmark utilities](@ref tools-benchmarks) are in `tts/benchmarks.hpp`, which needs
//! `nanobench.h` in the include path of the executable.
//!
//! When the CMake option `TTS_BENCHMARKS` is on, **TTS** fetches nanobench v4.6.0 through CPM and
//! defines the `tts::benchmarks` target: the project has nothing to install. This target links
//! `tts::tts` and puts the directory of `nanobench.h` on the include path. The option is `OFF` by
//! default, and goes in the `OPTIONS` of `CPMAddPackage`:
//!
//! @code{cmake}
//! cmake_minimum_required(VERSION 3.28)
//! project(tts-bench LANGUAGES CXX)
//!
//! include(cpm.cmake)
//!
//! CPMAddPackage ( NAME tts
//!                 GIT_REPOSITORY "https://github.com/jfalcou/tts.git"
//!                 GIT_TAG main
//!                 OPTIONS "TTS_BUILD_TEST OFF" "TTS_BENCHMARKS ON"
//!               )
//!
//! add_executable(my_bench my_bench.cpp)
//! target_link_libraries(my_bench PRIVATE tts::benchmarks)
//! @endcode
//!
//! With FetchContent, `set(TTS_BENCHMARKS ON CACHE BOOL "" FORCE)` is placed before
//! `FetchContent_MakeAvailable(tts)`, as `TTS_BUILD_TEST` is.
//!
//! With the CMake option `TTS_EXTERNAL_DEPENDENCIES` on, **TTS** fetches nothing. It requires
//! `COPACABANA_SOURCE_DIR` to name the directory of a copacabana source tree, and looks for
//! `nanobench.h` in the paths CMake searches, or in the directory that `TTS_NANOBENCH_INCLUDE_DIR`
//! names.
//!
//! An installed **TTS** has `tts/benchmarks.hpp`, and the standalone files also have
//! `benchmarks.hpp`, but neither defines the `tts::benchmarks` target. A benchmark built against
//! them needs [nanobench](https://nanobench.ankerl.com/tutorial.html#installation) v4.6.0 to be
//! installed, and the directory of `nanobench.h` to be on the include path.
//!
//! @section setup-first First program
//!
//! `tts/tts.hpp` declares the macros and the functions of **TTS**, the benchmark utilities aside.
//! The `main` function of a test executable is generated in the one translation unit that defines
//! @ref TTS_MAIN before that include:
//!
//! @snippet case.cpp snippet
//!
//! <div class="section_buttons">
//!
//! | Previous |                            Next |
//! |:---------|--------------------------------:|
//! |          | [Getting Started](@ref tts101) |
//!
//! </div>
//==================================================================================================
