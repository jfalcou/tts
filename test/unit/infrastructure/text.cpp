//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#include <tts/tts.hpp>

TTS_CASE("Check that a text compares with a character array by its characters, whatever its size")
{
  char const empty[ 8 ] = "";    // NOSONAR - a character array is the operand under test
  char const tap[ 8 ]   = "tap"; // NOSONAR - a character array is the operand under test

  TTS_EXPECT(tts::text {} == empty);
  TTS_EXPECT(tts::text {"tap"} == tap);
  TTS_EXPECT(tts::text {"tap"} == "tap");
  TTS_EXPECT_NOT(tts::text {"tap"} == empty);
};
