//======================================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/text.hpp>
#include <tts/tools/options.hpp>
#include <tts/tools/source_location.hpp>
#include <tts/tools/types.hpp>

namespace tts
{
  //====================================================================================================================
  //! @defgroup tools-text Text Utilities
  //! @brief Functions and types that turn a value into the text of a report.
  //! @{
  //====================================================================================================================

  //====================================================================================================================
  //! @defgroup tts_as_text tts::as_text
  //! @ingroup tools-text
  //! @brief Converts a value to the tts::text a report prints for it.
  //====================================================================================================================
  //! @ingroup tts_as_text
  //! @public
  //!
  //! The text of a value comes from the first row of the table that matches its type.
  //!
  //! | Type | Text |
  //! |------|------|
  //! | `bool` | `true` or `false` |
  //! | `std::nullptr_t` | `nullptr` |
  //! | character array | its characters |
  //! | `tts::text` | its characters |
  //! | type with a specialization of tts::display | the text its `render` returns |
  //! | floating-point type | at most 17 significant digits, as `%.17g` in `printf` |
  //! | integer type | its decimal digits |
  //! | string type, such as `std::string_view` | its characters between single quotes |
  //! | `std::optional<T>` | `optional<T>{v}` for a value `v`, `optional<T>{}` when empty |
  //! | pointer | its address and its type |
  //! | sequence | its elements between braces, as in `{ 1 2 3 }` |
  //! | any other type | its name and its bytes in memory order, in hexadecimal |
  //!
  //! The options of the [command line](@ref cli) change the text of a number:
  //!
  //! - `--%precision=N` sets the digits of a floating-point value:
  //!   - its significant digits by default, 17 without the option.
  //!   - its digits after the point under `--scientific`, 16 without the option.
  //!   - its hexadecimal digits after the point under `--hex`, without the option those of the
  //!     fraction of its type, 13 for a `double` and 6 for a `float`.
  //! - `--hex` prints an integer as hexadecimal digits without prefix, and a floating-point value
  //!   as `%#.*A` in `printf`.
  //! - `--scientific` prints a floating-point value as `%.*E` in `printf`, with 16 digits after the
  //!   point by default, even under `--hex`.
  //!
  //! @param e Value to convert.
  //! @return The text of `e`.
  //!
  //! @groupheader{Example}
  //! @snippet doc/as_text.cpp snippet
  //!
  //! @see tts::display
  //! @see tts::text
  //====================================================================================================================
  // Declared before the base because the base recurses through it: the elements of a sequence
  // are rendered by as_text, and for a scalar element ADL alone would find nothing.
  template<typename T> text as_text(T const& e);

  namespace _
  {
    //==================================================================================================================
    // How TTS renders a value when nothing more specific is known. Pulled into a base so that a
    // specialization of tts::display only has to say what it changes.
    //==================================================================================================================
    template<typename T> struct builtin_display
    {
      static text render(T const& e)
      {
        static_assert(
        !requires { to_text(e); },
        "[TTS] tts::to_text is no longer a customization point. "
        "Specialize tts::display<T>::render instead.");

        if constexpr(std::floating_point<T>) return floating(e);
        else if constexpr(std::integral<T>) return integral(e);
        else if constexpr(_::string<T>)
          return text("'%.*s'", static_cast<int>(e.size()), e.data() ? e.data() : "");
        else if constexpr(_::optional<T>) return optional(e);
        else if constexpr(std::is_pointer_v<T>) return pointer(e);
        else if constexpr(_::sequence<T>) return sequence(e);
        else return bytes(e);
      }

    private:
      TTS_NOINLINE static text floating(T const& e)
      {
        bool           hexmode   = ::tts::arguments()("-x", "--hex");
        bool           scimode   = ::tts::arguments()("-s", "--scientific");
        int            digits    = hexmode ? (std::numeric_limits<T>::digits + 2) / 4 : 17;
        auto           precision = ::tts::arguments().value(scimode ? 16 : digits, "--precision");

        constexpr bool extended  = sizeof(T) > sizeof(double);
        auto           v = static_cast<std::conditional_t<extended, long double, double>>(e);

        if(scimode) return text(extended ? "%.*LE" : "%.*E", precision, v);
        else if(hexmode) return text(extended ? "%#.*LA" : "%#.*A", precision, v);
        else return text(extended ? "%.*Lg" : "%.*g", precision, v);
      }

      TTS_NOINLINE static text integral(T const& e)
      {
        constexpr bool wide = sizeof(T) > sizeof(int);
        using signed_t      = std::conditional_t<wide, long long, int>;
        using unsigned_t    = std::make_unsigned_t<signed_t>;

        if(::tts::arguments()("-x", "--hex"))
          return text(wide ? "%llX" : "%X", static_cast<unsigned_t>(e));
        else if constexpr(std::is_signed_v<T>)
          return text(wide ? "%lld" : "%d", static_cast<signed_t>(e));
        else return text(wide ? "%llu" : "%u", static_cast<unsigned_t>(e));
      }

      TTS_NOINLINE static text optional(T const& e)
      {
        // Safe access to type name
        text type_desc = typename_<typename T::value_type>;
        text base {"optional<%s>", type_desc.data() ? type_desc.data() : "unknown"};

        if(e.has_value())
        {
          auto val_desc = as_text(e.value());
          return base + text("{%s}", val_desc.data() ? val_desc.data() : "?");
        }
        else return base + "{}";
      }

      TTS_NOINLINE static text pointer(T const& e)
      {
        text type_desc = typename_<T>;
        return text("%p (%s)", (void*)(e), type_desc.data() ? type_desc.data() : "unknown");
      }

      TTS_NOINLINE static text sequence(T const& e)
      {
        text that("{ ");
        for(auto const& v: e)
          that += as_text(v) + " ";
        that += "}";
        return that;
      }

      TTS_NOINLINE static text bytes(T const& e)
      {
        // Display accessible bytes
        auto const* raw = reinterpret_cast<std::byte const*>(&e);
        text        txt_bytes("[ ");
        for(std::size_t i = 0; i < sizeof(e); ++i)
          txt_bytes += text("%2.2X", std::to_integer<unsigned>(raw[ i ])) + " ";
        txt_bytes      += "]";

        text type_desc  = typename_<T>;
        return text("%s: %s",
                    type_desc.data() ? type_desc.data() : "unknown",
                    txt_bytes.data() ? txt_bytes.data() : "[]");
      }
    };
  }

  //====================================================================================================================
  //! @brief Customization point that sets the text of a value of type T in a report.
  //!
  //! A specialization defines `static tts::text render(T const&)`, which tts::as_text calls for
  //! every value of type `T`, the operands of a failed check included. A specialization for
  //! `bool`, `std::nullptr_t`, or a character array is never called, since tts::as_text gives these
  //! types a fixed text. A type without a specialization keeps the text tts::as_text gives it. A
  //! specialization whose `render` does not accept a `T` fails to compile.
  //!
  //! A `render` that builds its text from tts::as_text follows the options of the
  //! [command line](@ref cli) on numbers. The check of the example fails, and its report prints
  //! both payloads through the specialization.
  //!
  //! @tparam T Type whose text the specialization sets.
  //!
  //! @groupheader{Example}
  //! @snippet doc/custom-display.cpp snippet1
  //!
  //! @see tts::as_text
  //====================================================================================================================
  template<typename T> struct display
  {
  };

  //====================================================================================================================
  // TTS renders its own types through its own trait. They used to carry a hidden friend to_text,
  // which was the customization point being removed, so they answer here like anyone else would.
  //====================================================================================================================
  template<> struct display<text>
  {
    static text render(text const& t)
    {
      return t;
    }
  };

  template<typename T> struct display<type<T>>
  {
    static text render(type<T> const&)
    {
      return typename_<T>;
    }
  };

  template<typename T> struct display<_::typename_impl<T>>
  {
    static text render(_::typename_impl<T> const& t)
    {
      return text("%.*s", t.size(), t.data());
    }
  };

  template<> struct display<_::source_location>
  {
    static text render(_::source_location const& s)
    {
      return text(s.data());
    }
  };
}

namespace tts::_
{
  template<typename T>
  concept described = requires(T const& e) { display<T>::render(e); };
}

namespace tts
{

  //! @ingroup tts_as_text
  template<typename T> TTS_NOINLINE text as_text(T const& e)
  {
    if constexpr(_::described<T>) return display<T>::render(e);
    else
    {
      static_assert(
      !requires { display<T>::render; },
      "[TTS] tts::display<T>::render does not accept a value of type T.");

      return _::builtin_display<T>::render(e);
    }
  }

  //====================================================================================================================
  //! @}
  //====================================================================================================================

  template<std::size_t N> auto as_text(char const (&t)[ N ])
  {
    return text(t);
  }
  inline auto as_text(std::nullptr_t)
  {
    return text("nullptr");
  }
  inline auto as_text(bool b)
  {
    return text(b ? "true" : "false");
  }
}
