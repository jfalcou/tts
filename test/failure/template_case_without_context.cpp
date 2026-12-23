//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: A case run in a context takes TTS_CONTEXT(...) as its parameter list.
#define TTS_MAIN
#include <tts/tts.hpp>

TTS_CASE_TPL(TTS_CONSTEXPR("A template case without TTS_CONTEXT"), int, float)
<typename T>(tts::type<T>)
{
  TTS_EQUAL(T(1), T(1));
};
