//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_CUSTOM_DRIVER_FUNCTION fail_main

//! [snippet1]
#define TTS_MAIN                   // No need for main()
#include <tts/tts.hpp>

namespace sample
{
  template<typename T> struct box
  {
    T value;
  };

}

namespace tts
{
  template<typename T> struct comparison<sample::box<T>, sample::box<T>>
  {
    static bool equal(sample::box<T> const& l, sample::box<T> const& r)
    {
      return l.value == r.value;
    }
  };
}

TTS_CASE("A tts::comparison specialization defines equality for a type")
{
  sample::box<int> a {42};
  sample::box<int> b {13};

  TTS_EQUAL(a, a);
  TTS_NOT_EQUAL(a, b);
};
//! [snippet1]

#undef TTS_MAIN

//! [snippet2]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>
#include <cmath>

namespace sample
{
  template<typename T> struct absolute
  {
    T value;
  };

}

namespace tts
{
  template<typename T> struct comparison<sample::absolute<T>, sample::absolute<T>>
  {
    static bool equal(sample::absolute<T> const& l, sample::absolute<T> const& r)
    {
      return std::abs(l.value) == std::abs(r.value);
    }

    static bool less(sample::absolute<T> const& l, sample::absolute<T> const& r)
    {
      return std::abs(l.value) < std::abs(r.value);
    }
  };
}

TTS_CASE("A tts::comparison specialization defines the order on a type")
{
  sample::absolute<int> a {42};
  sample::absolute<int> b {-42};
  sample::absolute<int> c {-13};

  TTS_LESS(c, b);
  TTS_LESS_EQUAL(a, a);
  TTS_GREATER(b, c);
  TTS_GREATER_EQUAL(b, a);
};
//! [snippet2]

#undef TTS_MAIN

//! [snippet3]
#define TTS_MAIN // No need for main()
#include <tts/tts.hpp>

namespace sample
{
  // The value is the tag alone, and the storage is left out of the comparison
  struct tagged_word
  {
    std::uint8_t  tag;
    std::uint64_t storage;
  };
}

namespace tts
{
  template<> struct comparison<sample::tagged_word, sample::tagged_word>
  {
    static bool bit_equal(sample::tagged_word const& l, sample::tagged_word const& r)
    {
      return l.tag == r.tag;
    }
  };
}

TTS_CASE("A tts::comparison specialization defines bitwise equality for a type")
{
  sample::tagged_word const a {7, 0};
  sample::tagged_word const b {7, 0xDEADBEEF};
  sample::tagged_word const c {9, 0};

  TTS_BIT_EQUAL(a, b);
  TTS_BIT_NOT_EQUAL(a, c);
};
//! [snippet3]

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);
  fail_main(argc, argv);
  return ::tts::report(0, 0);
}
