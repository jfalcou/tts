//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION capture_crash_main
#include <tts/tts.hpp>
#include "unit/driver/event_sink.hpp"
#include <array>

#if !defined(__EMSCRIPTEN__)
#include <csignal>

TTS_CASE("Case crashing under --capture")
{
  TTS_EXPECT(true);
  std::raise(SIGSEGV);
};
#endif

int main([[maybe_unused]] int argc, [[maybe_unused]] char const** argv)
{
#if defined(__EMSCRIPTEN__)
  return 77;
#else
  static tts::test::event_sink sink;

  std::array<char const*, 2>   args {argv[ 0 ], "--capture=tts_capture_crash_test.txt"};
  ::tts::initialize(static_cast<int>(args.size()), args.data());

  ::tts::set_abort_handler(
  [](int reason)
  {
    bool ok = reason == SIGSEGV && sink.logged("suite_aborted CRASH: SIGSEGV") &&
              sink.logged("suite_metric\n") && sink.logged("suite_finished\n") &&
              sink.logged("finish\n") && &::tts::output().sink() == &sink &&
              tts::test::take_file("tts_capture_crash_test.txt") == sink.text;

    if(ok) std::puts("CAPTURE CRASH OK");
  });

  ::tts::scoped_sink scope(sink);
  capture_crash_main(static_cast<int>(args.size()), args.data());

  return 1;
#endif
}
