//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include "common.hpp"

TTS_CASE("Check that tts::bench::random stays in its range and repeats under the same seed")
{
  tts::set_random_seed(42);
  auto first = tts::bench::random<int>(-20, 20);
  tts::set_random_seed(42);
  auto again = tts::bench::random<int>(-20, 20);

  TTS_EQUAL(first.size(), tts::bench::size);

  bool in_range = true;
  bool same     = true;
  for(std::size_t i = 0; i < first.size(); ++i)
  {
    in_range = in_range && first[ i ] >= -20 && first[ i ] <= 20;
    same     = same && first[ i ] == again[ i ];
  }
  TTS_EXPECT(in_range);
  TTS_EXPECT(same);
};

TTS_CASE("Check that tts::bench::random generates the number of values it is given")
{
  TTS_EQUAL(tts::bench::random<int>(0, 9, 10).size(), std::size_t {10});
};

TTS_CASE("Check that tts::bench::random generates both values of bool")
{
  auto        flags = tts::bench::random<bool>(false, true);

  std::size_t trues = 0;
  for(bool f: flags)
    trues += f ? 1U : 0U;

  TTS_GREATER(trues, std::size_t {0});
  TTS_LESS(trues, flags.size());
};

TTS_CASE("Check that tts::bench::flip generates both values")
{
  auto        flags = tts::bench::flip(1024);
  std::size_t set   = 0;
  for(bool f: flags)
    set += f ? 1 : 0;

  TTS_EQUAL(flags.size(), std::size_t {1024});
  TTS_GREATER(set, std::size_t {0});
  TTS_LESS(set, std::size_t {1024});
};

TTS_CASE("Check that tts::bench::convert converts every value of its buffer")
{
  auto values    = tts::bench::random<int>(-20, 20);
  auto converted = tts::bench::convert<double>(values);

  TTS_EQUAL(converted.size(), values.size());

  bool same = true;
  for(std::size_t i = 0; i < values.size(); ++i)
    same = same && converted[ i ] == static_cast<double>(values[ i ]);
  TTS_EXPECT(same);
};
