//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION invalid_option_main
#include <tts/tts.hpp>
#include <array>

TTS_CASE("Dummy test that a refused run never starts")
{
  TTS_EXPECT(1 == 1);
};

namespace
{
  struct refusal
  {
    char const* argument;
    char const* message;
    char const* again = nullptr;
  };

  bool refuses(refusal const& r)
  {
    std::array<char const*, 3> arguments {"prog", r.argument, r.again};
    int const                  argc = r.again ? 3 : 2;
    ::tts::_::current_arguments     = ::tts::options {argc, arguments.data()};

    ::tts::gathering_sink seen;
    ::tts::scoped_sink    scope(seen);
    ::tts::global_runtime = {};

    int const  rc         = invalid_option_main(argc, arguments.data());
    bool const ok         = rc == 1 && seen.content() == r.message &&
                            ::tts::global_runtime.case_count == 0 && ::tts::report(0, 0) == 1;
    if(!ok) puts(::tts::text {"%s: %d, %s", r.argument, rc, seen.content().data()}.data());
    return ok;
  }

  bool accepts(char const* argument)
  {
    std::array<char const*, 2> arguments {"prog", argument};
    ::tts::text const error = ::tts::_::invalid_option(::tts::options {2, arguments.data()});
    if(!error.is_empty()) puts(error.data());
    return error.is_empty();
  }
}

TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE
int main(int, char const**)
{
  bool ok = true;

  // clang-format off
  for(refusal const& r:
      { refusal {"--loop=2^10"     , "Invalid --loop value '2^10', expected a positive integer\n"}
      , refusal {"--loop=0"        , "Invalid --loop value '0', expected a positive integer\n"}
      , refusal {"--loop="         , "Invalid --loop value '', expected a positive integer\n"}
      , refusal {"--loop"          , "Invalid --loop value '', expected a positive integer\n"}
      , refusal {"--seed=1e3"      , "Invalid --seed value '1e3', expected a 32-bit integer\n"}
      , refusal {"--seed=4294967296", "Invalid --seed value '4294967296', expected a 32-bit integer\n"}
      , refusal {"--timeout=-1"    , "Invalid --timeout value '-1', expected a non-negative integer\n"}
      , refusal {"--precision=x"   , "Invalid --precision value 'x', expected a non-negative integer\n"}
      , refusal {"--warmup=abc"    , "Invalid --warmup value 'abc', expected an integer\n"}
      , refusal {"--ulpmax=abc"    , "Invalid --ulpmax value 'abc', expected a number\n"}
      , refusal {"--valmin=1.5.2"  , "Invalid --valmin value '1.5.2', expected a number\n"}
      , refusal {"--valmax=nan"    , "Invalid --valmax value 'nan', expected a number\n"}
      , refusal {"--shard=4/4"     , "Invalid --shard value '4/4', expected i/n with 0 <= i < n\n"}
      , refusal {"--capture"       , "Invalid --capture value '', expected a path\n"}
      , refusal {"--sink="         , "Invalid --sink value '', expected the name of a sink\n"}
      , refusal {"--sink=json"     , "Option --sink given twice, 'json' and 'tap'\n", "--sink=tap"}
      , refusal {"--seed=1"        , "Option --seed given twice, '1' and '2'\n", "--seed=2"}
      })
    ok = refuses(r) && ok;

  for(char const* argument:
      { "--loop=3", "--seed=-1", "--timeout=0", "--epochs=-5", "--ulpmax=2.5", "--valmin=-1e3"
      , "--valmax=inf", "--shard=0/4", "--dump", "--dump=out/", "--mine=2^10"
      })
    ok = accepts(argument) && ok;
  // clang-format on

  std::array<char const*, 3> twice {"prog", "--sink=json", "--sink=json"};
  ok = ::tts::_::invalid_option(::tts::options {3, twice.data()}).is_empty() && ok;

  putenv(const_cast<char*>("TTS_LOOP=2^10")); // NOSONAR
  ok = refuses({"--quiet", "Invalid TTS_LOOP value '2^10', expected a positive integer\n"}) && ok;
  ok = accepts("--loop=3") && ok;

  putenv(const_cast<char*>("TTS_LOOP=5")); // NOSONAR
  ok = accepts("--quiet") && ok;

  return ok ? 0 : 1;
}
TTS_DISABLE_WARNING_POP
