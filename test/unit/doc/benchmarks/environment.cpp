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

// The line above the table names the instruction set the executable was built for
struct instruction_set
{
  static tts::text environment()
  {
#if defined(__AVX2__)
    return tts::text("Built for AVX2");
#else
    return tts::text("Built without AVX2");
#endif
  }
};

TTS_CASE("Benchmark std::exp under traits that name the instruction set")
{
  auto x = tts::bench::random<double>(-10., 10.);

  // The benchmark prints the line of its traits above the table
  tts::bench::basic_benchmark<instruction_set> b("exp");

  // A measured function has a positive time per element
  TTS_REGISTER_BENCHMARK(b, double, "std::exp", [](double v) { return std::exp(v); }, x);
  TTS_GREATER(b.run()[ 0 ].time, 0.);
};
//! [snippet]
