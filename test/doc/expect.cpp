//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_EXPECT passes on a true expression")
{
  int a = 42, b = 69;

  TTS_EXPECT(a < b);
  TTS_EXPECT(b > a);
  TTS_EXPECT(a != b);

  // A failing check marked REQUIRED stops the program before the remaining tests
  // TTS_EXPECT(a == b, REQUIRED);

  TTS_EXPECT(a <= b);
  TTS_EXPECT(b >= a);
};
//! [snippet]
