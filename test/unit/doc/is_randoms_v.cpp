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

TTS_CASE("tts::is_randoms_v is true only for a tts::randoms generator")
{
  auto g = tts::randoms(0., 1.);

  TTS_EXPECT(tts::is_randoms_v<decltype(g)>);
  TTS_EXPECT(tts::is_randoms_v<decltype(g) const&>);

  TTS_EXPECT_NOT(tts::is_randoms_v<decltype(tts::value(3))>);
};
//! [snippet]
