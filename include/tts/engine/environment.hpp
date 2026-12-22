//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/deps.hpp>
#include <tts/engine/known_options.hpp>
#include <tts/tools/clock.hpp>
#include <tts/tools/options.hpp>
#include <tts/tools/output.hpp>

//======================================================================================================================
// Test environment
//======================================================================================================================
namespace tts::_
{
  struct env
  {
    void start_case()
    {
      case_count++;
      case_start_ns = now_ns();
    }
    nanoseconds end_case()
    {
      auto duration_ns   = now_ns() - case_start_ns;
      total_duration_ns += duration_ns;
      return duration_ns;
    }
    void pass()
    {
      test_count++;
      success_count++;
    }
    void fail()
    {
      test_count++;
      failure_count++;
    }
    void fatal()
    {
      test_count++;
      failure_count++;
      fatal_count++;
    }
    void invalid()
    {
      test_count++;
      invalid_count++;
    }
    void unexpected()
    {
      unexpected_count++;
    }

    TTS_NOINLINE int report(counter fails, counter invalids) const
    {
      auto  case_txt = case_count == 1 ? "" : "s";
      auto  test_txt = test_count == 1 ? "" : "s";
      auto  pass_txt = success_count > 1 ? "es" : "";
      auto  fail_txt = failure_count > 1 ? "s" : "";
      auto  inv_txt  = invalid_count > 1 ? "s" : "";

      auto& out      = ::tts::output();

      // Also cleans up a color colorized_sink left dangling by -q, not just "Results:".
      out.suite_finished(failure_count, invalid_count);

      ::tts::_::separator();
      out.write("Results: %llu case%s, %llu check%s ", case_count, case_txt, test_count, test_txt);
      if(success_count != 0)
      {
        out.suite_metric(::tts::outcome::success, success_count, test_count);
        out.write("- %llu/%llu (%2.2f%%) success%s ",
                  success_count,
                  test_count,
                  100.f * static_cast<float>(success_count) / static_cast<float>(test_count),
                  pass_txt);
      }
      if(failure_count != 0)
      {
        out.suite_metric(::tts::outcome::failure, failure_count, test_count);
        out.write("- %llu/%llu (%2.2f%%) failure%s ",
                  failure_count,
                  test_count,
                  100.f * static_cast<float>(failure_count) / static_cast<float>(test_count),
                  fail_txt);
      }
      if(invalid_count != 0)
      {
        out.suite_metric(::tts::outcome::invalid, invalid_count, test_count);
        out.write("- %llu/%llu (%2.2f%%) invalid%s ",
                  invalid_count,
                  test_count,
                  100.f * static_cast<float>(invalid_count) / static_cast<float>(test_count),
                  inv_txt);
      }

      out.writeln();

      double avg_duration_ns =
      case_count ? static_cast<double>(total_duration_ns) / static_cast<double>(case_count) : 0.0;
      out.writeln("Total Time: %s - %s/case",
                  ::tts::_::format_duration(static_cast<double>(total_duration_ns)).data(),
                  ::tts::_::format_duration(avg_duration_ns).data());

      ::tts::_::warn_unknown_options(::tts::arguments());

      // A shard landing on zero tests is expected, not a bug - behaves like --allow-empty here.
      if(test_count == 0 && !::tts::arguments()("--allow-empty") && !::tts::arguments()("--shard"))
        return 1;

      // No explicit fails/invalids: unexpected_count alone decides pass/fail.
      if(!fails && !invalids) return unexpected_count == 0 ? 0 : 1;
      else return (failure_count == fails && invalid_count == invalids) ? 0 : 1;
    }

    counter     case_count        = 0;
    counter     test_count        = 0;
    counter     success_count     = 0;
    counter     failure_count     = 0;
    counter     fatal_count       = 0;
    counter     invalid_count     = 0;
    counter     unexpected_count  = 0;
    nanoseconds total_duration_ns = 0;
    nanoseconds case_start_ns     = 0;
    bool        fail_status       = false;
    bool        invalid_status    = false;
  };
}

namespace tts
{
  inline _::env global_runtime       = {};
  inline bool   fatal_error_status   = false;
  inline bool   global_logger_status = false;

  //====================================================================================================================
  /**
    @defgroup tts_report tts::report
    @ingroup customization-points
    @brief Prints the summary of the run and returns its exit code
  **/
  //====================================================================================================================
  /**
    @ingroup tts_report

    Prints the summary of the run, then a warning for each [unknown option](@ref cli), and compares
    the counts of the run with the expected ones.

    @param fails    Number of failed checks expected.
    @param invalids Number of invalid cases expected.

    @return 0 when the run matches the expectation, and 1 otherwise. With both parameters at 0, the
            outcome of every case must match its tag. Otherwise, both counts must be equal to the
            parameters. A run without any case returns 1, unless `--allow-empty` or `--shard` is
            given.
  **/
  //====================================================================================================================
  inline int report(counter fails, counter invalids)
  {
    return global_runtime.report(fails, invalids);
  }
}
