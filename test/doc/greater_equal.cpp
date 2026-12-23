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

TTS_CASE("TTS_GREATER_EQUAL passes when the first value is greater than or equal to the second")
{
  TTS_GREATER_EQUAL(69, 42);
  TTS_GREATER_EQUAL(69., 69);

  std::vector<float> a {12, 3}, b {7, 9, 11};
  TTS_GREATER_EQUAL(a, b);
  TTS_GREATER_EQUAL(a, a);

  // A failing check marked REQUIRED stops the program
  // TTS_GREATER_EQUAL(1., 10., REQUIRED);
};
//! [snippet]
