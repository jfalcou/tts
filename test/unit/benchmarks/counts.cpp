//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "common.hpp"

TTS_CASE("Check that a benchmark prints the epochs and the warmup of its constructor")
{
  TTS_EXPECT(
  holds(table_of("counts", tts::bench::random<int>(-20, 20), 3, 2), " - Epochs: 3 - Warmup: 2"));
};

TTS_CASE("Check that --epochs and --warmup take precedence over the constructor")
{
  scoped_env epochs("TTS_EPOCHS", "7");
  scoped_env warmup("TTS_WARMUP", "5");

  TTS_EXPECT(
  holds(table_of("override", tts::bench::random<int>(-20, 20), 3, 2), " - Epochs: 7 - Warmup: 5"));
};

TTS_CASE("Check that an even number of epochs is raised to the next odd one")
{
  TTS_EXPECT(holds(table_of("even epochs", tts::bench::random<int>(-20, 20), 4, 2),
                   " - Epochs: 5 - Warmup: 2"));
};

TTS_CASE("Check that a benchmark runs one epoch at least")
{
  scoped_env epochs("TTS_EPOCHS", "0");

  TTS_EXPECT(
  holds(table_of("one epoch", tts::bench::random<int>(-20, 20), 3, 2), " - Epochs: 1 - Warmup: 2"));
};

TTS_CASE("Check the default counts of a benchmark")
{
  TTS_EXPECT(holds(table_of("default counts", tts::bench::random<int>(-20, 20)),
                   " - Epochs: 101 - Warmup: 100 - Repetitions: 5"));
};

TTS_CASE("Check that --repetitions takes precedence and is raised to an odd number")
{
  scoped_env repetitions("TTS_REPETITIONS", "2");

  TTS_EXPECT(holds(table_of("override repetitions", tts::bench::random<int>(-20, 20), 3, 0, 7),
                   " - Repetitions: 3"));
};

TTS_CASE("Check that a negative count is raised to its minimum")
{
  scoped_env epochs("TTS_EPOCHS", "-5");
  scoped_env warmup("TTS_WARMUP", "-1");

  TTS_EXPECT(holds(table_of("negative counts", tts::bench::random<int>(-20, 20), 3, 2),
                   " - Epochs: 1 - Warmup: 0"));
};
