//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <array>

struct pulse
{
  constexpr explicit pulse(int p)
      : period(p)
  {
  }

  template<typename T> T operator()(tts::type<T>, auto i, auto) const
  {
    return static_cast<T>(i % period == 0 ? 1 : -1);
  }

  int period;
};

TTS_CASE_WITH("A custom generator gives 1 at every third index and -1 elsewhere",
              (std::array<float, 10>, std::array<int, 4>),
              pulse {3})
<typename T, std::size_t N>(std::array<T, N> const& args)
{
  for(std::size_t i = 0; i < args.size(); ++i)
  {
    TTS_EQUAL(args[ i ], ((i % 3 == 0) ? T {1} : T {-1}));
  }
};
//! [snippet]
