//======================================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once
#include <tts/tools/bitcast.hpp>
#include <limits>
#include <tts/engine/math.hpp>
#include <tts/tools/comparators.hpp>

namespace tts::_
{
  inline long double steps(long double a, long double b)
  {
    using limits = std::numeric_limits<long double>;

    auto place   = [](long double x, int& binade)
    {
      int         exponent    = limits::max_exponent + 1;
      long double significand = x < 0 ? -1 / limits::epsilon() : 1 / limits::epsilon();

      if(!is_inf(x))
      {
        frexp(x, &exponent);
        exponent    = x == 0 ? limits::min_exponent : max(exponent, limits::min_exponent);
        significand = ldexp(x, limits::digits - exponent);
      }

      binade = exponent - limits::min_exponent;
      if(x < 0) binade = -binade;
      return significand;
    };

    int         binade_a      = 0;
    int         binade_b      = 0;
    long double significand_a = place(a, binade_a);
    long double significand_b = place(b, binade_b);
    auto        binades       = static_cast<long double>(binade_a - binade_b);

    return abs(binades / limits::epsilon() + (significand_a - significand_b));
  }

  //====================================================================================================================
  // How TTS measures a distance when nothing more specific is known. Pulled into a base so that a
  // specialization of tts::precision only has to redefine what it actually changes.
  //====================================================================================================================
  template<typename T> struct builtin_precision
  {
    static double absolute(T const& a, T const& b)
    {
      static_assert(
      !requires { absolute_distance(a, b); },
      "[TTS] tts::absolute_distance is no longer a customization point. "
      "Specialize tts::precision<T>::absolute instead.");

      if constexpr(std::is_same_v<T, bool>) return a == b ? 0. : 1.;
      else if constexpr(std::is_floating_point_v<T>)
      {
        if((a == b) || (is_nan(a) && is_nan(b))) return 0.;
        if(is_inf(a) || is_inf(b) || is_nan(a) || is_nan(b))
          return std::numeric_limits<double>::infinity();
        return abs(a - b);
      }
      else if constexpr(std::is_integral_v<T>)
        return builtin_precision<double>::absolute(static_cast<double>(a), static_cast<double>(b));
      else
      {
        static_assert(
        std::is_floating_point_v<T> || std::is_integral_v<T>,
        "[TTS] TTS_ABSOLUTE_EQUAL requires integral or floating points data to compare. "
        "Did you mean to use TTS_ALL_ABSOLUTE_EQUAL or to specialize "
        "tts::precision<T>::absolute ?");
        return 0.;
      }
    }

    static double relative(T const& a, T const& b)
    {
      static_assert(
      !requires { relative_distance(a, b); },
      "[TTS] tts::relative_distance is no longer a customization point. "
      "Specialize tts::precision<T>::relative instead.");

      if constexpr(std::is_same_v<T, bool>) return a == b ? 0. : 1.;
      else if constexpr(std::is_floating_point_v<T>)
      {
        if((a == b) || (is_nan(a) && is_nan(b))) return 0.;
        if(is_inf(a) || is_inf(b) || is_nan(a) || is_nan(b))
          return std::numeric_limits<double>::infinity();
        return abs(a - b) / max(T(1), max(abs(a), abs(b)));
      }
      else if constexpr(std::is_integral_v<T>)
        return builtin_precision<double>::relative(static_cast<double>(a), static_cast<double>(b));
      else
      {
        static_assert(
        std::is_floating_point_v<T> || std::is_integral_v<T>,
        "[TTS] TTS_RELATIVE_EQUAL requires integral or floating points data to compare. "
        "Did you mean to use TTS_ALL_RELATIVE_EQUAL or to specialize "
        "tts::precision<T>::relative ?");
        return 0.;
      }
    }

    static double ulp(T const& a, T const& b)
    {
      static_assert(
      !requires { ulp_distance(a, b); },
      "[TTS] tts::ulp_distance is no longer a customization point. "
      "Specialize tts::precision<T>::ulp instead.");

      if constexpr(std::is_same_v<T, bool>)
        return a == b ? 0. : std::numeric_limits<double>::infinity();
      else if constexpr(std::is_floating_point_v<T>)
      {
        using ui_t = std::conditional_t<std::is_same_v<T, float>, std::uint32_t, std::uint64_t>;
        if((a == b) || (is_nan(a) && is_nan(b))) return 0.;
        else if(is_unordered(a, b)) return std::numeric_limits<double>::infinity();
        else if constexpr(std::is_same_v<T, long double>)
          return static_cast<double>(steps(a, b) + (signbit(a) != signbit(b) ? 1 : 0)) / 2.;
        else
        {
          auto aa = bitinteger(a);
          auto bb = bitinteger(b);
          auto z  = static_cast<ui_t>(a < b ? bb - aa : aa - bb);
          if(signbit(a) != signbit(b)) ++z;
          return static_cast<double>(z) / 2.;
        }
      }
      else if constexpr(std::is_integral_v<T>)
      {
        using u_t = typename std::make_unsigned<T>::type;
        auto ua   = static_cast<u_t>(a);
        auto ub   = static_cast<u_t>(b);
        return static_cast<double>(static_cast<u_t>((a < b) ? (ub - ua) : (ua - ub))) / 2.;
      }
      else
      {
        static_assert(std::is_floating_point_v<T> || std::is_integral_v<T>,
                      "[TTS] TTS_ULP_EQUAL requires integral or floating points data to compare. "
                      "Did you mean to use TTS_ALL_ULP_EQUAL or to specialize "
                      "tts::precision<T>::ulp ?");
        return 0.;
      }
    }

    static bool ieee(T const& a, T const& b)
    {
      static_assert(
      !requires { ieee_equal(a, b); },
      "[TTS] tts::ieee_equal is no longer a customization point. "
      "Specialize tts::precision<T>::ieee instead.");

      if constexpr(std::is_floating_point_v<T>) return (a == b) || (is_nan(a) && is_nan(b));
      else return eq(a, b);
    }
  };
}

namespace tts
{
  //====================================================================================================================
  /**
    @defgroup tools-precision Precision Utilities
    @brief Distances between two values, and the customization points of the precision checks
    @{
  **/
  //====================================================================================================================

  //====================================================================================================================
  /*!
    @ingroup tools-precision
    @brief Customization point of the distances and of the IEEE comparison of a type `T`

    A specialization defines the static members `ulp`, `relative`, and `absolute`, which return
    the distance between two values of `T` as a `double`, and `ieee`, which returns whether they
    are equal or both NaN. A member left out keeps its default, and a member that does not accept
    two values of `T` is a compilation error.

    A specialization for a compound type measures its elements with tts::ulp_check,
    tts::relative_check, tts::absolute_check, and tts::ieee_check. These functions use the
    specialization of the element type when it has one, and the default otherwise.

    An overload of the free functions `ulp_distance`, `relative_distance`, `absolute_distance`, or
    `ieee_equal` is a compilation error where a check would call it.
  **/
  //====================================================================================================================
  template<typename T> struct precision
  {
  };

  namespace _
  {
    template<typename T> inline double dispatch_absolute(T const& a, T const& b)
    {
      if constexpr(requires { precision<T>::absolute(a, b); }) return precision<T>::absolute(a, b);
      else
      {
        static_assert(
        !requires { precision<T>::absolute; },
        "[TTS] tts::precision<T>::absolute does not accept the two operands.");
        return builtin_precision<T>::absolute(a, b);
      }
    }

    template<typename T> inline double dispatch_relative(T const& a, T const& b)
    {
      if constexpr(requires { precision<T>::relative(a, b); }) return precision<T>::relative(a, b);
      else
      {
        static_assert(
        !requires { precision<T>::relative; },
        "[TTS] tts::precision<T>::relative does not accept the two operands.");
        return builtin_precision<T>::relative(a, b);
      }
    }

    template<typename T> inline double dispatch_ulp(T const& a, T const& b)
    {
      if constexpr(requires { precision<T>::ulp(a, b); }) return precision<T>::ulp(a, b);
      else
      {
        static_assert(
        !requires { precision<T>::ulp; },
        "[TTS] tts::precision<T>::ulp does not accept the two operands.");
        return builtin_precision<T>::ulp(a, b);
      }
    }

    template<typename T> inline bool dispatch_ieee(T const& a, T const& b)
    {
      if constexpr(requires { precision<T>::ieee(a, b); }) return precision<T>::ieee(a, b);
      else
      {
        static_assert(
        !requires { precision<T>::ieee; },
        "[TTS] tts::precision<T>::ieee does not accept the two operands.");
        return builtin_precision<T>::ieee(a, b);
      }
    }

    // A finite relative tolerance of one or more accepts any error up to the value itself, which
    // is never what a test means: it is a percentage left over from TTS 3, where the distance was
    // reported as one. An infinite tolerance is deliberate, it accepts the nan and infinity
    // cases. Only the native floating point path can say so; a precision specialisation of its
    // own has its own unit.
    template<typename T>
    concept native_precision = !requires { precision<T>::relative; };

    template<typename T, typename N> constexpr bool reads_as_percent(N const& n)
    {
      using type = std::remove_cvref_t<T>;
      if constexpr(native_precision<type> && std::is_arithmetic_v<type> &&
                   !std::is_same_v<type, bool>)
        return n >= 1 && n != std::numeric_limits<N>::infinity();
      else return false;
    }
  }

  //====================================================================================================================
  /**
    @defgroup tts_absolute_check tts::absolute_check
    @ingroup tools-precision
    @brief Computes the absolute distance between two values
  **/
  //====================================================================================================================
  /*!
    @ingroup tts_absolute_check
    @public

    Returns `abs(a - b)`, through the `absolute` member of tts::precision when `T` specializes it.
    Two equal values or two NaNs are 0 apart, and any other pair with a NaN or an infinity is
    infinitely far apart.

    `a` and `b` must be of the same type, or the call does not compile.

    @ref TTS_ABSOLUTE_EQUAL calls this function, and a specialization of tts::precision for a
    compound type calls it on the elements (see @ref customize-precision).

    @param  a Value to compare
    @param  b Value to compare
    @return The absolute distance between `a` and `b`
  **/
  //====================================================================================================================
  template<typename T, typename U> inline double absolute_check(T const& a, U const& b)
  {
    static_assert(std::is_same_v<T, U>,
                  "[TTS] TTS_ABSOLUTE_EQUAL and tts::absolute_check need both operands to have "
                  "the same type. Comparing through their common type would express the distance "
                  "in the unit of the promoted type, which is not the one being tested. Convert "
                  "the expected value at the call site instead.");
    if constexpr(std::is_same_v<T, U>) return _::dispatch_absolute(a, b);
    else return 0.;
  }

  //====================================================================================================================
  /**
    @defgroup tts_relative_check tts::relative_check
    @ingroup tools-precision
    @brief Computes the relative distance between two values
  **/
  //====================================================================================================================
  /*!
    @ingroup tts_relative_check
    @public

    Returns `abs(a - b) / max(1, abs(a), abs(b))`, through the `relative` member of tts::precision
    when `T` specializes it. Two equal values or two NaNs are 0 apart, and any other pair with a
    NaN or an infinity is infinitely far apart.

    `a` and `b` must be of the same type, or the call does not compile.

    @ref TTS_RELATIVE_EQUAL calls this function, and a specialization of tts::precision for a
    compound type calls it on the elements (see @ref customize-precision).

    @param  a Value to compare
    @param  b Value to compare
    @return The relative distance between `a` and `b`
  **/
  //====================================================================================================================
  template<typename T, typename U> inline double relative_check(T const& a, U const& b)
  {
    static_assert(std::is_same_v<T, U>,
                  "[TTS] TTS_RELATIVE_EQUAL and tts::relative_check need both operands to have "
                  "the same type. Comparing through their common type would express the distance "
                  "in the unit of the promoted type, which is not the one being tested. Convert "
                  "the expected value at the call site instead.");
    if constexpr(std::is_same_v<T, U>) return _::dispatch_relative(a, b);
    else return 0.;
  }

  //====================================================================================================================
  /**
    @defgroup tts_ulp_check tts::ulp_check
    @ingroup tools-precision
    @brief Computes the distance in ULP between two values
  **/
  //====================================================================================================================
  /*!
    @ingroup tts_ulp_check
    @public

    Returns the [ULP distance](rationale.html#ulp-computing) between `a` and `b`, through the `ulp`
    member of tts::precision when `T` specializes it. The distance is half the number of steps from
    `a` to `b` in the increasing order of the values of `T`: two neighboring values are 0.5 apart,
    two integers \f$|a - b| / 2\f$ apart, and -0 and +0 are 0 apart.

    `a` and `b` must be of the same type, or the call does not compile.

    @ref TTS_ULP_EQUAL calls this function, and a specialization of tts::precision for a compound
    type calls it on the elements (see @ref customize-precision).

    @param  a Value to compare
    @param  b Value to compare
    @return The distance between `a` and `b`, in ULP
  **/
  //====================================================================================================================
  template<typename T, typename U> inline double ulp_check(T const& a, U const& b)
  {
    static_assert(std::is_same_v<T, U>,
                  "[TTS] TTS_ULP_EQUAL and tts::ulp_check need both operands to have the same "
                  "type. Comparing through their common type would express the distance in the "
                  "unit of the promoted type, which is not the one being tested. Convert the "
                  "expected value at the call site instead.");
    if constexpr(std::is_same_v<T, U>) return _::dispatch_ulp(a, b);
    else return 0.;
  }

  //====================================================================================================================
  /**
    @defgroup tts_ieee_check tts::ieee_check
    @ingroup tools-precision
    @brief Checks that two values are equal or both NaN
  **/
  //====================================================================================================================
  /*!
    @ingroup tts_ieee_check
    @public

    Returns `a == b` or whether both are NaN, through the `ieee` member of tts::precision when `a`
    and `b` have the same type `T` and `T` specializes it.

    @ref TTS_IEEE_EQUAL calls this function, and a specialization of tts::precision for a compound
    type calls it on the elements (see @ref customize-precision).

    @param  a Value to compare
    @param  b Value to compare
    @return Whether `a == b`, or both are NaN
  **/
  //====================================================================================================================
  template<typename T, typename U> inline bool ieee_check(T const& a, U const& b)
  {
    // Left permissive on the pair of types, unlike the three distances: this one manufactures no
    // conversion, it ends on eq(a, b). Two different types here are the TTS_EQUAL case, not the
    // precision one, and neither of them can name a single tts::precision to answer.
    if constexpr(std::is_same_v<T, U>) return _::dispatch_ieee(a, b);
    else if constexpr(std::is_floating_point_v<T>)
      return (a == b) || (_::is_nan(a) && _::is_nan(b));
    else return _::eq(a, b);
  }
  //====================================================================================================================
  //! @}
  //====================================================================================================================
}
