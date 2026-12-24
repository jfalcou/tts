//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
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

TTS_CASE("A range check through a TTS 3 adapter does not compile")
{
  auto twice_scalar = [](float x) { return 2 * x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), float, wrapped, twice_scalar, twice, 0.);
};
