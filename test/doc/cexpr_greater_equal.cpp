//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_CONSTEXPR_GREATER_EQUAL checks at compile time that the first value is not less")
{
  constexpr int a = 45;
  constexpr int b = 4;

  TTS_CONSTEXPR_GREATER_EQUAL(a, b);
  TTS_CONSTEXPR_GREATER_EQUAL(a, a);
};
//! [snippet]
