//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/test.hpp>
#include <tts/tools/output.hpp>

namespace tts
{
  //====================================================================================================================
  /**
    @ingroup tools-sinks
    @public
    @brief output_sink rendering the run as [TAP](https://testanything.org/) (Test Anything
    Protocol).

    Writes one `ok` or `not ok` line per @ref TTS_CASE, after the `TAP version 13` and plan lines,
    to a target sink (`tts::output_handler::default_sink()` by default) once `dump()` or `finish()`
    runs. See @ref output-sinks for the format of the report.

    @groupheader{Example}
    @code
    tts::tap_sink tap;
    tts::output().sink(tap);

    // ... run the test suite ...

    tap.dump(); // stream the TAP-formatted report to stdout
    @endcode
  **/
  //====================================================================================================================
  struct tap_sink : output_sink
  {
    explicit tap_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }

    void write(text const&) override
    {
      // Intentionally empty: TAP output is built entirely from test_finished() below.
    }

    void test_started(text const& name) override
    {
      name_ = name;
    }

    void test_finished(text const&                  name,
                       bool                         passed,
                       [[maybe_unused]] bool        invalid,
                       [[maybe_unused]] nanoseconds duration_ns) override
    {
      add(passed, name);
    }

    void suite_aborted(text const& reason, counter not_run) override
    {
      add(false, name_);
      not_run_  = not_run;
      body_    += text {"Bail out! %s\n", reason.data()};
    }

    /// Renders everything gathered so far as TAP-formatted text.
    TTS_NOINLINE text render() const
    {
      return text {"TAP version 13\n1..%llu\n", count_ + not_run_} + body_;
    }

    /// Forwards the TAP-rendered report to target, then clears the gathered results.
    TTS_NOINLINE void dump(output_sink& target)
    {
      target.write(render());
      clear();
    }

    /// Streams the TAP-rendered report to `stdout`, then clears the gathered results.
    TTS_NOINLINE void dump()
    {
      stdout_sink target;
      dump(target);
    }

    /// Discards everything gathered so far.
    TTS_NOINLINE void clear()
    {
      body_    = text {};
      count_   = 0;
      not_run_ = 0;
    }

    /// Dumps the TAP-rendered report to the target given at construction.
    void finish() override
    {
      dump(*target_);
    }

  private:
    TTS_NOINLINE void add(bool passed, text const& name)
    {
      ++count_;
      body_ += text {"%s %llu - ", passed ? "ok" : "not ok", count_};
      for(char c: name)
      {
        if(c == '#' || c == '\\') body_ += text {"\\%c", c};
        else if(c == '\n' || c == '\r') body_ += " ";
        else body_ += text {"%c", c};
      }
      if(_::current_tag != expected_outcome::pass)
        body_ += text {" # TODO %s", _::tag_name(_::current_tag)};
      body_ += "\n";
    }

    output_sink* target_;
    text         body_;
    text         name_;
    counter      count_   = 0;
    counter      not_run_ = 0;
  };
}
