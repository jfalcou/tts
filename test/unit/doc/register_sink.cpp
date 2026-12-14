//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================

//! [snippet]
#define TTS_MAIN
#include <tts/tts.hpp>

// A report with one line per test case, and no text of the run.
struct outcome_sink : tts::output_sink
{
  explicit outcome_sink(tts::output_sink& target)
      : target_(&target)
  {
  }

  void write(tts::text const&) override
  {
    // Empty on purpose: the report has no text of the run.
  }

  void test_finished(tts::text const& name, bool passed, bool, tts::nanoseconds) override
  {
    target_->write(tts::text {"%s: %s\n", passed ? "PASS" : "FAIL", name.data()});
  }

private:
  tts::output_sink* target_;
};

TTS_REGISTER_SINK("outcome", outcome_sink);

TTS_CASE("Sum of two integers")
{
  TTS_EQUAL(1 + 1, 2);
};

TTS_CASE("Product of two integers")
{
  TTS_EQUAL(2 * 3, 6);
};
//! [snippet]
