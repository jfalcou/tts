//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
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

TTS_CASE("Check that a text copies a string given alone and formats one given with arguments")
{
  char const* format = "%d%%";
  char const* null   = nullptr;

  TTS_EXPECT(tts::text {format} == "%d%%");
  TTS_EXPECT(tts::text {null}.is_empty());
  TTS_EXPECT((tts::text {format, 50} == "50%"));
  TTS_EXPECT((tts::text {"%s %g %.1Lf", "x", 1.5f, 2.5L} == "x 1.5 2.5"));
};
