//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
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
#include <vector>

//======================================================================================================================
//! @defgroup tools-benchmarks Benchmark Utilities
//! @brief Tools for benchmarking functions with [nanobench](https://nanobench.ankerl.com) and
//! printing their time per call and throughput as Markdown tables.
//!
//! `tts/benchmarks.hpp` provides tts::bench::basic_benchmark, which measures functions as the rows
//! of a table and prints that table, @ref TTS_RUN_BENCHMARK, which measures one function and
//! returns its tts::bench::measurement, and the functions that generate the input data of the
//! rows (see @ref benchmarking "First Benchmark" and the pages after it).
//!
//! The header is separate from `tts/tts.hpp`, which it includes, and it includes `nanobench.h` (see
//! @ref setup-benchmarks). The standalone branch holds it as `benchmarks.hpp`, unchanged, to put in
//! a `tts` directory with the standalone `tts.hpp` (see @ref setup-standalone). The translation
//! unit that defines @ref TTS_MAIN has to include this header, so that the implementation of
//! nanobench is compiled in that unit, with no other macro to define:
//! @code
//! #define TTS_MAIN
//! #include <tts/benchmarks.hpp>
//! @endcode
//!
//! @groupheader{Example}
//! @snippet benchmarks/hypot.cpp snippet
//! @{
//======================================================================================================================

//======================================================================================================================
//! @def TTS_RUN_BENCHMARK
//! @brief Measures a function as a row of a benchmark.
//!
//! The function is measured when the macro runs. The traits of the benchmark build its inputs
//! first, outside the measured time. Each pass over the buffers calls the function once per index,
//! up to the size of the shortest buffer, and keeps the result of each call from being optimized
//! away.
//! A lambda or a [callable object](https://en.cppreference.com/w/cpp/named_req/Callable) can be
//! inlined in the measured loop, while a function name passes a pointer, whose calls the compiler
//! may leave indirect.
//!
//! The macro returns the tts::bench::measurement of the row, whose fields a case can check. Running
//! a benchmark adds no check to the case, so **TTS** reports a case that only runs benchmarks as
//! invalid (see @ref TTS_CASE).
//!
//! The macro also serves a benchmark whose type depends on a template parameter, such as one built
//! in a @ref TTS_CASE_TPL, since it writes the `.template` keyword.
//!
//! @param RUNNER Benchmark receiving the row.
//! @param TYPE   Type of the row, a label that the traits read to build its input and to give its
//!               batch. Under `tts::bench::default_traits`, any type serves, such as the type of
//!               the values, and `N` is 1.
//! @param NAME   Name of the row, as printed in the table.
//! @param FUNC   Function to measure, called once per index of the buffers. A function taking its
//!               parameters by `const&` reads them without a copy.
//! @param ...    Buffers from which the traits build the arguments of `FUNC`, in parameter order.
//!               Under `tts::bench::default_traits`, the `i`-th call takes the `i`-th value of each
//!               buffer.
//!
//! @groupheader{Example}
//! @snippet benchmarks/hypot.cpp snippet
//======================================================================================================================
#define TTS_RUN_BENCHMARK(RUNNER, TYPE, NAME, FUNC, ...)                                           \
  (RUNNER).template run<TYPE>(NAME, FUNC, __VA_ARGS__) /**/

namespace tts::bench
{
  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief The default number of values in each buffer that `tts::bench::random` generates (a
  //!        multiple of the lane counts of common SIMD registers).
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/inputs.cpp snippet
  //======================================================================================================================
  inline constexpr std::size_t size = 1024;

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Generates a value uniformly distributed over [mini, maxi] with the random generator of
  //!        the run, as `tts::bench::random` does for each element.
  //!
  //! @tparam T   Arithmetic type of the value, `bool` included.
  //! @param mini Inclusive lower bound of the value.
  //! @param maxi Inclusive upper bound of the value.
  //! @return A value of type `T` between `mini` and `maxi`.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/inputs.cpp snippet
  //======================================================================================================================
  template<typename T>
    requires(std::is_arithmetic_v<T>)
  T roll(T mini, T maxi)
  {
    return tts::_::roll(mini, maxi);
  }

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Generates a buffer of `count` random values uniformly distributed over [mini, maxi].
  //!
  //! Floating-point values are uniformly distributed, whereas those of `tts::random_value` are
  //! log-uniformly distributed. A floating-point value is the interpolation of the bounds at a
  //! uniform fraction, rounded to `T`. Each representable value has a probability proportional to
  //! the width of its rounding cell, which differs visibly on a range of few representable values.
  //! Each value of a `bool` buffer generated on [false, true] is `true` or `false` with equal odds.
  //!
  //! The values come from the random generator of the run, so `--seed` with the seed printed at
  //! startup repeats the values of a run. Each case of an executable, and each type of a
  //! @ref TTS_CASE_TPL, uses this generator in turn, so the values of a case depend on the cases
  //! that ran before it, under `--shard` as well.
  //!
  //! @tparam T    Arithmetic type of the values, `bool` included.
  //! @param mini  Inclusive lower bound of the values.
  //! @param maxi  Inclusive upper bound of the values.
  //! @param count Number of values to generate (`tts::bench::size` if not specified).
  //! @return A tts::buffer holding `count` values of type `T`.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/inputs.cpp snippet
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
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Generates a buffer of `count` random flags, each `true` or `false` with equal odds.
  //!
  //! The flags come from the random generator of the run, as the values of tts::bench::random do.
  //!
  //! @param count Number of flags to generate (`tts::bench::size` if not specified).
  //! @return A tts::buffer holding `count` values of type `bool`.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/inputs.cpp snippet
  //======================================================================================================================
  inline tts::buffer<bool> flip(std::size_t count = size)
  {
    return random<bool>(false, true, count);
  }

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Converts every value of a buffer to `U`, so that a row can run on the same values in
  //!        another type.
  //!
  //! @tparam U     Type to which every value is converted.
  //! @param values Buffer to convert.
  //! @return A `tts::buffer` holding `U(v)` for every value `v` of `values`.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/traits.cpp snippet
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
  //! @brief Traits under which a function runs on its buffers unchanged and each call processes a
  //!        single element.
  //!
  //! `tts::bench::basic_benchmark` uses three members of its traits, and builds the input of a row
  //! once, before its measurement. The row type selects an overload through a `tts::type<Row>`
  //! argument.
  //!
  //! - `input(tts::type<Row>, values)` builds the input of a row from a buffer, by value or by
  //!   reference, and that input lives until the row has been measured.
  //! - `batch(tts::type<Row>)` returns the number of values that a call processes.
  //! - `environment()` returns a line printed above the table, under the assertions and the notes.
  //!
  //! A traits class declares only the overloads it needs, and need not derive from
  //! `default_traits`. For a member it lacks, or a row that none of its overloads accepts, the
  //! benchmark uses the member of `default_traits`. Here, `batch` gives four values per call to
  //! every row, and the table divides the time of each row by four, whatever its function computes:
  //! @code
  //! struct four_per_call
  //! {
  //!   template<typename Row> static std::size_t batch(tts::type<Row>) { return 4; }
  //! };
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/traits.cpp snippet
  //======================================================================================================================
  struct default_traits
  {
    //======================================================================================================================
    //! @brief Returns `values` unchanged, as the buffer read by a row of type `Row`.
    //!
    //! `values` may be any buffer with <code>%size()</code> and `operator[]`.
    //======================================================================================================================
    template<typename Row, typename Buffer>
    static Buffer const& input(tts::type<Row>, Buffer const& values)
    {
      return values;
    }

    //======================================================================================================================
    //! @brief Returns 1, the number of values that each call processes for a row of type `Row`.
    //======================================================================================================================
    template<typename Row> static std::size_t batch(tts::type<Row>)
    {
      return 1;
    }

    //======================================================================================================================
    //! @brief Returns an empty text, which the benchmark does not print.
    //======================================================================================================================
    static tts::text environment()
    {
      return tts::text {};
    }
  };

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Measurement of a row, as @ref TTS_RUN_BENCHMARK returns it.
  //!
  //! Its times are in microseconds per element, at full precision. The table prints the same times
  //! in nanoseconds, rounded. A row whose calls process `N` values has its times divided by `N`, as
  //! in the table. Its speedups compare it with the first row of the benchmark, repetition by
  //! repetition. The seven fields come in the order `time`, `fastest`, `slowest`, `error`,
  //! `speedup`, `speedup_min`, and `speedup_max`, which a structured binding follows.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/measurement.cpp snippet
  //======================================================================================================================
  struct measurement
  {
    //! @brief Median time per element, in microseconds (`ns/elem` in the table).
    //!
    //! Each repetition gives the median of its epochs, and the field holds the median of these
    //! medians. The numbers of epochs and of repetitions are odd, so each median is one value.
    double time;

    //! @brief Time per element of the fastest epoch, in microseconds (`min` in the table).
    double fastest;

    //! @brief Time per element of the slowest epoch, in microseconds (`max` in the table).
    double slowest;

    //! @brief Median of \f$|t - m| / t\f$ over the epochs, `err%` divided by 100.
    //!
    //! \f$t\f$ is the time per element of an epoch and \f$m\f$ the median of these times, taken
    //! in each repetition, and the field holds the median over the repetitions. A row is unstable
    //! from 0.05, and a single epoch gives 0.
    double error;

    //! @brief Median over the repetitions of the speedup over the first row (`Speedup` in the
    //!        table).
    //!
    //! Each repetition of a row is compared with the same repetition of the first row.
    double speedup;

    //! @brief Lowest speedup over the repetitions (first bound in the brackets of `Speedup`).
    double speedup_min;

    //! @brief Highest speedup over the repetitions (second bound in the brackets of `Speedup`).
    double speedup_max;
  };

  namespace _
  {
    inline tts::text digits(double v)
    {
      int decimals = 2;
      if(v >= 100.) decimals = 0;
      else if(v >= 10.) decimals = 1;

      double bound = 1.;
      for(int k = 0; k < 7; ++k)
      {
        if(v <= 0. || v >= bound) break;
        ++decimals;
        bound /= 10.;
      }
      return tts::text("%.*f", decimals, v);
    }

    inline tts::text rate(double v)
    {
      char const* const suffixes[] = {"", "k", "M", "G", "T"};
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
      for(std::size_t i = 1; i < values.size(); ++i)
        for(std::size_t j = i; j > 0 && values[ j - 1 ] > values[ j ]; --j)
        {
          double const v  = values[ j ];
          values[ j ]     = values[ j - 1 ];
          values[ j - 1 ] = v;
        }
      return values[ values.size() / 2 ];
    }

    inline tts::text spread(double error)
    {
      tts::text cell("%.1f%%", error * 100.0);
      if(error >= 0.05) cell += "~";
      return cell;
    }

    inline void quoted(FILE* file, char const* name)
    {
      std::fputc('"', file);
      for(char const* c = name; *c; ++c)
      {
        if(*c == '"') std::fputc('"', file);
        std::fputc(*c, file);
      }
      std::fputc('"', file);
    }
  }

  TTS_DISABLE_WARNING_PUSH
  TTS_DISABLE_WARNING_CRT_SECURE

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Measures functions with [nanobench](https://nanobench.ankerl.com) as the rows of a
  //!        table, and prints this table when the benchmark goes out of scope.
  //!
  //! The first row is the baseline of every speedup. An epoch is a sequence of complete passes over
  //! all the buffers of a row, and nanobench calibrates the passes per epoch of each row to reach
  //! its target time (left at the
  //! [defaults of nanobench](https://nanobench.ankerl.com/reference.html)).
  //!
  //! @groupheader{Title lines}
  //!
  //! The title line names the benchmark. Under it, the quoted line
  //! `> Assertions: disabled - Epochs: 101 - Warmup: 100 - Repetitions: 5` gives the state of the
  //! assertions in the translation unit (from `NDEBUG`) and the three counts, and the notes on the
  //! run follow it as quoted lines. Assertions left enabled in the measured functions run inside
  //! the measured calls, so a benchmark built without `NDEBUG` measures them too, and `-DNDEBUG` on
  //! the compile line removes these assertions.
  //!
  //! If `environment()` of the traits returns a line that is not empty, the benchmark prints that
  //! line after the quoted lines, before the table.
  //!
  //! @groupheader{Columns}
  //!
  //! Each call of a row processes the `N` elements of its batch, one element whatever the type of
  //! its arguments under `tts::bench::default_traits`. The table gives each @ref TTS_RUN_BENCHMARK
  //! its row, with these columns:
  //!
  //! | Column | Content |
  //! |---|---|
  //! | `ns/elem`, `min`, `max` | median, smallest, and largest time per element, in nanoseconds |
  //! | `err%` | median absolute percentage error of the epoch times, followed by `~` from 5% |
  //! | `N` | values processed per call, from the traits |
  //! | `Speedup` | median of the speedups over the first row, then their extremes in brackets |
  //! | `Eff.` | the speedup over `N` in percent, `-` on a row whose `N` is 1 |
  //! | `elem/s` | elements per second, the inverse of the median time, with a k, M, or G suffix |
  //! | `cyc/elem` | median CPU cycles per element |
  //! | `ins/elem` | median instructions per element |
  //! | `bra/elem` | median branch instructions per element |
  //! | `miss%` | median mispredicted branches over median branch instructions, in percent |
  //!
  //! @groupheader{Notes}
  //!
  //! `err%` is the median of `|t - m| / t` over the epochs (`t` being the time per element in an
  //! epoch, and `m` their median).
  //!
  //! `err%` is the spread of the epochs, which is not the uncertainty of their median. From 5%,
  //! **TTS** flags a measurement as unstable, and the `~` follows the unrounded value, so a
  //! printed `5.0%` can lack it. With few epochs, `err%` means little, and a single epoch gives 0%.
  //!
  //! If the operating system blocks the CPU performance counters (as many containers do), the table
  //! leaves out their four columns, and a note above the table says so, as for an `err%` of 5% or
  //! more.
  //!
  //! @groupheader{CSV file}
  //!
  //! With `-d` or `--dump`, the executable also writes `<title>.csv` to the working directory,
  //! replacing any earlier file of that title. `--dump=<prefix>` puts the prefix, a path included,
  //! before that name. The file holds:
  //!
  //! - the header line of quoted row names.
  //! - one line per epoch of each repetition, holding the time per element of every row, in
  //!   seconds, the epochs of the first repetition first.
  //!
  //! Rows are measured one after the other, so each line puts side by side epochs taken at
  //! different times. The file of a benchmark titled `hypot`, with two rows, starts as follows:
  //! @code{.unparsed}
  //! "std::hypot","naive"
  //! 3.26695e-09,1.33364e-09
  //! 3.09817e-09,1.23072e-09
  //! @endcode
  //!
  //! If this file cannot be opened (for instance, because the title contains a `/`), a note above
  //! the table reports the failure.
  //!
  //! @tparam Traits Class providing any of `input`, `batch`, and `environment`, whose missing
  //!                members come from `tts::bench::default_traits`.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/traits.cpp snippet
  //======================================================================================================================
  template<typename Traits> class basic_benchmark
  {
  private:
    static constexpr char const* columns[]       = {"ns/elem",
                                                    "min",
                                                    "max",
                                                    "err%",
                                                    "N",
                                                    "Speedup",
                                                    "Eff.",
                                                    "elem/s",
                                                    "cyc/elem",
                                                    "ins/elem",
                                                    "bra/elem",
                                                    "miss%"};

    static constexpr std::size_t counter_columns = 4;

    ankerl::nanobench::Bench     bench_;
    tts::buffer<std::size_t>     batches_;
    tts::text                    title_;
    std::size_t                  repetitions_;
    std::uint64_t                warmup_;

    template<typename Row, typename Func, typename... Inputs>
    measurement time_run(tts::text const& name, Func& func, Inputs const&... in)
    {
      std::size_t const N = batch_of<Row>();
      batches_.push_back(N);

      auto count = static_cast<std::size_t>(-1);
      ((count = tts::_::min(count, std::size(in))), ...);
      bench_.batch(count * N);

      for(std::size_t k = 0; k < repetitions_; ++k)
      {
        bench_.warmup(k == 0 ? warmup_ : 0);
        bench_.run(name.data(),
                   [ &count, &func, &in... ]()
                   {
                     for(std::size_t i = 0; i < count; ++i)
                     {
                       decltype(auto) res = func(in[ i ]...);
                       ankerl::nanobench::doNotOptimizeAway(res);
                     }
                   });
      }
      return measured(batches_.size() - 1);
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

    static tts::text environment_of()
    {
      if constexpr(requires { Traits::environment(); }) return Traits::environment();
      else return default_traits::environment();
    }

    ankerl::nanobench::Result const& repetition(std::size_t row, std::size_t k) const
    {
      return bench_.results()[ row * repetitions_ + k ];
    }

    double per_element(std::size_t row, ankerl::nanobench::Result::Measure m) const
    {
      tts::buffer<double> values;
      for(std::size_t k = 0; k < repetitions_; ++k)
      {
        auto const& res = repetition(row, k);
        values.push_back(res.median(m) / static_cast<double>(res.config().mBatch));
      }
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
      for(std::size_t k = 0; k < repetitions_; ++k)
      {
        auto const&  res   = repetition(row, k);
        auto const&  base  = repetition(0, k);
        double const batch = static_cast<double>(res.config().mBatch);
        double const time  = 1e6 * res.median(measure::elapsed) / batch;
        double const first =
        1e6 * base.median(measure::elapsed) / static_cast<double>(base.config().mBatch);
        double const low  = 1e6 * res.minimum(measure::elapsed) / batch;
        double const high = 1e6 * res.maximum(measure::elapsed) / batch;
        times.push_back(time);
        errors.push_back(res.medianAbsolutePercentError(measure::elapsed));
        speedups.push_back(first / time);
        fastest = (k == 0 || low < fastest) ? low : fastest;
        slowest = (k == 0 || high > slowest) ? high : slowest;
      }

      double low  = speedups[ 0 ];
      double high = speedups[ 0 ];
      for(auto s: speedups)
      {
        low  = s < low ? s : low;
        high = s > high ? s : high;
      }
      return {
      _::median(times), fastest, slowest, _::median(errors), _::median(speedups), low, high};
    }

    void dump_csv() const
    {
      auto const&     results = bench_.results();
      tts::text const filename =
      ::tts::arguments().value<tts::text>("--dump", "-d") + title_ + ".csv";
      tts::_::file_guard file(std::fopen(filename.data(), "w"));
      if(!file)
      {
        tts::output().writeln("> Note: %s could not be opened for writing.", filename.data());
        return;
      }

      std::size_t const rows = results.size() / repetitions_;
      for(std::size_t r = 0; r < rows; ++r)
      {
        if(r != 0) std::fputc(',', file.get());
        _::quoted(file.get(), repetition(r, 0).config().mBenchmarkName.c_str());
      }
      for(std::size_t k = 0; k < repetitions_; ++k)
        for(std::size_t e = 0; e < bench_.epochs(); ++e)
        {
          std::fputc('\n', file.get());
          for(std::size_t r = 0; r < rows; ++r)
          {
            if(r != 0) std::fputc(',', file.get());
            auto const&  res     = repetition(r, k);
            double const elapsed = res.get(e, ankerl::nanobench::Result::Measure::elapsed);
            double const element = elapsed / static_cast<double>(res.config().mBatch);
            std::fprintf(file.get(), "%g", element); // NOSONAR - C++23 on a C++20 project
          }
        }
      std::fputc('\n', file.get());
    }

    static void print_row(std::size_t                     name_width,
                          tts::buffer<std::size_t> const& widths,
                          char const*                     name,
                          tts::buffer<tts::text> const&   cells)
    {
      tts::text line("| ");
      line += tts::text("%-*s", static_cast<int>(name_width), name);
      for(std::size_t c = 0; c < widths.size(); ++c)
        line += tts::text(" | %*s", static_cast<int>(widths[ c ]), cells[ c ].data());
      line += " |";
      tts::output().writeln(line);
    }

    tts::buffer<tts::text> row_cells(std::size_t i) const
    {
      using measure                  = ankerl::nanobench::Result::Measure;
      std::size_t       N            = batches_[ i ];
      measurement const m            = measured(i);
      double const      efficiency   = m.speedup / static_cast<double>(N);
      double const      branches     = per_element(i, measure::branchinstructions);
      bool const        has_counters = counted(i);
      tts::text         speedup      = tts::text("x") + _::digits(m.speedup);
      if(i != 0 && repetitions_ > 1)
        speedup +=
        tts::text(" [") + _::digits(m.speedup_min) + ", " + _::digits(m.speedup_max) + "]";

      return {
      _::digits(1e3 * m.time),
      _::digits(1e3 * m.fastest),
      _::digits(1e3 * m.slowest),
      _::spread(m.error),
      tts::text("%zu", N),
      speedup,
      N == 1 ? tts::text("-") : tts::text("%.1f%%", efficiency * 100.0),
      _::rate(1e6 / m.time),
      has_counters ? tts::text("%.2f", per_element(i, measure::cpucycles)) : tts::text("-"),
      has_counters ? tts::text("%.2f", per_element(i, measure::instructions)) : tts::text("-"),
      has_counters ? tts::text("%.2f", branches) : tts::text("-"),
      branches > 0.0 ? tts::text("%.1f%%", 100.0 * per_element(i, measure::branchmisses) / branches)
                     : tts::text("-")};
    }

    void print_table() const
    {
      std::size_t const count      = bench_.results().size() / repetitions_;
      auto&             out        = tts::output();
      std::size_t       name_width = 4;
      for(std::size_t i = 0; i < count; ++i)
        name_width = tts::_::max(name_width, repetition(i, 0).config().mBenchmarkName.size());

      std::size_t counted_rows = 0;
      for(std::size_t i = 0; i < count; ++i)
        if(counted(i)) ++counted_rows;
      std::size_t const shown =
      counted_rows == 0 ? std::size(columns) - counter_columns : std::size(columns);

      tts::buffer<tts::buffer<tts::text>> rows;
      for(std::size_t i = 0; i < count; ++i)
        rows.push_back(row_cells(i));

      tts::buffer<std::size_t> widths;
      for(std::size_t c = 0; c < shown; ++c)
      {
        std::size_t width = std::strlen(columns[ c ]);
        for(auto const& row: rows)
          width = tts::_::max(width, row[ c ].size());
        widths.push_back(width);
      }

      bool const blocked  = counted_rows < count;
      bool       unstable = false;
      for(std::size_t i = 0; i < count; ++i)
        unstable = unstable || measured(i).error >= 0.05;

      if(counted_rows == 0)
        out.writeln("> Note: the OS blocks the performance counters so none are displayed.");
      else if(blocked)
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

      tts::text header("| ");
      header += tts::text("%-*s", static_cast<int>(name_width), "Name");
      tts::text separator("|:");
      separator += std::string(name_width, '-').c_str();
      separator += "-|";
      for(std::size_t c = 0; c < shown; ++c)
      {
        header    += tts::text(" | %*s", static_cast<int>(widths[ c ]), columns[ c ]);
        separator += std::string(widths[ c ] + 1, '-').c_str();
        separator += ":|";
      }
      header += " |";
      out.writeln(header);
      out.writeln(separator);

      for(std::size_t i = 0; i < count; ++i)
        print_row(name_width, widths, repetition(i, 0).config().mBenchmarkName.c_str(), rows[ i ]);
    }

    void report() const
    {
      if(bench_.results().empty()) return;

      auto& out = tts::output();
      out.writeln("# Benchmarking for : `%s`", title_.data());
#if defined(NDEBUG)
      char const* assertions = "disabled";
#else
      char const* assertions = "enabled";
#endif
      out.writeln("> Assertions: %s - Epochs: %zu - Warmup: %llu - Repetitions: %zu",
                  assertions,
                  bench_.epochs(),
                  static_cast<unsigned long long>(warmup_),
                  repetitions_);
      if(::tts::arguments()("-d", "--dump")) dump_csv();
      print_table();

      out.writeln();
      out.flush();
    }

  public:
    //======================================================================================================================
    //! @brief Builds a benchmark whose table bears the title @p title.
    //!
    //! Each row is measured @p repetitions times in a row, after the warmup, and each repetition
    //! runs all its epochs. The three counts can be overridden with `--epochs=N`, `--warmup=N`, and
    //! `--repetitions=N` (see @ref cli). A count of epochs or repetitions under 1 becomes 1, a
    //! negative warmup becomes 0, and an even number of epochs or repetitions is raised to the next
    //! odd number, which makes each median a single value.
    //!
    //! @param title       Title of the table, a string literal or a `tts::text`, also the base
    //!                    name of its CSV file.
    //! @param epochs      Number of epochs for each repetition (101 if not specified), raised to
    //!                    the next odd number when even, and to 1 when 0.
    //! @param warmup      Number of warmup passes over all buffers (100 if not specified).
    //! @param repetitions Number of measurements of each row (5 if not specified), raised to the
    //!                    next odd number when even, and to 1 when 0.
    //======================================================================================================================
    template<typename Name>
    explicit basic_benchmark(Name const& title,
                             std::size_t epochs      = 101,
                             std::size_t warmup      = 100,
                             std::size_t repetitions = 5)
        : title_(tts::text(title))
    {
      bench_.output(nullptr);
      long long const e = ::tts::arguments().value(static_cast<long long>(epochs), "--epochs");
      long long const w = ::tts::arguments().value(static_cast<long long>(warmup), "--warmup");
      long long const r =
      ::tts::arguments().value(static_cast<long long>(repetitions), "--repetitions");
      auto const n = static_cast<std::size_t>(e < 1 ? 1 : e);
      auto const k = static_cast<std::size_t>(r < 1 ? 1 : r);
      bench_.epochs(n % 2 == 0 ? n + 1 : n);
      warmup_      = static_cast<std::uint64_t>(w < 0 ? 0 : w);
      repetitions_ = k % 2 == 0 ? k + 1 : k;
    }

    basic_benchmark(basic_benchmark const&)            = delete;
    basic_benchmark& operator=(basic_benchmark const&) = delete;

    //======================================================================================================================
    //! @brief Prints the table, and writes the CSV file if `-d` or `--dump` is given, when at least
    //!        one row was measured.
    //!
    //! Two benchmarks of the same scope thus print in the reverse order of their construction.
    //======================================================================================================================
    ~basic_benchmark()
    {
      report();
    }

    //======================================================================================================================
    //! @brief Measures a function as a row of type `Row` (the function called by
    //!        @ref TTS_RUN_BENCHMARK).
    //!
    //! @tparam Row     Type of the row, used by the traits to build its input and to give its
    //!                 batch.
    //! @param row_name Name of the row, as printed in the table.
    //! @param func     Function to measure, called once per index of the buffers.
    //! @param values   Buffers holding the arguments for `func`, in parameter order.
    //! @return The measurement of the row.
    //======================================================================================================================
    template<typename Row, typename Name, typename Func, typename... Values>
    measurement run(Name const& row_name, Func func, Values const&... values)
    {
      return time_run<Row>(tts::text(row_name), func, input_of<Row>(values)...);
    }
  };

  TTS_DISABLE_WARNING_POP

  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief A `tts::bench::basic_benchmark` on `tts::bench::default_traits`.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/hypot.cpp snippet
  //======================================================================================================================
  using benchmark = basic_benchmark<default_traits>;
}

/// @}
