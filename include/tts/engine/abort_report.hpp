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
#include <tts/engine/deps.hpp>
#include <tts/engine/environment.hpp>
#include <tts/engine/test.hpp>

namespace tts::_
{
  inline ::tts::counter remaining_tests = 0; // NOSONAR - the loop updates it before each case

  TTS_NOINLINE inline void
  report_abort(char const* headline, char const* reason, char const* detail)
  {
    ::tts::global_runtime.end_case();

    // Without fatal() the Results: line reads 100% success on a run that died.
    ::tts::global_runtime.fatal();

    // A case tagged xfail or may_fail asked for this end, so the run is not surprised by it.
    if(!abort_matches_tag(current_tag, ::tts::fatal_error_status))
      ::tts::global_runtime.unexpected();

    ::tts::output().writeln(headline);
    ::tts::output().suite_aborted(::tts::text {"%s: %s", reason, detail}, remaining_tests);
    ::tts::output().writeln("@@ ABORTING DUE TO %s @@ - %llu case%s not run",
                            reason,
                            remaining_tests,
                            remaining_tests == 1 ? "" : "s");

    int verdict     = ::tts::report(0, 0);
    abort_exit_code = remaining_tests == 0 ? verdict : 1;
    ::tts::output().finish();
  }
}
