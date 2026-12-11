//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================

//! [snippet]
#define TTS_MAIN
#include <tts/tts.hpp>
#include <cmath>
#include <limits>
#include <numbers>

TTS_CASE("Distances measured by tts::ulp_check")
{
  using float_limits   = std::numeric_limits<float>;
  constexpr double pi  = std::numbers::pi;
  constexpr double inf = std::numeric_limits<double>::infinity();

  TTS_EQUAL(tts::ulp_check(1.f, std::nextafter(1.f, 2.f)), 0.5);
  TTS_EQUAL(tts::ulp_check(-0.f, 0.f), 0.);
  TTS_EQUAL(tts::ulp_check(-float_limits::denorm_min(), float_limits::denorm_min()), 1.5);
  TTS_EQUAL(tts::ulp_check(-0.f, float_limits::denorm_min()), 1.);
  TTS_EQUAL(tts::ulp_check(0.f, float_limits::denorm_min()), 0.5);
  TTS_EQUAL(tts::ulp_check(float_limits::max(), float_limits::infinity()), 0.5);
  TTS_EQUAL(tts::ulp_check(1.f, float_limits::quiet_NaN()), inf);
  TTS_EQUAL(tts::ulp_check(3, 10), 3.5);
  TTS_EQUAL(tts::ulp_check(static_cast<double>(static_cast<float>(pi)), pi), 98429300.);
};
//! [snippet]
