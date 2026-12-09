//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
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
