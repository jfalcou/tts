//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

//! [real_types]
TTS_CASE_TPL("1 / 2 equals 0.5 in each type of tts::real_types", tts::real_types)
<typename T>(tts::type<T>)
{
  TTS_EQUAL(T {1} / T {2}, static_cast<T>(0.5));
};
//! [real_types]

//! [int_types]
TTS_CASE_TPL("-1 is less than 0 in each type of tts::int_types", tts::int_types)
<typename T>(tts::type<T>)
{
  TTS_LESS(T {-1}, T {0});
};
//! [int_types]

//! [uint_types]
TTS_CASE_TPL("-1 converted to each type of tts::uint_types is greater than 0", tts::uint_types)
<typename T>(tts::type<T>)
{
  TTS_GREATER(static_cast<T>(-1), T {0});
};
//! [uint_types]

//! [integral_types]
TTS_CASE_TPL("7 / 2 equals 3 in each type of tts::integral_types", tts::integral_types)
<typename T>(tts::type<T>)
{
  TTS_EQUAL(T {7} / T {2}, T {3});
};
//! [integral_types]

//! [signed_types]
TTS_CASE_TPL("-1 is less than 0 in each type of tts::signed_types", tts::signed_types)
<typename T>(tts::type<T>)
{
  TTS_LESS(T {-1}, T {0});
};
//! [signed_types]

//! [arithmetic_types]
TTS_CASE_TPL("2 + 2 equals 4 in each type of tts::arithmetic_types", tts::arithmetic_types)
<typename T>(tts::type<T>)
{
  TTS_EQUAL(T {2} + T {2}, T {4});
};
//! [arithmetic_types]
