//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: TTS_CASE_WITH takes no context: its values are produced at run time.
#define TTS_MAIN
#include <tts/tts.hpp>

TTS_CASE_WITH(TTS_CONSTEXPR("A context on a generated case"), (int, float), tts::value {37})
<typename V>(V v)
{
  TTS_EQUAL(v, V {37});
};
