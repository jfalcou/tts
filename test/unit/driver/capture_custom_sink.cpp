//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION capture_custom_sink_main
#include <tts/tts.hpp>
#include "unit/driver/event_sink.hpp"
#include <array>

TTS_CASE("Passing case")
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE(TTS_XFAIL("Failing case"))
{
  TTS_EXPECT(1 == 2);
};

TTS_CASE(TTS_XINVALID("Empty case"))
{
// Empty on purpose: the case is tagged TTS_XINVALID
};

namespace
{
  template<std::size_t N> bool run(tts::test::event_sink& sink, std::array<char const*, N> args)
  {
    ::tts::_::current_arguments = ::tts::options {static_cast<int>(N), args.data()};

    ::tts::scoped_sink scope(sink);
    int                rc = capture_custom_sink_main(static_cast<int>(N), args.data());
    return rc == 0 && &::tts::output().sink() == &sink;
  }
}

int main(int, char const** argv)
{
  std::array plain_args {argv[ 0 ], "--seed=42"};
  std::array capture_args {argv[ 0 ], "--seed=42", "--capture=tts_capture_custom_sink_test.txt"};

  tts::test::event_sink plain;
  tts::test::event_sink captured;

  bool                  plain_ok   = run(plain, plain_args);
  bool                  capture_ok = run(captured, capture_args);

  tts::text             file       = tts::test::take_file("tts_capture_custom_sink_test.txt");

  bool hooks_ok = plain.logged("test_started Passing case") && plain.logged("assertion_failed") &&
                  plain.logged("test_finished Empty case invalid");
  bool same_run = captured.events == plain.events && file == plain.text;

  return plain_ok && capture_ok && hooks_ok && same_run ? 0 : 1;
}
