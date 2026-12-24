//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION sink_flag_main
#include <tts/tts.hpp>
#include <array>

TTS_CASE("The table of sinks accepts empty and known values, rejects unknown ones")
{
  tts::_::sink_table const table;

  for(char const* name: {"", "colored", "tap", "diagnostics", "json", "junit"})
    TTS_EXPECT(table.error(tts::text {name}).is_empty());

  TTS_EQUAL(table.error(tts::text {"bogus"}),
            tts::text {"Unknown --sink value 'bogus', expected one of: colored, tap, diagnostics, "
                       "json, junit"});
};

TTS_CASE("Each sink of TTS has its own extension")
{
  tts::_::sink_table const table;

  TTS_EQUAL(tts::text {table.find(tts::text {"colored"})->extension}, tts::text {"txt"});
  TTS_EQUAL(tts::text {table.find(tts::text {"tap"})->extension}, tts::text {"tap"});
  TTS_EQUAL(tts::text {table.find(tts::text {"diagnostics"})->extension}, tts::text {"txt"});
  TTS_EQUAL(tts::text {table.find(tts::text {"json"})->extension}, tts::text {"json"});
  TTS_EQUAL(tts::text {table.find(tts::text {"junit"})->extension}, tts::text {"xml"});
};

TTS_CASE("A sink of the table is accepted again with its extension alone")
{
  tts::_::sink_table table;

  table.add({"json", &tts::_::build_sink<tts::json_sink>, "json"});
  TTS_EXPECT(table.error(tts::text {}).is_empty());

  table.add({"json", &tts::_::build_sink<tts::json_sink>, "jsonl"});
  TTS_EQUAL(table.error(tts::text {}), tts::text {"Two sinks are registered as 'json'"});
};

TTS_CASE("Dummy test so sink_flag_main has something to run")
{
  TTS_EXPECT(1 == 1);
};

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);

  bool ok = true;

  // --sink is a no-op for a custom driver, same as --shard: a sink pre-installed by the caller
  // stays active untouched, not swapped out for colorized_sink.
  {
    std::array<char const*, 2> sink_argv {argv[ 0 ], "--sink=colored"};
    ::tts::_::current_arguments = ::tts::options {2, sink_argv.data()};

    tts::gathering_sink target;
    tts::scoped_sink    scope(target);
    sink_flag_main(argc, argv);

    char const* content = target.content().data();
    ok                  = ok && (strstr(content, "\033[32m") == nullptr); // NOSONAR
    ok                  = ok && (strstr(content, "[PASSED]") != nullptr); // NOSONAR
  }

  return ok && ::tts::report(0, 0) == 0 ? 0 : 1;
}
