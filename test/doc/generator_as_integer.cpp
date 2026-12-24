//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE_WITH("tts::as_integer generates unsigned integers as wide as each type",
              (float, double),
              tts::as_integer {
              tts::randoms {0, 10}
})
<typename T>(T value)
{
  TTS_EXPECT(std::is_integral_v<decltype(value)>);
  TTS_EXPECT(std::is_unsigned_v<decltype(value)>);
  TTS_LESS_EQUAL(value, T {10});
  TTS_GREATER_EQUAL(value, T {0});
};
//! [snippet]
