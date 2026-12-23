//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION timed_main
#include <tts/tts.hpp>

// A sink that sums the case durations and records the number of failed checks
struct timing_sink : tts::output_sink
{
  tts::nanoseconds total    = 0;
  tts::counter     failures = 0;

  // The report itself still goes to the standard output
  void write(tts::text const& t) override
  {
    fputs(t.data(), stdout);
  }

  void test_finished(tts::text const&, bool, bool, tts::nanoseconds duration) override
  {
    total += duration;
  }

  void suite_finished(tts::counter fail_count, tts::counter) override
  {
    failures = fail_count;
  }
};

TTS_CASE("timing_sink adds each case duration to its total")
{
  TTS_EXPECT(1 + 1 == 2);
};

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);

  timing_sink sink;
  int         status = 0;
  {
    tts::scoped_sink scope(sink);
    timed_main(argc, argv);
    status = tts::report(0, 0);
  }

  printf("%llu failed check(s) in %llu ns\n", sink.failures, sink.total);
  return status;
}
//! [snippet]
