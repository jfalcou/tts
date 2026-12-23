//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE_WITH("tts::random_bits generates an unsigned integer as wide as each type",
              tts::arithmetic_types,
              tts::random_bits {})
<typename T>(T)
{
  TTS_EXPECT(std::is_unsigned_v<T>);
};
//! [snippet]
