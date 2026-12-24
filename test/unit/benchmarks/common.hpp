//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/benchmarks.hpp>
#include "unit/driver/recording_sink.hpp"
#include <cstdlib>
#include <cstring>

using tts::test::recording_sink;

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
    TTS_REGISTER_BENCHMARK(b, int, "twice", twice, x);
    b.run();
  }
  return sink.seen;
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
