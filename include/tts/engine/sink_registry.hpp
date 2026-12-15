//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/buffer.hpp>
#include <tts/tools/output.hpp>

namespace tts::_
{
  struct sink_entry
  {
    char const* name;
    ::tts::output_sink* (*build)(::tts::output_sink&);
    char const* extension = "txt";
  };

  template<typename Sink>::tts::output_sink* build_sink(::tts::output_sink& target)
  {
    constexpr bool valid =
    std::is_base_of_v<::tts::output_sink, Sink> && requires { Sink {target}; };

    static_assert(valid,
                  "[TTS] TTS_REGISTER_SINK takes a type derived from tts::output_sink that "
                  "overrides write and whose constructor takes a tts::output_sink&.");

    if constexpr(valid) return new Sink {target}; // NOSONAR - the driver deletes it
    else return nullptr;
  }

  inline buffer<sink_entry>& registered_sinks()
  {
    static buffer<sink_entry> that = {};
    return that;
  }

  TTS_NOINLINE inline bool register_sink(sink_entry const& s)
  {
    registered_sinks().push_back(s);
    return true;
  }
}

//======================================================================================================================
//! @defgroup tts_register_sink TTS_REGISTER_SINK
//! @ingroup customization-points
//! @brief Registers an output sink under the name that `--sink` selects it by.
//! @{
//======================================================================================================================

//======================================================================================================================
//! @def TTS_REGISTER_SINK
//!
//! `--sink=name` and the variable `TTS_SINK` select the sink as they select those of **TTS**, and
//! `--help` lists its name. Neither has an effect under a @ref TTS_CUSTOM_DRIVER_FUNCTION.
//!
//! The macro is used at namespace scope, in any translation unit of the program. A header included
//! by several units registers its sink once, unless the type is in an anonymous namespace.
//!
//! A name belongs to one sink with one extension, and the names of the sinks of **TTS** are taken.
//! The run stops before its first test, with exit code 1, when a name is registered for another
//! sink or another extension, under a custom driver as well.
//!
//! The constructor of the sink receives the destination of the report, which writes to the standard
//! output, or to the file of `--capture` at the end of the run. Only the selected sink is
//! constructed, before the first test. After a crash or a timeout, **TTS** calls `finish()`, and
//! the destructor of the sink does not run.
//!
//! @param NAME String literal, the value of `--sink`.
//! @param TYPE Type derived from tts::output_sink, with a constructor that takes a
//!             `tts::output_sink&`. A type whose name contains a comma needs an alias.
//! @param ...  Extension of the report in a directory given to `--capture`, as a string literal.
//!             It is `"txt"` by default.
//!
//! @groupheader{Example}
//! @snippet doc/register_sink.cpp snippet
//!
//! @see tts::output_sink
//======================================================================================================================
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_REGISTER_SINK(NAME, TYPE, ...)
#else
#define TTS_REGISTER_SINK(NAME, TYPE, ...)                                                         \
  [[maybe_unused]] static bool const TTS_REGISTRATION =                                            \
  ::tts::_::register_sink({NAME, &::tts::_::build_sink<TYPE> __VA_OPT__(, ) __VA_ARGS__}) /**/
#endif

//======================================================================================================================
//! @}
//======================================================================================================================
