//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION duplicate_sink_main
#include <tts/tts.hpp>

struct other_json_sink : tts::json_sink
{
  using tts::json_sink::json_sink;
};

TTS_REGISTER_SINK("json", other_json_sink);

TTS_CASE("Dummy test that a refused run never starts")
{
  TTS_EXPECT(1 == 1);
};

int main(int argc, char const** argv)
{
  tts::gathering_sink seen;
  tts::scoped_sink    scope(seen);

  int const           rc = duplicate_sink_main(argc, argv);
  bool const          ok = rc == 1 && seen.content() == "Two sinks are registered as 'json'\n" &&
                           tts::global_runtime.case_count == 0 && tts::report(0, 0) == 1;

  if(!ok) puts(seen.content().data());
  return ok ? 0 : 1;
}
