//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <csignal>

TTS_CASE("a case that runs to the end")
{
  TTS_EQUAL(1 + 1, 2);
};

#if !defined(__EMSCRIPTEN__)
TTS_CASE(TTS_XFAIL("a case that brings the run down"))
{
  // A signal brings the run down without an invalid access
  std::raise(SIGSEGV);
};
#endif

TTS_CASE("a case the run never reaches")
{
  TTS_EXPECT(true);
};
//! [snippet]
