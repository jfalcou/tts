//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/tts.hpp>

TTS_CASE("ULP distance")
{
  auto eps = std::numeric_limits<float>::epsilon();

  TTS_ULP_EQUAL(static_cast<long long>('A'), 80LL, 15.);
  TTS_ULP_EQUAL(1.f, 1.f + eps, 0.5);
  TTS_ULP_EQUAL(static_cast<long long>('A'), 80LL, 15., REQUIRED);
};

TTS_CASE("ULP distance next to a local named like a macro local")
{
  float r = 1.f;
  TTS_ULP_EQUAL(r, 1.f, 0.);
};

TTS_CASE("ULP distance between boolean")
{
  TTS_ULP_EQUAL(true, true, 0.);
  TTS_ULP_EQUAL(false, false, 0.);

#if !defined(__FAST_MATH__)
  auto const inf = std::numeric_limits<double>::infinity();
  TTS_ULP_EQUAL(true, false, inf);
  TTS_ULP_EQUAL(false, true, inf);
#endif
};

TTS_CASE_TPL("ULP distance between integers",
             std::uint8_t,
             std::uint16_t,
             std::uint32_t,
             std::uint64_t,
             std::int8_t,
             std::int16_t,
             std::int32_t,
             std::int64_t)
<typename T>(::tts::type<T>)
{
  T a = 65, b = static_cast<T>(a + 5);

  TTS_ULP_EQUAL(a, a, 0.);
  TTS_ULP_EQUAL(a, b, 5.);
  TTS_ULP_EQUAL(b, a, 5.);
};

TTS_CASE_TPL("ULP distance between floating points", double, float)
<typename T>(::tts::type<T>)
{
  T a {1};
  T eps = std::numeric_limits<T>::epsilon();

  TTS_ULP_EQUAL(a, a, 0.);
  TTS_ULP_EQUAL(a, a - eps, 1);
  TTS_ULP_EQUAL(a, a + eps, 0.5);
  TTS_ULP_EQUAL(a, a + 3 * eps, 1.5);

  TTS_ULP_EQUAL(a - eps, a, 1);
  TTS_ULP_EQUAL(a + eps, a, 0.5);
  TTS_ULP_EQUAL(a + 3 * eps, a, 1.5);

#if !defined(__FAST_MATH__)
  T qnan = std::numeric_limits<T>::quiet_NaN();
  T inf  = std::numeric_limits<T>::infinity();
  T minf = -inf;
  TTS_ULP_EQUAL(a, qnan, inf);
  TTS_ULP_EQUAL(qnan, a, inf);
  TTS_ULP_EQUAL(qnan, qnan, 0.);

  TTS_ULP_EQUAL(a, inf, inf);
  TTS_ULP_EQUAL(inf, a, inf);
  TTS_ULP_EQUAL(inf, inf, inf);

  TTS_ULP_EQUAL(a, minf, inf);
  TTS_ULP_EQUAL(minf, a, inf);
  TTS_ULP_EQUAL(minf, minf, inf);
#endif
};

TTS_CASE_TPL("ULP distance between small signed integers of opposite signs",
             std::int8_t,
             std::int16_t)
<typename T>(::tts::type<T>)
{
  auto lo = std::numeric_limits<T>::min();
  auto hi = std::numeric_limits<T>::max();

  TTS_EQUAL(tts::ulp_check(T {-1}, T {0}), 0.5);
  TTS_EQUAL(tts::ulp_check(T {0}, T {-1}), 0.5);
  TTS_EQUAL(tts::ulp_check(lo, hi), (static_cast<double>(hi) - static_cast<double>(lo)) / 2.);
};

TTS_CASE_TPL("ULP distance between floating points of opposite signs", float, double)
<typename T>(::tts::type<T>)
{
  using l_t = std::numeric_limits<T>;
  using u_t = std::conditional_t<sizeof(T) == 4, std::uint32_t, std::uint64_t>;

  // Do not use subnormals here: nvc++ flushes them, which makes -denorm_min equal to -0.
  auto const steps = static_cast<double>(std::bit_cast<u_t>(l_t::min()));
  TTS_EQUAL(tts::ulp_check(-T {0}, -l_t::min()), steps / 2);
  TTS_EQUAL(tts::ulp_check(T {0}, -l_t::min()), (steps + 1) / 2);
  TTS_EQUAL(tts::ulp_check(T {-1}, T {1}), static_cast<double>(std::bit_cast<u_t>(T {1})) + 0.5);
  TTS_EQUAL(tts::ulp_check(l_t::max(), l_t::lowest()), tts::ulp_check(l_t::lowest(), l_t::max()));
};

TTS_CASE("ULP distance between long double")
{
  using l_t                = std::numeric_limits<long double>;

  long double volatile eps = l_t::epsilon(); // NOSONAR - no thread, it keeps the guard from folding
  auto const steps         = static_cast<double>(1 / eps);

  TTS_EQUAL(tts::ulp_check(1.L, 1.L), 0.);
  TTS_EQUAL(tts::ulp_check(1.L, 2.L), steps / 2);
  TTS_EQUAL(tts::ulp_check(2.L, 1.L), steps / 2);
  TTS_EQUAL(tts::ulp_check(1.L, 1.5L), steps / 4);
  TTS_EQUAL(tts::ulp_check(-1.L, -2.L), steps / 2);
  TTS_EQUAL(tts::ulp_check(-0.L, 0.L), 0.);
  TTS_EQUAL(tts::ulp_check(-1.L, 1.L), 2 * tts::ulp_check(0.L, 1.L));

  if(long double next = 1 + eps; next != 1)
  {
    TTS_EQUAL(tts::ulp_check(1.L, next), 0.5);
    TTS_EQUAL(tts::ulp_check(-next, -1.L), 0.5);
    TTS_EQUAL(tts::ulp_check(1 - eps, 1.L), 1.);
    TTS_EQUAL(tts::ulp_check(0.L, l_t::min()), steps / 2);
    TTS_EQUAL(tts::ulp_check(-0.L, l_t::min()), steps / 2 + 0.5);
  }

#if !defined(__FAST_MATH__)
  auto const inf = std::numeric_limits<double>::infinity();
  TTS_EQUAL(tts::ulp_check(1.L, l_t::quiet_NaN()), inf);
  TTS_EQUAL(tts::ulp_check(l_t::quiet_NaN(), l_t::quiet_NaN()), 0.);
  TTS_EQUAL(tts::ulp_check(l_t::infinity(), l_t::infinity()), 0.);
  TTS_EQUAL(tts::ulp_check(-l_t::infinity(), l_t::infinity()),
            2 * tts::ulp_check(0.L, l_t::infinity()));
#endif
};

TTS_CASE("ULP distance avoids signed overflow near a large integral type's limits")
{
  auto lo       = std::numeric_limits<std::int64_t>::min();
  auto hi       = std::numeric_limits<std::int64_t>::max();

  auto expected = static_cast<double>(std::numeric_limits<std::uint64_t>::max()) / 2.;

  TTS_EQUAL(tts::ulp_check(lo, hi), expected);
  TTS_EQUAL(tts::ulp_check(hi, lo), expected);
};

#include "my_real.hpp"

TTS_CASE("ULP distance of type with custom ulpdist")
{
  TTS_ULP_EQUAL(n1::my_real {1.f}, n1::my_real {8.f}, 0.125);
  TTS_ULP_EQUAL(n1::my_real {8.f}, n1::my_real {1.f}, 8.);
};
