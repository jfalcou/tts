//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/abort.hpp>
#include <tts/engine/logger.hpp>
#include <tts/engine/test.hpp>
#include <tts/engine/environment.hpp>
#include <tts/tools/clock.hpp>
#include <tts/tools/file.hpp>
#include <tts/tools/options.hpp>
#include <tts/tools/random.hpp>

#if defined(TTS_DOXYGEN_INVOKED)
//======================================================================================================================
/**
  @defgroup customization-points Customization Points
  @{
**/
//======================================================================================================================

//======================================================================================================================
/*!
  @def TTS_CUSTOM_DRIVER_FUNCTION
  @brief Names the function that runs the tests when `main` comes from elsewhere.

  A program that writes its own `main` defines @ref TTS_MAIN and @ref TTS_CUSTOM_DRIVER_FUNCTION
  before including tts/tts.hpp. Its `main` calls tts::initialize, the function of that name with
  `argc` and `argv`, then tts::report.

  @groupheader{Example}
  @snippet doc/custom_driver.cpp snippet

  @see TTS_MAIN
  @see tts::initialize
  @see tts::report
**/
//======================================================================================================================
#define TTS_CUSTOM_DRIVER_FUNCTION

//======================================================================================================================
/*!
  @def TTS_MAIN
  @brief Defines the entry point of the test program in the translation unit that defines it.

  A program split over several translation units defines @ref TTS_MAIN in a single unit, before
  including tts/tts.hpp.
**/
//======================================================================================================================
#define TTS_MAIN

//======================================================================================================================
/// @}
//======================================================================================================================
#endif

#if !defined(TTS_CUSTOM_DRIVER_FUNCTION)
#define TTS_CUSTOM_DRIVER_FUNCTION main
namespace tts::_
{
  inline constexpr bool use_main = true;
}
#else
namespace tts::_
{
  inline constexpr bool use_main = false;
}
#endif

#if defined(TTS_MAIN)
#include <tts/engine/guard.hpp>    // NOSONAR - the driver is the only unit that needs the signals
#include <tts/engine/watchdog.hpp> // NOSONAR - it needs the timers, and only the driver does
#include <tts/engine/capture.hpp>  // NOSONAR - only the driver reads it, so only its unit parses it
#include <tts/engine/option_check.hpp> // NOSONAR - only the driver reads it, so only its unit parses it
#include <tts/engine/shard.hpp> // NOSONAR - only the driver reads it, so only its unit parses it
#include <tts/engine/sink_selection.hpp> // NOSONAR - only the driver reads it, so only its unit parses it
#include <tts/engine/usage.hpp> // NOSONAR - only the driver reads it, so only its unit parses it
#include <tts/sinks/sinks.hpp>  // NOSONAR - only the driver reads it, so only its unit parses it

TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE
int TTS_CUSTOM_DRIVER_FUNCTION([[maybe_unused]] int argc, [[maybe_unused]] char const** argv)
{
  ::tts::initialize(argc, argv);
  if(::tts::arguments()("-h", "--help")) return ::tts::_::usage(argv[ 0 ]);

  if(::tts::text error = ::tts::_::invalid_option(::tts::arguments()); !error.is_empty())
  {
    ::tts::output().writeln(error);
    ::tts::global_runtime.unexpected();
    return 1;
  }

  auto shard = ::tts::_::selected_shard();

  // No-op for a custom driver: tts::report(fails, invalids) expects the whole suite's count.
  if constexpr(!::tts::_::use_main) shard.active = false;

  if(::tts::arguments()("--dry"))
  {
    std::size_t position = 0;
    for(auto const& t: ::tts::_::suite())
    {
      if(!shard.selects(position++)) continue;

      ::tts::text line {t.name};
      if(!t.types.is_empty()) line += " <" + t.types + ">";
      if(!t.contexts.is_empty()) line += " [" + t.contexts + "]";
      ::tts::output().writeln(line);
    }
    return 0;
  }

  ::tts::_::set_verbose(::tts::arguments()("-v", "--verbose"));
  ::tts::_::set_quiet(::tts::arguments()("-q", "--quiet"));

  // Like --shard, no-op for a custom driver: it already manages its own sink lifecycle.
  ::tts::text sink_name = ::tts::arguments().value<::tts::text>("--sink");
  if constexpr(!::tts::_::use_main) sink_name = ::tts::text {};

  bool        sink_ok    = true;
  ::tts::text sink_error = ::tts::_::validate_sink_name(sink_name, sink_ok);
  if(!sink_ok)
  {
    ::tts::output().writeln(sink_error);
    return 1;
  }

  ::tts::text capture_path =
  ::tts::_::capture_file_path(::tts::arguments().value<::tts::text>("--capture"),
                              argc > 0 ? argv[ 0 ] : nullptr,
                              sink_name,
                              shard);
  ::tts::_::file_guard capture_file;

  if(!capture_path.is_empty())
  {
    capture_file = ::tts::_::file_guard {fopen(capture_path.data(), "w")}; // NOSONAR
    if(!capture_file)
    {
      ::tts::output().writeln("Unable to open '%s' for writing (--capture)", capture_path.data());
      return 1;
    }
  }

  ::tts::output_sink& installed_sink = ::tts::output().sink();

  // --sink and --capture are orthogonal - every candidate sink below targets capture_target.
  ::tts::gathering_sink capture_sink;
  ::tts::output_sink& capture_target = capture_file ? static_cast<::tts::output_sink&>(capture_sink)
                                                    : ::tts::output_handler::default_sink();

  ::tts::colorized_sink   colorized_candidate {capture_target};
  ::tts::tap_sink         tap_candidate {capture_target};
  ::tts::diagnostics_sink diagnostics_candidate {capture_target};
  ::tts::json_sink        json_candidate {capture_target};
  ::tts::junit_sink       junit_candidate {capture_target};
  ::tts::_::shared_sink   shared_candidate {installed_sink, capture_sink};

  // Neither flag given: leave whatever sink is already installed alone.
  if(bool const custom_sink = &installed_sink != &::tts::output_handler::default_sink();
     sink_name.is_empty() && capture_file && custom_sink)
    ::tts::output().sink(shared_candidate);
  else if(sink_name.is_empty() && capture_file) ::tts::output().sink(capture_sink);
  else if(sink_name == "colored") ::tts::output().sink(colorized_candidate);
  else if(sink_name == "tap") ::tts::output().sink(tap_candidate);
  else if(sink_name == "diagnostics") ::tts::output().sink(diagnostics_candidate);
  else if(sink_name == "json") ::tts::output().sink(json_candidate);
  else if(sink_name == "junit") ::tts::output().sink(junit_candidate);

  auto        nb_tests   = shard.count(::tts::_::suite().size());
  std::size_t done_tests = 0;
  auto        seed       = ::tts::random_seed();
  ::tts::set_random_seed(static_cast<std::uint64_t>(seed));
  ::tts::output().writeln(
  "Random seed: %d (rerun with --seed=%d to reproduce this run)", seed, seed);
  if(shard.active)
    ::tts::output().writeln("Shard: %u/%u (%zu test%s selected)",
                            shard.index,
                            shard.total,
                            nb_tests,
                            nb_tests > 1 ? "s" : "");

  // perform_abort() never returns here, so the capture file is flushed from there.
  ::tts::_::abort_epilogue =
  ::tts::_::callable {[ &capture_file, &capture_sink, &installed_sink ]()
                      {
                        if(capture_file)
                        {
                          ::tts::output().sink(installed_sink);
                          fputs(capture_sink.content().data(),
                                capture_file.get()); // NOSONAR
                          fflush(capture_file.get());
                        }
                      }};

  try
  {
    std::size_t position = 0;
    for(auto& t: ::tts::_::suite())
    {
      if(!shard.selects(position++)) continue;

      auto test_count                      = ::tts::global_runtime.test_count;
      auto failure_count                   = ::tts::global_runtime.failure_count;
      ::tts::global_runtime.fail_status    = false;
      ::tts::global_runtime.invalid_status = false;

      ::tts::output().test_started(::tts::text {t.name});

      if(!::tts::is_quiet()) ::tts::output().writeln("TEST: '%s'", t.name);
      ::tts::output().flush();

      ::tts::_::remaining_tests = nb_tests - done_tests - 1;

      // Always measured regardless of --verbose - sinks and the Total Time: line need it either way.
      ::tts::global_runtime.start_case();
      {
        [[maybe_unused]] ::tts::_::crash_guard guard {};
        [[maybe_unused]] ::tts::_::watchdog    deadline {
        t.timeout_set ? t.timeout_ns : ::tts::_::default_timeout_ns()};
        t();
      }
      auto duration_ns = ::tts::global_runtime.end_case();
      done_tests++;

      bool invalid =
      (test_count == ::tts::global_runtime.test_count) || ::tts::global_runtime.invalid_status;
      bool passed = !invalid && (failure_count == ::tts::global_runtime.failure_count);

      // invalid/passed reflect what happened, not the tag - only the comparison below does.
      bool matches_expectation = ::tts::_::matches_tag(t.tag, passed, invalid);

      if(invalid) ::tts::global_runtime.invalid();
      if(!matches_expectation) ::tts::global_runtime.unexpected();

      ::tts::output().test_finished(::tts::text {t.name}, passed, invalid, duration_ns);

      ::tts::text duration_txt = ::tts::_::format_duration(static_cast<double>(duration_ns));

      if(t.tag != ::tts::expected_outcome::pass && !matches_expectation)
      {
        if(!::tts::is_quiet())
          ::tts::output().writeln("TEST: '%s' - ** UNEXPECTED ** (tagged %s) (%s)",
                                  t.name,
                                  ::tts::_::tag_name(t.tag),
                                  duration_txt.data());
        ::tts::output().flush();
      }
      else if(invalid)
      {
        if(!::tts::is_quiet())
        {
          char const* what = ::tts::global_runtime.invalid_status ? "INVALID" : "EMPTY";
          ::tts::text line = ::tts::is_verbose()
                             ? ::tts::text {"  [!!]: %s TEST CASE (%s)", what, duration_txt.data()}
                             : ::tts::text {"  [!!]: %s TEST CASE", what};
          ::tts::output().writeln(line);
        }
        ::tts::output().flush();
      }
      else if(passed)
      {
        if(!::tts::is_quiet())
        {
          ::tts::text line =
          ::tts::is_verbose()
          ? ::tts::text {"TEST: '%s' - [PASSED] (%s)", t.name, duration_txt.data()}
          : ::tts::text {"TEST: '%s' - [PASSED]", t.name};
          ::tts::output().writeln(line);
        }
        ::tts::output().flush();
      }
      else if(::tts::is_verbose() && !::tts::is_quiet())
      {
        ::tts::output().writeln("TEST: '%s' - (%s)", t.name, duration_txt.data());
        ::tts::output().flush();
      }
    }
  }
  catch(::tts::_::fatal_signal&)
  {
    // t() never returned, so per-case bookkeeping above never ran - count the abort here instead.
    ::tts::global_runtime.end_case();
    ::tts::global_runtime.unexpected();

    ::tts::output().suite_aborted(::tts::text {"EARLY FAILURE"}, ::tts::_::remaining_tests);

    if(!::tts::is_quiet())
      ::tts::output().writeln("@@ ABORTING DUE TO EARLY FAILURE @@ - %llu case%s not run",
                              ::tts::_::remaining_tests,
                              ::tts::_::remaining_tests == 1 ? "" : "s");
  }

  int exit_code = 0;
  if constexpr(::tts::_::use_main)
  {
    exit_code = ::tts::report(0, 0);
    ::tts::output().finish();
  }

  if(capture_file)
  {
    ::tts::output().sink(installed_sink);
    fputs(capture_sink.content().data(), capture_file.get()); // NOSONAR
  }

  return exit_code;
}
TTS_DISABLE_WARNING_POP

#endif
