//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_CUSTOM_DRIVER_FUNCTION fail_main

//! [snippet]
#define TTS_MAIN                   // No need for main()
#include <tts/tts.hpp>
#include <vector>

TTS_CASE("TTS_TYPED_LESS compares like TTS_LESS and fails when the types differ")
{
  TTS_TYPED_LESS(42., 69.);
  TTS_TYPED_LESS(42., 69);

  std::vector<float> a {1, 2, 3}, b {12, 3};
  TTS_TYPED_LESS(a, b);
};
//! [snippet]

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);
  fail_main(argc, argv);
  return ::tts::report(1, 0);
}
