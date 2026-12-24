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

// Traits that give the double row the float row's values, converted to double
struct widening
{
  static tts::buffer<double> input(tts::type<double>, tts::buffer<float> const& values)
  {
    return tts::bench::convert<double>(values);
  }
};

TTS_CASE("Benchmark std::sqrt in float and in double")
{
  auto x = tts::bench::random<float>(1.f, 100.f);

  // Both rows share one table under the widening traits
  tts::bench::basic_benchmark<widening> b("sqrt by precision");
  TTS_REGISTER_BENCHMARK(b, float, "float", [](float v) { return std::sqrt(v); }, x);
  TTS_REGISTER_BENCHMARK(b, double, "double", [](double v) { return std::sqrt(v); }, x);
  TTS_GREATER(b.run()[ 1 ].time, 0.);
};
//! [snippet]
