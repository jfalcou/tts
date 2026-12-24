//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include "unit/registered_sink/events_sink.hpp"
#include <csignal>

struct late_writer
{
  ~late_writer()
  {
    tts::output().writeln("after main");
  }
};

static late_writer const writer = {};

TTS_CASE("A sink registered without an extension has txt")
{
  TTS_EQUAL(tts::text {tts::_::sink_table {}.find(tts::text {"plain"})->extension},
            tts::text {"txt"});
};

TTS_CASE("Case that crashes on demand")
{
  if(tts::arguments()("--crash")) std::raise(SIGSEGV);
  TTS_EXPECT(true);
};
