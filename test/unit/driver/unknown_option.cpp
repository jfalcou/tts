//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION unknown_option_main
#include <tts/tts.hpp>
#include <array>

TTS_CASE("A test reads its own options, one of them absent from the command line")
{
  TTS_EQUAL(tts::arguments().value<int>("--mine"), 3);
  TTS_EXPECT_NOT(tts::arguments()[ "--absent" ]);
};

int main(int, char const**)
{
  std::array<char const*, 7> arguments {
  "prog", "--mine=3", "--epoch=3", "--ulpmax=4", "input.txt", "-d", "--frobnicate"};

  ::tts::initialize(7, arguments.data());

  ::tts::gathering_sink seen;
  ::tts::scoped_sink    scope(seen);

  unknown_option_main(7, arguments.data());
  int const   rc   = ::tts::report(0, 0);

  char const* last = strstr(seen.content().data(), "Total Time:"); // NOSONAR
  last             = last ? strchr(last, '\n') : nullptr;

  bool const ok    = rc == 0 && last &&
                     ::tts::text {last} == "\nWarning: unknown option '--epoch=3', see --help\n"
                                           "Warning: unknown option '--frobnicate', see --help\n";

  if(!ok) puts(seen.content().data());
  return ok ? 0 : 1;
}
