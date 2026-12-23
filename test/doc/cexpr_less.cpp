//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_CONSTEXPR_LESS checks at compile time that the first value is less")
{
  constexpr int a = 4;
  constexpr int b = 45;

  TTS_CONSTEXPR_LESS(a, b);
};
//! [snippet]
