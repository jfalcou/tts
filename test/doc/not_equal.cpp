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

TTS_CASE("TTS_NOT_EQUAL passes when two values differ")
{
  TTS_NOT_EQUAL(42, 69);

  std::vector<float> a {1, 2, 3}, b {7, 9};
  TTS_NOT_EQUAL(a, b);

  // A failing check marked REQUIRED stops the program
  // TTS_NOT_EQUAL('A', 65, REQUIRED);
};
//! [snippet]
