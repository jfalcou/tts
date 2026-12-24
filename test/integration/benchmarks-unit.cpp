//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/benchmarks.hpp>

#include <cmath>

double sqrt_time()
{
  auto                  x = tts::bench::random<double>(1., 100.);
  tts::bench::benchmark b("sqrt", 11, 10);
  TTS_REGISTER_BENCHMARK(b, double, "std::sqrt", [](double v) { return std::sqrt(v); }, x);
  return b.run()[ 0 ].time;
}
