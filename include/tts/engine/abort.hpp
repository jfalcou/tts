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
#include <tts/tools/erased.hpp>

namespace tts::_
{
  using abort_handler                  = erased<void(int)>;

  inline callable      abort_epilogue  = {}; // NOSONAR - the driver sets it once it is ready
  inline abort_handler abort_action    = {}; // NOSONAR - set_abort_handler replaces it

  inline int           abort_exit_code = 1; // NOSONAR - report_abort sets it once it has summed up

  [[noreturn]] inline void exit_now()
  {
    // No atexit handler and no static destructor may run on a half-finished case, and _Exit
    // flushes nothing.
    fflush(stdout);
    fflush(stderr);
    std::_Exit(abort_exit_code);
  }

  [[noreturn]] inline void perform_abort(int reason)
  {
    if(abort_epilogue) abort_epilogue();
    if(abort_action) abort_action(reason);
    exit_now();
  }
}

namespace tts
{
  //====================================================================================================================
  /**
    @defgroup tts_set_abort_handler tts::set_abort_handler
    @ingroup customization-points
    @brief Sets the handler that runs before **TTS** exits a crashed or timed-out run
  **/
  //====================================================================================================================
  /**
    @ingroup tts_set_abort_handler

    Runs just before **TTS** exits a crashed or timed-out run. Its argument is the signal of the
    crash, or `0` for a timeout. On Windows, a hardware exception passes its exception code
    instead, such as `EXCEPTION_ACCESS_VIOLATION`.

    The handler runs from the signal handler of the crash, or from the timer of the timeout, and
    applies to the crashes and timeouts that occur after its installation.

    Once the handler returns, **TTS** exits with 1. When the case that ended the run is tagged
    @ref TTS_XFAIL or @ref TTS_MAYFAIL and no case is left to run, it exits with 0 if every other
    case matches its tag, and with 1 otherwise.

    Under `--no-crash-guard`, a crash ends the process without the handler.

    Useful when a test binary has to handle an abrupt stop in its own way.

    @param h  Any callable taking an `int`.

    @return The handler installed before this call, called with an `int`, and converting to
            `false` when there was none.

    @see TTS_CUSTOM_DRIVER_FUNCTION

    @groupheader{Example}
    @snippet doc/abort_handler.cpp snippet
  **/
  //====================================================================================================================
  template<typename Handler> inline _::abort_handler set_abort_handler(Handler h)
  {
    _::abort_handler previous = TTS_MOVE(_::abort_action);
    _::abort_action           = _::abort_handler {TTS_MOVE(h)};
    return previous;
  }
}
