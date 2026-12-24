//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

struct some_exception_type
{
};

void foo()
{
  throw some_exception_type();
}

TTS_CASE("TTS_THROW catches an exception of the given type")
{
  TTS_THROW(foo(), some_exception_type);
};
//! [snippet]
