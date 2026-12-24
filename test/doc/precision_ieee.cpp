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
    static bool ieee(sample::ratio const& a, sample::ratio const& b)
    {
      auto ra = static_cast<float>(static_cast<double>(a.n) / a.d);
      auto rb = static_cast<float>(static_cast<double>(b.n) / b.d);

      return tts::ieee_check(ra, rb);
    }
  };
}

TTS_CASE("A tts::precision specialization defines the IEEE equality of a type")
{
  sample::ratio a {1, 3};
  sample::ratio b {11184811, 33554432};
  sample::ratio c {0, 0};

  TTS_IEEE_EQUAL(a, b);
  TTS_IEEE_EQUAL(c, c);
};
//! [snippet]
