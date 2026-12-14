//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/options.hpp>
#include <tts/tools/output.hpp>

namespace tts::_
{
  enum class option_value
  {
    none,
    text,
    shard,
    integer,
    number
  };

  struct known_option
  {
    char const*  name;
    char const*  shortcut = nullptr;
    option_value value    = option_value::none;
    char const*  expected = "";
    long long    least    = 0;
    long long    most     = 0;
  };

  inline constexpr long long    integer_max     = std::numeric_limits<long long>::max() - 1;
  inline constexpr long long    int_max         = std::numeric_limits<int>::max();
  inline constexpr long long    int_min         = std::numeric_limits<int>::min();

  inline constexpr known_option known_options[] = // NOSONAR - <array> costs compile time
  // clang-format off
  {
    {"--help"          , "-h"},
    {"--hex"           , "-x"},
    {"--scientific"    , "-s"},
    {"--verbose"       , "-v"},
    {"--quiet"         , "-q"},
    {"--dump"          , "-d"},
    {"--dry"           },
    {"--no-crash-guard"},
    {"--allow-empty"   },
    {"--capture"       , nullptr, option_value::text   , "a path"},
    {"--sink"          , nullptr, option_value::text   , "the name of a sink"},
    {"--shard"         , nullptr, option_value::shard  , "i/n with 0 <= i < n"},
    {"--timeout"       , nullptr, option_value::integer, "a non-negative integer"  , 0, integer_max / 1'000'000},
    {"--precision"     , nullptr, option_value::integer, "a non-negative integer"  , 0, int_max},
    {"--seed"          , nullptr, option_value::integer, "a 32-bit integer"        , int_min, int_max},
    {"--loop"          , nullptr, option_value::integer, "a positive integer"      , 1, integer_max},
    {"--epochs"        , nullptr, option_value::integer, "an integer"              , -integer_max, integer_max},
    {"--warmup"        , nullptr, option_value::integer, "an integer"              , -integer_max, integer_max},
    {"--repetitions"   , nullptr, option_value::integer, "an integer"              , -integer_max, integer_max},
    {"--ulpmax"        , nullptr, option_value::number , "a number"},
    {"--valmin"        , nullptr, option_value::number , "a number"},
    {"--valmax"        , nullptr, option_value::number , "a number"}
  };
  // clang-format on

  TTS_NOINLINE inline bool is_known(option const& o)
  {
    for(auto const& k: known_options) // NOSONAR - <algorithm> costs compile time
    {
      if(o.has_flag(k.name) || (k.shortcut && o.has_flag(k.shortcut))) return true;
    }
    return false;
  }

  TTS_NOINLINE inline void warn_unknown_options(options const& args)
  {
    if(!args.read) return;

    for(int i = 1; i < args.argc; ++i)
    {
      if(args.argv[ i ][ 0 ] != '-' || args.read[ i ] || is_known(option {args.argv[ i ]}))
        continue;
      ::tts::output().writeln("Warning: unknown option '%s', see --help", args.argv[ i ]);
    }
  }
}
