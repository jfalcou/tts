//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: a challenger type holding float for a reference type of double.
#define TTS_MAIN
#include <tts/tts.hpp>

float twice(float x)
{
  return 2 * x;
}

TTS_CASE("A range check whose challenger type holds another element type")
{
  auto twice_double = [](double x) { return 2 * x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1., 1.), double, float, twice_double, twice, 0.);
};
