//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <type_traits>

TTS_CASE("TTS_TYPE_IS compares two types")
{
  TTS_TYPE_IS(std::add_pointer<float const>::type, float const*);
};
//! [snippet]
