//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN

#include <tts/benchmarks.hpp>

double sqrt_time();

TTS_CASE("Check that a benchmark runs in another unit than the one that defines TTS_MAIN")
{
  double const time = sqrt_time();

  TTS_GREATER(time, 0.);
  TTS_LESS(time, 1000.);
};
