#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  benchmarking-results  Reading the Results
//!
//! @tableofcontents
//!
//! A tts::bench::benchmark prints its results as one table. @ref TTS_RUN_BENCHMARK also returns the
//! results of its function as a tts::bench::measurement, whose fields can be checked in a test
//! case.
//!
//! @section benchmarking-results-timings Timings
//!
//! Here is the output of the hypot benchmark on another machine, which blocks the CPU performance
//! counters:
//!
//! @code{.unparsed}
//! # Benchmarking for : `hypot`
//! > Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//! > Note: the OS blocks the performance counters so none are displayed.
//!
//! | Name       | ns/elem |  min |  max | err% | N |            Speedup | Eff. | elem/s |
//! |:-----------|--------:|-----:|-----:|-----:|--:|-------------------:|-----:|-------:|
//! | std::hypot |    2.91 | 2.80 | 7.34 | 2.3% | 1 |              x1.00 |    - |   344M |
//! | naive      |    1.24 | 1.19 | 2.34 | 2.8% | 1 | x2.34 [2.23, 2.39] |    - |   805M |
//! @endcode
//!
//! Each row gives two main numbers, the time per element and the speedup over the baseline. In this
//! run, `std::hypot` takes 2.91 ns per element, and the naive formula is 2.34 times faster. The
//! rest of the output shows how stable the measurements are, whether assertions are enabled, and
//! what the CPU performance counters record when they are available.
//!
//! @subsection benchmarking-results-time Time per element
//!
//! All times are per element:
//!
//! - `ns/elem` is the median time per element, in nanoseconds: the median over the epochs of each
//!   repetition, then the median of these medians.
//! - `min` and `max` are the times of the fastest and of the slowest epoch of all the repetitions.
//! - `elem/s` is the number of elements per second, the inverse of `ns/elem`, with a suffix `k`,
//!   `M`, `G`, or `T` for thousands, millions, billions, and trillions.
//!
//! One element is one index of the buffers, unless the
//! [traits](@ref benchmarking-traits-batch) of the benchmark give a function several elements per
//! call.
//!
//! @subsection benchmarking-results-speedup Speedup
//!
//! Each function is measured 5 times by default, and each of these repetitions runs all the epochs.
//! The fourth constructor argument of tts::bench::benchmark and `--repetitions=N` on the
//! [command line](@ref cli) set the number of repetitions.
//!
//! The median time of each repetition of the baseline is divided by the median time of the
//! corresponding repetition of the function, which gives one speedup per repetition. `Speedup`
//! gives the median of these speedups, then their lowest and highest values in brackets. With a
//! single repetition, no brackets are printed. In the run above, the naive formula is 2.34 times
//! faster than `std::hypot`, between 2.23 and 2.39 over the 5 repetitions.
//!
//! @note The run shows a function to be faster than the baseline only when the whole range of its
//! speedup is above 1, and slower only when the whole range is under 1. When the range contains 1,
//! as in `x1.02 [0.97, 1.08]`, some repetitions ran faster than the baseline and others slower, and
//! the run does not show which function is faster.
//!
//! @warning A range above 1 or under 1 does not prove a difference. All the repetitions of a
//! function run before those of the next function. When another program uses the CPU while one of
//! the two compared functions runs, every repetition of that function is slower, and all the
//! speedups shift the same way. Two functions of the same speed can then print
//! `x1.10 [1.08, 1.12]`.
//!
//! @subsection benchmarking-results-efficiency Efficiency
//!
//! - `N` is the number of elements processed by one call, 1 unless the
//!   [traits](@ref benchmarking-traits-batch) of the benchmark set it.
//! - `Eff.` is the speedup divided by `N`, as a percentage.
//!
//! `Eff.` is the [parallel efficiency](https://en.wikipedia.org/wiki/Speedup#Additional_details) of
//! a function that processes `N` elements per call, such as a SIMD version, over a baseline that
//! processes one. At 100%, the function is `N` times faster than the baseline. When `N` is 1,
//! `Eff.` would equal the speedup, and the table prints `-` in its place.
//!
//! @subsection benchmarking-results-stability Stability
//!
//! `err%` measures how much the epoch times of a function fluctuate. Here, the cbrt benchmark of
//! [Designing a Benchmark](@ref benchmarking-design-counts) runs with
//! `--epochs=5 --warmup=0 --repetitions=1`:
//!
//! @code{.unparsed}
//! # Benchmarking for : `cbrt`
//! > Assertions: disabled - Epochs: 5 - Warmup: 0 - Repetitions: 1
//! > Note: the OS blocks the performance counters so none are displayed.
//! > Note: ~ marks an unstable measurement, with an err% of 5% or more.
//!
//! | Name      | ns/elem |  min |  max |  err% | N | Speedup | Eff. | elem/s |
//! |:----------|--------:|-----:|-----:|------:|--:|--------:|-----:|-------:|
//! | std::cbrt |    9.75 | 9.16 | 11.3 | 6.5%~ | 1 |   x1.00 |    - |   103M |
//! @endcode
//!
//! In a repetition, the `err%` of a function is the median of \f$|t - m| / t\f$ over the epochs,
//! where \f$t\f$ is the time per element of an epoch and \f$m\f$ the median of these times. With
//! several repetitions, the table gives the median over the repetitions.
//!
//! The `err%` of this row, 6.5%, reaches the threshold of 5%, so **TTS** flags the measurement as
//! unstable. A `~` follows the value, and a note above the table reports it. The threshold applies
//! to the value before it is rounded, so a printed 5.0% can appear without a `~`.
//!
//! With so few epochs and no warmup, a measurement is likely to be unstable, and its `err%` is
//! itself unreliable. A single epoch gives an `err%` of 0%. Run the benchmark again with more
//! epochs before reading the speedup of an unstable measurement.
//!
//! An `err%` under 5% does not make a measurement accurate, since another program that slows most
//! epochs raises the median and leaves `err%` small.
//!
//! @subsection benchmarking-results-counters Performance counters
//!
//! `cyc/elem`, `ins/elem`, `bra/elem`, and `miss%` are the cycles, the instructions, and the
//! branches per element, and the share of mispredicted branches. **TTS** reads them from the CPU
//! [performance counters](https://nanobench.ankerl.com/tutorial.html#output-columns), on Linux
//! only. On other systems, and on Linux when the setting
//! [perf_event_paranoid](https://www.kernel.org/doc/html/latest/admin-guide/sysctl/kernel.html#perf-event-paranoid)
//! blocks the counters, the table leaves out these four columns, and a note above the table reports
//! their absence.
//!
//! @section benchmarking-results-information Information
//!
//! The `Assertions` line under the title gives the settings of the run:
//!
//! - `Assertions` reads `enabled` when `NDEBUG` is not defined in the source file of the benchmark,
//!   and `disabled` when it is. Assertions left enabled in the measured functions run inside the
//!   measured calls, so a benchmark built without `NDEBUG` measures them too. Add `-DNDEBUG` to the
//!   compiler flags to remove them. A function compiled in another file or library keeps the
//!   assertions of its own build.
//! - `Epochs` is the number of epochs of each repetition.
//! - `Warmup` is the number of unmeasured passes over the buffers before the first repetition.
//! - `Repetitions` is the number of times each function is measured.
//!
//! With assertions enabled and the default counts, the benchmark prints this line:
//!
//! @code{.unparsed}
//! > Assertions: enabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//! @endcode
//!
//! @section benchmarking-results-measurement Checks on measurements
//!
//! @ref TTS_RUN_BENCHMARK returns the tts::bench::measurement of its function. The fields of the
//! measurement are the exact numbers given by the benchmark:
//!
//! - `time`, `fastest`, and `slowest` are the `ns/elem`, `min`, and `max` columns in microseconds
//!   per element instead of nanoseconds, so a `time` of 0.003 appears as 3.00 in the table.
//! - `error` is the `err%` column divided by 100, 0.05 for 5%.
//! - `speedup`, `speedup_min`, and `speedup_max` are the median of the `Speedup` column and the two
//!   bounds in its brackets.
//!
//! Here, the first case contains one check per function, and each check requires the time of its
//! function to stay under one microsecond per element. In the second case, a
//! [structured binding](https://en.cppreference.com/w/cpp/language/structured_binding) gives the
//! seven fields in their order of declaration, and the checks require the time and the speedup to
//! lie within their ranges, and the error to be non-negative:
//!
//! @snippet benchmarks/measurement.cpp snippet
//!
//! @warning A check on a measurement can fail without any regression when other programs run on the
//! machine. The two functions that a speedup compares are measured one after the other, so a
//! program that uses the CPU during one of them shifts the speedup. Wrapping a check in
//! `if(reference.error < 0.05)` skips it for an unstable measurement, but not for a measurement
//! that another program slows evenly. A case whose checks are all skipped needs another check,
//! @ref TTS_PASS for instance, or **TTS** reports it as invalid.
//!
//! @section benchmarking-results-csv CSV file
//!
//! With `-d` or `--dump` on the [command line](@ref cli), a benchmark also writes the times of its
//! epochs to `<title>.csv` in the working directory, replacing any file of that name, such as the
//! file of another benchmark with the same title.
//!
//! `--dump=<prefix>` puts a prefix, which may include a path, before that name, so that several
//! runs keep separate files: `--dump=out/run1-` writes `out/run1-<title>.csv`, in a directory that
//! must already exist.
//!
//! The file contains:
//!
//! - a first line with the names of the rows, in quotes.
//! - one line per epoch, with the time per element of every function, in seconds. The epochs of the
//!   first repetition come first.
//!
//! The functions are measured one after the other, so the times on one line were measured at
//! different moments. If the file cannot be opened, for instance in a directory that does not
//! exist, a note above the table gives its name.
//!
//! Here are the first lines of `hypot.csv`, from the hypot benchmark:
//!
//! @code{.unparsed}
//! "std::hypot","naive"
//! 3.11494e-09,1.33064e-09
//! 3.09032e-09,1.34276e-09
//! 3.21809e-09,1.39597e-09
//! @endcode
//!
//! <div class="section_buttons">
//!
//! | Previous                                          |                                      Next |
//! |:--------------------------------------------------|------------------------------------------:|
//! | [Designing a Benchmark](@ref benchmarking-design) | [Custom Traits](@ref benchmarking-traits) |
//!
//! </div>
//==================================================================================================
