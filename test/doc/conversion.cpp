//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <cstdint>
#include <limits>

namespace sample
{
  struct largest
  {
  };
}

namespace tts
{
  template<typename T> struct conversion<T, sample::largest>
  {
    static T from(sample::largest const&)
    {
      return std::numeric_limits<T>::max();
    }
  };
}

TTS_CASE_WITH("tts::conversion turns a custom value into the largest value of each type",
              (std::int8_t, std::int16_t),
              tts::value {sample::largest {}})
<typename T>(T const& v)
{
  TTS_EQUAL(v, std::numeric_limits<T>::max());
};
//! [snippet]
