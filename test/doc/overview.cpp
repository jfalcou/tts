//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

#include <stdexcept>
#include <type_traits>
#include <utility>

TTS_CASE("TTS_EXPECT passes on a true expression and TTS_EXPECT_NOT on a false one")
{
  TTS_EXPECT(true == true);
  TTS_EXPECT_NOT(1 + 1 == 3);
};

TTS_CASE("The relation checks compare two values")
{
  double x = 12.34;
  TTS_EQUAL(12.34, x);
  TTS_NOT_EQUAL(17.65, x);
  TTS_LESS(1.95f, x);
  TTS_GREATER(2 * x, x);
  TTS_LESS_EQUAL(x, 12.35);
  TTS_GREATER_EQUAL(x, 3.5f);
};

void foo(bool x)
{
  if(x) throw std::runtime_error {"THIS IS AN ERROR"};
}

TTS_CASE("TTS_THROW catches an exception and TTS_NO_THROW passes on a call that throws none")
{
  TTS_THROW(foo(true), std::runtime_error);
  TTS_NO_THROW(foo(false));
};

TTS_CASE("The precision checks compare floating-point values")
{
  double x = 1.;

  TTS_ABSOLUTE_EQUAL(x, 1.001, 1e-3);
  TTS_RELATIVE_EQUAL(1., 1.1, 0.1);
  TTS_ULP_EQUAL(1. + 1e-16, x, 0.5);
  TTS_IEEE_EQUAL(1., x);
};

TTS_CASE("The type checks compare types and test whether code compiles")
{
  double d = 1., e = 2.;
  TTS_EXPR_IS(d + 5, double);
  TTS_EXPR_IS(std::swap(d, e), void);

  TTS_TYPE_IS(std::add_pointer<float const>::type, float const*);

  TTS_EXPECT_COMPILES(d, e, { d += e; });
  TTS_EXPECT_NOT_COMPILES(e, { e.foo(); });
};
//! [snippet]
