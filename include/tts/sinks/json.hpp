//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/environment.hpp>
#include <tts/engine/test.hpp>
#include <tts/tools/clock.hpp>
#include <tts/tools/output.hpp>

TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE

namespace tts::_
{
  // Test names and failure messages are arbitrary user text - this is what keeps them valid JSON.
  TTS_NOINLINE inline ::tts::text json_escape(::tts::text const& t)
  {
    ::tts::text out;
    for(char c: t)
    {
      switch(c)
      {
      case '"': out += R"(\")"; break;
      case '\\': out += R"(\\)"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if(static_cast<unsigned char>(c) < 0x20)
          out += ::tts::text {"\\u%04x", static_cast<unsigned>(static_cast<unsigned char>(c))};
        else out += ::tts::text {"%c", c};
        break;
      }
    }
    return out;
  }
}

namespace tts
{
  //====================================================================================================================
  /**
    @ingroup tools-sinks
    @public
    @brief output_sink rendering the run as a single structured JSON document.

    Writes one entry per @ref TTS_CASE and a summary of the run to a target sink
    (`tts::output_handler::default_sink()` by default) once `dump()` or `finish()` runs. See
    @ref output-sinks for the schema of the document.

    @groupheader{Example}
    @code
    tts::json_sink json;
    tts::output().sink(json);

    // ... run the test suite ...

    json.dump(); // stream the JSON report to stdout
    @endcode
  **/
  //====================================================================================================================
  struct json_sink : output_sink
  {
    explicit json_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }

    void write(text const&) override
    {
      // Intentionally empty: the JSON report is built entirely from the structured hooks below.
    }

    void test_started(text const& name) override
    {
      name_     = name;
      start_ns_ = _::now_ns();
    }

    void assertion_failed(text const& location, text const& message, bool fatal) override
    {
      // location is "[file:line]" - strip the brackets, split so line is a real integer.
      char const* loc      = location.data();
      std::size_t len      = strlen(loc); // NOSONAR - loc always comes from a well-formed tts::text
      auto        stripped = text {"%.*s", static_cast<int>(len - 2), loc + 1};

      char const* colon    = strrchr(stripped.data(), ':'); // NOSONAR - stripped always has one
      text        file =
      colon ? text {"%.*s", static_cast<int>(colon - stripped.data()), stripped.data()} : stripped;
      int line = 0;
      if(colon) sscanf(colon + 1, "%d", &line); // NOSONAR - colon+1 is always digits here

      if(!current_failures_.is_empty()) current_failures_ += ",";
      current_failures_ += text {R"({"location":{"file":"%s","line":%d},"message":"%s",)"
                                 R"("fatal":%s})",
                                 _::json_escape(file).data(),
                                 line,
                                 _::json_escape(message).data(),
                                 fatal ? "true" : "false"};
    }

    void
    test_finished(text const& name, bool passed, bool invalid, nanoseconds duration_ns) override
    {
      char const* status = "failed";
      if(invalid)
      {
        status = "invalid";
        ++invalid_count_;
      }
      else if(passed)
      {
        status = "passed";
        ++passed_count_;
      }
      else ++failed_count_;

      add(name, status, !_::matches_tag(_::current_tag, passed, invalid), duration_ns, text {});
    }

    void suite_aborted(text const& reason, counter not_run) override
    {
      not_run_count_ = not_run;
      ++aborted_count_;
      add(name_,
          "aborted",
          !_::abort_matches_tag(_::current_tag, ::tts::fatal_error_status),
          _::now_ns() - start_ns_,
          text {R"("reason":"%s",)", _::json_escape(reason).data()});
    }

    /// Renders everything gathered so far as a single JSON document.
    TTS_NOINLINE text render() const
    {
      counter total = passed_count_ + failed_count_ + invalid_count_ + aborted_count_;
      return text {R"({"tests":[%s],"summary":{"total":%llu,"passed":%llu,"failed":%llu,)"
                   R"("invalid":%llu,"aborted":%llu,"not_run":%llu,"unexpected":%llu,)"
                   R"("duration_ns":%llu}})",
                   body_.data(),
                   total,
                   passed_count_,
                   failed_count_,
                   invalid_count_,
                   aborted_count_,
                   not_run_count_,
                   unexpected_count_,
                   total_duration_ns_};
    }

    /// Forwards the JSON-rendered report to target, then clears the gathered results.
    TTS_NOINLINE void dump(output_sink& target)
    {
      target.write(render());
      clear();
    }

    /// Streams the JSON-rendered report to `stdout`, then clears the gathered results.
    TTS_NOINLINE void dump()
    {
      stdout_sink target;
      dump(target);
    }

    /// Discards everything gathered so far.
    TTS_NOINLINE void clear()
    {
      body_              = text {};
      current_failures_  = text {};
      passed_count_      = 0;
      failed_count_      = 0;
      invalid_count_     = 0;
      aborted_count_     = 0;
      not_run_count_     = 0;
      unexpected_count_  = 0;
      total_duration_ns_ = 0;
    }

    /// Dumps the JSON-rendered report to the target given at construction.
    void finish() override
    {
      dump(*target_);
    }

  private:
    TTS_NOINLINE void add(text const& name,
                          char const* status,
                          bool        unexpected,
                          nanoseconds duration_ns,
                          text const& reason)
    {
      if(unexpected) ++unexpected_count_;
      total_duration_ns_ += duration_ns;

      if(!body_.is_empty()) body_ += ",";
      body_             += text {R"({"name":"%s","status":"%s","expected":"%s","unexpected":%s,)"
                                 R"("duration_ns":%llu,%s"failures":[%s]})",
                                 _::json_escape(name).data(),
                                 status,
                                 _::tag_name(_::current_tag),
                                 unexpected ? "true" : "false",
                                 duration_ns,
                                 reason.data(),
                                 current_failures_.data()};

      current_failures_  = text {};
    }

    output_sink* target_;
    text         body_;
    text         current_failures_;
    text         name_;
    nanoseconds  start_ns_          = 0;
    counter      passed_count_      = 0;
    counter      failed_count_      = 0;
    counter      invalid_count_     = 0;
    counter      aborted_count_     = 0;
    counter      not_run_count_     = 0;
    counter      unexpected_count_  = 0;
    nanoseconds  total_duration_ns_ = 0;
  };
}

TTS_DISABLE_WARNING_POP
