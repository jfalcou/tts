//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <tts/benchmarks.hpp>
#include <cstdlib>
#include <cstring>

struct recording_sink : tts::output_sink
{
  tts::text all;

  void      write(tts::text const& t) override
  {
    all += t;
  }
};

struct scoped_env
{
  char const* name;

  scoped_env(char const* n, char const* value)
      : name(n)
  {
#if defined(_WIN32)
    _putenv_s(name, value);
#else
    setenv(name, value, 1);
#endif
  }

  scoped_env(scoped_env const&)            = delete;
  scoped_env& operator=(scoped_env const&) = delete;

  ~scoped_env()
  {
#if defined(_WIN32)
    _putenv_s(name, "");
#else
    unsetenv(name);
#endif
  }
};

template<typename Traits = tts::bench::default_traits, typename Buffer, typename... Counts>
inline tts::text table_of(char const* title, Buffer const& x, Counts... counts)
{
  auto           twice = [](int v) { return 2 * v; };

  recording_sink sink;
  {
    tts::scoped_sink                    scope(sink);
    tts::bench::basic_benchmark<Traits> b(title, static_cast<std::size_t>(counts)...);
    TTS_RUN_BENCHMARK(b, int, "twice", twice, x);
  }
  return sink.all;
}

inline tts::text squeezed(tts::text const& output)
{
  tts::text out;
  for(char const* c = output.data(); *c; ++c)
    if(*c != ' ') out += tts::text("%c", *c);
  return out;
}

inline bool holds(tts::text const& output, char const* s)
{
  return std::strstr(output.data(), s) != nullptr; // NOSONAR - C++23 on a C++20 project
}
