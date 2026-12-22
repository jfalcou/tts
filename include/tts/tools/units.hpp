//======================================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace tts
{
  //====================================================================================================================
  //! @defgroup tts_nanoseconds tts::nanoseconds
  //! @ingroup tools-output
  //! @brief Unsigned integer type of every duration in **TTS**, counted in nanoseconds.
  //====================================================================================================================
  //! @ingroup tts_nanoseconds
  //!
  //! The duration argument of tts::output_sink::test_finished is a `tts::nanoseconds`.
  //! `--timeout` and @ref TTS_TIMEOUT take milliseconds, converted to nanoseconds when they are
  //! read.
  //!
  //! @groupheader{Example}
  //! @snippet doc/units.cpp snippet
  //====================================================================================================================
  using nanoseconds = unsigned long long;

  //====================================================================================================================
  //! @defgroup tts_counter tts::counter
  //! @ingroup tools-output
  //! @brief Unsigned integer type of every count in **TTS**.
  //====================================================================================================================
  //! @ingroup tts_counter
  //!
  //! The count arguments of tts::output_sink::suite_finished and tts::output_sink::suite_metric are
  //! `tts::counter` values. The first argument of `suite_finished` counts the failed checks, and
  //! its second argument the invalid cases.
  //!
  //! @groupheader{Example}
  //! @snippet doc/units.cpp snippet
  //====================================================================================================================
  using counter = unsigned long long;
}
