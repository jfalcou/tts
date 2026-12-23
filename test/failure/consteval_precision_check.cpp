//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: constant
#define TTS_MAIN
#include <tts/tts.hpp>

TTS_CASE(TTS_CONSTEVAL("A precision check in a consteval case"))
{
  TTS_ULP_EQUAL(1.f, 1.f, 0.5);
};
