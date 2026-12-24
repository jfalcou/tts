//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: TTS_ULP_RANGE_CHECK needs one generator per argument, or one for all.
#define TTS_MAIN
#include <tts/tts.hpp>

float sum(float x, float y)
{
  return x + y;
}

TTS_CASE("A range check with more generators than arguments does not compile")
{
  TTS_ULP_RANGE_CHECK((tts::between(-1.f, 1.f), tts::between(-1.f, 1.f), tts::between(-1.f, 1.f)),
                      (tts::types<float, float>),
                      (tts::types<float, float>),
                      sum,
                      sum,
                      0.);
};
