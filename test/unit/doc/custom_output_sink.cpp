//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================

//! [snippet]
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION custom_sink_main
#include <tts/tts.hpp>

// An output_sink that prefixes every line TTS writes before forwarding it to stdout.
struct prefixed_sink : tts::output_sink
{
  int  messages      = 0;
  bool at_line_start = true;

  void write(tts::text const& t) override
  {
    messages++;
    for(char const* c = t.data(); *c; ++c)
    {
      if(at_line_start && *c != '\n') fputs("[MY-TTS] ", stdout);
      fputc(*c, stdout);
      at_line_start = (*c == '\n');
    }
  }
};

TTS_CASE("Some test running through our custom output_sink")
{
  TTS_EXPECT(1 == 1);
};

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);

  prefixed_sink sink;
  int           code = 0;
  {
    tts::scoped_sink scope(sink); // Install our custom sink for this scope...
    custom_sink_main(argc, argv); // ...run the test suite through it...
    code = tts::report(0, 0);     // ...and report through it.
  } // The previous sink is back.

  printf("Our custom output_sink received %d message(s)\n", sink.messages);

  return code;
}
//! [snippet]
