//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: a challenger type of four elements returning one.
#define TTS_MAIN
#include <tts/tts.hpp>
#include <array>

using pack4 = std::array<float, 4>;

namespace tts
{
  template<> struct adapter<pack4>
  {
    using element_type                = float;
    static constexpr std::size_t size = 4;

    static pack4                 load(float const* src)
    {
      return {src[ 0 ], src[ 1 ], src[ 2 ], src[ 3 ]};
    }
    static void store(pack4 const& v, float* dst)
    {
      for(std::size_t i = 0; i < 4; ++i)
        dst[ i ] = v[ i ];
    }
  };
}

float first(pack4 const& x)
{
  return x[ 0 ];
}

TTS_CASE("A range check whose challenger result holds fewer elements than its arguments")
{
  auto identity = [](float x) { return x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), float, pack4, identity, first, 0.);
};
