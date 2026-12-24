//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet1]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <vector>

TTS_CASE_TPL("tts::typename_ gives the readable name of a type", int, float, std::vector<double>)
<typename T>(tts::type<T>)
{
  TTS_PASS("Type name: '" + tts::typename_<T> + "'");
};
//! [snippet1]

#undef TTS_MAIN

//! [snippet2]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <vector>

TTS_CASE_WITH("tts::name returns the readable name of a value's type",
              (int, float, std::vector<double>),
              tts::value {37})
(auto const& args)
{
  TTS_PASS("tts::name(args) = '" + tts::name(args) + "'");
};
//! [snippet2]
