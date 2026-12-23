//======================================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/text.hpp>

namespace tts::_
{
  inline constexpr auto usage_text =
  R"(
Flags:
  -h, --help        Display this help message
  -x, --hex         Print the floating results in hexfloat mode
  -s, --scientific  Print the floating results in scientific mode
  -v, --verbose     Display tests results regardless of their status.
  -q, --quiet       Display only the seed and the summary of the run.
  --allow-empty     Do not fail when the test suite registers no test.
  --dry             Print registered test names without running them.
  --no-crash-guard  Leave a crash to the system instead of naming the case that caused it.

Parameters:
  --precision=arg   Set the precision for displaying floating point values
  --seed=arg        Set the seed of the random generator (default is the time in seconds)
  --capture=path    Capture this run's output and write it to path instead of stdout,
                    or into the directory path when it ends with /
  --shard=i/n       Only run the tests in shard i of n (0 <= i < n), for CI parallelization
  --sink=name       Format the output as name, one of: %s
  --timeout=arg     Kill the run when a case is still going after arg milliseconds

Range specifics Parameters:
  --loop=arg        Repeat each range check arg times
  --ulpmax=arg      Replace the ULP bound of every range check by arg
  --valmax=arg      Generate tts::sweep, tts::sample, and tts::randoms at arg or below
  --valmin=arg      Generate tts::sweep, tts::sample, and tts::randoms at arg or above

Benchmark Parameters:
  -d, --dump        Append the ns/elem of the rows of each benchmark to <title>.csv
  --dump=prefix     Same, to <prefix><title>.csv
  --epochs=arg      Measure arg epochs in each repetition of each function
  --warmup=arg      Run arg warmup passes before the first epoch of each function
  --repetitions=arg Measure each function arg times

)";

  //====================================================================================================================
  // Prints the CLI option of any TTS test executable
  //====================================================================================================================
  TTS_NOINLINE inline int usage(char const* name, ::tts::text const& sinks)
  {
    printf("TTS Unit Tests Driver\nUsage: %s [OPTION...]", name);
    printf(usage_text, sinks.data());
    return 0;
  }
}
