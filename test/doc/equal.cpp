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

TTS_CASE("TTS_EQUAL passes when two values are equal")
{
  TTS_EQUAL(45, 45);

  std::vector<float> a {1, 2, 3}, b {1, 2, 3};
  TTS_EQUAL(a, b);

  // A failing check marked REQUIRED stops the program
  // TTS_EQUAL(12, 21, REQUIRED);
};
//! [snippet]
