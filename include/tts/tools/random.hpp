//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/math.hpp>

namespace tts
{
  //====================================================================================================================
  /**
    @defgroup tools-random Utilities
    @{
  **/
  //====================================================================================================================

  namespace _
  {
    // SplitMix64 PRNG State
    inline thread_local std::uint64_t prng_state = 0x853c49e6748fea9bULL;

    constexpr std::uint64_t           mix(std::uint64_t z) noexcept
    {
      z += 0x9e3779b97f4a7c15ULL;
      z  = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
      z  = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
      return z ^ (z >> 31);
    }

    // SplitMix64 generator: extremely fast, statistically robust,  reproducible
    inline std::uint64_t next_random()
    {
      return mix(std::exchange(prng_state, prng_state + 0x9e3779b97f4a7c15ULL));
    }

    // Unbiased Integer Roll
    // Uses Rejection Sampling to fix modulo bias and extend range for full 64-bit capability
    template<std::integral T> T roll(T M, T N)
    {
      if(M == N) return M;
      if(M > N) std::swap(M, N);

      using U   = std::make_unsigned_t<T>;
      auto diff = static_cast<U>(static_cast<U>(N) - static_cast<U>(M));

      // If the range spans the absolute maximum of the data type (e.g., 0 to UINT64_MAX)
      if(diff == std::numeric_limits<U>::max())
      {
        return static_cast<T>(next_random());
      }

      auto          range       = static_cast<U>(diff + 1);
      std::uint64_t r_max       = std::numeric_limits<std::uint64_t>::max();
      std::uint64_t bucket_size = r_max / range;
      std::uint64_t limit       = bucket_size * range;

      std::uint64_t r;
      do
      {
        r = next_random();
      } while(r >= limit);

      return static_cast<T>(M + static_cast<T>(r / bucket_size));
    }

    inline bool roll(bool M, bool N)
    {
      if(M == N) return M;
      return (next_random() & 1U) != 0U;
    }

    // High-Resolution Float Roll
    // Uses full 64-bit precision to avoid quantization errors (step artifacts)
    template<std::floating_point T> T roll(T M, T N)
    {
      if(M == N) return M;
      if(M > N) std::swap(M, N);

      // Normalize exactly to [0, 1] based on full 64-bit precision
      T uniform_01 =
      static_cast<T>(next_random()) / static_cast<T>(std::numeric_limits<std::uint64_t>::max());

      // Use proportional interpolation to avoid N - M overflow
      // (e.g., when N = numeric_limits::max and M = numeric_limits::lowest)
      return (T(1.0) - uniform_01) * M + uniform_01 * N;
    }

    template<std::integral T> T roll_random(T mini, T maxi)
    {
      return _::roll(mini, maxi);
    }

    // The floor a log-uniform roll starts from, for a range entirely above zero. It only moves when
    // mini is the placeholder rather than a bound the caller wrote: smvlp is what the zero-crossing
    // branch recurses with, and what an explicit 0 becomes. Rolling from there up to 1 would
    // practically never come near 1, hence the lift. A bound the caller asked for is the range they
    // want tested, so it stays.
    template<std::floating_point T> T rolling_floor(T mini, T maxi)
    {
      constexpr T smvlp = std::numeric_limits<T>::min();
      constexpr T eps   = std::numeric_limits<T>::epsilon();

      if(mini != smvlp) return mini;
      if(maxi == 1) return eps;
      if(maxi > 1) return max(T(1) / _::sqrt(maxi), mini);
      return mini;
    }

    // Floating point complex logic (Logarithmic distribution)
    template<std::floating_point T> T roll_random(T mini, T maxi)
    {
      constexpr T smvlp     = std::numeric_limits<T>::min();
      constexpr T valmax    = std::numeric_limits<T>::max();
      constexpr T quiet_nan = std::numeric_limits<T>::quiet_NaN();

      // Degenerate range: the only value in [mini,maxi] is mini itself
      if(mini == maxi) return mini;

      // Sanitize 0
      if(mini == 0) mini = smvlp;
      if(maxi == 0) maxi = -smvlp;

      // Fix Infinite inputs (Prevent NaN propagation)
      if(_::is_inf(mini) && mini < 0) mini = -valmax;
      if(_::is_inf(maxi) && maxi > 0) maxi = valmax;

      // Handle Zero-Crossing Ranges [-A, +B]
      if(mini < 0 && maxi > 0)
      {
        // Weight probability by magnitude
        if(_::roll(mini, maxi) > 0) return roll_random(smvlp, maxi);
        else return -roll_random(smvlp, -mini);
      }

      T value = {};

      // Handle Single-Sided Ranges
      if(mini > 0)
      {
        mini      = rolling_floor(mini, maxi);

        T log_min = _::log10(mini);
        T log_max = _::log10(maxi);

        // Roll in log-space
        T log_val = _::roll(log_min, log_max);
        value     = _::exp10(log_val);
      }
      else if(maxi < 0)
      {
        // Mirrored: the same floor, applied to the magnitudes.
        maxi      = -rolling_floor(-maxi, -mini);

        T log_min = _::log10(-maxi);
        T log_max = _::log10(-mini);

        T log_val = _::roll(log_min, log_max);
        value     = -_::exp10(log_val);
      }
      else
      {
        return quiet_nan;
      }

      return min(max(value, mini), maxi);
    }
  }

  //====================================================================================================================
  /**
    @defgroup tts_set_random_seed tts::set_random_seed
    @ingroup tools-random
    @brief Sets the seed for the internal PRNG to guarantee reproducibility.
  **/
  //====================================================================================================================
  /**
    @ingroup tts_set_random_seed
    @public

    @param seed The 64-bit seed value to initialize the generator state.
  **/
  //====================================================================================================================
  inline void set_random_seed(std::uint64_t seed)
  {
    _::prng_state = seed;
  }

  //====================================================================================================================
  /**
    @defgroup tts_random_value tts::random_value
    @ingroup tools-random
    @brief Generates a random value between two bounds.
  **/
  //====================================================================================================================
  /**
    @ingroup tts_random_value
    @public

    The bounds are given in increasing order, and equal bounds give `mini`. The value is drawn
    uniformly with both bounds included for an integral type, and log-uniformly for a
    floating-point type, from the generator of the run, whose seed tts::set_random_seed and
    `--seed` set.

    A floating-point value is never 0 unless both bounds are 0, and subnormal only when a bound is
    subnormal:

    - A bound of 0 gives values of the sign of the other bound.
    - An infinite bound stands for the largest finite value of its sign.
    - Over a range that contains 0, the value is positive with the probability
      `maxi / (maxi - mini)`, and its magnitude is drawn log-uniformly up to the bound of its sign.
    - Up to a bound `b`, from 0 or across 0, the magnitude is at least the smallest positive normal
      value when `|b| < 1`, `std::numeric_limits<T>::epsilon()` when `|b| = 1`, and
      \f$1/\sqrt{|b|}\f$ when `|b| > 1`.

    @groupheader{Example}
    @snippet doc/random.cpp snippet

    @param mini Lower bound for the random value generation.
    @param maxi Upper bound for the random value generation.
    @return A random value of type `T` between `mini` and `maxi`.

    @see tts::randoms
  **/
  //====================================================================================================================
  template<typename T> T random_value(T mini, T maxi)
  {
    return _::roll_random(mini, maxi);
  }
}
