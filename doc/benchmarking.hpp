#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  benchmarking  First Benchmark
//!
//! @tableofcontents
//!
//! A benchmark runs a piece of code many times and reports statistics on the time it takes, since a
//! single call is too short to measure and its time varies. A call to a small function takes a few
//! nanoseconds, less than it takes to read the clock, and its time changes with its arguments, with
//! the code that ran before it, and with whatever else the machine is doing.
//!
//! **TTS** benchmarks functions as well as it tests them, and works around both problems. It
//! measures a function over as many passes through buffers of input data as fill at least 1 ms, and
//! divides that time by the number of elements. It repeats that measurement, called an epoch, many
//! times, with the same data for every function, and reports the median. A benchmark is given the
//! functions to compare and their input data, and prints how long each function takes. **TTS**
//! takes the measurements with [nanobench](https://nanobench.ankerl.com), and a complete benchmark
//! fits in a single test case.
//!
//! Here, `std::hypot` is compared with the naive formula `std::sqrt(x * x + y * y)`:
//!
//! @snippet benchmarks/hypot.cpp snippet
//!
//! @section benchmarking-inputs Input data
//!
//! The functions run on values generated once, before anything is measured. That way, the time
//! spent generating them stays out of the measurements, and every function runs on the same data.
//!
//! `tts::bench::random<T>(min, max)` returns a buffer of random values of type `T`, uniformly
//! distributed between `min` and `max`. A buffer has 1024 values unless a size is passed as a
//! third argument. Since `std::hypot` takes two arguments, the benchmark uses two buffers:
//!
//! @code{.cpp}
//! auto x = tts::bench::random<double>(-100., 100.);
//! auto y = tts::bench::random<double>(-100., 100.);
//! @endcode
//!
//! @section benchmarking-functions Functions
//!
//! Each function is called once per element and takes one parameter per buffer. The first call
//! receives `x[0]` and `y[0]`, the second `x[1]` and `y[1]`, and so on up to the last element.
//! Write the functions as [lambdas](https://en.cppreference.com/w/cpp/language/lambda) (functions
//! defined where they are used) or as regular
//! [Callable objects](https://en.cppreference.com/w/cpp/named_req/Callable):
//!
//! @code{.cpp}
//! auto hypot = [](double u, double v) { return std::hypot(u, v); };
//! auto naive = [](double u, double v) { return std::sqrt(u * u + v * v); };
//! @endcode
//!
//! @section benchmarking-benchmark Benchmark
//!
//! A tts::bench::benchmark collects the results in a table whose title is passed when the benchmark
//! is constructed. Each @ref TTS_RUN_BENCHMARK then measures a function and adds its row to the
//! table. The macro takes the benchmark, the value type, the row name, the function, and the
//! buffers. The first row is the baseline, and every other row is compared with it:
//!
//! @code{.cpp}
//! tts::bench::benchmark b("hypot");
//! TTS_RUN_BENCHMARK(b, double, "std::hypot", hypot, x, y);
//! TTS_RUN_BENCHMARK(b, double, "naive", naive, x, y);
//! @endcode
//!
//! @section benchmarking-case Test case
//!
//! Write a benchmark inside a [regular test case](@ref tts101), with @ref TTS_MAIN and
//! @ref TTS_CASE as in a test file. A benchmark file differs from a test file in two ways:
//!
//! - Include `tts/benchmarks.hpp` instead of `tts/tts.hpp`. This header brings in `tts/tts.hpp`
//!   and the benchmark utilities. Include it in the file that defines @ref TTS_MAIN, since
//!   nanobench is compiled in that file.
//! - End the case with a check. Measuring a function checks nothing, and **TTS** reports a test
//!   case without a check as invalid. Check that the functions agree on the input data, with
//!   @ref TTS_ULP_EQUAL for instance, or check the tts::bench::measurement that each
//!   @ref TTS_RUN_BENCHMARK returns, whose times are in microseconds. Without such a check,
//!   @ref TTS_PASS is enough. The example checks that both functions agree within 2 ULP on every
//!   pair of values.
//!
//! @section benchmarking-build Build
//!
//! Turn on the [`TTS_BENCHMARKS` option](@ref setup-benchmarks) of **TTS**, and link the
//! executable to the `tts::benchmarks` target:
//!
//! @code{cmake}
//! add_executable(my_bench my_bench.cpp)
//! target_link_libraries(my_bench PRIVATE tts::benchmarks)
//! @endcode
//!
//! @warning Build a benchmark with the release flags of the project, that is, with optimizations
//! on and assertions off, for instance `-O3 -DNDEBUG`. Otherwise the benchmark measures code that
//! differs from the code that ships. The output shows whether assertions are enabled, but not
//! whether optimizations are on.
//!
//! @section benchmarking-output Output
//!
//! Run the executable like any test. The benchmark prints its table when it goes out of scope,
//! here at the end of the test case, so the table appears in the middle of the test report:
//!
//! @code{.unparsed}
//! # Benchmarking for : `hypot`
//! > Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//!
//! | Name       | ns/elem |  min |  max | err% | N |            Speedup | Eff. | elem/s | cyc/elem | ins/elem | bra/elem | miss% |
//! |:-----------|--------:|-----:|-----:|-----:|--:|-------------------:|-----:|-------:|---------:|---------:|---------:|------:|
//! | std::hypot |    3.97 | 3.93 | 4.90 | 0.1% | 1 |              x1.00 |    - |   252M |    14.28 |    63.18 |    10.59 |  0.1% |
//! | naive      |    1.20 | 1.20 | 1.27 | 0.0% | 1 | x3.30 [3.27, 3.34] |    - |   831M |     4.33 |    15.00 |     1.00 |  0.1% |
//! @endcode
//!
//! The numbers depend on the machine and on the compiler. In this run:
//!
//! - The `Assertions` line under the title shows the settings of the run. Assertions are disabled.
//!   Each function first runs 100 warmup passes over the buffers, which are not measured, then 101
//!   epochs, and the epochs are repeated 5 times.
//! - `ns/elem` is the time per element in a loop over the buffers, in nanoseconds. A call processes
//!   one element here, so it is also the time per call: 3.97 ns for `std::hypot` and 1.20 ns for
//!   the naive formula. Each repetition gives the median of its epoch times, and `ns/elem` is the
//!   median of these medians. `min` and `max` are the smallest and the largest epoch times.
//! - `err%` measures how much the epochs fluctuate around their median. Both rows stay under 5%,
//!   the threshold at which a `~` flags a measurement as unstable.
//! - `Speedup` compares each row with the baseline. The naive formula is 3.30 times faster than
//!   `std::hypot`, which does more work to avoid overflow and underflow in the squares. The
//!   brackets give the lowest and the highest speedup over the 5 repetitions, 3.27 and 3.34.
//! - `N` is the number of elements a call processes, 1 here. `Eff.` is the speedup divided by `N`,
//!   in percent. With an `N` of 1, it reads `-`, where it would repeat the speedup.
//! - `elem/s` is the number of elements per second, which is the inverse of the median time. Its
//!   `M` suffix stands for millions.
//! - `cyc/elem`, `ins/elem`, `bra/elem`, and `miss%` come from the CPU performance counters: the
//!   cycles, the instructions, and the branches per element, and the share of mispredicted
//!   branches. `std::hypot` runs 63 instructions and 10.6 branches per element, against 15
//!   instructions for the naive formula, whose only branch is the one of the loop. When the system
//!   blocks these counters, as containers and virtual machines often do, the table leaves out these
//!   four columns, and a note above it says so.
//!
//! This benchmark keeps the default epoch, warmup, and repetition counts, buffers of 1024 values,
//! and one element per call. To choose these for another benchmark, along with its input data, its
//! functions, and its baseline, continue with @ref benchmarking-design "Designing a Benchmark".
//!
//! <div class="section_buttons">
//!
//! | Previous |                                              Next |
//! |:---------|--------------------------------------------------:|
//! |          | [Designing a Benchmark](@ref benchmarking-design) |
//!
//! </div>
//==================================================================================================
