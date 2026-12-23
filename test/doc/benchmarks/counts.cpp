//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/benchmarks.hpp>
#include <cmath>

TTS_CASE("Benchmark std::cbrt over 21 epochs, 3 times")
{
  auto x = tts::bench::random<double>(0., 100.);

  // Each function is measured 3 times, each time over 21 epochs, after 10 warmup passes
  tts::bench::benchmark b("cbrt", 21, 10, 3);

  // A measured function has a positive time per element
  TTS_REGISTER_BENCHMARK(b, double, "std::cbrt", [](double v) { return std::cbrt(v); }, x);
  TTS_GREATER(b.run()[ 0 ].time, 0.);
};
//! [snippet]
