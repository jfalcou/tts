//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <cstdint>

TTS_CASE_WITH("tts::random_shift generates a shift amount below the number of bits of each type",
              (std::uint16_t, std::int32_t, double),
              tts::random_shift {})
<typename T>(T amount)
{
  // For each type in the list, T is the unsigned integer type of the same width
  TTS_EXPECT(std::is_unsigned_v<T>);
  TTS_LESS(amount, static_cast<T>(8 * sizeof(T)));
};
//! [snippet]
