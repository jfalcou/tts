//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

TTS_CASE("TTS_EXPR_IS compares the type of an expression with a type")
{
  [[maybe_unused]] double d;

  TTS_EXPR_IS(&d + 5, double*);
  TTS_EXPR_IS(std::move(d), double&&);
  TTS_EXPR_IS(std::swap(d, d), void);
};
//! [snippet]
