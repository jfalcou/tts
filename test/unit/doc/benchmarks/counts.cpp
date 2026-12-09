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

TTS_CASE("Benchmark std::cbrt over 21 epochs, 3 times")
{
  auto x = tts::bench::random<double>(0., 100.);

  // 21 epochs after 10 warmup passes, repeated 3 times, for every function of this benchmark
  tts::bench::benchmark b("cbrt", 21, 10, 3);

  // A measured function has a positive time per element
  TTS_REGISTER_BENCHMARK(b, double, "std::cbrt", [](double v) { return std::cbrt(v); }, x);
  TTS_GREATER(b.run()[ 0 ].time, 0.);
};
//! [snippet]
