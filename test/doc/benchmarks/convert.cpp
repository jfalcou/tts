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

TTS_CASE("Benchmark std::sin in float and in double on the same values")
{
  // One buffer in float, and its copy in double
  auto const xf = tts::bench::random<float>(-1, 1);
  auto const xd = tts::bench::convert<double>(xf);

  // Both types share one table, float being the baseline
  tts::bench::benchmark b("sin");
  TTS_REGISTER_BENCHMARK(b, float, "float", [](float v) { return std::sin(v); }, xf);
  TTS_REGISTER_BENCHMARK(b, double, "double", [](double v) { return std::sin(v); }, xd);
  b.run();

  TTS_EQUAL(xd[ 0 ], static_cast<double>(xf[ 0 ]));
};
//! [snippet]
