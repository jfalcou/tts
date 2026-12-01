//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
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
    light = TTS_RUN_BENCHMARK(several, int, "twice", twice, x);
    heavy = TTS_RUN_BENCHMARK(several, int, "roots", roots, x);

    tts::bench::benchmark one("one epoch", 1, 0, 1);
    single = TTS_RUN_BENCHMARK(one, int, "twice", twice, x);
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
