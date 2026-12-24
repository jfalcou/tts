//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

void bar()
{
  // An exception thrown here would make TTS_NO_THROW report a failure
}

TTS_CASE("TTS_NO_THROW passes on a call that throws nothing")
{
  TTS_NO_THROW(bar());
};
//! [snippet]
