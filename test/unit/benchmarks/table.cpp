//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "common.hpp"

TTS_CASE("Check that a benchmark reports one row per run under its name")
{
  auto           x     = tts::bench::random<int>(-20, 20);
  auto           twice = [](int v) { return 2 * v; };

  recording_sink sink;
  {
    tts::scoped_sink      scope(sink);
    tts::bench::benchmark b("table", 3);
    TTS_REGISTER_BENCHMARK(b, int, "first", twice, x);
    TTS_REGISTER_BENCHMARK(b, int, "second", twice, x);
    b.run();
  }

  TTS_EXPECT(holds(sink.seen, "# Benchmarking for: `table`"));
  TTS_EXPECT(holds(sink.seen, "| Name "));
  TTS_EXPECT(holds(sink.seen, "| first "));
  TTS_EXPECT(holds(sink.seen, "| second "));
  TTS_EXPECT(holds(squeezed(sink.seen), "|ns/elem|min|max|err%|N|Speedup|Eff.|elem/s|"));
  bool const counters = holds(sink.seen, " bra/elem |") && holds(sink.seen, " miss% |");
  bool const left_out = holds(sink.seen, ", so none are displayed");
  TTS_EXPECT(counters != left_out);
#if !defined(__linux__)
  TTS_EXPECT(holds(sink.seen, "the performance counters are read on Linux only"));
#endif
};

TTS_CASE("Check that the table prints the times of a measurement in the same unit")
{
  auto                    x     = tts::bench::random<int>(-20, 20);
  auto                    twice = [](int v) { return 2 * v; };

  recording_sink          sink;
  tts::bench::measurement m {};
  {
    tts::scoped_sink      scope(sink);
    tts::bench::benchmark b("unit", 3);
    TTS_REGISTER_BENCHMARK(b, int, "twice", twice, x);
    m = b.run()[ 0 ];
  }

  using tts::bench::_::digits;
  auto const row =
  tts::text("|twice|") + digits(m.time) + "|" + digits(m.fastest) + "|" + digits(m.slowest) + "|";
  auto const rate = tts::text("|") + tts::bench::_::rate(1e9 / m.time) + "|";
  TTS_EXPECT(holds(squeezed(sink.seen), row.data()));
  TTS_EXPECT(holds(squeezed(sink.seen), rate.data()));
};

TTS_CASE("Check that a benchmark states whether the assertions of its unit are enabled")
{
  auto const output = table_of("assertions", tts::bench::random<int>(-20, 20), 3);

#if defined(NDEBUG)
  TTS_EXPECT(holds(output, "Assertions: disabled"));
#else
  TTS_EXPECT(holds(output, "Assertions: enabled"));
#endif
};

TTS_CASE("Check that each column is as wide as its header or its widest value")
{
  auto const output = table_of("widths", tts::bench::random<int>(-20, 20), 3);

  TTS_EXPECT(holds(output, " | N | Speedup | Eff. | "));
  TTS_EXPECT(holds(output, " | 1 |   x1.00 |    - | "));
};

TTS_CASE("Check that the assertions line and the notes are quoted above the table")
{
  auto const  output = table_of("quoted", tts::bench::random<int>(-20, 20), 3);
  char const* table  = std::strstr(output.data(), "| Name ");
  char const* line   = std::strstr(output.data(), "> Assertions: ");
  char const* note   = std::strstr(output.data(), "> Note: ");

  TTS_EXPECT(table != nullptr);
  TTS_EXPECT(line != nullptr && line < table);
  TTS_EXPECT(note == nullptr || note < table);
};

TTS_CASE("Check that the table prints three significant digits")
{
  TTS_EQUAL(tts::bench::_::digits(1.), tts::text("1.00"));
  TTS_EQUAL(tts::bench::_::digits(24.13), tts::text("24.1"));
  TTS_EQUAL(tts::bench::_::digits(0.0412), tts::text("0.0412"));
  TTS_EQUAL(tts::bench::_::digits(7140.), tts::text("7140"));
};

TTS_CASE("Check that a value rounded up to a power of ten keeps three digits")
{
  TTS_EQUAL(tts::bench::_::digits(0.9996), tts::text("1.00"));
  TTS_EQUAL(tts::bench::_::digits(9.996), tts::text("10.0"));
  TTS_EQUAL(tts::bench::_::digits(99.96), tts::text("100"));
  TTS_EQUAL(tts::bench::_::digits(999.6), tts::text("1000"));
};

TTS_CASE("Check that the table prints a rate with three significant digits and a suffix")
{
  TTS_EQUAL(tts::bench::_::rate(812.), tts::text("812"));
  TTS_EQUAL(tts::bench::_::rate(12345.), tts::text("12.3k"));
  TTS_EQUAL(tts::bench::_::rate(343514157.), tts::text("344M"));
  TTS_EQUAL(tts::bench::_::rate(1.5e9), tts::text("1.50G"));
};

TTS_CASE("Check that an err% of 5% or more carries a mark, as in nanobench")
{
  TTS_EQUAL(tts::bench::_::spread(0.02), tts::text("2.0%"));
  TTS_EQUAL(tts::bench::_::spread(0.05), tts::text("5.0%~"));
  TTS_EQUAL(tts::bench::_::spread(0.06), tts::text("6.0%~"));
};
