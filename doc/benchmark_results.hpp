#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  benchmarking-results  Reading the Results
//!
//! @tableofcontents
//!
//! A tts::bench::benchmark prints its results as one table, from its member function
//! @ref tts::bench::basic_benchmark::run "run()". `run()` also returns the results of each row as a
//! tts::bench::measurement, whose fields can be checked in a test case.
//!
//! @section benchmarking-results-timings Timings
//!
//! Here is the output of the hypot benchmark on another machine, which blocks the CPU performance
//! counters:
//!
//! @code{.unparsed}
//! # Benchmarking for: `hypot`
//! > Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//! > Note: the OS blocks the performance counters, so none are displayed.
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
//! - `elem/s` is the number of elements per second, \f$10^9\f$ divided by `ns/elem`, with a suffix
//!   `k`, `M`, `G`, or `T` for thousands, millions, billions, and trillions.
//!
//! One element is one index of the buffers, unless the
//! [traits](@ref benchmarking-traits-batch) of the benchmark give a function several elements per
//! call.
//!
//! When the `unit()` of the [traits](@ref benchmarking-traits-throughput) returns `flop`, the columns
//! read `ns/flop` and `flop/s`, and give a time and a rate per floating-point operation.
//!
//! @subsection benchmarking-results-speedup Speedup
//!
//! By default, each function runs 5 [repetitions](@ref benchmarking-design-counts), and each
//! repetition runs all the epochs. The repetitions run in rounds, and a round measures one
//! repetition of every function.
//!
//! The median time of each repetition of the baseline is divided by the median time of the
//! repetition of the function in the same round, which gives one speedup per round. The two
//! repetitions of a speedup run one after the other, so a program that slows the machine for a
//! while slows both and changes their ratio little. `Speedup` gives the median of these speedups,
//! then their lowest and highest values in brackets. The baseline, and every row of a run with a
//! single repetition, have no brackets.
//!
//! In the run above, the naive formula is 2.34 times faster than `std::hypot`, between 2.23 and
//! 2.39 over the 5 rounds. The two `ns/elem` give 2.91 / 1.24 = 2.35. `Speedup` is the median of
//! the five ratios of the rounds, which can differ from this ratio of the two medians.
//!
//! @note A range above 1 means that the function ran faster than the baseline in every round of
//! the run, and a range under 1 that it ran slower in every round. When the range contains 1, as in
//! `x1.02 [0.97, 1.08]`, the function ran faster than the baseline in some rounds and slower in
//! others, and the run does not show which function is faster. A bound printed as `1.00` is rounded
//! to three digits, and may lie on either side of 1.
//!
//! @warning A range above 1 or under 1 does not
//! [prove a difference](@ref benchmarking-results-csv). The speedups of one run share its input
//! data and the state of the machine during the run, which change from one run to the next. Two
//! functions of the same speed can then print `x0.993 [0.991, 0.997]`.
//!
//! @subsection benchmarking-results-efficiency Efficiency
//!
//! - `N` is the number of elements processed by one call, 1 unless the
//!   [traits](@ref benchmarking-traits-batch) of the benchmark set it.
//! - `Eff.` is the time of a call of the baseline divided by the time of a call of the function, as
//!   a percentage.
//!
//! The time of a call is `ns/elem` times `N`, so that
//! \f$\mathrm{Eff.} = \mathrm{Speedup} \times N_{\mathrm{baseline}} / N\f$. When the baseline
//! processes one element per call, `Eff.` is the
//! [parallel efficiency](https://en.wikipedia.org/wiki/Speedup#Additional_details) of a function
//! that processes `N` elements per call, such as a SIMD version: at 100%, the function is `N` times
//! faster than the baseline. When both values of `N` are equal, `Eff.` would equal the speedup, and
//! the table prints `-` in its place.
//!
//! @subsection benchmarking-results-stability Stability
//!
//! `err%` measures how much the epoch times of a function fluctuate. Here, the cbrt benchmark of
//! [Designing a Benchmark](@ref benchmarking-design-counts) runs with
//! `--epochs=5 --warmup=0 --repetitions=1`:
//!
//! @code{.unparsed}
//! # Benchmarking for: `cbrt`
//! > Assertions: disabled - Epochs: 5 - Warmup: 0 - Repetitions: 1
//! > Note: the OS blocks the performance counters, so none are displayed.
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
//! A few slow epochs leave this median small. In the hypot run above, the slowest epoch of
//! `std::hypot` takes 7.34 ns, against a median of 2.91 ns and an `err%` of 2.3%.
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
//! only.
//!
//! On other systems, and on Linux when the setting
//! [perf_event_paranoid](https://www.kernel.org/doc/html/latest/admin-guide/sysctl/kernel.html#perf-event-paranoid)
//! blocks the counters, the table leaves out these four columns, and a note above the table gives
//! the reason.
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
//! - `Epochs` is the number of epochs measured in each repetition, without the
//!   [additional one](@ref benchmarking-design-counts) that begins it.
//! - `Warmup` is the number of unmeasured passes over the buffers before the first repetition of
//!   each function.
//! - `Repetitions` is the number of repetitions of each function, which is the number of rounds.
//!
//! With assertions enabled and the default counts, the benchmark prints this line:
//!
//! @code{.unparsed}
//! > Assertions: enabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//! @endcode
//!
//! @section benchmarking-results-measurement Checks on measurements
//!
//! `run()` returns the tts::bench::measurement of every row, in the order of the rows. The fields of
//! a measurement are the exact numbers given by the benchmark:
//!
//! - `time`, `fastest`, and `slowest` are the `ns/elem`, `min`, and `max` columns, in nanoseconds
//!   per element.
//! - `error` is the `err%` column divided by 100, 0.05 for 5%.
//! - `speedup`, `speedup_min`, and `speedup_max` are the value of the `Speedup` column and the two
//!   bounds in its brackets.
//!
//! Here, the first case contains one check per function, and each check requires the time of its
//! function to stay under 1000 ns per element.
//!
//! In the second case, a
//! [structured binding](https://en.cppreference.com/w/cpp/language/structured_binding) gives the
//! seven fields of the second row in their order of declaration, and the checks require the time
//! and the speedup to lie within their ranges, and the error to be non-negative:
//!
//! @snippet benchmarks/measurement.cpp snippet
//!
//! @warning A check on a measurement can fail without any regression when other programs run on the
//! machine. Wrapping a check in `if(reference.error < 0.05)` skips it for an unstable measurement,
//! but not for a measurement that another program slows evenly. A case whose checks are all skipped
//! needs another check, @ref TTS_PASS for instance, or **TTS** reports it as invalid.
//!
//! @section benchmarking-results-csv CSV file
//!
//! With `-d` or `--dump` on the [command line](@ref cli), each benchmark appends the `ns/elem` of
//! its rows to a file of its own, `<title>.csv`, in the working directory. In that name, every
//! character other than a letter, a digit, `.`, `-`, or `_` becomes `_`, so a benchmark titled
//! `hypot of float` goes to `hypot_of_float.csv`.
//!
//! `--dump=<prefix>` puts a prefix, which may include a path, before that name: `--dump=out/`
//! writes `out/hypot.csv`, in a directory that must already exist. If a file cannot be opened, a
//! note above the table gives its name.
//!
//! The file has one column per row of the table. Its first line, written when the file is created,
//! gives the names of the rows between double quotes, and each run of the executable adds a line
//! with the `ns/elem` of every row in that run. Here is `out/hypot.csv` after three runs of the
//! hypot benchmark with `--dump=out/`:
//!
//! @code{.unparsed}
//! "std::hypot","naive"
//! 3.25568,1.28205
//! 3.28219,1.24039
//! 3.28211,1.25524
//! @endcode
//!
//! A file keeps the lines of earlier runs, so remove the file, or change the prefix, before
//! measuring a changed function. After a row is added, removed, renamed, or moved, the header no
//! longer matches the rows, so the run appends nothing, and a note above the table gives the name
//! of the file. A run appends its line whatever the `err%` of its rows.
//!
//! To compare two functions, run the executable 10 times or more with the same prefix, load the
//! file on [codebenchmarking.com](https://codebenchmarking.com), and select the columns of the two
//! functions. Its analysis follows the
//! [statistical methodology for analyzing performance](https://codereckons.com/articles/statistical-methodology-for-analyzing-performance),
//! tests whether one function is faster than the other on the machine of the runs, and estimates
//! by how much.
//!
//! Each run takes its seed from the time in seconds, unless the [`--seed` option](@ref cli) fixes
//! it, so two runs started in different seconds generate different input data. All the functions
//! of a run receive the same values. The seed also selects the function measured first in the first
//! round, which therefore varies from one run to the next.
//!
//! A file has one time per row and per run, since the epochs of one run share the state of the
//! machine during that run and vary less than the runs do. A comparison of the epochs of one run
//! can therefore show a difference between two functions of the same speed.
//!
//! <div class="section_buttons">
//!
//! | Previous                                          |                                      Next |
//! |:--------------------------------------------------|------------------------------------------:|
//! | [Designing a Benchmark](@ref benchmarking-design) | [Custom Traits](@ref benchmarking-traits) |
//!
//! </div>
//==================================================================================================
