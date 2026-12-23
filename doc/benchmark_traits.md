Custom Traits {#benchmarking-traits}
=============

@tableofcontents

tts::bench::basic_benchmark takes as its template parameter a traits class, which adapts the
benchmark to the types of a library. The traits provide four members:

- `input` builds what each function runs on.
- `environment` returns a line of text printed above the table.
- `batch` returns the number of elements a call processes.
- `unit` returns the element name that the column headers use in place of `elem`.

tts::bench::benchmark is tts::bench::basic_benchmark with tts::bench::default_traits. Under
these traits:

- each function runs on its buffers unchanged.
- no line is printed above the table.
- a call processes one element, named `elem`.

A traits class is any class that defines, as static functions, the members it changes. The
benchmark takes the others from tts::bench::default_traits.

# Input {#benchmarking-traits-input}

`input(tts::type<Row>, values)` returns what the function runs on, by value or by reference.
**TTS** calls it once on each buffer of a row, before the measurement. Like a buffer, the result
provides `size()` and `operator[]`.

`Row` is the type given to @ref TTS_REGISTER_BENCHMARK. Only the traits use it, and it can differ
from the buffers' value type. When no overload of `input` accepts a row's type, its function
runs on the buffers unchanged.

Here, `input` has an overload for `double` alone. The `double` function then runs on the `float`
buffer converted with tts::bench::convert, while the `float` function runs on the buffer
unchanged. Both functions run on the same values and share a table, whereas a
@ref benchmarking-design-types "template test case" gives each type a table of its own. A call
to tts::bench::convert converts a buffer for a single test case, while the traits convert the
buffers of every `double` row in every benchmark that uses them:

@godbolt{doc/benchmarks/traits.cpp,snippet}

@warning An `input` that does not accept the buffer's type is ignored, and the function
runs on the buffer unchanged. Compilation fails only when the function does not accept the
values of that buffer.

# Environment {#benchmarking-traits-environment}

`environment()` returns a line of text as a tts::text, which can name the instruction set that
the executable was built for. **TTS** prints the line above the table, under the `Assertions`
line and the notes. The default returns an empty text, and no line is printed.

Here, the line is `Built for AVX2` or `Built without AVX2`, according to the compiler flags:

@godbolt{doc/benchmarks/environment.cpp,snippet}

Built without AVX2 flags, the benchmark prints:

```text
# Benchmarking for: `exp`
> Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
> Note: the OS blocks the performance counters, so none are displayed.

Built without AVX2

| Name     | ns/elem |  min |  max | err% | N | Speedup | Eff. | elem/s |
|:---------|--------:|-----:|-----:|-----:|--:|--------:|-----:|-------:|
| std::exp |    3.11 | 2.67 | 7.09 | 2.5% | 1 |   x1.00 |    - |   322M |
```

# Batch {#benchmarking-traits-batch}

`batch(tts::type<Row>)` returns the number of elements that a call processes, which the `N`
column shows. When no overload of `batch` accepts a row's type, its batch is 1. **TTS**
divides each measured time by the batch, so that `ns/elem` is a time per element in every row.

`Eff.` is the baseline's time per call divided by the function's time per call. From the times
per element, it equals \f$\mathrm{Speedup} \times N_{\mathrm{baseline}} / N\f$. When the
baseline computes the same result an element at a time, `Eff.` is the
[parallel efficiency](@ref benchmarking-results-efficiency).

Here, `pack` is an alias of `std::array<float, 4>`, since the macro would split a type whose
name contains a comma. The function in the `pack` row processes four `float` values per call,
taken from the buffer that the scalar function reads value by value:

@godbolt{doc/benchmarks/batch.cpp,snippet}

On one machine, the benchmark prints:

```text
# Benchmarking for: `sqrt by batch`
> Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
> Note: the OS blocks the performance counters, so none are displayed.

Four floats per pack

| Name        | ns/elem |   min |  max | err% | N |            Speedup |  Eff. | elem/s |
|:------------|--------:|------:|-----:|-----:|--:|-------------------:|------:|-------:|
| one float   |   0.642 | 0.630 | 1.28 | 1.1% | 1 |              x1.00 |     - |  1.56G |
| four floats |   0.590 | 0.581 | 1.11 | 1.1% | 4 | x1.09 [1.05, 1.09] | 27.2% |  1.70G |
```

With an `N` of 4 and a speedup of 1.09, the `four floats` row has an `Eff.` of 27.2%. `roots`
computes its four square roots in sequence, which keeps its speedup near 1. A function four
times faster than the baseline would have a speedup of 4 and an `Eff.` of 100%.

@warning **TTS** divides each time by the batch, whatever the function computes. If the traits
give a row a batch of `N` while its function processes a single element per call, as when its
`input` is ignored, its `ns/elem` is `N` times too small.

# Throughput {#benchmarking-traits-throughput}

The throughput of a function is the amount it processes per second, in a unit that fits the
function: elements, bytes, or floating-point operations. **TTS** prints it in the `elem/s`
column. The amount a call processes can depend on its data, as with the size of a vector or a
matrix. In these cases, two members of the traits compute the amount from the row's inputs and
name its unit:

- `batch(tts::type<Row>, inputs...)` returns the amount a call processes, computed from the
  row's inputs.
  - The inputs are the results of `input`, one per buffer of the row, in parameter order.
  - The amount is computed before each repetition of the row, and applies to every call of that
    repetition.
  - When the traits define both forms of `batch`, this one is used.
- `unit()` returns the unit name as a tts::text. That name replaces `elem` in the
  columns `ns/elem`, `elem/s`, `cyc/elem`, `ins/elem`, and `bra/elem`.

Here, the benchmark compares two dot-product implementations by their throughput in
floating-point operations. The third argument of tts::bench::random sets the size of each vector
to 4096 values. A dot product of vectors of \f$n\f$ values performs \f$2n\f$ floating-point
operations, since each value takes a multiplication and an addition.

`input` wraps each buffer in a single `std::span`, so that a call runs over the whole vector.
The span views the copy of the buffer that the benchmark keeps until `run()` returns.

The rows are registered with the type `float`, which selects these overloads whatever
parameters the functions take. `batch` counts two operations per value of the first input, and
`unit` names them `flop`:

@godbolt{doc/benchmarks/flops.cpp,snippet}

On one machine, the benchmark prints:

```text
# Benchmarking for: `dot`
> Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5
> Note: the OS blocks the performance counters, so none are displayed.

| Name               | ns/flop |   min |   max | err% |     N |              Speedup | Eff. | flop/s |
|:-------------------|--------:|------:|------:|-----:|------:|---------------------:|-----:|-------:|
| loop               |   0.212 | 0.210 | 0.448 | 0.9% | 8.19k |                x1.00 |    - |  4.71G |
| std::inner_product |   0.212 | 0.204 | 0.469 | 1.3% | 8.19k | x0.997 [0.988, 1.00] |    - |  4.71G |
```

Both rows process 8192 flops per call, which the `N` column shows as `8.19k`. From 1000 upward,
the `N` column abbreviates its numbers with the suffixes `k`, `M`, `G`, and `T`, as the `elem/s`
column does. The `Eff.` column shows `-`, since both
rows process the same amount per call.

<div class="section_buttons">

| Previous                                         | Next |
|:-------------------------------------------------|-----:|
| [Reading the Results](@ref benchmarking-results) |      |

</div>
