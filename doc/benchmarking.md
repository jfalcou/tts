First Benchmark {#benchmarking}
===============

@tableofcontents

A benchmark runs a piece of code many times and reports statistics on the time it takes, since a
single call is too short to measure and its time varies. A call to a small function takes a few
nanoseconds, less than it takes to read the clock. Its time also depends on its arguments and on
the code that ran before it, and other work on the machine changes it as well.

**TTS** benchmarks functions in addition to testing them, and works around both problems. It
calls a function once per element of the input buffers, which is a pass over the buffers. It
repeats these passes for about 1 ms and divides the measured time by the number of elements
processed. Such a measurement is an epoch. **TTS** repeats the epochs with the same data for
every function and reports their median times. It takes the measurements with
[nanobench](https://nanobench.ankerl.com).

A benchmark takes the functions to compare and their input data, and prints how long each
function takes. A complete benchmark fits in a single test case.

Here, `std::hypot` is compared with the naive formula `std::sqrt(x * x + y * y)`:

@godbolt{doc/benchmarks/hypot.cpp,snippet}

# Input data {#benchmarking-inputs}

The functions run on values generated once, before anything is measured. The time spent
generating them then stays out of the measurements, and every function runs on the same data.
`tts::bench::random<T>(mini, maxi)` returns a tts::buffer of random values of type `T`,
uniformly distributed between `mini` and `maxi`. The buffer has 1024 values unless a size is
passed as the third argument. Since `std::hypot` takes two arguments, the benchmark uses two
buffers:

```cpp
auto x = tts::bench::random<double>(-100., 100.);
auto y = tts::bench::random<double>(-100., 100.);
```

# Functions {#benchmarking-functions}

Each function is called once per element and takes one parameter per buffer.
The first call receives `x[0]` and `y[0]`, the second `x[1]` and `y[1]`, and so on up to the
last element.

Write the functions as [lambdas](https://en.cppreference.com/w/cpp/language/lambda) or as
[callable objects](https://en.cppreference.com/w/cpp/named_req/Callable):

```cpp
auto hypot = [](double u, double v) { return std::hypot(u, v); };
auto naive = [](double u, double v) { return std::sqrt(u * u + v * v); };
```

# Benchmark {#benchmarking-benchmark}

A tts::bench::benchmark collects the results in a table whose title is passed when the benchmark
is constructed. Each @ref TTS_REGISTER_BENCHMARK adds a function to the benchmark as a row of
the table, and measures nothing.

The macro takes the benchmark and a row type and name, then the function and its buffers. It
copies the function and the buffers. The row type is used only by
[custom traits](@ref benchmarking-traits), and here it is the value type of the buffers.

The member function @ref tts::bench::basic_benchmark::run "run()" then measures the rows,
alternating between them. It prints the table and returns the measurements. A benchmark
destroyed before its rows are measured makes its test case invalid.

The first row is the baseline, and every other row is compared with it:

```cpp
tts::bench::benchmark b("hypot");
TTS_REGISTER_BENCHMARK(b, double, "std::hypot", hypot, x, y);
TTS_REGISTER_BENCHMARK(b, double, "naive", naive, x, y);
b.run();
```

# Test case {#benchmarking-case}

Write a benchmark inside a [regular test case](@ref tutorial), with @ref TTS_MAIN and
@ref TTS_CASE as in a test file. A benchmark file differs from a test file in three ways:

- Include `tts/benchmarks.hpp` instead of `tts/tts.hpp` in every file that contains a benchmark.
  `tts/benchmarks.hpp` includes `tts/tts.hpp` and provides the benchmark utilities.
- Include it as well in the file that defines @ref TTS_MAIN, even when that file contains no
  benchmark. The header provides the implementation of nanobench in that file only, and the link
  fails without it.
- Add a check to the case, since **TTS** reports a test case without a check as invalid:
  - a check that the functions agree on the input data, with @ref TTS_ULP_EQUAL for instance. In
    the example, both functions have to agree within 2 ULP on every pair of values.
  - a check of the tts::bench::measurement that `run()` returns for a row. Its times are in
    nanoseconds per element.
  - @ref TTS_PASS when neither applies.

# Build {#benchmarking-build}

With **TTS** added by CPM or FetchContent, turn on its
[`TTS_BENCHMARKS` option](@ref setup-benchmarks), and link the executable to the
`tts::benchmarks` target:

```cmake
add_executable(my_bench my_bench.cpp)
target_link_libraries(my_bench PRIVATE tts::benchmarks)
```

An [installed](@ref setup-git-clone) or a [standalone](@ref setup-standalone) **TTS** has no
`tts::benchmarks` target and does not provide nanobench.
[Install nanobench](https://nanobench.ankerl.com/tutorial.html#installation) v4.6.0, and add the
directory that contains `nanobench.h` to the executable's include path.

@warning Build a benchmark with the project's release flags, with optimizations on and assertions
off, such as `-O3 -DNDEBUG`. Otherwise the benchmark measures code that differs from the code that
ships. The output shows whether assertions are enabled in the benchmark file. It does not show,
however, whether optimizations are on.

# Output {#benchmarking-output}

Run the executable like any test. `b.run()` prints the table inside the test case, so the table
appears after the `TEST:` line of the case and before its result:

```text
# Benchmarking for: `hypot`
> Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5

| Name       | ns/elem |  min |  max | err% | N |            Speedup | Eff. | elem/s | cyc/elem | ins/elem | bra/elem | miss% |
|:-----------|--------:|-----:|-----:|-----:|--:|-------------------:|-----:|-------:|---------:|---------:|---------:|------:|
| std::hypot |    3.97 | 3.93 | 4.90 | 0.1% | 1 |              x1.00 |    - |   252M |    14.28 |    63.18 |    10.59 |  0.1% |
| naive      |    1.20 | 1.20 | 1.27 | 0.0% | 1 | x3.30 [3.27, 3.34] |    - |   831M |     4.33 |    15.00 |     1.00 |  0.1% |
```

The numbers depend on the machine and on the compiler. In this run, `std::hypot` takes 3.97 ns
per element, while the naive formula is 3.30 times faster at 1.20 ns. `std::hypot` does more
work to avoid overflow and underflow in the squares. The `ins/elem` and `bra/elem` columns give
63 instructions and 10.6 branches per element for it. The naive formula takes 15 instructions,
and its only branch is the loop over the buffers. Each table column is explained in
[Reading the Results](@ref benchmarking-results).

<div class="section_buttons">

| Previous |                                              Next |
|:---------|--------------------------------------------------:|
|          | [Designing a Benchmark](@ref benchmarking-design) |

</div>
