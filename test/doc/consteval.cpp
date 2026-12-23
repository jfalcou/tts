//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

consteval int table_size(int n)
{
  return n * n + 1;
}

// A consteval function can be called only in constant evaluation, where the whole body runs
TTS_CASE(TTS_CONSTEVAL("TTS_CONSTEVAL runs the body in constant evaluation alone"))
{
  TTS_EQUAL(table_size(0), 1);
  TTS_EQUAL(table_size(4), 17);
};
//! [snippet]
