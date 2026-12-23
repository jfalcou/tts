//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

constexpr int twice(int x)
{
  return 2 * x;
}

// The body runs in constant evaluation first, then at run time
TTS_CASE_IN("TTS_CASE_IN runs the body in each context, in order", tts::constant, tts::runtime)
{
  TTS_EQUAL(twice(21), 42);
};

// The title takes a tag as in TTS_CASE, here for an expected failure
TTS_CASE_IN(TTS_XFAIL("A constant evaluation failure under TTS_XFAIL is expected"), tts::constant)
{
  TTS_EQUAL(twice(21), 41);
};

// In a template case, the types between parentheses precede the contexts, here constant
// evaluation alone
TTS_CASE_TPL_IN("TTS_CASE_TPL_IN runs the body for each type in each context",
                (int, long),
                tts::constant)<typename T>(TTS_CONTEXT(tts::type<T>))
{
  TTS_EQUAL(twice(T(21)), T(42));
};
//! [snippet]
