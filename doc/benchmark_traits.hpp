#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  benchmarking-traits  Custom Traits
//!
//! @tableofcontents
//!
//! tts::bench::basic_benchmark takes a traits class as its template parameter, which adapts the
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
//! A traits class declares only the members that change, as static functions. `input` and `batch`
//! take a `tts::type<Row>` as first parameter, where `Row` is the type passed as the second
//! argument of @ref TTS_RUN_BENCHMARK, so that each type of row can have its own overload. For the
//! other rows and the other members, the benchmark uses tts::bench::default_traits.
//!
//! @section benchmarking-traits-input Input
//!
//! `input(tts::type<Row>, values)` is called once on each buffer, before the measurement, and
//! returns what the function runs on, by value or by reference. `Row` need not be the type of the
//! values in the buffers, and only the traits use it. A type whose name contains a comma needs an
//! alias, since the macro would split it. Here, the `double` function runs on the
//! `float` buffer, converted with tts::bench::convert, while the `float` function runs on the
//! buffer unchanged. Both functions run on the same values and share one table, whereas a
//! @ref benchmarking-design-types "template test case" gives each type a table of its own:
//!
//! @snippet benchmarks/traits.cpp snippet
//!
//! @warning An `input` that does not accept the type of the buffer is ignored, and the row runs on
//! the buffer unchanged, while its `batch` still applies. The compiler reports it only when the
//! function does not accept the values of that buffer.
//!
//! @section benchmarking-traits-environment Environment
//!
//! `environment()` returns a line of text that the benchmark prints above the table, under the
//! `Assertions` line and the notes, such as the instruction set the executable was built for. The
//! default returns an empty text, which prints nothing. Here, the line says whether the compiler
//! targeted AVX2:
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
//! on every row. `Eff.` is the speedup divided by `N`. When the baseline is the scalar version of
//! the same computation, `Eff.` is the parallel efficiency. Here, the function of the `pack` row
//! processes four `float` values per call, from the buffer that the scalar function reads one value
//! at a time:
//!
//! @snippet benchmarks/batch.cpp snippet
//!
//! @warning **TTS** divides by the batch whatever the function computes. If the traits give a row a
//! batch of `N` and its function processes one element per call, its `ns/elem` is `N` times too
//! small.
//!
//! <div class="section_buttons">
//!
//! | Previous                                         | Next |
//! |:-------------------------------------------------|-----:|
//! | [Reading the Results](@ref benchmarking-results) |      |
//!
//! </div>
//==================================================================================================
