//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <cstdint>

TTS_CASE_WITH("Test tts::random_shift generator",
              (std::uint16_t, std::int32_t, double),
              tts::random_shift {})
<typename T>(T amount)
{
  // T is the unsigned integer as wide as the type of the list
  TTS_EXPECT(std::is_unsigned_v<T>);
  TTS_LESS(amount, static_cast<T>(8 * sizeof(T)));
};
//! [snippet]
