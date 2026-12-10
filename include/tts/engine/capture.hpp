//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/shard.hpp>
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

  inline char const* capture_extension(::tts::text const& sink_name)
  {
    if(sink_name == "junit") return "xml";
    if(sink_name == "json") return "json";
    if(sink_name == "tap") return "tap";
    return "txt";
  }

  inline bool has_exe_suffix(char const* name, std::size_t length)
  {
    if(length <= 4) return false;

    char const* suffix = name + length - 4;
    return suffix[ 0 ] == '.' && (suffix[ 1 ] == 'e' || suffix[ 1 ] == 'E') &&
           (suffix[ 2 ] == 'x' || suffix[ 2 ] == 'X') && (suffix[ 3 ] == 'e' || suffix[ 3 ] == 'E');
  }

  inline ::tts::text capture_file_path(::tts::text const& path,
                                       char const*        program,
                                       ::tts::text const& sink_name,
                                       shard_spec const&  shard)
  {
    if(path.is_empty() || path.data()[ path.size() - 1 ] != '/') return path;

    char const* base = program ? program : "";
    for(char const* p = base; *p; ++p)
      if(ends_directory_part(*p)) base = p + 1;

    std::size_t length = strlen(base); // NOSONAR - argv[0] is null-terminated
    if(has_exe_suffix(base, length)) length -= 4;
    if(length == 0)
    {
      base   = "tts";
      length = 3;
    }

    ::tts::text file {"%s%.*s", path.data(), static_cast<int>(length), base};
    if(shard.active) file += ::tts::text {".shard%u", shard.index};
    file += ::tts::text {".%s", capture_extension(sink_name)};
    return file;
  }
}
