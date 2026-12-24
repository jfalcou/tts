//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/tts.hpp>
#include <array>
#include <optional>
#include <string>
#include <vector>
#include <list>
#include <iostream>

TTS_CASE("Check display of integral types")
{
  TTS_EQUAL(tts::as_text(true), "true");
  TTS_EQUAL(tts::as_text(false), "false");

  TTS_EQUAL(tts::as_text(std::int8_t {-42}), "-42");
  TTS_EQUAL(tts::as_text(std::int16_t {-42}), "-42");
  TTS_EQUAL(tts::as_text(std::int32_t {-42}), "-42");
  TTS_EQUAL(tts::as_text(std::int64_t {-42}), "-42");

  TTS_EQUAL(tts::as_text(std::uint8_t {69}), "69");
  TTS_EQUAL(tts::as_text(std::uint16_t {69}), "69");
  TTS_EQUAL(tts::as_text(std::uint32_t {69}), "69");
  TTS_EQUAL(tts::as_text(std::uint64_t {69}), "69");
};

TTS_CASE("Check display of the limits of integral types")
{
  TTS_EQUAL(tts::as_text(std::numeric_limits<std::uint8_t>::max()), "255");
  TTS_EQUAL(tts::as_text(std::numeric_limits<std::uint16_t>::max()), "65535");
  TTS_EQUAL(tts::as_text(std::numeric_limits<std::uint32_t>::max()), "4294967295");
  TTS_EQUAL(tts::as_text(std::numeric_limits<std::uint64_t>::max()), "18446744073709551615");

  TTS_EQUAL(tts::as_text(std::numeric_limits<std::int32_t>::min()), "-2147483648");
  TTS_EQUAL(tts::as_text(std::numeric_limits<std::int64_t>::min()), "-9223372036854775808");
  TTS_EQUAL(tts::as_text(std::numeric_limits<std::int64_t>::max()), "9223372036854775807");
};

TTS_CASE_TPL("Check display of floating-point types", float, double, long double)
<typename T>(tts::type<T>)
{
  TTS_EQUAL(tts::as_text(T(1.5)), "1.5");
  TTS_EQUAL(tts::as_text(T(-0.375)), "-0.375");
  TTS_EQUAL(tts::as_text(T(1048576)), "1048576");
};

TTS_CASE("Check display tells two neighboring doubles apart")
{
  TTS_EQUAL(tts::as_text(0.3), "0.29999999999999999");
  TTS_EQUAL(tts::as_text(std::bit_cast<double>(std::bit_cast<std::uint64_t>(0.3) + 1)),
            "0.30000000000000004");
};

TTS_CASE("Check display of a floating-point value under --hex with the digits of its type")
{
  auto                       saved = ::tts::_::current_arguments;
  std::array<char const*, 2> argv {"display", "--hex"};
  ::tts::_::current_arguments = ::tts::options {2, argv.data()};

  auto wide                   = tts::as_text(0.1);
  auto narrow                 = tts::as_text(0.1f);

  ::tts::_::current_arguments = saved;

  TTS_EQUAL(wide, "0X1.999999999999AP-4");
  TTS_EQUAL(narrow, "0X1.99999AP-4");
};

TTS_CASE("Check display of numbers under the options that set their format")
{
  auto                       saved = ::tts::_::current_arguments;
  std::array<char const*, 2> argv {"display", "--hex"};
  ::tts::_::current_arguments = ::tts::options {2, argv.data()};

  auto wide                   = tts::as_text(std::numeric_limits<std::uint64_t>::max());
  auto narrow                 = tts::as_text(std::int8_t {-1});

  argv[ 1 ]                   = "--scientific";
  auto real                   = tts::as_text(1.5L);

  ::tts::_::current_arguments = saved;

  TTS_EQUAL(wide, "FFFFFFFFFFFFFFFF");
  TTS_EQUAL(narrow, "FFFFFFFF");
  TTS_EQUAL(real, "1.5000000000000000E+00");
};

TTS_CASE("Check display of string types")
{
  using namespace std::literals;
  using namespace tts::literals;
  TTS_EQUAL(tts::as_text("some string"s), "'some string'");
  TTS_EQUAL(tts::as_text("some string_view"sv), "'some string_view'");
  TTS_EQUAL(tts::as_text("some string"_txt), "some string");
};

TTS_CASE("Check display of pointer types")
{
  TTS_EQUAL(tts::as_text(nullptr), "nullptr");

#if defined(macintosh) || defined(Macintosh) || (defined(__APPLE__) && defined(__MACH__))
  TTS_EQUAL(tts::as_text((float*)(0)), "0x0 (float *)");
  TTS_EQUAL(tts::as_text((void*)(0)), "0x0 (void *)");
  TTS_EQUAL(tts::as_text((char*)(0)), "0x0 (char *)");
#elif defined(__EMSCRIPTEN__)
  TTS_EQUAL(tts::as_text((float*)(0)), "0 (float *)");
  TTS_EQUAL(tts::as_text((void*)(0)), "0 (void *)");
  TTS_EQUAL(tts::as_text((char*)(0)), "0 (char *)");
#elif defined(_MSC_VER)
  TTS_EQUAL(tts::as_text((float*)(0)), "0000000000000000 (float *)");
  TTS_EQUAL(tts::as_text((void*)(0)), "0000000000000000 (void *)");
  TTS_EQUAL(tts::as_text((char*)(0)), "0000000000000000 (char *)");
#elif defined(__clang__) || defined(__EDG__)
  TTS_EQUAL(tts::as_text((float*)(0)), "(nil) (float *)");
  TTS_EQUAL(tts::as_text((void*)(0)), "(nil) (void *)");
  TTS_EQUAL(tts::as_text((char*)(0)), "(nil) (char *)");
#else
  TTS_EQUAL(tts::as_text((float*)(0)), "(nil) (float*)");
  TTS_EQUAL(tts::as_text((void*)(0)), "(nil) (void*)");
  TTS_EQUAL(tts::as_text((char*)(0)), "(nil) (char*)");
#endif
};

TTS_CASE("Check display of sequence type")
{
  TTS_EQUAL(tts::as_text(std::list<int> {1, 2, 3, 4}), "{ 1 2 3 4 }");
};

TTS_CASE("Check display of std::optional")
{
  TTS_EQUAL(tts::as_text(std::optional {42}), "optional<int>{42}");
  TTS_EQUAL(tts::as_text(std::optional<int> {}), "optional<int>{}");
};

//==================================================================================================
// operator<< is not a rendering hook. Up to 2.2 it was tried before the dumps; since 3.0 a type
// renders through tts::display<T> or not at all, and these two pin that down.
//==================================================================================================
struct temperature
{
  double               celsius;

  friend std::ostream& operator<<(std::ostream& os, temperature t)
  {
    return os << t.celsius << "C";
  }
};

struct reading_log
{
  double        samples[ 3 ]; // NOSONAR - a raw array is the shape under test here

  double const* begin() const
  {
    return samples;
  }
  double const* end() const
  {
    return samples + 3;
  }

  friend std::ostream& operator<<(std::ostream& os, reading_log const& l)
  {
    os << "log[";
    for(auto v: l)
      os << ' ' << v;
    return os << " ]";
  }
};

TTS_CASE("Check a streamable type still falls on the byte dump")
{
  temperature const t {21.5};
#if defined(_MSC_VER) && !defined(__clang__)
  TTS_EQUAL(tts::as_text(t), "struct temperature: [ 00 00 00 00 00 80 35 40 ]");
#else
  TTS_EQUAL(tts::as_text(t), "temperature: [ 00 00 00 00 00 80 35 40 ]");
#endif
};

TTS_CASE("Check a streamable sequence still falls on the element dump")
{
  reading_log const log {
  {1., 2., 3.}
  };
  TTS_EQUAL(tts::as_text(log), "{ 1 2 3 }");
};

struct payload
{
  double       d;
  unsigned int i, j;
};

TTS_CASE("Check display of unknown type")
{
  payload p {1.5, 0xAABBCCDD, 0x11223344};

#if defined(_MSC_VER) && !defined(__clang__)
  TTS_EQUAL(tts::as_text(p), "struct payload: [ 00 00 00 00 00 00 F8 3F DD CC BB AA 44 33 22 11 ]");
#else
  TTS_EQUAL(tts::as_text(p), "payload: [ 00 00 00 00 00 00 F8 3F DD CC BB AA 44 33 22 11 ]");
#endif
};
