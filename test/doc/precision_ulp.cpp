//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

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
    static double ulp(sample::ratio const& a, sample::ratio const& b)
    {
      auto ra = static_cast<float>(static_cast<double>(a.n) / a.d);
      auto rb = static_cast<float>(static_cast<double>(b.n) / b.d);

      return tts::ulp_check(ra, rb);
    }
  };
}

TTS_CASE("A tts::precision specialization defines the ULP distance of a type")
{
  sample::ratio a {8388608, 8388608};
  sample::ratio b {8388618, 8388608};

  TTS_ULP_EQUAL(a, b, 5);
};
//! [snippet]
