//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("tts::limits returns the limits and special values of a type")
{
  // The limits and special values of float
  auto l = tts::limits(tts::type<float> {});

  // NaN differs from itself, and the other values follow from std::numeric_limits
  TTS_EXPECT(l.nan != l.nan);
  TTS_EQUAL(l.inf, std::numeric_limits<float>::infinity());
  TTS_EQUAL(l.valmax, std::numeric_limits<float>::max());
  TTS_EQUAL(l.valmin, std::numeric_limits<float>::lowest());
  TTS_EQUAL(l.maxflint, static_cast<float>(1u << std::numeric_limits<float>::digits));
};
//! [snippet]
