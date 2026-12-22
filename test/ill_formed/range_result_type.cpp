//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: a challenger result of double for a reference result of float.
// build error: TTS_ULP_RANGE_CHECK needs the challenger result to hold elements of the reference result type, member by member for a tuple.
#define TTS_MAIN
#include <tts/tts.hpp>

double twice(float x)
{
  return 2. * x;
}

TTS_CASE("A range check whose challenger result has another element type")
{
  auto twice_float = [](float x) { return 2 * x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), float, float, twice_float, twice, 0.);
};
