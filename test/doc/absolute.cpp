//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_ABSOLUTE_EQUAL passes when the absolute distance is within the tolerance")
{
  TTS_ABSOLUTE_EQUAL(-2., 2., 4.);
  TTS_ABSOLUTE_EQUAL(static_cast<long long>('A'), 80LL, 15, REQUIRED);
};
//! [snippet]
