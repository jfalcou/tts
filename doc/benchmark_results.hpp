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
//! Here is one run of the hypot benchmark, on a machine that blocks the CPU performance counters:
//!
//! @code{.unparsed}
//! # Benchmarking for : `hypot`
//! > Assertions: disabled - Epochs: 101 - Warmup: 100
//! > Note: the OS blocks the performance counters so none are displayed.
//!
//! | Name       | ns/elem |  min |  max | err% | N | Speedup |   Eff. |    elem/s |
//! |:-----------|--------:|-----:|-----:|-----:|--:|--------:|-------:|----------:|
//! | std::hypot |    3.12 | 3.03 | 5.27 | 1.8% | 1 |   x1.00 | 100.0% | 320662785 |
//! | naive      |    1.25 | 1.18 | 3.25 | 1.1% | 1 |   x2.50 |      - | 801564182 |
//! @endcode
//!
//! Each row gives two main numbers, the time per element and the speedup over the baseline. In this
//! run, `std::hypot` takes 3.12 ns per element, and the naive formula is 2.50 times faster. The
//! rest of the output shows what the CPU performance counters record, how stable the measurements
//! are, and whether assertions are enabled. An element is one index of the buffers, and a call
//! processes `N` elements. The table has the following columns:
//!
//! - `ns/elem` is the median time per element over the epochs of the row, in nanoseconds. `min` and
//!   `max` are the fastest and the slowest of these epochs. `elem/s` is the inverse of the median.
//! - `err%` measures how much the epochs fluctuate around their median.
//! - `Speedup` is the median time of the baseline divided by the median time of the row.
//! - `N` is the number of elements that one call processes.
//! - `Eff.` is the speedup divided by `N`, in percent. When `N` is 1, `Eff.` equals the speedup, so
//!   the table prints `-` in its place, except on the baseline, where it reads 100%.
//! - `cyc/elem`, `ins/elem`, `bra/elem`, and `miss%` come from the CPU performance counters: the
//!   cycles, the instructions, and the branches per element, and the share of mispredicted
//!   branches. When the system blocks these counters, as containers and virtual machines often do,
//!   the table leaves out these four columns, and a note above it says so. On Linux, the setting
//!   [perf_event_paranoid](https://www.kernel.org/doc/html/latest/admin-guide/sysctl/kernel.html#perf-event-paranoid)
//!   decides whether they are blocked.
//!
//! @section benchmarking-results-speedup Speedup
//!
//! A speedup is the ratio of two medians from one run, and the table gives no confidence interval
//! for it. Run the same executable several times to see how much a speedup varies, with the same
//! `--seed` to keep the input data, or with different seeds to vary it as well. Here, five runs use
//! five sets of input data:
//!
//! @code{.sh}
//! for seed in 1 2 3 4 5
//! do
//!   ./my_bench --seed=$seed
//! done
//! @endcode
//!
//! @warning A speedup holds for one executable on one machine. Another compiler, other flags such
//! as `-march=native`, or another processor give another speedup, which more runs of the same
//! executable do not show.
//!
//! @section benchmarking-results-stability Stability
//!
//! The `err%` of a row is the median of \f$|t - m| / t\f$ over its epochs, where \f$t\f$ is the
//! time per element of an epoch and \f$m\f$ the median of these times. It measures how much the
//! epochs of one run fluctuate, which is different from the uncertainty of their median. With few
//! epochs, `err%` is unreliable, and a single epoch gives 0%.
//!
//! At 5% or more, **TTS** flags the measurement as unstable. A `~` follows the value, and a note
//! above the table says so. The threshold applies to the value before it is rounded, so a printed
//! 5.0% can appear without a `~`.
//!
//! A row is often unstable because the machine is busy with other work, because the processor
//! changes its clock frequency, or because the row has too few epochs. Run the benchmark again on a
//! quiet machine, or with more epochs, before reading anything into its speedup.
//!
//! An `err%` under 5% does not make a row accurate either: a load that slows most epochs raises the
//! median and leaves `err%` small.
//!
//! Here, `std::cbrt` is measured over 5 epochs without warmup:
//!
//! @code{.unparsed}
//! # Benchmarking for : `cbrt`
//! > Assertions: disabled - Epochs: 5 - Warmup: 0
//! > Note: the OS blocks the performance counters so none are displayed.
//! > Note: ~ marks an unstable measurement, with an err% of 5% or more.
//!
//! | Name      | ns/elem |  min |  max |   err% | N | Speedup |   Eff. |    elem/s |
//! |:----------|--------:|-----:|-----:|-------:|--:|--------:|-------:|----------:|
//! | std::cbrt |    9.75 | 7.27 | 11.7 | 16.4%~ | 1 |   x1.00 | 100.0% | 102534632 |
//! @endcode
//!
//! @section benchmarking-results-assertions Assertions
//!
//! The `Assertions` line reads `enabled` when `NDEBUG` is not defined in the source file of the
//! benchmark, and `disabled` when it is. Assertions left enabled in the measured functions run
//! inside the measured calls, so a benchmark built without `NDEBUG` measures them too. Add
//! `-DNDEBUG` to the compiler flags to remove them. With assertions enabled, the benchmark prints
//! this line:
//!
//! @code{.unparsed}
//! > Assertions: enabled - Epochs: 101 - Warmup: 100
//! @endcode
//!
//! @section benchmarking-results-measurement Checks on measurements
//!
//! @ref TTS_RUN_BENCHMARK returns the tts::bench::measurement of its row, which holds the numbers
//! of the table before rounding, so a test case can check them:
//!
//! - `time`, `fastest`, and `slowest` hold the `ns/elem`, `min`, and `max` columns in microseconds
//!   per element instead of nanoseconds, so a `time` of 0.003 appears as 3.00 in the table.
//! - `error` is the `err%` column divided by 100, 0.05 for 5%.
//!
//! The speedup of a row B over a row A is the `time` of A divided by the `time` of B, which is the
//! `Speedup` column of B when A is the baseline. Here, both functions take a few nanoseconds per
//! element, and the first case checks that the time of each stays under one microsecond. The second
//! case takes the four fields with a [structured
//! binding](https://en.cppreference.com/w/cpp/language/structured_binding), which follows their
//! order of declaration, `time`, `fastest`, `slowest`, and `error`:
//!
//! @snippet benchmarks/measurement.cpp snippet
//!
//! @warning A check on a measurement can fail on a busy machine without any regression. On a
//! machine shared with other work, the median time of a row varied by a factor of 2 over 30 runs.
//! The two rows of a speedup are measured one after the other, so a load during one of them moves
//! the speedup. An `error` under 0.05 does not make a row accurate, since a load that slows most
//! epochs leaves it small, and a single epoch gives 0. A case that leaves out the checks of its
//! unstable rows, `if(m.error < 0.05)` around each, still needs another check,
//! @ref TTS_PASS for instance, or **TTS** reports it as invalid.
//!
//! @section benchmarking-results-csv CSV file
//!
//! With `-d` or `--dump` on the [command line](@ref cli), a benchmark also writes the times of
//! its epochs to `<title>.csv` in the working directory. That file replaces any file of that name,
//! such as the file of a previous run or of another benchmark with the same title. To keep the
//! files of several runs, give each run a prefix, a path included: `--dump=out/run1-` writes
//! `out/run1-<title>.csv`, in a directory that has to exist. The first line
//! holds the names of the rows, in quotes. Each following line holds one epoch, with the time per
//! element of every row, in seconds. The functions are measured one after the other, so the epochs
//! on one line were taken at different times. If the file cannot be opened, for instance because
//! the title contains a `/`, a note above the table gives its name. Here are the first lines of
//! `hypot.csv`, from the hypot benchmark:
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
