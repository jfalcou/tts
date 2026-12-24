//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: TTS_ULP_RANGE_CHECK needs one bound per member of the result, or one for all.
#define TTS_MAIN
#include <tts/tts.hpp>
#include <utility>

std::pair<float, float> both(float x)
{
  return {x, 2 * x};
}

TTS_CASE("A range check with more bounds than members of the result does not compile")
{
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), float, float, both, both, 0., 0., 0.);
};
