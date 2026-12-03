#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  setup  Setup
//!
//! @tableofcontents
//!
//! @section setup-requirements Requirements
//!
//! **TTS** is a C++20 library, which builds with the following compilers, tools, and libraries:
//!
//! - g++ 11.1 or newer
//! - clang 13 or newer
//! - Visual Studio 2022, MSVC 19.30.30709.0
//! - clang-CL 15.0.1 or newer
//! - emscripten 3.1.14
//! - CMake 3.28 or newer
//! - nanobench v4.6.0, if benchmarks are used
//!
//! @section setup-source Install from the source
//!
//! Clone the source of **TTS** from GitHub:
//!
//! @code
//! $ git clone https://github.com/jfalcou/tts.git
//! @endcode
//!
//! The `tts` directory then contains the whole source. Create a `build` directory in it, and
//! generate the build system there with **CMake**. The commands below use Ninja, but any other
//! generator works:
//!
//! @code
//! $ mkdir build
//! $ cd build
//! $ cmake .. -G Ninja
//! @endcode
//!
//! Build and install **TTS** with the `install` target. The default destination, `/usr/local`,
//! requires root privileges:
//!
//! @code
//! $ sudo ninja install
//! @endcode
//!
//! Set another destination with the `CMAKE_INSTALL_PREFIX` option when configuring:
//!
//! @code
//! $ cmake .. -G Ninja -DCMAKE_INSTALL_PREFIX=path/to/install
//! $ ninja install
//! @endcode
//!
//! A CMake project then finds the installed **TTS** with `find_package(tts)` and links the
//! `tts::tts` target. Any other project adds the `include` directory of the installation to its
//! include path.
//!
//! The installation includes `tts/benchmarks.hpp`, but defines no `tts::benchmarks` target. To
//! build a benchmark against it,
//! [install nanobench](https://nanobench.ankerl.com/tutorial.html#installation) v4.6.0, and add the
//! directory of `nanobench.h` to the include path.
//!
//! @section setup-standalone Standalone setup
//!
//! **TTS** also comes as standalone files, which a project copies into its own tree instead of
//! handling **TTS** as a dependency. Fetch the archive of the `standalone` branch, extract it, and
//! rename the extracted directory `tts`. Add the parent of `tts` to the include path, so that
//! `#include <tts/tts.hpp>` finds `tts.hpp`:
//!
//! @code
//! wget https://github.com/jfalcou/tts/archive/refs/heads/standalone.tar.gz
//! tar xzf standalone.tar.gz
//! mv tts-standalone tts
//! @endcode
//!
//! The directory also contains `benchmarks.hpp`, the header of the
//! [benchmark utilities](@ref tools-benchmarks). This header includes `<tts/tts.hpp>`. To use it,
//! [install nanobench](https://nanobench.ankerl.com/tutorial.html#installation) v4.6.0, add the
//! directory of `nanobench.h` to the include path, and include `<tts/benchmarks.hpp>` in a
//! benchmark.
//!
//! @section setup-fetchcontent CMake FetchContent
//!
//! With the FetchContent module of CMake, declare **TTS**, turn its own tests off, make it
//! available, and link the `tts::tts` target:
//!
//! @code{cmake}
//! ##==================================================================================================
//! ## Project setup
//! ##==================================================================================================
//! cmake_minimum_required(VERSION 3.28)
//! project(tts-fetch LANGUAGES CXX)
//!
//! include(FetchContent)
//! FetchContent_Declare(tts GIT_REPOSITORY "https://github.com/jfalcou/tts.git" GIT_TAG main)
//! set(TTS_BUILD_TEST OFF)
//! FetchContent_MakeAvailable(tts)
//!
//! add_executable(test_tts main.cpp)
//! target_link_libraries(test_tts PUBLIC tts::tts)
//! @endcode
//!
//! @section setup-cpm Setup with CPM
//!
//! With [CPM](https://github.com/cpm-cmake/CPM.cmake), add **TTS** as a package with its own tests
//! turned off, and link the `tts::tts` target:
//!
//! @code{cmake}
//! ##==================================================================================================
//! ## Project setup
//! ##==================================================================================================
//! cmake_minimum_required(VERSION 3.28)
//! project(tts-cpm LANGUAGES CXX)
//!
//! # Setup CPM - See https://github.com/cpm-cmake/CPM.cmake#adding-cpm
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
//! @section setup-benchmarks Benchmark utilities
//!
//! The CMake option `TTS_BENCHMARKS` is `OFF` by default. When it is enabled, **TTS** defines the
//! target `tts::benchmarks` for the [benchmark utilities](@ref tools-benchmarks). This target links
//! `tts::tts` and adds the include path of `nanobench.h`. For that target, **TTS** fetches
//! [nanobench](https://nanobench.ankerl.com) v4.6.0 through CPM, so the project has nothing to
//! install. With CPM, the option goes in the `OPTIONS` of `CPMAddPackage`:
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
//! With FetchContent, `set(TTS_BENCHMARKS ON)` comes before `FetchContent_MakeAvailable(tts)`.
//!
//! With the CMake option `TTS_EXTERNAL_DEPENDENCIES` on, **TTS** fetches nothing. It requires
//! `COPACABANA_SOURCE_DIR`, and looks for `nanobench.h` in the paths CMake searches, or in the
//! directory that `TTS_NANOBENCH_INCLUDE_DIR` names.
//==================================================================================================
