Compile-Time Cost {#compile-time}
=================

@tableofcontents

# Standard headers in TTS {#compile-time-headers}

## Objectives {#compile-time-why}

**TTS** is header-only, and a test suite has dozens or hundreds of small translation units, each
of which includes `<tts/tts.hpp>`. No separately compiled object amortizes the parsing, so each
header included by **TTS** is parsed once per test file and per build, in every project that uses
the library. For **TTS** alone, the CI rebuilds the suite on more than a dozen combinations of
compiler, system, and standard library for each pull request, so a header added to a widely
included file adds its parsing time to each of those builds. **TTS** therefore defines small
replacements for the facilities it needs, listed in @ref compile-time-precedent, rather than
including the standard headers.

## Costly headers {#compile-time-cost}

A header is measured before it is included, since its cost cannot be told from its name. That cost
is the time the header adds to a minimal `TTS_MAIN` translation unit compiled at `-std=c++20` by
`g++ 15.2` and `clang++ 22.1`, best of eight runs.

Header            | g++    | clang++ | Replacement
----------------- | ------ | ------- | ----------------------------------------------
`<chrono>`        | +500ms | +920ms  | `now_ns()` in `tools/clock.hpp`
`<regex>`         | +250ms | +370ms  | none, not used
`<thread>`        | +200ms | +260ms  | none, not used
`<memory>`        | +150ms | +240ms  | `file_guard` in `tools/file.hpp`
`<sstream>`       | +140ms | +210ms  | `tts::text` in `tools/text.hpp`
`<iostream>`      | +140ms | +200ms  | `fputs` on a `FILE*`, in place of `std::cout`
`<functional>`    | +90ms  | +140ms  | `callable` in `tools/erased.hpp`
`<string>`        | +90ms  | +140ms  | @ref tts::text in `tools/text.hpp`
`<unordered_map>` | +60ms  | +80ms   | none, not used
`<vector>`        | +60ms  | +90ms   | `tts::buffer` in `tools/buffer.hpp`
`<map>`           | +50ms  | +70ms   | none, not used
`<array>`         | +10ms  | +20ms   | a C array sized by a constant

## Acceptable headers {#compile-time-fine}

A standard header is allowed when it adds no measurable compile time:

- Two translation units, identical but for the header, are compiled with `-std=c++20 -c` five to
  eight times each, and their best times are compared.
- `g++` and `clang++` are both measured, since the same header costs them differently.
- The pull request that adds the header gives both times.

`<windows.h>` is included only on the Windows branch of `tools/clock.hpp`, guarded by
`WIN32_LEAN_AND_MEAN` and `NOMINMAX`. Measured on `cl.exe`, it costs nothing relative to an empty
translation unit, and less than declaring by hand the three functions it provides.
Platform-specific code is measured on that platform.

Nearly every **TTS** header includes `engine/deps.hpp`, which already includes the acceptable
headers, so using one of them costs nothing more.

## TTS replacements {#compile-time-precedent}

Five files in `tools/` replace [costly standard headers](@ref compile-time-cost), and each is a
model for a new replacement:

+ `tools/clock.hpp`: `now_ns()`, a portable monotonic timer in nanoseconds built on
`clock_gettime` or `QueryPerformanceCounter`, in place of `std::chrono`.
+ `tools/file.hpp`: `file_guard`, a move-only RAII `FILE*` wrapper, in place of `std::unique_ptr`.
+ `tools/text.hpp`: `tts::text`, a minimal string type built on `malloc` and `snprintf`, in place
of `std::string` and the string streams of `<sstream>`.
+ `tools/buffer.hpp`: `tts::buffer`, a minimal `malloc`-based dynamic array, in place of
`std::vector`.
+ `tools/erased.hpp`: `callable`, a type-erased wrapper that stores each `TTS_CASE` body, in
place of `std::function`.

# Other test libraries {#compile-time-comparison}

At each publication of the documentation, a benchmark builds test executables with **TTS** and
five other test libraries and measures the CPU time of their compilation and link at
`-std=c++20 -O0`. The other libraries are [doctest](https://github.com/doctest/doctest),
[Catch2](https://github.com/catchorg/Catch2), [GoogleTest](https://github.com/google/googletest),
[Boost.Test](https://github.com/boostorg/test), and [ut](https://github.com/boost-ext/ut). An
executable has to run and pass before its time is kept. A chart point is the median time of its builds, and its whisker spans the shortest and the longest of them.
The benchmark runs on a different CI machine at each publication, so only the times measured in
the same publication are comparable.

## Protocol {#compile-time-comparison-protocol}

@htmlinclude bench-meta.html

## Test code {#compile-time-comparison-code}

Every test is the same trivial case, which passes: two integers `a` and `b = a + 1`, and three
checks.

- `a` equal to its value
- `a` different from `b`
- `a` less than `b`

For every library, the test uses the checks shown in its documentation, and these checks report
both operands of a failure. Each library is built in its default configuration. doctest and Catch2
are measured a second time, as doctest fast and Catch2 fast, each with the setting that its
documentation lists for faster compilation.

A multi-file executable has one file per test, plus a runner file when the library compiles its
runner with the tests. A single-file executable contains its tests. For a library whose runner is
compiled with the tests, the executable contains the runner as well.

@tab_begin

@tab{TTS}

  A unit that defines `TTS_MAIN` before `<tts/tts.hpp>` compiles the runner. That unit is a
  separate `main.cpp`, or the test file of a single-file executable. `TTS_EQUAL`, `TTS_NOT_EQUAL`,
  and `TTS_LESS` compare two values and report both on failure.

  ```cpp
  // main.cpp
  #define TTS_MAIN
  #include <tts/tts.hpp>

  // test.cpp
  #include <tts/tts.hpp>

  TTS_CASE("case 0")
  {
    int a = 0, b = 0 + 1;
    TTS_EQUAL(a, 0);
    TTS_NOT_EQUAL(a, b);
    TTS_LESS(a, b);
  };
  ```

@tab{doctest}

  A test file contains no runner. Each executable links a library that the benchmark builds once per
  compiler from `doctest.h` with `DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN` defined, as doctest's own
  `doctest_with_main` target does. The library build is excluded from the other results, and its
  time is reported under @ref compile-time-comparison-mains. `CHECK` decomposes the expression it
  receives to report both operands of a failure. The binary form `CHECK_EQ(a, b)` costs less per
  test. The doctest fast series measures the same files and the library built with
  `DOCTEST_CONFIG_SUPER_FAST_ASSERTS`, which the doctest documentation lists as the setting for
  the fastest compile times.

  ```cpp
  // runner, built once into a library
  #define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
  #include <doctest/doctest.h>

  // test.cpp
  #include <doctest/doctest.h>

  TEST_CASE("case 0")
  {
    int a = 0, b = 0 + 1;
    CHECK(a == 0);
    CHECK(a != b);
    CHECK(a < b);
  }
  ```

@tab{Catch2}

  A test file contains no runner. Each executable links a library that the benchmark builds once per
  compiler from the [Catch2](https://github.com/catchorg/Catch2) sources, `main` included, as
  `Catch2WithMain` does. The library build is excluded from the other results, and its time is
  reported under @ref compile-time-comparison-mains. `CHECK` decomposes its expression, as in
  doctest. The Catch2 fast series measures the same files and the library built with
  `CATCH_CONFIG_FAST_COMPILE`, which the Catch2 documentation lists as the setting for faster
  compilation of assertions.

  ```cpp
  // test.cpp
  #include <catch2/catch_test_macros.hpp>

  TEST_CASE("case 0")
  {
    int a = 0, b = 0 + 1;
    CHECK(a == 0);
    CHECK(a != b);
    CHECK(a < b);
  }
  ```

@tab{GoogleTest}

  A test file contains no runner. Each executable links, with `-pthread`, a library that the
  benchmark builds once per compiler from `gtest-all.cc` and `gtest_main.cc`, as `gtest_main` does.
  The library build is excluded from the other results, and its time is reported under
  @ref compile-time-comparison-mains.
  `EXPECT_EQ`, `EXPECT_NE`, and `EXPECT_LT` receive the two operands as separate arguments.

  ```cpp
  // test.cpp
  #include <gtest/gtest.h>

  TEST(Suite, Case0)
  {
    int a = 0, b = 0 + 1;
    EXPECT_EQ(a, 0);
    EXPECT_NE(a, b);
    EXPECT_LT(a, b);
  }
  ```

@tab{Boost.Test}

  The benchmark uses the Boost.Test installed on the build machine, and a machine without
  Boost.Test gives no Boost.Test results. A test file contains no runner. Each executable links a
  library that the benchmark builds once per compiler from a unit that defines `BOOST_TEST_MODULE`
  and includes `boost/test/included/unit_test.hpp`. This compiled form is the usage recommended in
  the Boost.Test documentation. The library build is excluded from the other results, and its time
  is reported under @ref compile-time-comparison-mains. `BOOST_TEST` decomposes its expression.

  ```cpp
  // runner, built once into a library
  #define BOOST_TEST_MODULE bench
  #include <boost/test/included/unit_test.hpp>

  // test.cpp
  #include <boost/test/unit_test.hpp>

  BOOST_AUTO_TEST_CASE(case_0)
  {
    int a = 0, b = 0 + 1;
    BOOST_TEST(a == 0);
    BOOST_TEST(a != b);
    BOOST_TEST(a < b);
  }
  ```

@tab{ut}

  A static object of the [ut](https://github.com/boost-ext/ut) header runs the tests from its
  destructor, so `main` is empty and each test file compiles the runner. `eq`, `neq`, and `lt`
  compare plain `int` and report both values, where `1_i` would create a type per value. The tests
  of a file share one `suite`, since `suite<"name">` creates an instantiation per name.

  ```cpp
  // test.cpp
  #include <boost/ut.hpp>
  using namespace boost::ut;
  static suite<"s0"> s0 = [] {
    "case 0"_test = [] {
      int a = 0, b = 0 + 1;
      expect(eq(a, 0));
      expect(neq(a, b));
      expect(lt(a, b));
    };
  };
  ```

@tab_end

## Include cost {#compile-time-comparison-include}

A test file with neither runner nor test, compiled with `-c`. The
[ut](https://github.com/boost-ext/ut) header declares its runner, which the first test
instantiates. The test files include no standard header: the code under test adds its own, the
same for every library.

@tab_begin

@tab{g++}
@htmlinclude bench-include-gcc.html

@tab{clang++}
@htmlinclude bench-include-clang.html

@tab_end

## Runner libraries {#compile-time-comparison-mains}

[doctest](https://github.com/doctest/doctest), [Catch2](https://github.com/catchorg/Catch2),
[GoogleTest](https://github.com/google/googletest), and [Boost.Test](https://github.com/boostorg/test)
link their runner from a library, compiled from its sources once per compiler and per build tree.
Every executable of these four libraries links the runner library, and the compilation and link
time measured for an executable excludes the runner library build. Each bar is one build of the
library.

@tab_begin

@tab{g++}
@htmlinclude bench-mains-gcc.html

@tab{clang++}
@htmlinclude bench-mains-clang.html

@tab_end

## Smallest executable {#compile-time-comparison-one}

An executable built from one file with one test. For **TTS** and
[ut](https://github.com/boost-ext/ut), the file also contains the runner. For the other libraries,
the executable links the runner library measured under @ref compile-time-comparison-mains.

@tab_begin

@tab{g++}
@htmlinclude bench-one-gcc.html

@tab{clang++}
@htmlinclude bench-one-clang.html

@tab_end

## Single-file executables {#compile-time-comparison-cases}

An executable built from one file that contains the runner and a growing number of tests. For some
libraries, the runner's compile time varies more between two builds than the time that 50
tests add, so no cost per test can be derived from these builds. The cost per test is measured
without the runner under @ref compile-time-comparison-tests.

@tab_begin

@tab{g++}
@htmlinclude bench-cases-gcc.html

@tab{clang++}
@htmlinclude bench-cases-clang.html

@tab_end

## Marginal cost of a test {#compile-time-comparison-tests}

A test file with 200 tests and no runner, compiled with `-c`. The cost per test is the time of this
file minus the time of the same file with one test, divided by 199. That difference excludes the
first test and the code it instantiates once, such as the [ut](https://github.com/boost-ext/ut)
runner.

@tab_begin

@tab{g++}
@htmlinclude bench-tests-gcc.html

@tab{clang++}
@htmlinclude bench-tests-clang.html

@tab_end

## Multi-file executables {#compile-time-comparison-files}

An executable built from a runner and a growing number of files of one test each, linked
together. **TTS** compiles its runner once, in its own file.
[doctest](https://github.com/doctest/doctest), [Catch2](https://github.com/catchorg/Catch2),
[GoogleTest](https://github.com/google/googletest), and [Boost.Test](https://github.com/boostorg/test)
link it, and [ut](https://github.com/boost-ext/ut) compiles it in each file.

@tab_begin

@tab{g++}
@htmlinclude bench-files-gcc.html

@tab{clang++}
@htmlinclude bench-files-clang.html

@tab_end
