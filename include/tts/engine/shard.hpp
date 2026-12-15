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
#include <tts/tools/preprocessor.hpp>

namespace tts::_
{
  // Splits the suite in `total` round-robin shards (test at registration index k belongs to
  // shard k % total), so a slow binary can be spread across parallel CI workers without
  // splitting source files. See --shard in doc/cli.hpp.
  struct shard_spec
  {
    bool         active = false;
    unsigned int index  = 0;
    unsigned int total  = 1;

    bool         selects(std::size_t position) const
    {
      return !active || (position % total == index);
    }

    std::size_t count(std::size_t suite_size) const
    {
      if(!active) return suite_size;
      if(suite_size <= index) return 0;
      return (suite_size - index - 1) / total + 1;
    }
  };

  // Parses i/n. `ok` is set to false if the text is malformed or out of range (n == 0 or i >= n),
  // and the returned shard_spec is then inactive.
  TTS_DISABLE_WARNING_PUSH
  TTS_DISABLE_WARNING_CRT_SECURE
  TTS_NOINLINE inline shard_spec parse_shard(char const* raw, bool& ok)
  {
    unsigned int i    = 0;
    unsigned int n    = 0;
    char         rest = '\0';

    bool const   dash = strchr(raw, '-') != nullptr; // NOSONAR - C++23 on a C++20 project

    ok                = !dash && sscanf(raw, "%u/%u%c", &i, &n, &rest) == 2 && i < n;
    return ok ? shard_spec {true, i, n} : shard_spec {};
  }

  TTS_NOINLINE inline shard_spec selected_shard()
  {
    ::tts::text raw = ::tts::arguments().value<::tts::text>("--shard");
    bool        ok  = true;
    return raw.is_empty() ? shard_spec {} : parse_shard(raw.data(), ok);
  }
  TTS_DISABLE_WARNING_POP
}
