//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/tts.hpp>
#include <vector>

TTS_CASE("Check correctness of equality tests")
{
  TTS_EQUAL(45, 45);

  std::vector<float> a {1, 2, 3}, b {1, 2, 3};
  TTS_EQUAL(a, b);

  TTS_EQUAL(45, 45, REQUIRED);
};

constexpr int f()
{
  return 45;
}

TTS_CASE("Check correctness of constexpr equality tests")
{
  constexpr int value = 45;
  TTS_CONSTEXPR_EQUAL(value, f());
  TTS_CONSTEXPR_EQUAL(value, f(), REQUIRED);
};

TTS_CASE("Check correctness of typed equality tests")
{
  TTS_TYPED_EQUAL(45.f, 45.f);

  std::vector<float> a {1, 2, 3}, b {1, 2, 3};
  TTS_TYPED_EQUAL(a, b);

  TTS_TYPED_EQUAL(45.f, 45.f, REQUIRED);
};

TTS_CASE("Check correctness of constexpr typed equality tests")
{
  TTS_TYPED_CONSTEXPR_EQUAL(45, f());
  TTS_TYPED_CONSTEXPR_EQUAL(45, f(), REQUIRED);
};

#include "foo.hpp"

TTS_CASE("Check correctness of equality tests on custom types")
{
  foo::bar x {0.3f}, y {0.3f};

  TTS_EQUAL(x, y);
};

TTS_CASE("Check correctness of typed equality tests on custom types")
{
  foo::bar x {0.3f}, y {0.3f};

  TTS_TYPED_EQUAL(x, y);
};
