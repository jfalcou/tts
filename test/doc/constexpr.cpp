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

constexpr int square(int x)
{
  return x * x;
}

// The body runs as ordinary code, then as one constant expression
TTS_CASE(TTS_CONSTEXPR("TTS_CONSTEXPR runs the body at run time and in constant evaluation"))
{
  std::array<int, 3> values = {1, 2, 3};
  int                sum    = 0;
  for(auto v: values)
    sum += square(v);

  TTS_EQUAL(sum, 14);
  TTS_EQUAL(square(-3), 9);
};
//! [snippet]
