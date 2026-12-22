//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: a challenger type of four elements returning one.
// build error: TTS_ULP_RANGE_CHECK needs every challenger type and its result to hold the same number of elements.
#define TTS_MAIN
#include <tts/tts.hpp>
#include <algorithm>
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
      pack4 v {};
      std::ranges::copy_n(src, 4, v.begin());
      return v;
    }

    static void store(pack4 const& v, float* dst)
    {
      std::ranges::copy(v, dst);
    }
  };
}

float first(pack4 const& x)
{
  return x[ 0 ];
}

TTS_CASE("A range check whose challenger result has fewer elements than its arguments")
{
  auto identity = [](float x) { return x; };
  TTS_ULP_RANGE_CHECK(tts::between(-1.f, 1.f), float, pack4, identity, first, 0.);
};
