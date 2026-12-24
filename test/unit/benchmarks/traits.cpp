//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "common.hpp"
#include <type_traits>
#include <vector>

struct four_per_call
{
  template<typename Row> static std::size_t batch(tts::type<Row>)
  {
    return 4;
  }

  static tts::text environment()
  {
    return tts::text("**Machine:** test");
  }
};

struct double_traits
{
  static std::size_t batch(tts::type<double>)
  {
    return 2;
  }

  static tts::buffer<double> input(tts::type<double>, tts::buffer<int> const& values)
  {
    return tts::bench::convert<double>(values);
  }
};

TTS_CASE("Check that a row without an overload in the traits takes the default members")
{
  auto           x = tts::bench::random<int>(-20, 20);

  recording_sink sink;
  bool           widened = false;
  bool           kept    = false;
  {
    tts::scoped_sink                           scope(sink);
    tts::bench::basic_benchmark<double_traits> b("partial", 3, 0, 1);
    TTS_REGISTER_BENCHMARK(
    b,
    int,
    "default",
    [ & ](auto v)
    {
      kept = std::is_same_v<decltype(v), int>;
      return v;
    },
    x);
    TTS_REGISTER_BENCHMARK(
    b,
    double,
    "overload",
    [ & ](auto v)
    {
      widened = std::is_same_v<decltype(v), double>;
      return v;
    },
    x);
    b.run();
  }

  auto const output = squeezed(sink.seen);

  TTS_EXPECT(kept);
  TTS_EXPECT(widened);
  TTS_EXPECT(holds(output, "|1|x1.00|-|"));
  TTS_EXPECT(holds(output, "|2|x"));
};

TTS_CASE("Check that a benchmark reads the batch and the machine from its traits")
{
  auto const output = table_of<four_per_call>("traits", tts::bench::random<int>(-20, 20), 3);

  TTS_EXPECT(holds(output, "**Machine:** test"));
  TTS_EXPECT(holds(squeezed(output), "|4|x1.00|"));
};

TTS_CASE("Check that a benchmark reads a std::vector under the default traits")
{
  auto const output = table_of("vector", std::vector(tts::bench::size, 3), 3);

  TTS_EXPECT(holds(output, "| twice "));
};

struct per_input
{
  static std::size_t batch(tts::type<int>)
  {
    return 1;
  }

  template<typename Input> static std::size_t batch(tts::type<int>, Input const& in)
  {
    return 3 * in.size();
  }

  static tts::text unit()
  {
    return tts::text("flop");
  }
};

TTS_CASE("Check that a batch read from the inputs replaces the batch of the row type")
{
  auto const output = table_of<per_input>("input batch", tts::bench::random<int>(-20, 20, 100), 3);

  TTS_EXPECT(holds(squeezed(output), "|300|x1.00|-|"));
};

TTS_CASE("Check that the unit of the traits names the columns per element")
{
  auto const output = squeezed(table_of<per_input>("unit", tts::bench::random<int>(-20, 20), 3));

  TTS_EXPECT(holds(output, "|ns/flop|min|max|err%|N|Speedup|Eff.|flop/s|"));
  TTS_EXPECT(!holds(output, "elem"));
};

TTS_CASE("Check that a batch of 1000 or more takes a suffix")
{
  auto const output = table_of<per_input>("large batch", tts::bench::random<int>(-20, 20, 1024), 3);

  TTS_EXPECT(holds(squeezed(output), "|3.07k|x1.00|-|"));
};

struct by_size
{
  template<typename Row, typename Input> static std::size_t batch(tts::type<Row>, Input const& in)
  {
    return in.size();
  }
};

TTS_CASE("Check that Eff. relates N to the N of the baseline")
{
  auto                                 x     = tts::bench::random<int>(-20, 20, 8);
  auto                                 y     = tts::bench::random<int>(-20, 20, 16);
  auto                                 twice = [](int v) { return 2 * v; };

  recording_sink                       sink;
  tts::buffer<tts::bench::measurement> m;
  {
    tts::scoped_sink                     scope(sink);
    tts::bench::basic_benchmark<by_size> b("relative efficiency", 3, 0, 1);
    TTS_REGISTER_BENCHMARK(b, int, "baseline", twice, x);
    TTS_REGISTER_BENCHMARK(b, int, "same batch", twice, x);
    TTS_REGISTER_BENCHMARK(b, int, "double batch", twice, y);
    m = b.run();
  }

  auto const output = squeezed(sink.seen);
  auto const same   = tts::text("|8|x%#.3g|-|", m[ 1 ].speedup);
  auto const half =
  tts::text("|16|x%#.3g|%.1f%%|", m[ 2 ].speedup, m[ 2 ].speedup * 8.0 / 16.0 * 100.0);

  TTS_EXPECT(holds(output, "|8|x1.00|-|"));
  TTS_EXPECT(holds(output, same.data()));
  TTS_EXPECT(holds(output, half.data()));
};
