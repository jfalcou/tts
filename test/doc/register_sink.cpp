//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN
#include <tts/tts.hpp>

// A report with one line per test case and none of the text TTS writes during the run.
struct outcome_sink : tts::output_sink
{
  explicit outcome_sink(tts::output_sink& target)
      : target_(&target)
  {
  }

  void write(tts::text const&) override
  {
    // Empty on purpose: the report leaves out the text TTS writes during the run.
  }

  void test_finished(tts::text const& name, bool passed, bool, tts::nanoseconds) override
  {
    target_->write(tts::text {"%s: %s\n", passed ? "PASS" : "FAIL", name.data()});
  }

private:
  tts::output_sink* target_;
};

TTS_REGISTER_SINK("outcome", outcome_sink);

TTS_CASE("The sum of 1 and 1 equals 2")
{
  TTS_EQUAL(1 + 1, 2);
};

TTS_CASE("The product of 2 and 3 equals 6")
{
  TTS_EQUAL(2 * 3, 6);
};
//! [snippet]
