//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: an adapter of TTS 3, through run and retrieve.
// build error: tts::adapter<T>::run and retrieve are no longer the protocol.
#define TTS_MAIN
#include <tts/tts.hpp>

struct wrapped
{
  float value;
};

namespace tts
{
  template<> struct adapter<wrapped>
  {
    static void retrieve(wrapped* dst, float const* src)
    {
      dst->value = *src;
    }
  };
}

wrapped twice(wrapped x)
{
  return {2 * x.value};
}

TTS_CASE("A range check through an adapter of TTS 3")
{
  auto twice_scalar = [](float x) { return 2 * x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), float, wrapped, twice_scalar, twice, 0.);
};
