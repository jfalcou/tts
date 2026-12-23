//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_EXPECT_NOT_COMPILES passes on an expression that does not compile")
{
  double d, e;

  TTS_EXPECT_NOT_COMPILES(d, e, { d.foo(e); });
};
//! [snippet]
