//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "common.hpp"

TTS_CASE("Check that run() measures the rows in rounds that rotate from the seed")
{
  auto             x = tts::bench::random<int>(-20, 20);
  tts::buffer<int> order;
  auto const       row = [ &order ](int id)
  {
    return [ &order, id ](int v)
    {
      if(order.empty() || order[ order.size() - 1 ] != id) order.push_back(id);
      return v;
    };
  };

  recording_sink sink;
  {
    tts::scoped_sink      scope(sink);
    tts::bench::benchmark b("rounds", 1, 0, 3);
    TTS_REGISTER_BENCHMARK(b, int, "zero", row(0), x);
    TTS_REGISTER_BENCHMARK(b, int, "one", row(1), x);
    TTS_REGISTER_BENCHMARK(b, int, "two", row(2), x);
    b.run();
  }

  auto const       s = static_cast<int>(static_cast<std::size_t>(tts::random_seed()) % 3);
  tts::buffer<int> expected;
  for(int k = 0; k < 3; ++k)
    for(int j = 0; j < 3; ++j)
      expected.push_back((s + k + j) % 3);

  std::size_t const n = order.size() < expected.size() ? order.size() : expected.size();
  TTS_EQUAL(order.size(), expected.size());
  for(std::size_t i = 0; i < n; ++i)
    TTS_EQUAL(order[ i ], expected[ i ]);
};

TTS_CASE("Check that a second run() prints nothing and returns the first measurements")
{
  auto                  x     = tts::bench::random<int>(-20, 20);
  auto                  twice = [](int v) { return 2 * v; };
  recording_sink        first;
  recording_sink        second;

  tts::bench::benchmark b("twice run", 3, 0, 1);
  TTS_REGISTER_BENCHMARK(b, int, "twice", twice, x);

  tts::buffer<tts::bench::measurement> a;
  tts::buffer<tts::bench::measurement> c;
  {
    tts::scoped_sink scope(first);
    a = b.run();
  }
  {
    tts::scoped_sink scope(second);
    c = b.run();
  }

  TTS_EXPECT(first.says("# Benchmarking for: `twice run`"));
  TTS_EQUAL(second.seen, tts::text {});
  TTS_EQUAL(a.size(), c.size());
  TTS_EQUAL(a[ 0 ].time, c[ 0 ].time);
};

TTS_CASE(TTS_XINVALID("Check that a benchmark destroyed without run() makes its case invalid"))
{
  auto           x     = tts::bench::random<int>(-20, 20);
  auto           twice = [](int v) { return 2 * v; };
  recording_sink sink;
  {
    tts::scoped_sink      scope(sink);
    tts::bench::benchmark b("forgotten", 3, 0, 1);
    TTS_REGISTER_BENCHMARK(b, int, "twice", twice, x);
  }

  TTS_EXPECT(sink.says("> Note: run() did not measure every row of `forgotten`."));
};
