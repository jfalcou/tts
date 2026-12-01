#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  benchmarking-results  Reading the Results
//!
//! @tableofcontents
//!
//! A benchmark prints one table per tts::bench::benchmark, and @ref TTS_RUN_BENCHMARK returns the
//! numbers of each row to the test case.
//!
//! @section benchmarking-results-timings Timings
//!
//! Here is a run of the hypot benchmark on another machine, which blocks the CPU performance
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
//! rest of the output shows what the CPU performance counters record, how stable the measurements
//! are, and whether assertions are enabled.
//!
//! @subsection benchmarking-results-time Time per element
//!
//! All times are per element, where @ref TTS_RUN_BENCHMARK counts one element per value of its
//! buffers:
//!
//! - `ns/elem` is the median time per element, in nanoseconds: the median over the epochs of each
//!   repetition, then the median of these medians.
//! - `min` and `max` are the times of the fastest and of the slowest epoch.
//! - `elem/s` is the number of elements per second, the inverse of `ns/elem`, with a `k`, `M`,
//!   `G`, or `T` suffix.
//!
//! @subsection benchmarking-results-speedup Speedup
//!
//! **TTS** measures each row several times, 5 by default, each time over all its epochs. The fourth
//! argument of tts::bench::benchmark and `--repetitions=N` on the [command line](@ref cli) change
//! that count.
//!
//! Each repetition of a row is compared with the same repetition of the baseline, which gives one
//! speedup per repetition. `Speedup` gives the median of these speedups, then their lowest and
//! highest values in brackets, so a range that contains 1 leaves the two functions undecided. A
//! single repetition prints no brackets. In the run above, the naive formula is 2.34 times faster
//! than `std::hypot`, between 2.23 and 2.39 over the 5 repetitions.
//!
//! @warning All the repetitions of a row run before those of the next row, so a load on the machine
//! moves the whole range, which can then exclude 1 for two functions of the same speed. Another
//! compiler, other flags such as `-march=native`, or another processor give another speedup, and so
//! can another process of the same executable.
//!
//! @subsection benchmarking-results-efficiency Efficiency
//!
//! `N` is the number of elements that one call processes, and `Eff.` is the speedup divided by `N`,
//! in percent. It serves to compare a regular function with a parallel one, such as a SIMD
//! version whose calls each process `N` elements. At 100%, the parallel row processes its elements
//! `N` times faster than the regular one.
//!
//! When `N` is 1, `Eff.` equals the speedup, so the table prints `-` in its place.
//!
//! @subsection benchmarking-results-stability Stability
//!
//! The `err%` of a row is the median of \f$|t - m| / t\f$ over the epochs of a repetition, where
//! \f$t\f$ is the time per element of an epoch and \f$m\f$ the median of these times. It measures
//! how much the epochs fluctuate, which is different from the uncertainty of their median. With
//! several repetitions, the table gives the median of their values. Here, `std::cbrt` is measured
//! once, over 5 epochs, without warmup:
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
//! The `err%` of this row, 6.5%, reaches the threshold of 5%, so **TTS** flags the measurement as
//! unstable. A `~` follows the value, and a note above the table says so. The threshold applies to
//! the value before it is rounded, so a printed 5.0% can appear without a `~`.
//!
//! With so few epochs and no warmup, this row is easily unstable, and its `err%` is itself
//! unreliable. A single epoch gives an `err%` of 0%. A row is also unstable when the machine is
//! busy with other work, or when the processor changes its clock frequency. Run the benchmark again
//! on a quiet machine, or with more epochs, before reading anything into its speedup.
//!
//! An `err%` under 5% does not make a row accurate either: a load that slows most epochs raises the
//! median and leaves `err%` small.
//!
//! @subsection benchmarking-results-counters Performance counters
//!
//! `cyc/elem`, `ins/elem`, `bra/elem`, and `miss%` come from the CPU
//! [performance counters](https://nanobench.ankerl.com/tutorial.html#output-columns): the cycles,
//! the instructions, and the branches per element, and the share of mispredicted branches. When the
//! system blocks these counters, as containers and virtual machines often do, the table leaves out
//! these four columns, and a note above it says so. On Linux, the setting
//! [perf_event_paranoid](https://www.kernel.org/doc/html/latest/admin-guide/sysctl/kernel.html#perf-event-paranoid)
//! decides whether they are blocked.
//!
//! @section benchmarking-results-information Information
//!
//! The quoted line under the title gives the settings of the run:
//!
//! - `Assertions` reads `enabled` when `NDEBUG` is not defined in the source file of the benchmark,
//!   and `disabled` when it is. Assertions left enabled in the measured functions run inside the
//!   measured calls, so a benchmark built without `NDEBUG` measures them too. Add `-DNDEBUG` to the
//!   compiler flags to remove them.
//! - `Epochs` is the number of epochs of each repetition.
//! - `Warmup` is the number of passes over the buffers, not measured, before the first repetition.
//! - `Repetitions` is the number of times each row is measured.
//!
//! With assertions enabled and the default counts, the benchmark prints this line:
//!
//! @code{.unparsed}
//! > Assertions: enabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//! @endcode
//!
//! @section benchmarking-results-measurement Checks on measurements
//!
//! @ref TTS_RUN_BENCHMARK returns the tts::bench::measurement of its row, which contains the
//! numbers of the table before rounding, so a test case can check them:
//!
//! - `time`, `fastest`, and `slowest` are the `ns/elem`, `min`, and `max` columns in microseconds
//!   per element instead of nanoseconds, so a `time` of 0.003 appears as 3.00 in the table.
//! - `error` is the `err%` column divided by 100, 0.05 for 5%.
//! - `speedup`, `speedup_min`, and `speedup_max` are the speedup of the `Speedup` column and the
//!   bounds in its brackets.
//!
//! Between two rows other than the baseline, the speedup of B over A is the `time` of A divided by
//! the `time` of B. Here, both functions take a few nanoseconds per element, and the first case
//! checks that each takes less than one microsecond per element. The second case takes the seven
//! fields with a
//! [structured binding](https://en.cppreference.com/w/cpp/language/structured_binding), which
//! follows their order of declaration, and checks that the speedup lies within its range:
//!
//! @snippet benchmarks/measurement.cpp snippet
//!
//! @warning A check on a measurement can fail on a busy machine without any regression. On a
//! machine shared with other work, the `ns/elem` of one function varied by a factor of 2 over 30
//! runs. The two rows of a speedup are measured one after the other, so a load during one of them
//! moves the speedup. An `error` under 0.05 does not make a row accurate, since a load that slows
//! most epochs leaves it small, and a single epoch gives 0. A case that leaves out the checks of
//! its unstable rows, `if(reference.error < 0.05)` around each, still needs another check,
//! @ref TTS_PASS for instance, or **TTS** reports it as invalid.
//!
//! @section benchmarking-results-csv CSV file
//!
//! With `-d` or `--dump` on the [command line](@ref cli), a benchmark also writes the times of its
//! epochs to `<title>.csv` in the working directory, replacing any file of that name, such as the
//! one of another benchmark with the same title.
//!
//! `--dump=<prefix>` puts a prefix before that name, which may include a path, so that several runs
//! keep their files: `--dump=out/run1-` writes `out/run1-<title>.csv`, in a directory that has to
//! exist.
//!
//! The file contains:
//!
//! - a first line with the names of the rows, in quotes.
//! - one line per epoch, with the time per element of every row, in seconds. The epochs of the
//!   first repetition come first.
//!
//! The functions are measured one after the other, so the epochs on one line were taken at
//! different times. If the file cannot be opened, for instance because the title contains a `/`, a
//! note above the table gives its name.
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
