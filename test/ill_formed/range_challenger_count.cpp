//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: two reference types and one challenger type.
// build error: TTS_ULP_RANGE_CHECK needs one challenger type per reference type.
#define TTS_MAIN
#include <tts/tts.hpp>

float twice(float x)
{
  return 2 * x;
}

TTS_CASE("A range check with fewer challenger types than reference types")
{
  auto sum = [](float x, float y) { return x + y; };
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), (tts::types<float, float>), float, sum, twice, 0.);
};
