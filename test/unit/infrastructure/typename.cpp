//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/tts.hpp>

TTS_CASE("Check that typename_ converts to text and joins a text or a string literal")
{
  tts::text name = tts::typename_<int>;

  TTS_EQUAL(name, tts::text("int"));
  TTS_EQUAL("vector of " + tts::typename_<int>, tts::text("vector of int"));
  TTS_EQUAL(tts::typename_<int> + " values", tts::text("int values"));
  TTS_EQUAL(tts::text("type ") + tts::typename_<int>, tts::text("type int"));
  TTS_EQUAL(tts::typename_<int> + tts::text(" type"), tts::text("int type"));
};
