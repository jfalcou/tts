//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "common.hpp"
#include <cstdio>
#include <cstdlib>

TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE

TTS_CASE("Check that a file name keeps letters, digits, dots, dashes, and underscores")
{
  TTS_EQUAL(tts::bench::_::file_part(tts::text("std::hypot, f32 v2.1_a-b")),
            tts::text("std__hypot__f32_v2.1_a-b"));
};

TTS_CASE("Check that --dump appends one line per run under a quoted header of the row names")
{
  char const* const path   = "tts-dump-test-appended.csv";
  auto              twice  = [](int v) { return 2 * v; };
  auto              thrice = [](int v) { return 3 * v; };
  auto              x      = tts::bench::random<int>(-20, 20);
  tts::buffer       times(4, 0.0);

  std::remove(path);
  {
    scoped_env dump("TTS_DUMP", "tts-dump-test-");
    for(std::size_t run = 0; run < 2; ++run)
    {
      recording_sink        sink;
      tts::scoped_sink      scope(sink);
      tts::bench::benchmark b("appended", 3, 0, 1);
      TTS_REGISTER_BENCHMARK(b, int, "twice", twice, x);
      TTS_REGISTER_BENCHMARK(b, int, "say \"3\", thrice", thrice, x);
      auto const m         = b.run();
      times[ 2 * run ]     = m[ 0 ].time;
      times[ 2 * run + 1 ] = m[ 1 ].time;
    }
  }

  FILE* file = std::fopen(path, "r");
  TTS_EXPECT(file != nullptr);
  if(file)
  {
    tts::buffer read(64, '\0');
    TTS_EXPECT(std::fgets(read.data(), static_cast<int>(read.size()), file) != nullptr);
    TTS_EQUAL(tts::text(read.data()), tts::text("\"twice\",\"say \"\"3\"\", thrice\"\n"));

    for(std::size_t run = 0; run < 2; ++run)
    {
      TTS_EXPECT(std::fgets(read.data(), static_cast<int>(read.size()), file) != nullptr);
      char* comma = nullptr;
      TTS_RELATIVE_EQUAL(std::strtod(read.data(), &comma), times[ 2 * run ], 1e-5);
      TTS_EQUAL(*comma, ',');
      TTS_RELATIVE_EQUAL(std::strtod(comma + 1, nullptr), times[ 2 * run + 1 ], 1e-5);
    }
    TTS_EXPECT(std::fgets(read.data(), static_cast<int>(read.size()), file) == nullptr);
    std::fclose(file);
  }
  std::remove(path);
};

TTS_CASE("Check that --dump leaves a file with other columns unchanged and reports it")
{
  char const* const path     = "tts-dump-test-other.csv";
  char const* const contents = "\"thrice\"\n3.5\n";
  auto              twice    = [](int v) { return 2 * v; };
  auto              x        = tts::bench::random<int>(-20, 20);

  FILE*             file     = std::fopen(path, "w");
  TTS_EXPECT(file != nullptr);
  if(file)
  {
    std::fputs(contents, file);
    std::fclose(file);
  }

  recording_sink sink;
  {
    scoped_env            dump("TTS_DUMP", "tts-dump-test-");
    tts::scoped_sink      scope(sink);
    tts::bench::benchmark b("other", 3, 0, 1);
    TTS_REGISTER_BENCHMARK(b, int, "twice", twice, x);
    b.run();
  }
  TTS_EXPECT(sink.says("> Note: tts-dump-test-other.csv has other columns"));

  file = std::fopen(path, "r");
  TTS_EXPECT(file != nullptr);
  if(file)
  {
    tts::buffer read(64, '\0');
    auto const  size = std::fread(read.data(), 1, read.size() - 1, file);
    TTS_EQUAL(tts::text(read.data()), tts::text(contents));
    TTS_EQUAL(size, std::strlen(contents));
    std::fclose(file);
  }
  std::remove(path);
};

TTS_DISABLE_WARNING_POP
