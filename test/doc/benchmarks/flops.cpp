//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/benchmarks.hpp>
#include <cstddef>
#include <numeric>
#include <span>

using view = std::span<float const>;

// A row runs once on each buffer as a whole, and a call performs two flops per value
struct whole_vectors
{
  static tts::buffer<view> input(tts::type<float>, tts::buffer<float> const& values)
  {
    return {view(values.data(), values.size())};
  }

  static std::size_t batch(tts::type<float>, tts::buffer<view> const& x, tts::buffer<view> const&)
  {
    return 2 * x[ 0 ].size();
  }

  static tts::text unit()
  {
    return tts::text("flop");
  }
};

float dot(view x, view y)
{
  float sum = 0.f;
  for(std::size_t i = 0; i < x.size(); ++i)
    sum += x[ i ] * y[ i ];
  return sum;
}

float inner(view x, view y)
{
  return std::inner_product(x.begin(), x.end(), y.begin(), 0.f);
}

TTS_CASE("Benchmark a dot product in flops")
{
  auto x = tts::bench::random<float>(-1.f, 1.f, 4096);
  auto y = tts::bench::random<float>(-1.f, 1.f, 4096);

  // The table gives ns/flop and flop/s, with 8192 flops per call
  tts::bench::basic_benchmark<whole_vectors> b("dot");
  TTS_REGISTER_BENCHMARK(b, float, "loop", dot, x, y);
  TTS_REGISTER_BENCHMARK(b, float, "std::inner_product", inner, x, y);
  b.run();

  // The compiler may reorder the additions of either function
  view const vx(x.data(), x.size());
  view const vy(y.data(), y.size());
  TTS_RELATIVE_EQUAL(dot(vx, vy), inner(vx, vy), 1e-3f);
};
//! [snippet]
