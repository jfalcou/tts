//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_CONSTEXPR_EQUAL checks at compile time that two values are equal")
{
  constexpr int a = 45;
  TTS_CONSTEXPR_EQUAL(a, a);
};
//! [snippet]
