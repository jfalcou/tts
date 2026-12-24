//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("tts::is_randoms_v is true only for a tts::randoms generator")
{
  using generator = decltype(tts::randoms(0., 1.));

  TTS_EXPECT(tts::is_randoms_v<generator>);
  TTS_EXPECT(tts::is_randoms_v<generator const&>);

  TTS_EXPECT_NOT(tts::is_randoms_v<decltype(tts::value(3))>);
};
//! [snippet]
