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
#include <tts/tools/preprocessor.hpp>
#include <cstdarg>

TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE

namespace tts
{
  //====================================================================================================================
  //! @ingroup tools-text
  //! @brief String type of **TTS**, built from a C string or from a format and its arguments.
  //!
  //! A `tts::text` owns a null-terminated copy of its characters.
  //!
  //! The `_txt` suffix of `tts::literals` builds a text from a string literal.
  //!
  //! @note `tts::text` storage is allocated with `malloc`, rather than by a global `operator new`
  //! that a test may replace.
  //!
  //! @groupheader{Example}
  //! @snippet doc/text.cpp snippet
  //!
  //! @see tts::as_text
  //====================================================================================================================
  struct text
  {
    //! @brief Constructs an empty text.
    text() = default;

    //! @brief Constructs a copy of the null-terminated string `ptr`, or an empty text when `ptr` is
    //!        null.
    //!
    //! @param ptr Null-terminated string, or a null pointer.
    TTS_NOINLINE explicit text(char const* ptr)
        : text()
    {
      if(ptr)
      {
        std::size_t len = strlen(ptr);
        if(len > 0)
        {
          data_ = reinterpret_cast<char*>(malloc(len + 1)); // NOSONAR
          if(data_)
          {
            size_ = len;
            memcpy(data_, ptr, size_);
            data_[ size_ ] = '\0';
          }
        }
      }
    }

    //! @brief Constructs the text that `printf` writes for `format` and its arguments.
    //!
    //! @param format Format of `printf`, as a null-terminated string.
    //! @param ...    Arguments of `format`.
    // A template, so that the constructor of a string alone is the better match for text {"abc"}.
    template<int = 0>
    TTS_NOINLINE explicit text(char const* format, ...) // NOSONAR - the arguments of printf
        : text()
    {
      va_list args;
      va_list probe;
      va_start(args, format);
      va_copy(probe, args);

      // Store result in local int to check for errors/negatives
      int len = vsnprintf(nullptr, 0, format, probe);
      va_end(probe);
      if(len > 0)
      {
        auto sz = static_cast<std::size_t>(len);
        data_   = reinterpret_cast<char*>(malloc(sz + 1)); // NOSONAR
        if(data_)
        {
          size_ = sz; // Only assign size if alloc succeeds
          vsnprintf(data_, size_ + 1, format, args);
        }
      }
      va_end(args);
    }

    //! @brief Constructs a copy of `other`.
    TTS_NOINLINE text(text const& other)
        : text()
    {
      // Strictly check for positive size and valid pointer to prevent allocation errors
      if(other.size_ > 0 && other.data_)
      {
        data_ = reinterpret_cast<char*>(malloc(other.size_ + 1)); // NOSONAR
        if(data_)
        {
          size_ = other.size_;
          memcpy(data_, other.data_, size_);
          data_[ size_ ] = '\0';
        }
      }
    }

    //! @brief Constructs a text from the characters of `other`, which becomes empty.
    text(text&& other) noexcept
        : text()
    {
      swap(other);
    }

    //! @brief Replaces the characters by a copy of those of `other`.
    TTS_NOINLINE text& operator=(text const& other)
    {
      text local(other);
      swap(local);
      return *this;
    }

    //! @brief Replaces the characters by those of `other`.
    text& operator=(text&& other) noexcept
    {
      text local(std::move(other));
      swap(local);
      return *this;
    }

    //! @brief Releases the characters.
    TTS_NOINLINE ~text()
    {
      if(data_) free(data_); // NOSONAR
    }

    //! @brief Exchanges the characters of two texts in constant time.
    void swap(text& o) noexcept
    {
      std::swap(o.data_, data_);
      std::swap(o.size_, size_);
    }

    //! @brief Appends the characters of `other`.
    TTS_NOINLINE text& operator+=(text const& other)
    {
      text local {"%.*s%.*s", size_, data(), other.size_, other.data()};
      swap(local);
      return *this;
    }

    //! @brief Appends the null-terminated string `other`, or nothing when `other` is null.
    TTS_NOINLINE text& operator+=(char const* other)
    {
      if(other)
      {
        text local {"%.*s%s", size_, data(), other};
        swap(local);
      }
      return *this;
    }

    //! @brief Returns the concatenation of the text and `other`.
    TTS_NOINLINE text operator+(text const& other) const
    {
      text local(*this);
      return local += other;
    }

    //! @brief Writes the characters of `t` to the stream `os`.
    template<_::stream OS> friend OS& operator<<(OS& os, text const& t)
    {
      if(t.data_)
      {
        for(size_t i = 0; i < t.size_; ++i)
          os << t.data_[ i ];
      }
      return os;
    }

    //! @brief Returns whether the text has no character.
    bool is_empty() const
    {
      return size_ == 0;
    }

    //! @brief Returns the number of characters, the null terminator excluded.
    size_t size() const
    {
      return size_;
    }

    //! @brief Returns a pointer to the null-terminated characters, an empty string for an empty
    //!        text.
    [[nodiscard]] char const* data() const
    {
      return data_ ? data_ : "";
    }

    //! @brief Returns a pointer to the first character.
    decltype(auto) begin() const
    {
      return data_;
    }

    //! @brief Returns a pointer to the first character.
    decltype(auto) begin()
    {
      return data_;
    }

    //! @brief Returns a pointer one past the last character.
    decltype(auto) end() const
    {
      return data_ + size_;
    }

    //! @brief Returns a pointer one past the last character.
    decltype(auto) end()
    {
      return data_ + size_;
    }

    //! @brief Returns whether `a` and `b` have the same characters.
    TTS_NOINLINE friend bool operator==(text const& a, text const& b) noexcept
    {
      if(a.size_ != b.size_) return false;
      if(a.is_empty()) return true;
      return strcmp(a.data_, b.data_) == 0;
    }

    //! @brief Returns whether `a` has the characters of the null-terminated string `b`.
    TTS_NOINLINE friend bool operator==(text const& a, char const* b) noexcept
    {
      if(a.is_empty()) return b[ 0 ] == '\0';
      return strcmp(a.data_, b) == 0;
    }

    //! @brief Compares `a` and `b` in lexicographical order.
    TTS_NOINLINE friend std::strong_ordering operator<=>(text const& a, text const& b) noexcept
    {
      if(a.is_empty() && b.is_empty()) return std::strong_ordering::equal;
      if(a.is_empty()) return std::strong_ordering::less;
      if(b.is_empty()) return std::strong_ordering::greater;

      size_t const size = a.size_ < b.size_ ? a.size_ : b.size_;
      int const    cmp  = strncmp(a.data_, b.data_, size);

      if(cmp != 0) return cmp <=> 0;
      return a.size_ <=> b.size_;
    }

    //! @brief Compares `a` and the string literal `b` in lexicographical order.
    template<std::size_t N> friend auto operator<=>(text const& a, char const (&b)[ N ]) noexcept
    {
      return a <=> text {b};
    }

  private:
    char*  data_ = nullptr;
    size_t size_ = 0;
  };

  //! @relatesalso text
  //! @brief Returns the concatenation of `lhs` and the null-terminated string `rhs`.
  TTS_NOINLINE inline text operator+(text const& lhs, char const* rhs)
  {
    text that(lhs);
    return that += rhs;
  }

  //! @relatesalso text
  //! @brief Returns the concatenation of the null-terminated string `lhs` and `rhs`.
  TTS_NOINLINE inline text operator+(char const* lhs, text const& rhs)
  {
    text that(lhs);
    return that += rhs;
  }

  inline namespace literals
  {
    //! @relatesalso tts::text
    //! @brief Returns the text of the `sz` characters of the string literal `ptr`.
    inline auto operator""_txt(char const* ptr, std::size_t sz)
    {
      return text("%.*s", sz, ptr);
    }
  }
}

TTS_DISABLE_WARNING_POP
