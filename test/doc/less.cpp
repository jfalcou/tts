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

TTS_CASE("TTS_LESS passes when the first value is less than the second")
{
  TTS_LESS(42., 69);

  std::vector<float> a {1, 2, 3}, b {12, 3};
  TTS_LESS(a, b);

  // A failing check marked REQUIRED stops the program
  // TTS_LESS(69, 42, REQUIRED);
};
//! [snippet]
