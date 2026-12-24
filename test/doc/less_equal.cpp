//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <vector>

TTS_CASE("TTS_LESS_EQUAL passes when the first value is less than or equal to the second")
{
  TTS_LESS_EQUAL(42., 69);
  TTS_LESS_EQUAL(69., 69);

  std::vector<float> a {1, 2, 3}, b {7, 9};
  TTS_LESS_EQUAL(a, b);
  TTS_LESS_EQUAL(a, a);

  // A failing check marked REQUIRED stops the program
  // TTS_LESS_EQUAL(10., 1., REQUIRED);
};
//! [snippet]
