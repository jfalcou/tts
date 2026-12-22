//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/concepts.hpp>
#include <tts/tools/text.hpp>

namespace tts::_
{
  template<typename T> struct typename_impl
  {
  private:
    using data_t = struct
    {
      char const* data;
      int         size;
    };
    data_t data_ = {};

  public:
    constexpr typename_impl()
    {
      data_ = typename_impl_value();
    }
    constexpr auto data() const
    {
      return data_.data;
    }
    constexpr auto size() const
    {
      return data_.size;
    }

    operator text() const // NOSONAR - implicit where a text is expected
    {
      return text("%.*s", size(), data());
    }

    friend text operator+(text const& lhs, typename_impl rhs)
    {
      return lhs + text(rhs);
    }

    friend text operator+(typename_impl lhs, text const& rhs)
    {
      return text(lhs) + rhs;
    }

    friend text operator+(char const* lhs, typename_impl rhs)
    {
      return lhs + text(rhs);
    }

    friend text operator+(typename_impl lhs, char const* rhs)
    {
      return text(lhs) + rhs;
    }

    template<_::stream OS> friend OS& operator<<(OS& os, typename_impl t)
    {
      for(int i = 0; i < t.size(); ++i)
        os << t.data()[ i ];
      return os;
    }

  private:
    //==================================================================================================================
    // constexpr C-style string queries
    //==================================================================================================================
    constexpr static int length(char const* str)
    {
      int i = 0;
      while(str[ i ] != '\0')
      {
        ++i;
      }
      return i;
    }

    constexpr static auto find(char const* str, char const* n)
    {
      auto compare = [](char const* lhs, char const* rhs, int count)
      {
        if(lhs == nullptr || rhs == nullptr)
        {
          return rhs != nullptr ? -1 : 1;
        }
        for(int i = 0; i < count; ++i)
        {
          if(lhs[ i ] != rhs[ i ])
          {
            return lhs[ i ] < rhs[ i ] ? -1 : 1;
          }
          else if(lhs[ i ] == '\0')
          {
            return 0;
          }
        }
        return 0;
      };

      auto begin = str;
      if(char c = *n++; c != '\0')
      {
        int len = length(n);
        do
        {
          char sc = {};
          do
          {
            if((sc = *str++) == '\0') return 0;
          } while(sc != c);
        } while(compare(str, n, len) != 0);
        --str;
      }

      return static_cast<int>(str - begin);
    }

    // Helper to find the last occurrence of a character
    constexpr static int find_last(char const* str, char c)
    {
      int last_pos = -1;
      for(int i = 0; str[ i ] != '\0'; ++i)
      {
        if(str[ i ] == c)
        {
          last_pos = i;
        }
      }
      return last_pos;
    }

    //==================================================================================================================
    // extract type name from easy-to-parse function
    //==================================================================================================================
    constexpr static auto typename_impl_value()
    {
      data_t that = {};

#if defined(_MSC_VER)
      that.data    = __FUNCSIG__;
      auto offset  = find(that.data, "<") + 1;
      that.size    = find(that.data, ">::typename_impl_value(") - offset;
      that.data   += offset;
#else
      that.data  = __PRETTY_FUNCTION__;
      auto i     = find(that.data, "=") + 2;
      that.size  = find_last(that.data, ']') - i;
      that.data += i;
#endif
      return that;
    }
  };
}

namespace tts
{
  //====================================================================================================================
  /**
    @defgroup tools-types Type Utilities
    @{
  **/
  //====================================================================================================================

  //====================================================================================================================
  /**
    @defgroup tts_typename_ tts::typename_
    @ingroup tools-types
    @brief Evaluates to an object containing the name of the type `T` in readable form.
  **/
  //====================================================================================================================
  /**
    @ingroup tts_typename_
    @public

    `typename_<T>` is a `constexpr` object that can be used to retrieve the name of a type `T` as a
  text-like object. It converts to tts::text and behaves as text for concatenation, streaming,
  and other operations.

    @groupheader{Example}
    @snippet doc/typename.cpp snippet1

    @tparam T Type to query.
  **/
  //====================================================================================================================
  template<typename T> inline auto constexpr typename_ = _::typename_impl<T> {};

  //====================================================================================================================
  /**
    @defgroup tts_name tts::name
    @ingroup tools-types
    @brief Returns the name of the type `T` in readable form.
  **/
  //====================================================================================================================
  /**
    @ingroup tts_name
    @public

    This function is a convenience wrapper around @ref typename_.

    @groupheader{Example}
    @snippet doc/typename.cpp snippet2

    @param t Value to retrieve the type name for.
    @return A `typename_` instance representing the name of `T` as a string-like object.
  **/
  //====================================================================================================================
  template<typename T> constexpr auto name([[maybe_unused]] T const& t)
  {
    return typename_<T>;
  }

  //====================================================================================================================
  /// @}
  //====================================================================================================================
}
