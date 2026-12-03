#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  benchmarking-traits  Custom Traits
//!
//! @tableofcontents
//!
//! tts::bench::basic_benchmark takes as its template parameter a traits class, which adapts the
//! benchmark to the types of a library. The traits provide three members:
//!
//! - `input` builds what each function runs on.
//! - `environment` returns a line of text printed above the table.
//! - `batch` returns the number of elements one call processes.
//!
//! tts::bench::benchmark is tts::bench::basic_benchmark with tts::bench::default_traits. Under
//! these traits, each function runs on its buffers unchanged, no line is printed, and a call
//! processes one element.
//!
//! A traits class declares, as static functions, only the members that differ from the defaults.
//! The first parameter of `input` and `batch` is a tts::type, written `tts::type<Row>`, where `Row`
//! is the type passed as the second argument of @ref TTS_RUN_BENCHMARK, so that each type of row
//! can have its own overload. A type whose name contains a comma needs an alias, since the macro
//! would split it. For a missing member, and for a row type that no overload accepts, the benchmark
//! uses the member of tts::bench::default_traits.
//!
//! @section benchmarking-traits-input Input
//!
//! `input(tts::type<Row>, values)` is called once per buffer, before the measurement, and returns
//! what the function runs on, by value or by reference. The result provides `size()` and
//! `operator[]`, like a buffer. `Row` need not be the type of the values in the buffers, and only
//! the traits use it. Here, the `double` function runs on the `float` buffer, converted with
//! tts::bench::convert, while the `float` function runs on the buffer unchanged. Both functions run
//! on the same values and share one table, whereas a
//! @ref benchmarking-design-types "template test case" gives each type a table of its own. Unlike a
//! call to tts::bench::convert in each test case, the traits convert the buffer of every row of
//! type `double`, in every benchmark that uses them:
//!
//! @snippet benchmarks/traits.cpp snippet
//!
//! @warning An `input` that does not accept the type of the buffer is ignored, and the function
//! runs on the buffer unchanged. The `batch` of the type of the row still applies, so the `ns/elem`
//! of the row is wrong when the function then processes one element per call. Compilation fails
//! only when the function does not accept the values of that buffer.
//!
//! @section benchmarking-traits-environment Environment
//!
//! `environment()` returns a line of text as a tts::text, such as the instruction set the
//! executable was built for. **TTS** prints it above the table, under the `Assertions` line and the
//! notes. The default returns an empty text, and no line is printed. Here, the line is
//! `Built for AVX2` or `Built without AVX2`, according to the flags of the compiler:
//!
//! @snippet benchmarks/environment.cpp snippet
//!
//! Built without AVX2 flags, the benchmark prints:
//!
//! @code{.unparsed}
//! # Benchmarking for : `exp`
//! > Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//! > Note: the OS blocks the performance counters so none are displayed.
//!
//! Built without AVX2
//!
//! | Name     | ns/elem |  min |  max | err% | N | Speedup | Eff. | elem/s |
//! |:---------|--------:|-----:|-----:|-----:|--:|--------:|-----:|-------:|
//! | std::exp |    3.11 | 2.67 | 7.09 | 2.5% | 1 |   x1.00 |    - |   322M |
//! @endcode
//!
//! @section benchmarking-traits-batch Batch
//!
//! `batch(tts::type<Row>)` returns the number of elements that one call processes, shown in the `N`
//! column. **TTS** divides each measured time by the batch, so that `ns/elem` is a time per element
//! on every row. `Eff.` is the speedup divided by `N`. When the baseline computes the same result
//! one element per call, `Eff.` is the [parallel efficiency](@ref benchmarking-results-efficiency).
//! Here, the function of the row of type `pack` processes four `float` values per call, from the
//! buffer that the scalar function reads one value at a time:
//!
//! @snippet benchmarks/batch.cpp snippet
//!
//! On one machine, the benchmark prints:
//!
//! @code{.unparsed}
//! # Benchmarking for : `sqrt by batch`
//! > Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
//! > Note: the OS blocks the performance counters so none are displayed.
//!
//! Four floats per pack
//!
//! | Name        | ns/elem |   min |  max | err% | N |            Speedup |  Eff. | elem/s |
//! |:------------|--------:|------:|-----:|-----:|--:|-------------------:|------:|-------:|
//! | one float   |   0.642 | 0.630 | 1.28 | 1.1% | 1 |              x1.00 |     - |  1.56G |
//! | four floats |   0.590 | 0.581 | 1.11 | 1.1% | 4 | x1.09 [1.05, 1.09] | 27.2% |  1.70G |
//! @endcode
//!
//! With an `N` of 4 and a speedup of 1.09, the `four floats` row has an `Eff.` of 27.2%. `roots`
//! computes its four square roots one after the other, where a function four times faster than the
//! baseline would reach 100%.
//!
//! @warning **TTS** divides each time by the batch, whatever the function computes. If the traits
//! give a row a batch of `N` and its function processes one element per call, its `ns/elem` is `N`
//! times too small.
//!
//! <div class="section_buttons">
//!
//! | Previous                                         | Next |
//! |:-------------------------------------------------|-----:|
//! | [Reading the Results](@ref benchmarking-results) |      |
//!
//! </div>
//==================================================================================================
