//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <tts/version.hpp>

#include <iostream>

int main()
{
  std::cout << "tts " << tts::version.major << '.' << tts::version.minor << "\n";
}
//! [snippet]
