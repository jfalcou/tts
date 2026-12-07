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
#include <cmath>

TTS_CASE_TPL("Benchmark std::sin against its cubic Taylor polynomial", float, double)
<typename T>(tts::type<T>)
{
  auto const x    = tts::bench::random<T>(-1, 1);
  auto const sine = [](T v) { return std::sin(v); };
  auto const poly = [](T v) { return v - v * v * v / 6; };

  // One table per type, titled with the name of the type
  tts::bench::benchmark b(tts::text("sin in ") + tts::as_text(tts::typename_<T>));
  TTS_REGISTER_BENCHMARK(b, T, "std::sin", sine, x);
  TTS_REGISTER_BENCHMARK(b, T, "polynomial", poly, x);
  b.run();

  // On [-1, 1], the polynomial is within 1/120 of the sine
  for(auto v: x)
    TTS_ABSOLUTE_EQUAL(poly(v), sine(v), 1. / 120);
};
//! [snippet]
