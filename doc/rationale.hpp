#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  rationale  Rationale
//!
//! @tableofcontents
//!
//! @section ulp Precision testing
//!
//! Floating-point arithmetic rounds the result of every operation to a representable value, so two
//! computations of the same quantity often differ in their last bits. A test of a computed result
//! compares it with a reference within a tolerance, and that tolerance is expressed in a unit.
//!
//! Goldberg's [paper](http://docs.oracle.com/cd/E19957-01/806-3568/ncg_goldberg.html) covers
//! floating-point arithmetic, and the [Floating-Point Guide](http://floating-point-gui.de/) is a
//! shorter introduction.
//!
//! @subsection ulp-metric Precision metric
//!
//! Two computed floating-point values are rarely strictly equal. An absolute difference under a
//! fixed threshold depends on the magnitude of the values: any two values of magnitude below half
//! the threshold pass, and two neighboring values whose gap exceeds the threshold fail.
//!
//! A difference in representable values is counted in units in the last place (ulps) instead.
//! The ulp of a finite nonzero value \f$x\f$ is the gap between \f$|x|\f$ and the next
//! representable value above \f$|x|\f$. The gap is constant between two consecutive powers of two,
//! and doubles at each power of two.
//!
//! The machine epsilon \f$\epsilon\f$ is the gap between 1 and the next representable value, the
//! value of `std::numeric_limits<T>::epsilon()`: \f$2^{-23}\f$ for `float` and \f$2^{-52}\f$ for
//! `double`. The values 1 and \f$1 + \epsilon\f$ differ in the last bit of their significand only.
//!
//! For a normal value \f$x > 0\f$ below the largest finite value, the gap between \f$x\f$ and its
//! successor is \f$2^E \times \epsilon\f$, with \f$E = \lfloor \log_2 x \rfloor\f$. The gap between
//! two neighboring subnormal values is the smallest subnormal value, \f$2^{-149}\f$ for `float` and
//! \f$2^{-1074}\f$ for `double`.
//!
//! These basic operations are correctly rounded under IEEE 754:
//!
//! - the four arithmetic operations,
//! - the square root,
//! - the fused multiply-add.
//!
//! Under round to nearest, the result of a basic operation is within half a gap of the exact
//! result. This error is written 0.5 ulp. A faithfully rounded result is one of the two values
//! around the exact result, and thus within one gap of it. The accuracy target of a numerical
//! library is an error between half a gap and one gap for the functions that several operations
//! compute, such as the transcendental functions.
//!
//! @subsection ulp-computing ULP distance
//!
//! tts::ulp_check measures in steps the distance between two values of the same type, either two
//! integers or two values of `float` or `double`. A step goes from a value to the next one in the
//! increasing order of the values of the type, which is the order of tts::enumeration.
//!
//! The distance is half the number of steps, so its unit is two gaps. This unit is written ULP, in
//! capitals, in the documentation of **TTS**: two neighbors are 1 ulp and 0.5 ULP apart.
//!
//! A bound of \f$N\f$ passes at most \f$\lfloor 2N \rfloor\f$ steps, so the bounds 0.5 and 0.75
//! give the same check, and a bound below 0.5 passes equal values alone.
//!
//! Against a correctly rounded reference:
//!
//! - a correctly rounded result is 0 ULP away, so a correctly rounded function takes a bound of 0.
//! - a faithfully rounded result is at most 0.5 ULP away, so a function whose error stays below 1
//!   ulp takes `TTS_ULP_EQUAL(result, reference, 0.5)`.
//! - a bound of 0.5 also passes a result whose error approaches 1.5 ulp, and 2.5 ulp just below a
//!   power of two, since the reference lies up to half a gap from the exact result.
//!
//! Two faithfully rounded values of one exact result are at most one step apart, so a bound of 0.5
//! also applies against a faithfully rounded reference.
//!
//! The distances at the special values follow from the order and from the half step:
//!
//! - -0 comes one step before +0 in the order. That step counts between two values of opposite
//!   signs, while -0 and +0, which compare equal, are 0 ULP apart. The smallest negative and the
//!   smallest positive subnormal values are thus three steps apart (1.5 ULP), while their
//!   difference is two gaps.
//! - The smallest positive subnormal value is 1 ULP from -0 and 0.5 ULP from +0, so the distance
//!   breaks the triangle inequality.
//! - Two equal values are 0 ULP apart, and so are two NaNs.
//! - The largest finite value and the infinity of its sign are neighbors 0.5 ULP apart, so a bound
//!   of 0.5 passes the largest finite value where the reference overflows.
//! - A NaN and a value that is not NaN are infinitely far apart.
//! - Two integers \f$a\f$ and \f$b\f$ are \f$|a - b| / 2\f$ apart.
//!
//! A correctly rounded `float` lies within half a gap of `float` from the `double` value \f$d\f$ it
//! comes from. Its `double` conversion is, from \f$d\f$:
//!
//! - up to \f$2^{27}\f$ ULP (about \f$1.3 \times 10^8\f$) when the `float` is normal, since half a
//!   gap of `float` spans \f$2^{28}\f$ gaps of `double`,
//! - up to about \f$2^{51}\f$ ULP when the `float` is subnormal,
//! - up to about \f$2^{61}\f$ ULP when \f$d\f$ underflows to zero or overflows to infinity.
//!
//! The `double` conversion of the `float` nearest to \f$\pi\f$ is 98429300 ULP (about
//! \f$2^{26.55}\f$) from the `double` nearest to \f$\pi\f$.
//!
//! @ref TTS_CASE defines a test case, and @ref TTS_MAIN defines the `main` that runs it.
//! tts::ulp_check gives these distances on `float` values, and on the conversion of \f$\pi\f$:
//!
//! @snippet doc/ulp_distance.cpp snippet
//!
//! @section ulp-testing Choice of a precision check
//!
//! The check of a floating-point result depends on how the result is computed:
//!
//! - A value equal by design, such as the result of a function that builds a floating-point value
//!   bitwise, takes @ref TTS_EQUAL.
//! - A value computed by several floating-point operations takes @ref TTS_ULP_EQUAL, whose bound is
//!   the largest distance the implementation gives. A numerical analysis of the function or a
//!   measurement gives that distance, and the check passes up to it.
//! - A function compared with a reference function over a range of inputs takes @ref
//!   TTS_ULP_RANGE_CHECK, which reports how many inputs fall at each distance.
//! - A value whose error has a bound independent of the architecture and of the magnitude of the
//!   value takes @ref TTS_ABSOLUTE_EQUAL, and @ref TTS_RELATIVE_EQUAL when the bound grows with the
//!   magnitude.
//!
//! A distance of hundreds of ULP is the accuracy of some classical algorithms, whose results remain
//! usable.
//==================================================================================================
