//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <iostream>

TTS_CASE("tts::set_abort_handler installs a handler and returns the previous one")
{
  auto previous = tts::set_abort_handler(
  [](int reason) { std::cout << "tearing down after signal " << reason << "\n"; });

  TTS_EXPECT_NOT(previous);
};
//! [snippet]
