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

namespace sample
{
  struct ratio
  {
    int n, d;
  };

}

namespace tts
{
  template<> struct precision<sample::ratio>
  {
    static double relative(sample::ratio const& a, sample::ratio const& b)
    {
      auto ra = static_cast<float>(static_cast<double>(a.n) / a.d);
      auto rb = static_cast<float>(static_cast<double>(b.n) / b.d);

      return tts::relative_check(ra, rb);
    }
  };
}

TTS_CASE("Compare values with custom relative distance computation")
{
  sample::ratio a {100, 1};
  sample::ratio b {101, 1};

  TTS_RELATIVE_EQUAL(a, b, 0.01);
};
//! [snippet]
