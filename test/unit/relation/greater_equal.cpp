//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/tts.hpp>
#include <vector>

TTS_CASE("Check correctness of greater-equal comparison tests")
{
  TTS_GREATER_EQUAL(69LL, 42LL);
  TTS_GREATER_EQUAL(69., 69);

  std::vector<float> a {12, 3}, b {7, 9, 11};
  TTS_GREATER_EQUAL(a, b);
  TTS_GREATER_EQUAL(a, a);

  TTS_GREATER_EQUAL(69LL, 42LL, REQUIRED);
};

constexpr int f()
{
  return 9;
}

TTS_CASE("Check correctness of constexpr greater or equal than comparison tests")
{
  TTS_CONSTEXPR_GREATER_EQUAL(17, f());
  TTS_CONSTEXPR_GREATER_EQUAL(9, f());
  TTS_CONSTEXPR_GREATER_EQUAL(9, f(), REQUIRED);
};

TTS_CASE("Check correctness of typed greater-equal comparison tests")
{
  TTS_TYPED_GREATER_EQUAL(45.f, 45.f);
  TTS_TYPED_GREATER_EQUAL(45.f, 45.f, REQUIRED);
};

TTS_CASE("Check correctness of constexpr typed greater-equal comparison tests")
{
  TTS_TYPED_CONSTEXPR_GREATER_EQUAL(9, f());
  TTS_TYPED_CONSTEXPR_GREATER_EQUAL(9, f(), REQUIRED);
};

#include "foo.hpp"

TTS_CASE("Check correctness of greater-equal comparison tests on custom types")
{
  foo::bar x {0.7f}, y {0.5f};

  TTS_GREATER_EQUAL(x, y);
  TTS_GREATER_EQUAL(x, x);
};
