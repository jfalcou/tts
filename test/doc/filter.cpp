//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! [snippet]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

template<typename T> struct small_type : std::bool_constant<(sizeof(T) < 4)>
{
};

TTS_CASE_TPL("tts::filter keeps the types of a list that satisfy a predicate",
             tts::filter<small_type, tts::arithmetic_types>::types_list)
<typename T>(tts::type<T>)
{
  TTS_LESS(sizeof(T), 4UL);
};
//! [snippet]
