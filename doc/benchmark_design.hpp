#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  benchmarking-design  Designing a Benchmark
//!
//! @tableofcontents
//!
//! @section benchmarking-design-measurement Measurement
//!
//! **TTS** measures each function in two steps:
//!
//! - The warmup runs the function on the buffers without measuring anything, which brings the data
//!   into the cache and trains the branch predictor.
//! - The epochs are the measurements. In each epoch, the function runs through all the buffers back
//!   to back, as many times as fill at least 1 ms: hundreds of passes for a function of a few
//!   nanoseconds. That time is then divided by the number of elements.
//!
//! In both steps, **TTS** marks the result of every call as used, so that the compiler cannot
//! remove the call. The `ns/elem` of a function is the median of its epochs, and, with several
//! repetitions of these epochs, the median of the medians.
//!
//! @warning `ns/elem` is the inverse of a throughput, the time per call in a loop over data already
//! in the cache. A single call on data out of the cache can take much longer, and no column of the
//! table measures that latency.
//!
//! @section benchmarking-design-counts Epoch, warmup, and repetition counts
//!
//! By default, each function gets 100 warmup passes through its buffers, then 101 epochs, and these
//! epochs are repeated 5 times, which gives the range of each speedup. With fewer epochs or fewer
//! repetitions, a slow function takes less time to benchmark, but its median is noisier.
//!
//! The three counts can be changed in two ways:
//!
//! - Pass the number of epochs, the number of warmup passes, and the number of repetitions as the
//!   second, third, and fourth arguments of tts::bench::benchmark.
//! - On the [command line](@ref cli), `--epochs=N`, `--warmup=N`, and `--repetitions=N` override
//!   them for every benchmark in the executable.
//!
//! Here, `std::cbrt` gets 10 warmup passes, then 21 epochs, repeated 3 times:
//!
//! @snippet benchmarks/counts.cpp snippet
//!
//! @section benchmarking-design-inputs Input data
//!
//! A benchmark takes its input data from any random-access container, one with `size()` and
//! `operator[]`, such as a `std::vector` or a tts::buffer. Fill the container with any values, or
//! generate it already filled:
//!
//! - tts::bench::roll returns one random value, uniformly distributed between two bounds, both
//!   included. Called for each element, or for each field of an element, it fills any container.
//! - tts::bench::random returns a `tts::buffer` already filled with such values. Its third argument
//!   is the number of values, tts::bench::size by default, which is 1024.
//! - tts::bench::flip returns a `tts::buffer` of random flags, each `true` or `false` with equal
//!   odds. Its argument is the number of flags, tts::bench::size by default.
//!
//! tts::bench::roll and tts::bench::random work for every arithmetic type. Run all the functions on
//! the same values, chosen like the ones they receive in real use. Some functions are slower on
//! huge or tiny values than on ordinary ones, and a mispredicted branch takes longer than a
//! predicted one.
//!
//! The random values come from the **TTS** random number generator. Its seed is printed when the
//! executable starts, and the [`--seed` option](@ref cli) sets it explicitly. Passing the printed
//! seed back runs the benchmark again on the same values. All the test cases of an executable use
//! the same generator, in the order they run. The input data of a case depends on the cases that
//! ran before it, and changes when `--shard` skips some of them. Here, a buffer of intervals is
//! filled from two random values per element, and a buffer of 64 flags is generated:
//!
//! @snippet benchmarks/inputs.cpp snippet
//!
//! @section benchmarking-design-functions Functions
//!
//! @ref TTS_RUN_BENCHMARK measures its function when execution reaches the macro, and the rows
//! appear in the order of the macros. The function is called once per index of its buffers, and the
//! shortest buffer sets the number of calls.
//!
//! The function can be a lambda, a
//! [callable object](https://en.cppreference.com/w/cpp/named_req/Callable), or the name of a
//! function. The compiler can inline a lambda or a callable object in the measured loop, as it does
//! in regular code. A function name is passed as a function pointer.
//!
//! @note The name of an overloaded function, such as `std::exp`, cannot be passed, since it names
//! several functions. Call such a function from a lambda.
//!
//! Here, three cases benchmark a lambda, a function passed by name that computes the same division,
//! and `std::exp` called from a lambda:
//!
//! @snippet benchmarks/calls.cpp snippet
//!
//! @warning The compiler may keep calls through a function pointer indirect, which slows the
//! function down and changes its speedup. In a run of this example, `halve` took 1.00 ns per call
//! when passed by name, and the lambda that does the same division took 0.406 ns. Inside a lambda,
//! the call to the function is direct, and the compiler can inline it.
//!
//! @section benchmarking-design-baseline Baseline
//!
//! The first row of a table is its baseline, against which the other rows are compared. The
//! `Speedup` of a row is how many times faster than the baseline it runs. Make the first row the
//! function that the others have to beat, the standard function or the implementation to replace.
//! Functions that need another baseline go in another tts::bench::benchmark, which prints a table
//! of its own.
//!
//! A benchmark prints its table from its destructor, so two benchmarks in the same scope print in
//! the reverse order of their construction. Put each benchmark in a block of its own to print the
//! tables in the order of the code.
//!
//! @section benchmarking-design-types Types
//!
//! A function is often benchmarked for several types. A template test case, written with
//! @ref TTS_CASE_TPL, runs once per type and builds one benchmark per type. Each type gets its own
//! table and its own baseline. Put the name of the type in the title with tts::as_text and
//! tts::typename_. A buffer generated inside the case gets new values for each type. Here,
//! `std::sin` and its cubic Taylor polynomial are benchmarked in `float` and in `double`:
//!
//! @snippet benchmarks/types.cpp snippet
//!
//! To run two types on the same values, benchmark both in one regular test case, from one buffer
//! and its copy converted with tts::bench::convert. Here, `std::sin` runs in `float` and in
//! `double` on the same values, as two rows of one table:
//!
//! @snippet benchmarks/convert.cpp snippet
//!
//! <div class="section_buttons">
//!
//! | Previous                             |                                             Next |
//! |:-------------------------------------|-------------------------------------------------:|
//! | [First Benchmark](@ref benchmarking) | [Reading the Results](@ref benchmarking-results) |
//!
//! </div>
//==================================================================================================
