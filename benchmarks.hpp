//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tts.hpp>

#if defined(TTS_MAIN) && !defined(ANKERL_NANOBENCH_IMPLEMENT)
#define ANKERL_NANOBENCH_IMPLEMENT
#endif
#include <nanobench.h>

#include <cstdint>
#include <cstdio>
#include <string>
#include <type_traits>

//======================================================================================================================
//! @defgroup tools-benchmarks Benchmark Utilities
//! @brief Tools for benchmarking functions with [nanobench](https://nanobench.ankerl.com) and
//! printing their times and speedups as Markdown tables.
//!
//! `tts/benchmarks.hpp` provides:
//!
//! - tts::bench::basic_benchmark, which measures functions and prints a table of results, and
//!   tts::bench::benchmark, which is its form with tts::bench::default_traits.
//! - @ref TTS_REGISTER_BENCHMARK, which adds a function to a benchmark as a row of its table.
//! - tts::bench::random, tts::bench::roll, and tts::bench::convert, which build input data, and
//!   tts::bench::size, the default size of a generated buffer.
//!
//! The header includes `tts/tts.hpp` and `nanobench.h`. The
//! [`TTS_BENCHMARKS` option](@ref setup-benchmarks) adds the directory of `nanobench.h` to the
//! include path. The `standalone` branch provides the header unchanged, as `benchmarks.hpp`,
//! [next to `tts.hpp`](@ref setup-standalone).
//!
//! The translation unit that defines @ref TTS_MAIN must include this header, which provides the
//! implementation of nanobench in that unit only:
//! @code
//! #define TTS_MAIN
//! #include <tts/benchmarks.hpp>
//! @endcode
//!
//! @groupheader{Example}
//! @godbolt{doc/benchmarks/hypot.cpp,snippet}
//! @{
//======================================================================================================================

//======================================================================================================================
//! @defgroup tts_register_benchmark TTS_REGISTER_BENCHMARK
//! @ingroup tools-benchmarks
//! @brief Registers a function over buffers of arguments as a row of a benchmark.
//======================================================================================================================
//! @def TTS_REGISTER_BENCHMARK
//! @ingroup tts_register_benchmark
//!
//! The macro copies the function and the buffers, and measures nothing. The member function
//! tts::bench::basic_benchmark::run measures every registered row:
//!
//! - The traits of the benchmark build the input of each row from each buffer, before any timing.
//! - The function is called once per index of the inputs, up to the size of the shortest one.
//! - The result of each call is kept from being optimized away. A function that returns `void`
//!   has no result, and the compiler may remove its calls when they have no side effect, such as
//!   a write into a variable declared outside the function.
//!
//! A variable that the function captures by reference must live until `run()` returns.
//!
//! The macro adds no check to the enclosing @ref TTS_CASE, which is reported as invalid when it
//! contains no check. A benchmark destroyed with a row that `run()` did not measure also makes the
//! case invalid.
//!
//! The macro accepts a benchmark whose type depends on a template parameter, such as a
//! `tts::bench::basic_benchmark<traits<T>>` in a @ref TTS_CASE_TPL.
//!
//! @param RUNNER Benchmark that receives the row.
//! @param TYPE   Type of the row, passed to the traits as `tts::type<TYPE>`.
//!               `tts::bench::default_traits` does not use it. A type whose name contains a comma
//!               needs an alias.
//! @param NAME   Name of the row in the table.
//! @param FUNC   Function to measure: a lambda, a
//!               [callable object](https://en.cppreference.com/w/cpp/named_req/Callable), or a
//!               function pointer. Calls through a function pointer may not be inlined. Every
//!               call goes to one copy of `FUNC`, made when the macro runs.
//! @param ...    Buffers of arguments, one per parameter of `FUNC`, in parameter order.
//!
//! @groupheader{Example}
//! @godbolt{doc/benchmarks/hypot.cpp,snippet}
//======================================================================================================================
#define TTS_REGISTER_BENCHMARK(RUNNER, TYPE, NAME, FUNC, ...)                                      \
  (RUNNER).template add<TYPE>(NAME, FUNC, __VA_ARGS__) /**/

namespace tts::bench
{
  //======================================================================================================================
  //! @defgroup tts_bench_size tts::bench::size
  //! @ingroup tools-benchmarks
  //! @brief Default number of values of a buffer generated by tts::bench::random.
  //======================================================================================================================
  //! @ingroup tts_bench_size
  //! @public
  //!
  //! Its value, 1024, is a multiple of the number of lanes of a 128-bit, 256-bit, or 512-bit SIMD
  //! register, for every arithmetic type.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/inputs.cpp,snippet}
  //======================================================================================================================
  inline constexpr std::size_t size = 1024;

  //======================================================================================================================
  //! @defgroup tts_bench_roll tts::bench::roll
  //! @ingroup tools-benchmarks
  //! @brief Generates a random value uniformly distributed over [mini, maxi].
  //======================================================================================================================
  //! @ingroup tts_bench_roll
  //! @public
  //!
  //! The value comes from the random generator of the run, as the values of tts::bench::random do.
  //!
  //! @tparam T   Arithmetic type of the value, `bool` included.
  //! @param mini Inclusive lower bound of the value.
  //! @param maxi Inclusive upper bound of the value.
  //! @return A value of type `T` between `mini` and `maxi`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/inputs.cpp,snippet}
  //======================================================================================================================
  template<typename T>
    requires(std::is_arithmetic_v<T>)
  T roll(T mini, T maxi)
  {
    return tts::_::roll(mini, maxi);
  }

  //======================================================================================================================
  //! @defgroup tts_bench_random tts::bench::random
  //! @ingroup tools-benchmarks
  //! @brief Generates a buffer of `count` random values uniformly distributed over [mini, maxi].
  //======================================================================================================================
  //! @ingroup tts_bench_random
  //! @public
  //!
  //! - A floating-point value is the linear interpolation of the bounds at a uniform fraction,
  //!   rounded to `T`. The probability of a representable value is proportional to the width of
  //!   its rounding interval. `tts::random_value` is log-uniform instead.
  //! - A `bool` value over [false, true] is `true` with probability 1/2.
  //!
  //! The values come from the random generator of the run:
  //!
  //! - `--seed=N` reproduces the values of a run.
  //! - All the cases of an executable share the generator. The values of a case therefore depend
  //!   both on the cases run before it and on `--shard`.
  //!
  //! @tparam T    Arithmetic type of the values, `bool` included.
  //! @param mini  Inclusive lower bound of the values.
  //! @param maxi  Inclusive upper bound of the values.
  //! @param count Number of values to generate (`tts::bench::size` if not specified).
  //! @return A tts::buffer of `count` values of type `T`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/inputs.cpp,snippet}
  //======================================================================================================================
  template<typename T>
    requires(std::is_arithmetic_v<T>)
  tts::buffer<T> random(T mini, T maxi, std::size_t count = size)
  {
    tts::buffer<T> values(count);
    for(auto& v: values)
      v = roll(mini, maxi);
    return values;
  }

  //======================================================================================================================
  //! @defgroup tts_bench_convert tts::bench::convert
  //! @ingroup tools-benchmarks
  //! @brief Converts every value of a buffer to `U`.
  //======================================================================================================================
  //! @ingroup tts_bench_convert
  //! @public
  //!
  //! A function of another type can then run on the same values.
  //!
  //! @tparam U     Type to which every value is converted.
  //! @param values Buffer to convert.
  //! @return A `tts::buffer` of the values `U(v)`, for every value `v` of `values`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/traits.cpp,snippet}
  //======================================================================================================================
  template<typename U, typename T> tts::buffer<U> convert(tts::buffer<T> const& values)
  {
    tts::buffer<U> out;
    for(auto const& v: values)
      out.push_back(U(v));
    return out;
  }

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Default traits of a benchmark.
  //!
  //! Under these traits, the buffers are unchanged, a call processes one element, and no
  //! environment line is printed.
  //!
  //! A traits class customizes tts::bench::basic_benchmark through four static member functions:
  //!
  //! - `input(tts::type<Row>, values)` returns the input of a row of type `Row`, built from the
  //!   buffer `values`, by value or by reference. The result provides <code>%size()</code> and
  //!   `operator[]`. It is called once per buffer, before the measurement.
  //! - `batch(tts::type<Row>)` returns the number of elements processed by one call, for a row of
  //!   type `Row`. `batch(tts::type<Row>, inputs...)` computes it from the results of `input`, in
  //!   the order of the parameters of the function. When both forms accept a row, the second one
  //!   gives its batch.
  //! - `environment()` returns a line of text printed above the table.
  //! - `unit()` returns the name of an element in the columns of the table, `elem` by default.
  //!
  //! A traits class may define any subset of these members, and need not derive from
  //! `default_traits`. The member of `default_traits` is used in place of a missing member, and for
  //! a row type that no overload accepts.
  //!
  //! **TTS** divides each measured time by the batch, whatever the function computes.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/batch.cpp,snippet}
  //======================================================================================================================
  struct default_traits
  {
    //======================================================================================================================
    //! @brief Returns `values` unchanged.
    //!
    //! `values` may be of any type with <code>%size()</code> and `operator[]`.
    //======================================================================================================================
    template<typename Row, typename Buffer>
    static Buffer const& input(tts::type<Row>, Buffer const& values)
    {
      return values;
    }

    //======================================================================================================================
    //! @brief Returns 1, the number of elements processed per call.
    //======================================================================================================================
    template<typename Row> static std::size_t batch(tts::type<Row>)
    {
      return 1;
    }

    //======================================================================================================================
    //! @brief Returns an empty text, for which the benchmark prints no line.
    //======================================================================================================================
    static tts::text environment()
    {
      return tts::text {};
    }

    //======================================================================================================================
    //! @brief Returns `elem`, the name of an element in the columns `ns/elem`, `elem/s`,
    //! `cyc/elem`, `ins/elem`, and `bra/elem`.
    //======================================================================================================================
    static tts::text unit()
    {
      return tts::text("elem");
    }
  };

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Result of the benchmark of a function, returned by tts::bench::basic_benchmark::run.
  //!
  //! - Times are in nanoseconds per element, unrounded. The table prints them with three
  //!   significant digits under 1000 ns and as integers above.
  //! - Times are divided by the batch of the row.
  //! - Speedups are relative to the first row of the benchmark.
  //!
  //! The fields are declared in the order `time`, `fastest`, `slowest`, `error`, `speedup`,
  //! `speedup_min`, and `speedup_max`, which a structured binding follows.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/measurement.cpp,snippet}
  //======================================================================================================================
  struct measurement
  {
    //! @brief Median time per element, in nanoseconds (`ns/elem` column).
    //!
    //! Median over the repetitions of the median over the epochs of each repetition. Both counts
    //! are odd, so each median is a measured value.
    double time;

    //! @brief Time per element of the fastest epoch, in nanoseconds (`min` column).
    double fastest;

    //! @brief Time per element of the slowest epoch, in nanoseconds (`max` column).
    double slowest;

    //! @brief Median absolute percentage error of the epoch times (`err%` column divided by 100).
    //!
    //! Median over the repetitions of the error of each repetition, which the notes of
    //! tts::bench::basic_benchmark define. A measurement is flagged as unstable at 0.05 and above,
    //! and a single epoch gives 0.
    double error;

    //! @brief Median speedup over the first row (`Speedup` column).
    //!
    //! Median over the rounds of \f$t_0 / t\f$, where \f$t_0\f$ and \f$t\f$ are the median times
    //! per element of the baseline function and of the measured function in the same round.
    double speedup;

    //! @brief Lowest speedup over the rounds (first value in the brackets of `Speedup`).
    double speedup_min;

    //! @brief Highest speedup over the rounds (second value in the brackets of `Speedup`).
    double speedup_max;
  };

  namespace _
  {
    inline tts::text digits(double v)
    {
      return v >= 99.95 ? tts::text("%.0f", v) : tts::text("%#.3g", v);
    }

    inline tts::text rate(double v)
    {
      char const* const suffixes[] = {"", "k", "M", "G", "T"}; // NOSONAR - tts avoids <array>
      int               s          = 0;
      while(v >= 1000. && s < 4)
      {
        v /= 1000.;
        ++s;
      }
      return digits(v) + suffixes[ s ];
    }

    inline double median(tts::buffer<double> values)
    {
      if(values.empty()) return 0.0;
      for(std::size_t gap = values.size() / 2; gap > 0; gap /= 2)
        for(std::size_t i = gap; i < values.size(); ++i)
          for(std::size_t j = i; j >= gap && values[ j - gap ] > values[ j ]; j -= gap)
          {
            double const v    = values[ j ];
            values[ j ]       = values[ j - gap ];
            values[ j - gap ] = v;
          }
      return values[ values.size() / 2 ];
    }

    inline tts::text spread(double error)
    {
      tts::text cell("%.1f%%", error * 100.0);
      if(error >= 0.05) cell += "~";
      return cell;
    }

    inline tts::text file_part(tts::text const& name)
    {
      std::string part(name.data(), name.size());
      for(char& c: part)
      {
        bool const kept = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                          (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_';
        if(!kept) c = '_';
      }
      return tts::text("%s", part.c_str());
    }

    inline tts::text csv_field(tts::text const& name)
    {
      std::string field;
      for(char c: std::string(name.data(), name.size()))
      {
        if(c == '"') field += '"';
        field += c;
      }
      return tts::text("\"%s\"", field.c_str());
    }
  }

  TTS_DISABLE_WARNING_PUSH
  TTS_DISABLE_WARNING_CRT_SECURE

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Benchmarks functions and prints their results as a Markdown table.
  //!
  //! @ref TTS_REGISTER_BENCHMARK adds a function to the benchmark as a row of the table, and the
  //! member function run() measures the rows and prints the table. The first row is the baseline of
  //! every speedup.
  //!
  //! @groupheader{Measurement}
  //!
  //! - Each function is measured `repetitions` times, in rounds. A round measures one repetition of
  //!   every function.
  //! - Before its first repetition, the function runs `warmup` unmeasured passes over its buffers.
  //! - A repetition runs one epoch more than `epochs`, and its first epoch is left out of every
  //!   column.
  //! - An epoch runs complete passes over the buffers until it reaches the
  //!   [target time of nanobench](https://nanobench.ankerl.com/reference.html), 1 ms by default.
  //!
  //! @groupheader{Output}
  //!
  //! The output consists of the following parts, in order:
  //!
  //! - the title line, `# Benchmarking for:` followed by the title between backticks.
  //! - the `Assertions` line, which gives the three counts and the state of the assertions:
  //!   `> Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5`. This state depends on
  //!   `NDEBUG` where the translation unit includes this header. With assertions enabled, the
  //!   measured calls include the assertions of the functions compiled in that translation unit.
  //! - one quoted note for each of the following, in this order: a CSV file that cannot be opened
  //!   or whose header differs from the rows, performance counters unavailable for every function
  //!   or for some functions, and an `err%` of 5% or more.
  //! - the line returned by `environment()` of the traits, when it is not empty.
  //! - the table.
  //!
  //! @groupheader{Columns}
  //!
  //! The table has one row per @ref TTS_REGISTER_BENCHMARK and the following columns:
  //!
  //! | Column | Content |
  //! |---|---|
  //! | `Name` | name passed to @ref TTS_REGISTER_BENCHMARK |
  //! | `ns/elem` | median over the repetitions of the median time per element, in nanoseconds |
  //! | `min`, `max` | time per element of the fastest and of the slowest epoch, in nanoseconds |
  //! | `err%` | median absolute percentage error of the epoch times, with a `~` at 5% or more |
  //! | `N` | elements per call, from `batch` of the traits, with the suffix of `elem/s` from 1000 |
  //! | `Speedup` | median over the rounds of the speedup over the first row, extremes in brackets |
  //! | `Eff.` | time of a call of the first row over that of the row, in percent, `-` if same `N` |
  //! | `elem/s` | elements per second, \f$10^9\f$ / `ns/elem`, with a suffix `k`, `M`, `G`, `T` |
  //! | `cyc/elem` | median CPU cycles per element |
  //! | `ins/elem` | median instructions per element |
  //! | `bra/elem` | median branch instructions per element |
  //! | `miss%` | median mispredicted branches over median branch instructions, in percent |
  //!
  //! The columns per element take the name that `unit()` of the traits returns in place of `elem`,
  //! such as `ns/flop` for `flop`.
  //!
  //! @groupheader{Notes}
  //!
  //! - In a repetition, `err%` is the median of `|t - m| / t` over the epochs, where `t` is the
  //!   time per element of an epoch and `m` the median of these times. The column gives the median
  //!   over the repetitions.
  //! - `err%` measures the spread of the epoch times. It does not bound the error of their median.
  //!   A single epoch gives 0%.
  //! - The `~` is decided before rounding, so a printed `5.0%` may have none.
  //! - The brackets of `Speedup` are omitted on the first row and with a single repetition.
  //! - The CPU performance counters are read on Linux only. The four counter columns are omitted on
  //!   the other systems, and on Linux when the system blocks the counters for every row. They read
  //!   `-` on the rows for which it blocks them.
  //!
  //! @groupheader{CSV file}
  //!
  //! With `-d` or `--dump`, run() appends one line to `<title>.csv` in the working directory.
  //! `--dump=<prefix>` writes `<prefix><title>.csv`, where the prefix may contain a path. In
  //! `<title>`, every character other than a letter, a digit, `.`, `-`, and `_` is replaced by `_`.
  //!
  //! The file has one column per row, in the order of the table. Its first line is the header,
  //! written when the file is created, with the name of each row between double quotes and each
  //! double quote of a name doubled. Each line after it gives the `ns/elem` of every row in one
  //! run, with six significant digits. A benchmark titled `hypot`, with the rows `std::hypot` and
  //! `naive`, writes `hypot.csv`, which contains after three runs:
  //! @code{.unparsed}
  //! "std::hypot","naive"
  //! 3.25568,1.28205
  //! 3.28219,1.24039
  //! 3.28211,1.25524
  //! @endcode
  //!
  //! A note above the table reports a file that cannot be opened, for instance in a directory that
  //! does not exist, and a file whose header differs from the rows of the benchmark, in their names
  //! or their order. The benchmark then appends nothing.
  //!
  //! @tparam Traits Traits class, as described by tts::bench::default_traits.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/traits.cpp,snippet}
  //======================================================================================================================
  template<typename Traits> class basic_benchmark
  {
  private:
    // clang-format off
    static constexpr char const* columns[] = // NOSONAR - tts avoids <array>
    {
      "ns/elem", "min", "max", "err%", "N", "Speedup", "Eff.", "elem/s"
    , "cyc/elem", "ins/elem", "bra/elem", "miss%"
    };
    // clang-format on

    static constexpr std::size_t counter_columns = 4;

    using repetition_t                           = tts::_::erased<void(std::uint64_t)>;
    using prepare_t                              = tts::_::erased<repetition_t()>;

    ankerl::nanobench::Bench bench_;
    tts::buffer<tts::text>   names_;
    tts::buffer<std::size_t> batches_;
    tts::buffer<prepare_t>   rows_;
    tts::buffer<std::size_t> slots_;
    tts::buffer<measurement> measures_;
    tts::text                title_;
    std::size_t              epochs_;
    std::size_t              repetitions_;
    std::uint64_t            warmup_;
    bool                     ran_ = false;

    template<typename Func, typename... Inputs>
    void time_repetition(std::size_t row, std::uint64_t warmup, Func& func, Inputs const&... in)
    {
      auto count = static_cast<std::size_t>(-1);
      ((count = tts::_::min(count, std::size(in))), ...);
      bench_.batch(count * batches_[ row ]);
      bench_.warmup(warmup);
      bench_.run(names_[ row ].data(),
                 [ &count, &func, &in... ]()
                 {
                   for(std::size_t i = 0; i < count; ++i)
                   {
                     if constexpr(std::is_void_v<decltype(func(in[ i ]...))>) func(in[ i ]...);
                     else
                     {
                       decltype(auto) res = func(in[ i ]...);
                       ankerl::nanobench::doNotOptimizeAway(res);
                     }
                   }
                 });
    }

    template<typename Row, typename Buffer> static decltype(auto) input_of(Buffer const& values)
    {
      if constexpr(requires { Traits::input(tts::type<Row> {}, values); })
        return Traits::input(tts::type<Row> {}, values);
      else return default_traits::input(tts::type<Row> {}, values);
    }

    template<typename Row> static std::size_t batch_of()
    {
      if constexpr(requires { Traits::batch(tts::type<Row> {}); })
        return Traits::batch(tts::type<Row> {});
      else return default_traits::batch(tts::type<Row> {});
    }

    template<typename Row, typename... Inputs> void read_batch(std::size_t row, Inputs const&... in)
    {
      if constexpr(requires { Traits::batch(tts::type<Row> {}, in...); })
        batches_[ row ] = Traits::batch(tts::type<Row> {}, in...);
    }

    static tts::text unit_of()
    {
      if constexpr(requires { Traits::unit(); }) return Traits::unit();
      else return default_traits::unit();
    }

    static tts::text environment_of()
    {
      if constexpr(requires { Traits::environment(); }) return Traits::environment();
      else return default_traits::environment();
    }

    ankerl::nanobench::Result const& repetition(std::size_t row, std::size_t k) const
    {
      return bench_.results()[ slots_[ row * repetitions_ + k ] ];
    }

    static tts::buffer<double> epochs_of(ankerl::nanobench::Result const&   res,
                                         ankerl::nanobench::Result::Measure m)
    {
      tts::buffer<double> values;
      if(!res.has(m)) return values;
      for(std::size_t e = 1; e < res.size(); ++e)
        values.push_back(res.get(e, m) / static_cast<double>(res.config().mBatch));
      return values;
    }

    double per_element(std::size_t row, ankerl::nanobench::Result::Measure m) const
    {
      tts::buffer<double> values;
      for(std::size_t k = 0; k < repetitions_; ++k)
        values.push_back(_::median(epochs_of(repetition(row, k), m)));
      return _::median(values);
    }

    bool counted(std::size_t row) const
    {
      using measure = ankerl::nanobench::Result::Measure;
      return per_element(row, measure::cpucycles) > 0.0 ||
             per_element(row, measure::instructions) > 0.0;
    }

    measurement measured(std::size_t row) const
    {
      using measure = ankerl::nanobench::Result::Measure;
      tts::buffer<double> times;
      tts::buffer<double> errors;
      tts::buffer<double> speedups;
      double              fastest = 0.0;
      double              slowest = 0.0;
      double              lowest  = 0.0;
      double              highest = 0.0;
      for(std::size_t k = 0; k < repetitions_; ++k)
      {
        auto const          epochs  = epochs_of(repetition(row, k), measure::elapsed);
        double const        time    = _::median(epochs);
        double const        base    = _::median(epochs_of(repetition(0, k), measure::elapsed));
        double const        speedup = base / time;
        tts::buffer<double> gaps;
        for(double const t: epochs)
        {
          double const gap = t > time ? t - time : time - t;
          gaps.push_back(gap > 0.0 ? gap / t : 0.0);
          slowest = tts::_::max(slowest, t);
          fastest = fastest > 0.0 ? tts::_::min(fastest, t) : t;
        }
        times.push_back(1e9 * time);
        errors.push_back(_::median(gaps));
        speedups.push_back(speedup);
        lowest  = k == 0 ? speedup : tts::_::min(lowest, speedup);
        highest = k == 0 ? speedup : tts::_::max(highest, speedup);
      }
      return {_::median(times),
              1e9 * fastest,
              1e9 * slowest,
              _::median(errors),
              _::median(speedups),
              lowest,
              highest};
    }

    void dump_csv() const
    {
      tts::text const prefix   = ::tts::arguments().value<tts::text>("--dump", "-d");
      tts::text const filename = prefix + _::file_part(title_) + ".csv";
      tts::text       header;
      tts::text       line;
      for(std::size_t r = 0; r < measures_.size(); ++r)
      {
        char const* separator  = r == 0 ? "" : ",";
        header                += separator + _::csv_field(names_[ r ]);
        line                  += tts::text("%s%.6g", separator, measures_[ r ].time);
      }
      header += "\n";
      line   += "\n";

      tts::_::file_guard file(std::fopen(filename.data(), "a+"));
      if(!file)
      {
        tts::output().writeln("> Note: %s could not be opened for writing.", filename.data());
        return;
      }

      std::rewind(file.get());
      std::string first;
      for(int c = std::fgetc(file.get()); c != EOF; c = std::fgetc(file.get()))
      {
        first += static_cast<char>(c);
        if(c == '\n') break;
      }
      if(!first.empty() && first != header.data())
      {
        tts::output().writeln("> Note: %s has other columns, so this run was not appended.",
                              filename.data());
        return;
      }

      std::fseek(file.get(), 0, SEEK_END);
      if(first.empty()) std::fputs(header.data(), file.get());
      std::fputs(line.data(), file.get());
    }

    static void print_row(tts::buffer<std::size_t> const& widths,
                          tts::buffer<tts::text> const&   cells)
    {
      tts::text line("|");
      for(std::size_t c = 0; c < widths.size(); ++c)
      {
        auto const width = static_cast<int>(widths[ c ]);
        if(c == 0) line += tts::text(" %-*s |", width, cells[ c ].data());
        else line += tts::text(" %*s |", width, cells[ c ].data());
      }
      tts::output().writeln(line);
    }

    static tts::buffer<tts::text> header_cells()
    {
      tts::text const        unit = unit_of();
      tts::buffer            cells {tts::text("Name")};
      std::string_view const per("/elem");
      for(char const* column: columns)
      {
        std::string_view const name(column);
        if(name == "elem/s") cells.push_back(unit + "/s");
        else if(name.ends_with(per))
          cells.push_back(tts::text("%.*s/", static_cast<int>(name.size() - per.size()), column) +
                          unit);
        else cells.push_back(tts::text(column));
      }
      return cells;
    }

    tts::buffer<tts::text> row_cells(std::size_t i, bool has_counters) const
    {
      using measure                 = ankerl::nanobench::Result::Measure;
      std::size_t        N          = batches_[ i ];
      std::size_t        N0         = batches_[ 0 ];
      measurement const& m          = measures_[ i ];
      double const       efficiency = m.speedup * static_cast<double>(N0) / static_cast<double>(N);
      double const       branches   = per_element(i, measure::branchinstructions);
      tts::text          speedup    = tts::text("x") + _::digits(m.speedup);
      if(i != 0 && repetitions_ > 1)
        speedup +=
        tts::text(" [") + _::digits(m.speedup_min) + ", " + _::digits(m.speedup_max) + "]";

      return {
      names_[ i ],
      _::digits(m.time),
      _::digits(m.fastest),
      _::digits(m.slowest),
      _::spread(m.error),
      N < 1000 ? tts::text("%zu", N) : _::rate(static_cast<double>(N)),
      speedup,
      N == N0 ? tts::text("-") : tts::text("%.1f%%", efficiency * 100.0),
      _::rate(1e9 / m.time),
      has_counters ? tts::text("%.2f", per_element(i, measure::cpucycles)) : tts::text("-"),
      has_counters ? tts::text("%.2f", per_element(i, measure::instructions)) : tts::text("-"),
      has_counters ? tts::text("%.2f", branches) : tts::text("-"),
      branches > 0.0 ? tts::text("%.1f%%", 100.0 * per_element(i, measure::branchmisses) / branches)
                     : tts::text("-")};
    }

    void print_table() const
    {
      auto&                               out          = tts::output();
      std::size_t const                   count        = measures_.size();
      std::size_t                         counted_rows = 0;
      bool                                unstable     = false;
      tts::buffer<tts::buffer<tts::text>> rows;
      rows.push_back(header_cells());
      for(std::size_t i = 0; i < count; ++i)
      {
        bool const has_counters = counted(i);
        rows.push_back(row_cells(i, has_counters));
        if(has_counters) ++counted_rows;
        unstable = unstable || measures_[ i ].error >= 0.05;
      }

      tts::buffer<std::size_t> widths;
      tts::text                separator("|");
      std::size_t const        shown = rows[ 0 ].size() - (counted_rows == 0 ? counter_columns : 0);
      for(std::size_t c = 0; c < shown; ++c)
      {
        std::size_t width = 0;
        for(auto const& row: rows)
          width = tts::_::max(width, row[ c ].size());
        widths.push_back(width);

        tts::text const dashes(std::string(width + 1, '-').c_str());
        if(c == 0) separator += tts::text(":") + dashes + "|";
        else separator += dashes + ":|";
      }

#if defined(__linux__)
      char const* reason = "the OS blocks the performance counters";
#else
      char const* reason = "the performance counters are read on Linux only";
#endif
      if(counted_rows == 0) out.writeln("> Note: %s, so none are displayed.", reason);
      else if(counted_rows < count)
        out.writeln("> Note: the OS blocks the performance counters of some rows, so their four "
                    "columns read -.");
      if(unstable)
        out.writeln("> Note: ~ marks an unstable measurement, with an err% of 5% or more.");
      out.writeln();

      if(tts::text const env = environment_of(); !env.is_empty())
      {
        out.writeln(env);
        out.writeln();
      }

      print_row(widths, rows[ 0 ]);
      out.writeln(separator);
      for(std::size_t i = 1; i < rows.size(); ++i)
        print_row(widths, rows[ i ]);
    }

    void report() const
    {
      auto& out = tts::output();
      out.writeln("# Benchmarking for: `%s`", title_.data());
#if defined(NDEBUG)
      char const* assertions = "disabled";
#else
      char const* assertions = "enabled";
#endif
      out.writeln("> Assertions: %s - Epochs: %zu - Warmup: %ju - Repetitions: %zu",
                  assertions,
                  epochs_,
                  static_cast<std::uintmax_t>(warmup_),
                  repetitions_);
      if(::tts::arguments()("-d", "--dump")) dump_csv();
      print_table();

      out.writeln();
      out.flush();
    }

  public:
    //======================================================================================================================
    //! @brief Constructs a benchmark titled @p title.
    //!
    //! `--epochs=N`, `--warmup=N`, and `--repetitions=N` on the [command line](@ref cli), or their
    //! environment variables, override the corresponding arguments. The counts are then adjusted:
    //!
    //! | Count | Adjustment |
    //! |---|---|
    //! | epochs, repetitions | raised to 1 when lower, then to the next odd number when even |
    //! | warmup | raised to 0 when negative |
    //!
    //! With an odd count, each median is a measured value.
    //!
    //! @param title       Title of the table and name of its CSV file, a string literal or a
    //!                    `tts::text`.
    //! @param epochs      Number of epochs measured per repetition.
    //! @param warmup      Number of unmeasured passes over the buffers before the first repetition
    //!                    of each function.
    //! @param repetitions Number of measurements of each function, which is the number of rounds.
    //======================================================================================================================
    template<typename Name>
    explicit basic_benchmark(Name const& title,
                             std::size_t epochs      = 101,
                             std::size_t warmup      = 100,
                             std::size_t repetitions = 5)
        : title_(tts::text(title))
    {
      bench_.output(nullptr);
      auto const count = [](std::size_t n, char const* flag)
      { return ::tts::arguments().value(static_cast<std::intmax_t>(n), flag); };
      auto const odd = [](std::intmax_t v)
      {
        auto const n = static_cast<std::size_t>(v < 1 ? 1 : v);
        return n % 2 == 0 ? n + 1 : n;
      };
      epochs_ = odd(count(epochs, "--epochs"));
      bench_.epochs(epochs_ + 1);
      std::intmax_t const w = count(warmup, "--warmup");
      warmup_               = static_cast<std::uint64_t>(w < 0 ? 0 : w);
      repetitions_          = odd(count(repetitions, "--repetitions"));
    }

    basic_benchmark(basic_benchmark const&)            = delete;
    basic_benchmark& operator=(basic_benchmark const&) = delete;

    //======================================================================================================================
    //! @brief Destroys the benchmark without measuring anything.
    //!
    //! When a registered row was not measured by run(), a note gives the title of the benchmark,
    //! and the enclosing test case is reported as invalid.
    //======================================================================================================================
    ~basic_benchmark()
    {
      if(names_.size() == measures_.size()) return;
      tts::output().writeln("> Note: run() did not measure every row of `%s`.", title_.data());
      ::tts::global_runtime.invalid_status = true;
    }

    //======================================================================================================================
    //! @brief Registers a function over buffers of arguments, as a row of type `Row`.
    //!
    //! @ref TTS_REGISTER_BENCHMARK calls this function.
    //!
    //! @tparam Row     Type of the row, passed to the traits as `tts::type<Row>`.
    //! @param row_name Name of the row in the table.
    //! @param func     Function to measure.
    //! @param values   Buffers of arguments, one per parameter of `func`, in parameter order.
    //======================================================================================================================
    template<typename Row, typename Name, typename Func, typename... Values>
    void add(Name const& row_name, Func func, Values const&... values)
    {
      std::size_t const row = names_.size();
      names_.push_back(tts::text(row_name));
      batches_.push_back(batch_of<Row>());
      rows_.push_back(
      prepare_t {[ this, row, f = TTS_MOVE(func), ... v = values ]() mutable
                 {
                   return repetition_t {
                   [ this, row, &f, ... in = input_of<Row>(v) ](std::uint64_t warmup) mutable
                   {
                     read_batch<Row>(row, in...);
                     time_repetition(row, warmup, f, in...);
                   }};
                 }});
    }

    //======================================================================================================================
    //! @brief Measures every registered row, prints the output, and returns the measurements.
    //!
    //! The rows are measured in rounds, one per repetition, and each round measures every row
    //! once. Round `k` starts at row `(s + k) % n`, where `n` is the number of rows and `s` the
    //! seed of the run. The row measured first thus changes from one round to the next, and the
    //! first round starts at a row that depends on the seed.
    //!
    //! A second call measures nothing and returns the measurements of the first.
    //!
    //! @return The tts::bench::measurement of every row, in the order of registration.
    //======================================================================================================================
    tts::buffer<measurement> run()
    {
      if(ran_ || names_.empty()) return measures_;
      ran_ = true;

      tts::buffer<repetition_t> repetitions;
      for(auto const& prepare: rows_)
        repetitions.push_back(prepare());

      std::size_t const n      = names_.size();
      std::size_t const offset = static_cast<std::size_t>(::tts::random_seed()) % n;
      slots_                   = tts::buffer<std::size_t>(n * repetitions_);
      for(std::size_t k = 0; k < repetitions_; ++k)
        for(std::size_t j = 0; j < n; ++j)
        {
          std::size_t const row            = (offset + k + j) % n;
          slots_[ row * repetitions_ + k ] = bench_.results().size();
          repetitions[ row ](k == 0 ? warmup_ : 0);
        }

      for(std::size_t row = 0; row < n; ++row)
        measures_.push_back(measured(row));
      report();
      return measures_;
    }
  };

  TTS_DISABLE_WARNING_POP

  //======================================================================================================================
  //! @defgroup tts_bench_benchmark tts::bench::benchmark
  //! @ingroup tools-benchmarks
  //! @brief Benchmark that uses tts::bench::default_traits.
  //======================================================================================================================
  //! @ingroup tts_bench_benchmark
  //! @public
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/benchmarks/hypot.cpp,snippet}
  //======================================================================================================================
  using benchmark = basic_benchmark<default_traits>;
}

/// @}
