//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include "common.hpp"
#include <cstdio>

TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE

TTS_CASE("Check that the CSV quotes a name and doubles its quotes")
{
  FILE* file = std::tmpfile();
  TTS_EXPECT(file != nullptr);

  tts::bench::_::quoted(file, "pow(x, \"3\")");
  std::rewind(file);

  tts::buffer read(32, '\0');
  TTS_EXPECT(std::fgets(read.data(), static_cast<int>(read.size()), file) != nullptr);
  TTS_EQUAL(tts::text(read.data()), tts::text("\"pow(x, \"\"3\"\")\""));
  std::fclose(file);
};

TTS_CASE("Check that --dump writes the CSV under the prefix it is given")
{
  {
    scoped_env dump("TTS_DUMP", "tts-dump-test-");
    table_of("prefixed", tts::bench::random<int>(-20, 20), 3, 0);
  }

  FILE* file = std::fopen("tts-dump-test-prefixed.csv", "r");
  TTS_EXPECT(file != nullptr);
  if(file)
  {
    tts::buffer read(32, '\0');
    TTS_EXPECT(std::fgets(read.data(), static_cast<int>(read.size()), file) != nullptr);
    TTS_EQUAL(tts::text(read.data()), tts::text("\"twice\"\n"));

    std::size_t lines = 0;
    while(std::fgets(read.data(), static_cast<int>(read.size()), file))
      ++lines;
    TTS_EQUAL(lines, std::size_t {3 * 5});
    std::fclose(file);
    std::remove("tts-dump-test-prefixed.csv");
  }
};

TTS_DISABLE_WARNING_POP
