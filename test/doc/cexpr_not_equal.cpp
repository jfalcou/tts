//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_CONSTEXPR_NOT_EQUAL checks at compile time that two values differ")
{
  constexpr int a = 4;
  constexpr int b = 45;

  TTS_CONSTEXPR_NOT_EQUAL(a, b);
};
//! [snippet]
