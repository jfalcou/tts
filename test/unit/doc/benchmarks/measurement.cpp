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

TTS_CASE("Check the time per element of std::hypot and of the naive formula")
{
  auto x = tts::bench::random<double>(-100., 100.);
  auto y = tts::bench::random<double>(-100., 100.);

  // Functions to compare, each called on one element of x and one element of y
  auto hypot = [](double u, double v) { return std::hypot(u, v); };
  auto naive = [](double u, double v) { return std::sqrt(u * u + v * v); };

  // One table of results, whose first row is the baseline
  tts::bench::benchmark b("hypot");

  TTS_REGISTER_BENCHMARK(b, double, "std::hypot", hypot, x, y);
  TTS_REGISTER_BENCHMARK(b, double, "naive", naive, x, y);

  // run() returns the measurements in the order of the rows
  auto m = b.run();

  // Both functions take a few nanoseconds per element, far under a bound of one microsecond
  TTS_LESS(m[ 0 ].time, 1.);
  TTS_LESS(m[ 1 ].time, 1.);
};

TTS_CASE("Check the times of the naive formula and its speedup over std::hypot")
{
  auto x = tts::bench::random<double>(-100., 100.);
  auto y = tts::bench::random<double>(-100., 100.);

  // The first row is the baseline of the speedups below
  tts::bench::benchmark b("hypot fields");
  TTS_REGISTER_BENCHMARK(
  b, double, "std::hypot", [](double u, double v) { return std::hypot(u, v); }, x, y);
  TTS_REGISTER_BENCHMARK(
  b, double, "naive", [](double u, double v) { return std::sqrt(u * u + v * v); }, x, y);

  // A structured binding takes the seven fields of the second row in their order of declaration
  auto [ time, fastest, slowest, error, speedup, speedup_min, speedup_max ] = b.run()[ 1 ];

  TTS_LESS_EQUAL(fastest, time);
  TTS_LESS_EQUAL(time, slowest);
  TTS_GREATER_EQUAL(error, 0.);
  TTS_LESS_EQUAL(speedup_min, speedup);
  TTS_LESS_EQUAL(speedup, speedup_max);
};
//! [snippet]
