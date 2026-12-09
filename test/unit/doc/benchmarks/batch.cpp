//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/benchmarks.hpp>
#include <array>
#include <cmath>

using pack = std::array<float, 4>;

// A row of type pack has a batch of four, read from the float buffer four values at a time
struct packed
{
  static std::size_t batch(tts::type<pack>)
  {
    return 4;
  }

  static tts::buffer<pack> input(tts::type<pack>, tts::buffer<float> const& values)
  {
    tts::buffer<pack> packs(values.size() / 4);
    for(std::size_t i = 0; i < packs.size(); ++i)
      packs[ i ] = {values[ 4 * i ], values[ 4 * i + 1 ], values[ 4 * i + 2 ], values[ 4 * i + 3 ]};
    return packs;
  }

  static tts::text environment()
  {
    return tts::text("Four floats per pack");
  }
};

pack roots(pack const& v)
{
  return {std::sqrt(v[ 0 ]), std::sqrt(v[ 1 ]), std::sqrt(v[ 2 ]), std::sqrt(v[ 3 ])};
}

TTS_CASE("Benchmark std::sqrt on one float and on a pack of four")
{
  auto x = tts::bench::random<float>(1.f, 100.f);

  // With the packed traits, TTS divides the time of the pack function by four
  tts::bench::basic_benchmark<packed> b("sqrt by batch");
  TTS_REGISTER_BENCHMARK(b, float, "one float", [](float v) { return std::sqrt(v); }, x);
  TTS_REGISTER_BENCHMARK(b, pack, "four floats", [](pack const& v) { return roots(v); }, x);
  b.run();

  // The pack function gives the square roots of its four values
  pack const r = roots({x[ 0 ], x[ 1 ], x[ 2 ], x[ 3 ]});
  TTS_EQUAL(r[ 0 ], std::sqrt(x[ 0 ]));
  TTS_EQUAL(r[ 3 ], std::sqrt(x[ 3 ]));
};
//! [snippet]
