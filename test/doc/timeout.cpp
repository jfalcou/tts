//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <chrono>
#include <thread>

TTS_CASE(TTS_TIMEOUT(5000, "a collective that answers in time"))
{
  TTS_EXPECT(true);
};

TTS_CASE(TTS_XFAIL(TTS_TIMEOUT(0, "known to sit there, and exempt from --timeout")))
{
  TTS_EXPECT(1 == 2);
};

#if !defined(__EMSCRIPTEN__)
TTS_CASE(TTS_XFAIL(TTS_TIMEOUT(250, "a case that outlives its own deadline")))
{
  std::this_thread::sleep_for(std::chrono::milliseconds(500));
};
#endif
//! [snippet]
