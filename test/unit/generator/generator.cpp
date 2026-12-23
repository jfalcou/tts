//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tts/tts.hpp>
#include <array>
#include <cstdint>
#include <limits>

template<typename T> struct array_of
{
  template<typename L> struct make;
  template<typename... Ls> struct make<tts::types<Ls...>>
  {
    using type = tts::types<std::array<Ls, 9>...>;
  };

  using types_list = typename make<T>::type;
};

TTS_CASE_WITH("Check behavior for scalar types",
              ::tts::arithmetic_types,
              tts::value {37},
              tts::ramp {65},
              tts::ramp {1, 2},
              tts::reverse_ramp {10},
              tts::reverse_ramp {100, 2},
              tts::between {0, 100},
              tts::randoms {0., 100.})
<typename T>(T const&    value,
             T const&    rmp,
             T const&    rmps,
             T const&    rrmp,
             T const&    rrmps,
             T const&    btw,
             auto const& rng)
{
  T value_ref = 37, rmp_ref = 65, rmps_ref = 1, rrmp_ref = 10, rrmps_ref = 100;
  T btw_ref = 0;

  TTS_EXPR_IS(value, T const&);
  TTS_EXPR_IS(rmp, T const&);
  TTS_EXPR_IS(rmps, T const&);
  TTS_EXPR_IS(rrmp, T const&);
  TTS_EXPR_IS(rrmps, T const&);
  TTS_EXPR_IS(btw, T const&);
  TTS_EXPR_IS(rng, T const&);

  TTS_EQUAL(value, value_ref);
  TTS_EQUAL(rmp, rmp_ref);
  TTS_EQUAL(rmps, rmps_ref);
  TTS_EQUAL(rrmp, rrmp_ref);
  TTS_EQUAL(rrmps, rrmps_ref);
  TTS_EQUAL(btw, btw_ref);

  TTS_GREATER_EQUAL(rng, T(0));
  TTS_LESS_EQUAL(rng, T(100));
};

TTS_CASE("Check tts::between supports both ascending and descending ranges")
{
  tts::between ascending {-4.0, 4.0};
  tts::between descending {10.0, 0.0};

  double       ascending_ref[]  = {-4., -2., 0., 2., 4.};  // NOSONAR
  double       descending_ref[] = {10., 7.5, 5., 2.5, 0.}; // NOSONAR

  for(std::size_t i = 0; i < 5; ++i)
  {
    TTS_ULP_EQUAL(ascending(tts::type<double> {}, i, 5UL), ascending_ref[ i ], 0.5);
    TTS_ULP_EQUAL(descending(tts::type<double> {}, i, 5UL), descending_ref[ i ], 0.5);
  }
};

TTS_CASE("Check tts::between over an integral type spans both bounds with more calls than values")
{
  tts::between<std::int16_t> ascending {-100, 100};
  tts::between<std::int16_t> descending {100, -100};

  std::size_t const          calls         = 4096;
  std::size_t                distinct_up   = 1;
  std::size_t                distinct_down = 1;
  bool                       ordered       = true;

  for(std::size_t i = 1; i < calls; ++i)
  {
    auto up        = ascending(tts::type<std::int16_t> {}, i, calls);
    auto prev_up   = ascending(tts::type<std::int16_t> {}, i - 1, calls);
    auto down      = descending(tts::type<std::int16_t> {}, i, calls);
    auto prev_down = descending(tts::type<std::int16_t> {}, i - 1, calls);
    ordered        = ordered && prev_up <= up && down <= prev_down;
    if(up != prev_up) ++distinct_up;
    if(down != prev_down) ++distinct_down;
  }

  TTS_EQUAL(ascending(tts::type<std::int16_t> {}, 0UL, calls), std::int16_t {-100});
  TTS_EQUAL(ascending(tts::type<std::int16_t> {}, calls - 1, calls), std::int16_t {100});
  TTS_EQUAL(descending(tts::type<std::int16_t> {}, 0UL, calls), std::int16_t {100});
  TTS_EQUAL(descending(tts::type<std::int16_t> {}, calls - 1, calls), std::int16_t {-100});
  TTS_EXPECT(ordered);
  TTS_EQUAL(distinct_up, 201UL);
  TTS_EQUAL(distinct_down, 201UL);
};

TTS_CASE("Check tts::between over an integral type rounds toward its first bound")
{
  tts::between descending {10, 0};
  int          descending_ref[] = {10, 7, 4, 0}; // NOSONAR

  for(std::size_t i = 0; i < 4; ++i)
    TTS_EQUAL(descending(tts::type<int> {}, i, 4UL), descending_ref[ i ]);
};

TTS_CASE("Check tts::between over an integral type reaches the bounds of the type")
{
  tts::between<std::uint64_t> full_unsigned {0, ~std::uint64_t {0}};
  tts::between                full_signed {std::numeric_limits<std::int64_t>::min(),
                                           std::numeric_limits<std::int64_t>::max()};

  TTS_EQUAL(full_unsigned(tts::type<std::uint64_t> {}, 1UL, 3UL), ~std::uint64_t {0} / 2);
  TTS_EQUAL(full_unsigned(tts::type<std::uint64_t> {}, 2UL, 3UL), ~std::uint64_t {0});
  TTS_EQUAL(full_signed(tts::type<std::int64_t> {}, 0UL, 3UL),
            std::numeric_limits<std::int64_t>::min());
  TTS_EQUAL(full_signed(tts::type<std::int64_t> {}, 1UL, 3UL), std::int64_t {-1});
  TTS_EQUAL(full_signed(tts::type<std::int64_t> {}, 2UL, 3UL),
            std::numeric_limits<std::int64_t>::max());
};

TTS_CASE_WITH("Check tts::logicals gives a scalar the value of the element at index 0",
              (int, double),
              tts::logicals {0, 3},
              tts::logicals {1, 3})
<typename T>(T on_period, T off_period)
{
  TTS_EXPECT(on_period);
  TTS_EXPECT_NOT(off_period);
};

TTS_CASE_WITH("Check behavior for non-scalar types",
              array_of<::tts::arithmetic_types>,
              tts::value {37},
              tts::ramp {65},
              tts::ramp {1, 2},
              tts::reverse_ramp {10},
              tts::reverse_ramp {100, 2},
              tts::between {0, 64},
              tts::randoms {0., 100.})
<typename T>(T const&    value,
             T const&    rmp,
             T const&    rmps,
             T const&    rrmp,
             T const&    rrmps,
             T const&    btw,
             auto const& rng)
{
  T value_ref {37, 37, 37, 37, 37, 37, 37, 37, 37}, rmp_ref {65, 66, 67, 68, 69, 70, 71, 72, 73},
  rmps_ref {1, 3, 5, 7, 9, 11, 13, 15, 17}, rrmp_ref {18, 17, 16, 15, 14, 13, 12, 11, 10},
  rrmps_ref {116, 114, 112, 110, 108, 106, 104, 102, 100};

  using v_t = typename T::value_type;
  v_t w1 {0};
  v_t w2 {64};
  v_t step {8};
  T   btw_ref;
  for(std::size_t i = 0; i < btw.size(); ++i)
  {
    btw_ref[ i ] = std::min(static_cast<v_t>(w1 + static_cast<v_t>(i) * step), w2);
  }

  TTS_EXPR_IS(value, (std::array<v_t, 9> const&));
  TTS_EXPR_IS(rmp, (std::array<v_t, 9> const&));
  TTS_EXPR_IS(rmps, (std::array<v_t, 9> const&));
  TTS_EXPR_IS(rrmp, (std::array<v_t, 9> const&));
  TTS_EXPR_IS(rrmps, (std::array<v_t, 9> const&));
  TTS_EXPR_IS(btw, (std::array<v_t, 9> const&));
  TTS_EXPR_IS(rng, (std::array<v_t, 9> const&));

  TTS_ALL_EQUAL(value, value_ref);
  TTS_ALL_EQUAL(rmp, rmp_ref);
  TTS_ALL_EQUAL(rmps, rmps_ref);
  TTS_ALL_EQUAL(rrmp, rrmp_ref);
  TTS_ALL_EQUAL(rrmps, rrmps_ref);
  TTS_ALL_EQUAL(btw, btw_ref);

  for(auto e: rng)
  {
    TTS_GREATER_EQUAL(e, v_t(0));
    TTS_LESS_EQUAL(e, v_t(100));
  }
};
