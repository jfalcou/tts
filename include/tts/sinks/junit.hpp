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
#include <tts/engine/program.hpp>
#include <tts/engine/test.hpp>
#include <tts/tools/clock.hpp>
#include <tts/tools/output.hpp>

namespace tts::_
{
  // Test names and failure messages are arbitrary user text - this is what keeps them valid XML.
  TTS_NOINLINE inline ::tts::text xml_escape(::tts::text const& t)
  {
    ::tts::text out;
    for(char c: t)
    {
      switch(c)
      {
      case '&': out += "&amp;"; break;
      case '<': out += "&lt;"; break;
      case '>': out += "&gt;"; break;
      case '"': out += "&quot;"; break;
      case '\'': out += "&apos;"; break;
      default:
        // XML 1.0 has no valid escape for raw control chars except tab/newline/CR - drop the rest.
        if(static_cast<unsigned char>(c) >= 0x20 || c == '\t' || c == '\n' || c == '\r')
          out += ::tts::text {"%c", c};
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
    @brief output_sink rendering the run as JUnit XML.

    Writes one `<testcase>` per @ref TTS_CASE inside one `<testsuite>` to a target sink
    (`tts::output_handler::default_sink()` by default) once `dump()` or `finish()` runs. See
    @ref output-sinks for the schema of the document.

    @groupheader{Example}
    @code
    tts::junit_sink junit;
    tts::output().sink(junit);

    // ... run the test suite ...

    junit.dump(); // stream the JUnit XML report to stdout
    @endcode
  **/
  //====================================================================================================================
  struct junit_sink : output_sink
  {
    explicit junit_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }

    void write(text const&) override
    {
      // Intentionally empty: the JUnit report is built entirely from the structured hooks below.
    }

    void test_started(text const& name) override
    {
      name_     = name;
      start_ns_ = _::now_ns();
    }

    void assertion_failed(text const&           location,
                          text const&           message,
                          [[maybe_unused]] bool fatal) override
    {
      // Strip the brackets to match tts::diagnostics_sink's "file:line: message" convention.
      char const* loc = location.data();
      std::size_t len = strlen(loc); // NOSONAR - loc always comes from a well-formed tts::text

      if(!current_failures_.is_empty()) current_failures_ += "&#10;"; // XML newline entity
      current_failures_ +=
      text {"%.*s: %s", static_cast<int>(len - 2), loc + 1, _::xml_escape(message).data()};

      if(first_failure_.is_empty()) first_failure_ = _::xml_escape(message);
    }

    void
    test_finished(text const& name, bool passed, bool invalid, nanoseconds duration_ns) override
    {
      auto        tag     = _::current_tag;
      char const* outcome = "failed";
      if(invalid) outcome = "invalid";
      else if(passed) outcome = "passed";

      if(tag == expected_outcome::pass)
      {
        if(invalid)
        {
          char const* reason = ::tts::global_runtime.invalid_status ? "invalid" : "no check";
          add_failure(name, duration_ns, text {reason}, false);
        }
        else if(!passed) add_failure(name, duration_ns, first_failure_, false);
        else add(name, duration_ns, text {});
      }
      else if(_::matches_tag(tag, passed, invalid))
      {
        if(passed) add(name, duration_ns, text {});
        else add_skipped(name, duration_ns, text {"%s, tagged %s", outcome, _::tag_name(tag)});
      }
      else
      {
        add_failure(name, duration_ns, text {"%s, tagged %s", outcome, _::tag_name(tag)}, false);
      }
    }

    void suite_aborted(text const& reason, counter not_run) override
    {
      not_run_count_   = not_run;
      auto duration_ns = _::now_ns() - start_ns_;
      auto escaped     = _::xml_escape(reason);

      if(_::abort_matches_tag(_::current_tag, ::tts::fatal_error_status))
      {
        add_skipped(name_,
                    duration_ns,
                    text {"aborted, tagged %s: %s", _::tag_name(_::current_tag), escaped.data()});
      }
      else add_failure(name_, duration_ns, escaped, true);
    }

    /// Renders everything gathered so far as a single JUnit XML document.
    TTS_NOINLINE text render() const
    {
      double seconds = static_cast<double>(total_duration_ns_) / 1'000'000'000.0;
      text   properties;
      if(not_run_count_ != 0)
        properties = text {R"(    <properties><property name="not_run" value="%llu"/></properties>)"
                           "\n",
                           not_run_count_};

      return text {"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                   R"(<testsuites><testsuite name="%s" tests="%llu" failures="%llu" errors="%llu")"
                   R"( skipped="%llu" time="%.6f">)"
                   "\n%s%s  </testsuite></testsuites>\n",
                   suite_name().data(),
                   tests_count_,
                   failures_count_,
                   errors_count_,
                   skipped_count_,
                   seconds,
                   properties.data(),
                   body_.data()};
    }

    /// Forwards the JUnit-rendered report to target, then clears the gathered results.
    TTS_NOINLINE void dump(output_sink& target)
    {
      target.write(render());
      clear();
    }

    /// Streams the JUnit-rendered report to `stdout`, then clears the gathered results.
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
      first_failure_     = text {};
      tests_count_       = 0;
      failures_count_    = 0;
      errors_count_      = 0;
      skipped_count_     = 0;
      not_run_count_     = 0;
      total_duration_ns_ = 0;
    }

    /// Dumps the JUnit-rendered report to the target given at construction.
    void finish() override
    {
      dump(*target_);
    }

  private:
    TTS_NOINLINE static text suite_name()
    {
      auto const& args = ::tts::arguments();
      return _::xml_escape(_::program_name(args.is_valid() ? args.argv[ 0 ] : nullptr));
    }

    TTS_NOINLINE void add(text const& name, nanoseconds duration_ns, text const& child)
    {
      ++tests_count_;
      total_duration_ns_ += duration_ns;

      body_ += text {R"(    <testcase name="%s" classname="%s" file="%s" line="%d" time="%.6f")",
                     _::xml_escape(name).data(),
                     suite_name().data(),
                     _::xml_escape(text {_::current_file}).data(),
                     _::current_line,
                     static_cast<double>(duration_ns) / 1'000'000'000.0};
      if(child.is_empty()) body_ += "/>\n";
      else body_ += text {">%s</testcase>\n", child.data()};

      current_failures_ = text {};
      first_failure_    = text {};
    }

    TTS_NOINLINE void add_skipped(text const& name, nanoseconds duration_ns, text const& message)
    {
      ++skipped_count_;
      if(current_failures_.is_empty())
        add(name, duration_ns, text {R"(<skipped message="%s"/>)", message.data()});
      else
        add(
        name,
        duration_ns,
        text {R"(<skipped message="%s">%s</skipped>)", message.data(), current_failures_.data()});
    }

    TTS_NOINLINE void
    add_failure(text const& name, nanoseconds duration_ns, text const& message, bool error)
    {
      char const* element = error ? "error" : "failure";

      if(error) ++errors_count_;
      else ++failures_count_;

      add(
      name,
      duration_ns,
      text {
      R"(<%s message="%s">%s</%s>)", element, message.data(), current_failures_.data(), element});
    }

    output_sink* target_;
    text         body_;
    text         current_failures_;
    text         first_failure_;
    text         name_;
    nanoseconds  start_ns_          = 0;
    counter      tests_count_       = 0;
    counter      failures_count_    = 0;
    counter      errors_count_      = 0;
    counter      skipped_count_     = 0;
    counter      not_run_count_     = 0;
    nanoseconds  total_duration_ns_ = 0;
  };
}
