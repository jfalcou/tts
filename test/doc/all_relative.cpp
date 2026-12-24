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
#include <list>

TTS_CASE("TTS_ALL_RELATIVE_EQUAL compares two sequences elementwise within a relative tolerance")
{
  std::vector v {1.f, 2.f, 3.f, -5.f};
  std::list   w {1.f, 2.f, 3.1f, -5.f};

  TTS_ALL_RELATIVE_EQUAL(v, w, 0.0333);
};
//! [snippet]
