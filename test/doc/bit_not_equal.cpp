//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
TTS_CASE("TTS_BIT_NOT_EQUAL passes when two values have different bits")
{
  TTS_BIT_NOT_EQUAL(1.f, 0x3F80F700);
  TTS_BIT_NOT_EQUAL(2., 0x3FF0000000000000ULL);

  // A failing check marked REQUIRED stops the program
  // TTS_BIT_NOT_EQUAL(21, 21, REQUIRED);
};
//! [snippet]
