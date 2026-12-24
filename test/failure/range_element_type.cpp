//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: TTS_ULP_RANGE_CHECK needs every challenger type to hold elements of its reference type.
#define TTS_MAIN
#include <tts/tts.hpp>

float twice(float x)
{
  return 2 * x;
}

TTS_CASE("A range check with a float challenger type for a double reference type does not compile")
{
  auto twice_double = [](double x) { return 2 * x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1., 1.), double, float, twice_double, twice, 0.);
};
