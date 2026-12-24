//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <vector>

TTS_CASE("TTS_GREATER passes when the first value is greater than the second")
{
  TTS_GREATER(69, 42);

  std::vector<float> a {13, 5}, b {2, 4, 6};
  TTS_GREATER(a, b);

  // A failing check marked REQUIRED stops the program
  // TTS_GREATER(1., 10., REQUIRED);
};
//! [snippet]
