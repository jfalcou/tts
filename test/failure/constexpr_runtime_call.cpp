//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: constant
#define TTS_MAIN
#include <tts/tts.hpp>

int runtime_only(int v)
{
  return v;
}

TTS_CASE(TTS_CONSTEXPR("A runtime call in a constexpr case"))
{
  TTS_EQUAL(runtime_only(1), 1);
};
