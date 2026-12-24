//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION random_main
#include <tts/tts.hpp>
#include <cstdio>

TTS_CASE("tts::random_seed keeps the seed of its first call")
{
  TTS_EQUAL(tts::random_seed(), 1234);

  // Calling with a different seed does not change the current one
  tts::random_seed(999);
  TTS_EQUAL(tts::random_seed(), 1234);
};

int main(int argc, char const** argv)
{
  tts::random_seed(1234);

  printf("TTS - Random Seed : %d\n", tts::random_seed());

  random_main(argc, argv);
  return tts::report(0, 0);
}
//! [snippet]
