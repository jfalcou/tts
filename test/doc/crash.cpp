//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <csignal>

TTS_CASE("a case that runs to the end")
{
  TTS_EQUAL(1 + 1, 2);
};

#if !defined(__EMSCRIPTEN__)
TTS_CASE(TTS_XFAIL("a case that ends the run"))
{
  // A signal ends the run without an invalid access
  std::raise(SIGSEGV);
};
#endif

TTS_CASE("a case the run never reaches")
{
  TTS_EXPECT(true);
};
//! [snippet]
