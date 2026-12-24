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

TTS_CASE("TTS_TYPED_GREATER_EQUAL compares like TTS_GREATER_EQUAL and fails when the types differ")
{
  TTS_TYPED_GREATER_EQUAL(69LL, 42.f);
  TTS_TYPED_GREATER_EQUAL(69.f, 42.f);
  TTS_TYPED_GREATER_EQUAL(69, 69);

  std::vector<float> a {12, 3}, b {7, 9, 11};
  TTS_TYPED_GREATER_EQUAL(a, b);
  TTS_TYPED_GREATER_EQUAL(a, a);
};
//! [snippet]

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);
  fail_main(argc, argv);
  return ::tts::report(1, 0);
}
