//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/text.hpp>

namespace tts::_
{
#if defined(_WIN32)
  inline bool ends_directory_part(char c)
  {
    return c == '/' || c == '\\' || c == ':';
  }
#else
  inline bool ends_directory_part(char c)
  {
    return c == '/';
  }
#endif

  TTS_NOINLINE inline std::size_t
  length_without(char const* suffix, char const* name, std::size_t length)
  {
    std::size_t const count = strlen(suffix); // NOSONAR - suffix is a string literal
    if(length <= count) return length;

    char const* last = name + length - count;
    for(std::size_t i = 0; i < count; ++i)
    {
      char const c = last[ i ];
      if((c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c) != suffix[ i ]) return length;
    }
    return length - count;
  }

  TTS_NOINLINE inline ::tts::text program_name(char const* program)
  {
    char const* base = program ? program : "";
    for(char const* p = base; *p; ++p)
      if(ends_directory_part(*p)) base = p + 1;

    std::size_t length = strlen(base); // NOSONAR - argv[0] is null-terminated
    length             = length_without(".js", base, length);
    length             = length_without(".exe", base, length);
    return length == 0 ? ::tts::text {"tts"} : ::tts::text {"%.*s", static_cast<int>(length), base};
  }
}
