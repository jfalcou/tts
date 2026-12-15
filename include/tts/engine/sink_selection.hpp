//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/sink_registry.hpp>
#include <tts/sinks/sinks.hpp>
#include <tts/tools/buffer.hpp>
#include <tts/tools/text.hpp>

namespace tts::_
{
  // clang-format off
  inline constexpr sink_entry built_in_sinks[] = // NOSONAR - <array> costs compile time
  { {"colored"    , &build_sink<::tts::colorized_sink>          }
  , {"tap"        , &build_sink<::tts::tap_sink>        , "tap" }
  , {"diagnostics", &build_sink<::tts::diagnostics_sink>        }
  , {"json"       , &build_sink<::tts::json_sink>       , "json"}
  , {"junit"      , &build_sink<::tts::junit_sink>      , "xml" }
  };
  // clang-format on

  //====================================================================================================================
  // The sinks --sink=name selects, those of TTS then those of TTS_REGISTER_SINK. A sink registered
  // by a header that several units include is in the table once.
  //====================================================================================================================
  struct sink_table
  {
    TTS_NOINLINE sink_table()
    {
      for(auto const& s: built_in_sinks)
        add(s);
      for(auto const& s: registered_sinks())
        add(s);
    }

    TTS_NOINLINE void add(sink_entry const& s)
    {
      auto const* known = find(::tts::text {s.name});
      if(!known) entries.push_back(s);
      else if(known->build != s.build || strcmp(known->extension, s.extension) != 0)
        duplicate = s.name;
    }

    TTS_NOINLINE sink_entry const* find(::tts::text const& name) const
    {
      for(auto const& s: entries)
        if(name == s.name) return &s;
      return nullptr;
    }

    TTS_NOINLINE ::tts::text names() const
    {
      ::tts::text that;
      for(auto const& s: entries)
        that += ::tts::text {that.is_empty() ? "%s" : ", %s", s.name};
      return that;
    }

    TTS_NOINLINE ::tts::text error(::tts::text const& name) const
    {
      if(duplicate) return ::tts::text {"Two sinks are registered as '%s'", duplicate};
      if(name.is_empty() || find(name)) return {};
      return ::tts::text {
      "Unknown --sink value '%s', expected one of: %s", name.data(), names().data()};
    }

    buffer<sink_entry> entries   = {};
    char const*        duplicate = nullptr;
  };
}
