//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: a challenger type of float for a reference type of double.
// build error: TTS_ULP_RANGE_CHECK needs every challenger type to hold elements of its reference type.
#define TTS_MAIN
#include <tts/tts.hpp>

float twice(float x)
{
  return 2 * x;
}

TTS_CASE("A range check whose challenger type has another element type")
{
  auto twice_double = [](double x) { return 2 * x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1., 1.), double, float, twice_double, twice, 0.);
};
