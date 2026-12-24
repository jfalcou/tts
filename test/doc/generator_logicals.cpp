//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <array>

TTS_CASE_WITH("tts::logicals generates true where start plus index is a multiple of the period",
              (std::array<float, 9>, std::array<int, 9>),
              tts::logicals {0, 3})
<typename T>(T values)
{
  // With a start of 0 and a period of 3, every third element is true, from index 0
  TTS_EQUAL(values[ 0 ], true);
  TTS_EQUAL(values[ 1 ], false);
  TTS_EQUAL(values[ 2 ], false);
  TTS_EQUAL(values[ 3 ], true);
  TTS_EQUAL(values[ 4 ], false);
  TTS_EQUAL(values[ 5 ], false);
  TTS_EQUAL(values[ 6 ], true);
  TTS_EQUAL(values[ 7 ], false);
  TTS_EQUAL(values[ 8 ], false);
};
//! [snippet]
