//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/tts.hpp>
#include <vector>
#include <list>
#include <cmath>

TTS_CASE("Equality over sequence")
{
  std::vector v {1.f, 2.f, 3.f, -5.f};
  std::list   w {1.f, 2.f, 3.f, -5.f};
  std::list   z {1.f, 2.f, 0.f, -5.f};

  TTS_ALL_ABSOLUTE_EQUAL(v, v, 0);
  TTS_ALL_ABSOLUTE_EQUAL(v, w, 0);
  TTS_ALL_ABSOLUTE_EQUAL(v, z, 3);
  TTS_ALL_ABSOLUTE_EQUAL(v, w, 0, REQUIRED);
};

TTS_CASE("Exact equality over sequence")
{
  std::vector v {1.f, 2.f, 3.f, -5.f};
  std::list   w {1.f, 2.f, 3.f, -5.f};

  TTS_ALL_EQUAL(v, v);
  TTS_ALL_EQUAL(v, w);
  TTS_ALL_EQUAL(v, w, REQUIRED);
};

TTS_CASE("Relative equality over sequence")
{
  std::vector v {1.f, 2.f, 3.f, -5.f};
  std::list   w {1.f, 2.f, 3.f, -5.f};
  std::list   z {1.f, 2.f, 3.1f, -5.f};

  TTS_ALL_RELATIVE_EQUAL(v, v, 0);
  TTS_ALL_RELATIVE_EQUAL(v, w, 0);
  TTS_ALL_RELATIVE_EQUAL(v, z, 0.0333);
  TTS_ALL_RELATIVE_EQUAL(v, w, 0, REQUIRED);
};

TTS_CASE("ULP equality over sequence")
{
  std::vector v {1.f, 2.f, 3.f, -5.f};
  std::list   w {1.f + 1e-7f, 2.f, 3.f, -5.f};
  std::list   z {1.f, 2.f, 3.f + 3e-6f, -5.f};

  TTS_ALL_ULP_EQUAL(v, v, 0);
  TTS_ALL_ULP_EQUAL(v, w, 0.5);
  TTS_ALL_ULP_EQUAL(v, z, 10);
  TTS_ALL_ULP_EQUAL(v, w, 0.5, REQUIRED);
};

TTS_CASE("Strict IEEE equality over sequence")
{
  std::vector v {1.f, 2.f, 3.f, 4.f};
  std::list   w {1.f, std::sqrt(4.f), std::sqrt(9.f), std::sqrt(16.f)};

  TTS_ALL_IEEE_EQUAL(v, v);
  TTS_ALL_IEEE_EQUAL(v, w);
  TTS_ALL_IEEE_EQUAL(v, w, REQUIRED);
};

TTS_CASE("Equality over sequence next to locals named like macro locals")
{
  std::vector ba {1.f, 2.f};
  std::vector bb {1.f, 2.f};
  std::vector ea {1.f, 2.f};
  std::size_t i        = 0;
  float       failures = 0.f;

  TTS_ALL_ULP_EQUAL(ba, bb, 0.5);
  TTS_ALL_EQUAL(ea, bb);
  TTS_EQUAL(i, std::size_t {0});
  TTS_EQUAL(failures, 0.f);
};
