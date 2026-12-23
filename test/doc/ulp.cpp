//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_ULP_EQUAL passes when the ULP distance is within the tolerance")
{
  float a {1};
  float eps  = std::numeric_limits<float>::epsilon();
  float qnan = std::numeric_limits<float>::quiet_NaN();
  float inf  = std::numeric_limits<float>::infinity();
  float minf = -inf;

  TTS_ULP_EQUAL(a, a, 0.);

  TTS_ULP_EQUAL(a, qnan, inf);
  TTS_ULP_EQUAL(qnan, qnan, 0.);

  TTS_ULP_EQUAL(a, inf, inf);
  TTS_ULP_EQUAL(inf, inf, inf);
  TTS_ULP_EQUAL(minf, minf, inf);

  // 1 - eps is two floats below 1, where the gap is eps / 2
  TTS_ULP_EQUAL(a, a - eps, 1);
  TTS_ULP_EQUAL(a, a + eps, 0.5);
  TTS_ULP_EQUAL(a, a + 3 * eps, 1.5, REQUIRED);
};
//! [snippet]
