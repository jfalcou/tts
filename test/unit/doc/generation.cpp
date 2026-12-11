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
#include <algorithm>

namespace sample
{
  struct percent
  {
    int            value;
    constexpr bool operator==(percent const&) const = default;
  };
}

namespace tts
{
  template<> struct generation<sample::percent>
  {
    static sample::percent make(auto g, auto... args)
    {
      return {std::clamp(produce(tts::type<int> {}, g, args...), 0, 100)};
    }
  };
}

TTS_CASE_WITH("Build a percentage from a generator", (sample::percent), tts::value {250})
<typename T>(T const& p)
{
  TTS_EQUAL(p, sample::percent {100});
};
//! [snippet]
