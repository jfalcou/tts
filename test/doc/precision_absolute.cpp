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
    static double absolute(sample::ratio const& a, sample::ratio const& b)
    {
      auto ra = static_cast<float>(static_cast<double>(a.n) / a.d);
      auto rb = static_cast<float>(static_cast<double>(b.n) / b.d);

      return tts::absolute_check(ra, rb);
    }
  };
}

TTS_CASE("A tts::precision specialization defines the absolute distance of a type")
{
  sample::ratio a {115, 77};
  sample::ratio b {397, 85};

  TTS_ABSOLUTE_EQUAL(a, b, 4);
};
//! [snippet]
