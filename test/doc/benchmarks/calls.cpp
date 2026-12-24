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

double halve(double v)
{
  return v / 2;
}

TTS_CASE("Benchmark a lambda")
{
  auto                  x = tts::bench::random<double>(-10., 10.);

  tts::bench::benchmark b("lambda");

  // A measured function has a positive time per element
  TTS_REGISTER_BENCHMARK(b, double, "v / 2", [](double v) { return v / 2; }, x);
  TTS_GREATER(b.run()[ 0 ].time, 0.);
};

TTS_CASE("Benchmark a function passed by name")
{
  auto                  x = tts::bench::random<double>(-10., 10.);

  tts::bench::benchmark b("function name");

  // halve computes the same division as the lambda
  TTS_REGISTER_BENCHMARK(b, double, "halve", halve, x);
  TTS_GREATER(b.run()[ 0 ].time, 0.);
};

TTS_CASE("Benchmark an overloaded function")
{
  auto                  x = tts::bench::random<double>(-10., 10.);

  tts::bench::benchmark b("overloaded function");

  // std::exp is overloaded, so call it from a lambda
  TTS_REGISTER_BENCHMARK(b, double, "std::exp", [](double v) { return std::exp(v); }, x);
  TTS_GREATER(b.run()[ 0 ].time, 0.);
};

TTS_CASE("Benchmark a function that returns void")
{
  auto                  x   = tts::bench::random<double>(-10., 10.);
  double                sum = 0.;

  tts::bench::benchmark b("void function");

  // The write into sum keeps the compiler from removing the calls to a function that returns void
  TTS_REGISTER_BENCHMARK(b, double, "sum += v", [ &sum ](double v) { sum += v; }, x);
  TTS_GREATER(b.run()[ 0 ].time, 0.);
};
//! [snippet]
