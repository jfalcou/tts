//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#include "common.hpp"
#include <cmath>

TTS_CASE("Check that each row returns its own times and its error")
{
  auto x     = tts::bench::random<int>(1, 20);
  auto twice = [](int v) { return 2 * v; };
  auto roots = [](int v)
  {
    double r = v;
    for(int i = 0; i < 64; ++i)
      r = std::sqrt(r + i);
    return r;
  };

  recording_sink          sink;
  tts::bench::measurement light {};
  tts::bench::measurement heavy {};
  tts::bench::measurement single {};
  {
    tts::scoped_sink      scope(sink);
    tts::bench::benchmark several("several epochs", 5);
    TTS_REGISTER_BENCHMARK(several, int, "twice", twice, x);
    TTS_REGISTER_BENCHMARK(several, int, "roots", roots, x);
    auto const both = several.run();
    light           = both[ 0 ];
    heavy           = both[ 1 ];

    tts::bench::benchmark one("one epoch", 1, 0, 1);
    TTS_REGISTER_BENCHMARK(one, int, "twice", twice, x);
    single = one.run()[ 0 ];
  }

  TTS_GREATER(light.time, 0.);
  TTS_LESS_EQUAL(light.fastest, light.time);
  TTS_LESS_EQUAL(light.time, light.slowest);
  TTS_GREATER_EQUAL(light.error, 0.);
  TTS_GREATER(heavy.time, light.time);

  TTS_EQUAL(light.speedup, 1.);
  TTS_EQUAL(light.speedup_min, 1.);
  TTS_EQUAL(light.speedup_max, 1.);
  TTS_LESS_EQUAL(heavy.speedup_min, heavy.speedup);
  TTS_LESS_EQUAL(heavy.speedup, heavy.speedup_max);
  TTS_LESS(heavy.speedup, 1.);

  TTS_EQUAL(single.fastest, single.time);
  TTS_EQUAL(single.slowest, single.time);
  TTS_EQUAL(single.error, 0.);
};

TTS_CASE("Check that a function returning void is called once per element of each pass")
{
  auto                    x     = tts::bench::random<int>(1, 20);
  std::size_t             calls = 0;
  auto                    count = [ &calls ](int) { ++calls; };

  recording_sink          sink;
  tts::bench::measurement m {};
  {
    tts::scoped_sink      scope(sink);
    tts::bench::benchmark b("void function", 1, 0, 1);
    TTS_REGISTER_BENCHMARK(b, int, "count", count, x);
    m = b.run()[ 0 ];
  }

  TTS_GREATER(m.time, 0.);
  TTS_GREATER(calls, std::size_t {0});
  TTS_EQUAL(calls % x.size(), std::size_t {0});
};
