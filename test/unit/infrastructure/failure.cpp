//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION fail_main
#include <tts/tts.hpp>
#include <stdexcept>
#include <list>
#include <utility>
#include <vector>

TTS_CASE("Invalid test")
{
// Expect to fail because of invalid test (missing assertion)
};

TTS_CASE_TPL("Empty invalid template tests", ::tts::arithmetic_types)
(auto) {
// Expect to fail because of invalid test (missing assertion)
};

TTS_CASE("Check that forced broken expectation fails")
{
  TTS_EXPECT(false == true);
  TTS_EXPECT_NOT(true == true);
};

TTS_CASE("Check that forced broken relation tests fails")
{
  int x = 0;
  TTS_EQUAL(1, x);
  TTS_NOT_EQUAL(x, x);
  TTS_LESS(195, x);
  TTS_GREATER(x, 1789);
  TTS_LESS_EQUAL(2, x);
  TTS_GREATER_EQUAL(x, 35);
};

TTS_CASE("Check that forced broken typed relation tests fails")
{
  int x = 0;
  TTS_TYPED_EQUAL(0.f, x);
  TTS_TYPED_NOT_EQUAL(1.f, x);
  TTS_TYPED_LESS(-0.5, x);
  TTS_TYPED_GREATER(1.789, x);
  TTS_TYPED_LESS_EQUAL(short {-2}, x);
  TTS_TYPED_GREATER_EQUAL('A', x);
};

TTS_CASE("Check that forced broken type tests fails")
{
  TTS_TYPE_IS(std::add_pointer<float>::type, double**);
  TTS_EXPR_IS(4.f * 3, (std::list<int[ 4 ]>));

  int x {}, y {};
  TTS_EXPECT_COMPILES(x, { x.foo(); });
  TTS_EXPECT_NOT_COMPILES(x, y, { x += y; });
};

void foo(bool x)
{
  if(x) throw std::runtime_error {"THIS IS AN ERROR"};
}

TTS_CASE("Check that forced broken exceptions tests fails")
{
  TTS_THROW(foo(false), std::runtime_error);
  TTS_THROW(foo(true), std::bad_alloc);
  TTS_NO_THROW(foo(true));
};

TTS_CASE("Check that forced broken precision tests fails")
{
  double x = 1. + 1e-15;

  TTS_RELATIVE_EQUAL(1, 2, 0);
  TTS_RELATIVE_EQUAL(1., 1.1, 10);
  TTS_ULP_EQUAL(1., x, 0.5);
  TTS_IEEE_EQUAL(1., x);
  TTS_ABSOLUTE_EQUAL(x, 1., 1e-16);
};

TTS_CASE("Check broken sequence comparisons")
{
  std::vector v {1.f, 2.f, 3.f, -5.f};
  std::list   w {1.000001f, 2.5f, 3.f, -5.f};

  TTS_ALL_ABSOLUTE_EQUAL(v, w, 0);
  TTS_ALL_RELATIVE_EQUAL(v, w, 0.1);
  // A tolerance of one or more is a percentage left over from TTS 3, reported as such
  TTS_ALL_RELATIVE_EQUAL(v, w, 10);
  TTS_ALL_ULP_EQUAL(v, w, 0.5);
  TTS_ALL_IEEE_EQUAL(v, w);
};

int same(int x)
{
  return x;
}

int off_by_two(int x)
{
  return x + 2;
}

// The range check adds one failure, and each expectation on its report one more if it breaks.
TTS_CASE("Check that a broken range check prints its histogram without --verbose")
{
  ::tts::_::scoped_verbosity verbosity({.verbose = false, .quiet = false});

  tts::gathering_sink        gs;
  {
    tts::scoped_sink scope(gs);
    TTS_ULP_RANGE_CHECK(tts::between(0, 9), int, int, same, off_by_two, 0.);
  }

  auto has = [ & ](char const* s)
  {
    return std::strstr(gs.content().data(), s) != nullptr; // NOSONAR - contains() is C++23
  };

  // Type names come from tts::typename_, whose spelling depends on the compiler
  tts::text int_name = tts::typename_<int>;
  TTS_EXPECT(has(
  tts::text("Comparing: same(%s) with off_by_two(%s)", int_name.data(), int_name.data()).data()));
  TTS_EXPECT(has("Found:      2\n"));
  TTS_EXPECT(has("instead of: 0\n"));
};

std::pair<int, int> same_pair(int x)
{
  return {x, x};
}

std::pair<int, int> second_off_by_two(int x)
{
  return {x, x + 2};
}

TTS_CASE("Check that a broken range check on a tuple result names the member over its bound")
{
  ::tts::_::scoped_verbosity verbosity({.verbose = false, .quiet = false});

  tts::gathering_sink        gs;
  {
    tts::scoped_sink scope(gs);
    TTS_ULP_RANGE_CHECK(tts::between(0, 9), int, int, same_pair, second_off_by_two, 0.);
  }

  auto has = [ & ](char const* s)
  {
    return std::strstr(gs.content().data(), s) != nullptr; // NOSONAR - contains() is C++23
  };

  TTS_EXPECT(has("Member 1 of the result\n"));
  TTS_EXPECT(has("within 0 ULP on member 1 of the result but found: 1 ULP instead"));
};

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);
  fail_main(argc, argv);
  return ::tts::report(33, 2);
}
