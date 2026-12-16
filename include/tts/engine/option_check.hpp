//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/known_options.hpp>
#include <tts/engine/math.hpp>
#include <tts/engine/shard.hpp>

namespace tts::_
{
  TTS_NOINLINE inline bool is_integer(char const* value, long long least, long long most)
  {
    char*     end = nullptr;
    long long v   = strtoll(value, &end, 10);
    return end != value && *end == '\0' && v >= least && v <= most;
  }

  TTS_NOINLINE inline bool is_number(char const* value)
  {
    char*  end = nullptr;
    double v   = strtod(value, &end);
    return end != value && *end == '\0' && !is_nan(v);
  }

  TTS_NOINLINE inline bool is_shard(char const* value)
  {
    bool ok = false;
    parse_shard(value, ok);
    return ok;
  }

  TTS_NOINLINE inline bool accepts(known_option const& k, char const* value)
  {
    using enum option_value;
    switch(k.value)
    {
    case none: return true;
    case text: return *value != '\0';
    case shard: return is_shard(value);
    case integer: return is_integer(value, k.least, k.most);
    case number: return is_number(value);
    }
    return false;
  }

  TTS_NOINLINE inline ::tts::text invalid_option(options const& args)
  {
    for(auto const& k: known_options)
    {
      option o = find_option(args.argc, args.argv, nullptr, k.name);
      if(!o.is_valid()) continue;

      char const* raw   = o.raw_value();
      char const* value = raw ? raw : "";

      if(!(o.env_value && *value == '\0') && !accepts(k, value))
      {
        ::tts::text name = o.env_value ? env_var_name(k.name) : ::tts::text {k.name};
        return ::tts::text {"Invalid %s value '%s', expected %s", name.data(), value, k.expected};
      }

      if(k.value == option_value::none || o.env_value) continue;

      for(int i = 1; i < args.argc; ++i)
      {
        option      other(args.argv[ i ]);
        char const* again = other.raw_value() ? other.raw_value() : "";
        if(other.has_flag(k.name) && strcmp(again, value) != 0)
          return ::tts::text {"Option %s given twice, '%s' and '%s'", k.name, value, again};
      }
    }
    return {};
  }
}
