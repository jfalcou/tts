//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tts.hpp>

struct events_sink : tts::output_sink
{
  explicit events_sink(tts::output_sink& target)
      : target_(&target)
  {
  }

  void write(tts::text const&) override
  {
    // Empty on purpose: the report has no text of the run.
  }

  void test_started(tts::text const& name) override
  {
    events_ += "started " + name + "\n";
  }

  void suite_aborted(tts::text const&, tts::counter) override
  {
    events_ += "aborted\n";
  }

  void finish() override
  {
    target_->write(events_ + "finished\n");
  }

private:
  tts::output_sink* target_;
  tts::text         events_ = {};
};

TTS_REGISTER_SINK("events", events_sink, "log");
