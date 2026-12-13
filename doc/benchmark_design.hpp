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
//! - The epochs are the measurements. In each epoch, **TTS** runs complete passes over the buffers
//!   for about 1 ms, hundreds of passes for a function that takes a few nanoseconds per call and a
//!   single pass when one pass takes more than 1 ms, and divides the time of the epoch by the
//!   number of elements processed.
//!
//! In both steps, **TTS** marks the result of every call as used, so that the compiler cannot
//! remove the call.
//!
//! @warning `ns/elem` is the inverse of a throughput, the time per element in a loop over buffers
//! that stay in the cache when they fit in it. A single call on data out of the cache can take much
//! longer, and no column of the table measures that latency.
//!
//! @section benchmarking-design-counts Epoch, warmup, and repetition counts
//!
//! By default, each function gets 100 warmup passes over its buffers, then 5 repetitions of 101
//! epochs each. The repetitions give the range of each speedup. With fewer epochs or fewer
//! repetitions, a benchmark takes less time, but its medians vary more from one run to the next.
//!
//! **TTS** measures the repetitions in rounds. A round measures one repetition of every function,
//! and each round starts at the row after the one that started the round before it. With two
//! functions `a` and `b`, five rounds measure `a b`, `b a`, `a b`, `b a`, and `a b`. The first round
//! starts at a row that depends on the seed of the run.
//!
//! Each repetition begins with one additional epoch, which is left out of every column of the table.
//! This epoch can take longer than the ones that follow, since the function measured before it has
//! left its own data in the cache.
//!
//! The three counts can be changed in two ways:
//!
//! - Pass the number of epochs, the number of warmup passes, and the number of repetitions as the
//!   second, third, and fourth constructor arguments of tts::bench::benchmark.
//! - Pass `--epochs=N`, `--warmup=N`, and `--repetitions=N` on the [command line](@ref cli). Each
//!   option replaces its count in every benchmark of the executable, whatever the constructor
//!   arguments.
//!
//! An even number of epochs or of repetitions is raised to the next odd number, so that each median
//! is a measured value.
//!
//! Here, `std::cbrt` gets 10 warmup passes, then 3 repetitions of 21 epochs each:
//!
//! @snippet benchmarks/counts.cpp snippet
//!
//! @section benchmarking-design-inputs Input data
//!
//! A benchmark takes its input data from any random-access container, one with `size()` and
//! `operator[]`, such as a `std::vector` or a tts::buffer. Fill the container with any values, or
//! use the functions that generate random ones:
//!
//! - tts::bench::roll returns one random value, uniformly distributed in value between two
//!   bounds, both included. A loop that calls it for each element, or for each field of an
//!   element, fills any container.
//! - tts::bench::random returns a tts::buffer already filled with such values. Its third argument
//!   is the number of values, tts::bench::size by default, which is 1024.
//!
//! tts::bench::roll and tts::bench::random work for every arithmetic type, `bool` included. Between
//! `false` and `true`, a value is `true` with probability 1/2.
//!
//! Run all the functions on the same values, and choose values similar to those the functions
//! receive in real use. Some functions are slower on huge or tiny values than on ordinary ones, and
//! the values determine how often a branch is mispredicted.
//!
//! Here, a buffer of intervals is filled from two random values per element, and a buffer of 64
//! flags is generated:
//!
//! @snippet benchmarks/inputs.cpp snippet
//!
//! The random values come from the random generator of the run. Its seed is printed when the
//! executable starts, and the [`--seed` option](@ref cli) sets it explicitly. Passing the printed
//! seed to this option runs the benchmark again on the same values.
//!
//! All the test cases of an executable draw from the same generator, in the order in which they
//! run. The input data of a case therefore depends on the cases that ran before it, and changes
//! when the [`--shard` option](@ref cli) skips some of them.
//!
//! @section benchmarking-design-functions Functions
//!
//! @ref TTS_REGISTER_BENCHMARK copies its function and its buffers, and the rows appear in the
//! order of the macros. The function is called once per index of its buffers, and the shortest
//! buffer sets the number of calls.
//!
//! A variable that the function captures by reference, such as a sum declared in the test case, is
//! used when `run()` measures the row, and must live until `run()` returns.
//!
//! A function that returns `void` has no result to mark as used, and the compiler may remove its
//! calls unless each one has a side effect, such as a write into a variable declared outside the
//! function.
//!
//! The function can be a lambda, a
//! [callable object](https://en.cppreference.com/w/cpp/named_req/Callable), or the name of a
//! function, which is passed as a function pointer.
//!
//! @note The name of an overloaded function, such as `std::exp`, cannot be passed, since it names
//! several functions. Call such a function from a lambda.
//!
//! Here, four cases benchmark a lambda that halves its argument, a function passed by name that
//! computes the same division, `std::exp` called from a lambda, and a lambda that returns `void`
//! and adds its argument to a sum declared in the case:
//!
//! @snippet benchmarks/calls.cpp snippet
//!
//! @warning The compiler may keep calls through a function pointer indirect, which slows the
//! function down and changes its speedup. In a run of this example, `halve` took 1.00 ns per call
//! when passed by name, and the lambda that does the same division took 0.406 ns. Call such a
//! function from a lambda to measure it as a direct call.
//!
//! @section benchmarking-design-baseline Baseline
//!
//! **TTS** compares every row of a table with the first one, called the baseline. The `Speedup`
//! column gives how many times faster than the baseline each function runs. Put first the reference
//! function, such as the standard function or the implementation being replaced. Functions that
//! need another baseline go in another tts::bench::benchmark, which prints a table of its own.
//!
//! A benchmark prints its table from its call to `run()`, so the tables of a test case appear in
//! the order of these calls.
//!
//! @section benchmarking-design-types Types
//!
//! A template test case, written with @ref TTS_CASE_TPL, runs once per type and builds one
//! benchmark per type. Each type gets its own table and its own baseline.
//!
//! Put the name of the type in the title by joining tts::typename_ to a string literal.
//! A buffer generated inside the case gets new values for each type.
//!
//! Here, `std::sin` and its cubic Taylor polynomial are benchmarked in `float` and in `double`:
//!
//! @snippet benchmarks/types.cpp snippet
//!
//! To compare two types on the same values, benchmark both in one regular test case, one on a
//! buffer and the other on a copy of it converted with tts::bench::convert. Here, `std::sin` runs
//! in `float` and in `double` on the same values, as two rows of one table:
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
