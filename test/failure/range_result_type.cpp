//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: TTS_ULP_RANGE_CHECK needs the challenger result to hold elements of the reference result type, member by member for a tuple.
#define TTS_MAIN
#include <tts/tts.hpp>

double twice(float x)
{
  return 2. * x;
}

TTS_CASE("A range check with a double challenger result for a float reference does not compile")
{
  auto twice_float = [](float x) { return 2 * x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), float, float, twice_float, twice, 0.);
};
