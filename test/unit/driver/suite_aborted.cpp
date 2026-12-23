//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION suite_aborted_main
#include <tts/tts.hpp>

TTS_CASE("Fatal case triggering an early abort")
{
  TTS_FATAL("boom");
};

TTS_CASE("First case left unrun")
{
  TTS_EXPECT(true);
};

TTS_CASE("Second case left unrun")
{
  TTS_EXPECT(true);
};

namespace
{
  struct recording_sink : tts::output_sink
  {
    void write(tts::text const& t) override
    {
      seen += t;
    }

    void suite_aborted(tts::text const& why, tts::counter left) override
    {
      aborted = true;
      reason  = why;
      not_run = left;
    }

    tts::text    seen    = {};
    tts::text    reason  = {};
    tts::counter not_run = 0;
    bool         aborted = false;
  };
}

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);

  recording_sink sink;
  {
    tts::scoped_sink scope(sink);
    suite_aborted_main(argc, argv);
  }

  bool ok = sink.aborted && sink.reason == "EARLY FAILURE" && sink.not_run == 2;
  ok      = ok && tts::global_runtime.total_duration_ns > 0;
  ok      = ok && strstr(sink.seen.data(), "- 2 cases not run") != nullptr; // NOSONAR

  // A TTS_FATAL abort must still make tts::report(0, 0) reflect the failure.
  ok = ok && (::tts::report(0, 0) == 1);

  return ok ? 0 : 1;
}
