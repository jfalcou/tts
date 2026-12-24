//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_EXPECT_NOT passes on a false expression")
{
  int a = 42, b = 69;

  TTS_EXPECT_NOT(a == b);
  TTS_EXPECT_NOT(b < a);

  // A failing check marked REQUIRED stops the program before the remaining tests
  // TTS_EXPECT_NOT(a != b, REQUIRED);

  TTS_EXPECT_NOT(a >= b);
  TTS_EXPECT_NOT(a > b);
};
//! [snippet]
