//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE(TTS_MAYFAIL("Flaky under load on some CI runners"))
{
  TTS_EXPECT(true); // A flaky check may fail on some runs, and either outcome is accepted
};
//! [snippet]
