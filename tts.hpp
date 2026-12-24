//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once
namespace tts
{
}
#if defined(_MSC_VER)
#if _MSVC_LANG < 202002L
#error "TTS C++ version error: /std:c++20 or higher is missing"
#include "TTS requires C++20 or higher. Use /std:c++20 or higher to enable C++20 features."
#endif
#if defined(_MSVC_TRADITIONAL) && _MSVC_TRADITIONAL
#error "TTS preprocessor error: /Zc:preprocessor is missing"
#include "TTS requires the conforming preprocessor of MSVC. Use /Zc:preprocessor to enable it."
#endif
#else
#if __cplusplus < 202002L
#error "TTS C++ version error"
#include "TTS requires C++20 or higher. Use -std=c++20 or higher to enable C++20 features."
#endif
#endif
#include <bit>
#include <cassert>
#include <concepts>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <new>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <time.h>
#include <type_traits>
#include <utility>
#include <initializer_list>
#if defined(_OPENMP)
#include <omp.h>
#endif
#if !defined(__GNUC__) && !defined(__clang__)
#define TTS_USE_STDMATH
#include <math.h>
#endif
namespace tts::_
{
  template<typename T> using identity_t = T;
  template<typename, typename = void> extern identity_t<void (*)() noexcept> declval;
  template<typename T> extern identity_t<T && (*)() noexcept> declval<T, std::void_t<T&&>>;
}
#define TTS_MOVE(...) static_cast<std::remove_reference_t<decltype(__VA_ARGS__)>&&>(__VA_ARGS__)
#define TTS_FWD(...)  static_cast<decltype(__VA_ARGS__)&&>(__VA_ARGS__)
#if (defined(__NVCC__) || defined(__CUDACC__)) && defined(__NVCC_DIAG_PRAGMA_SUPPORT__)
#define TTS_DO_PRAGMA(X)                   _Pragma(#X)
#define TTS_DISABLE_WARNING_PUSH           TTS_DO_PRAGMA(nv_diagnostic push)
#define TTS_DISABLE_WARNING_POP            TTS_DO_PRAGMA(nv_diagnostic pop)
#define TTS_DISABLE_WARNING(warningNumber) TTS_DO_PRAGMA(nv_diag_suppress warningNumber)
#define TTS_DISABLE_WARNING_SHADOW         TTS_DISABLE_WARNING(1349)
#define TTS_DISABLE_WARNING_CRT_SECURE
#elif defined(__EDG__) || defined(__EDG_VERSION__)
#define TTS_DO_PRAGMA(X)                   _Pragma(#X)
#define TTS_DISABLE_WARNING_PUSH           TTS_DO_PRAGMA(diag_push)
#define TTS_DISABLE_WARNING_POP            TTS_DO_PRAGMA(diag_pop)
#define TTS_DISABLE_WARNING(warningNumber) TTS_DO_PRAGMA(diag_suppress warningNumber)
#define TTS_DISABLE_WARNING_SHADOW         TTS_DISABLE_WARNING(1349)
#define TTS_DISABLE_WARNING_CRT_SECURE
#elif defined(_MSC_VER)
#define TTS_DISABLE_WARNING_PUSH           __pragma(warning(push))
#define TTS_DISABLE_WARNING_POP            __pragma(warning(pop))
#define TTS_DISABLE_WARNING(warningNumber) __pragma(warning(disable : warningNumber))
#define TTS_DISABLE_WARNING_SHADOW
#define TTS_DISABLE_WARNING_CRT_SECURE __pragma(warning(disable : 4996))
#elif defined(__GNUC__) || defined(__clang__)
#define TTS_DO_PRAGMA(X)                 _Pragma(#X)
#define TTS_DISABLE_WARNING_PUSH         TTS_DO_PRAGMA(GCC diagnostic push)
#define TTS_DISABLE_WARNING_POP          TTS_DO_PRAGMA(GCC diagnostic pop)
#define TTS_DISABLE_WARNING(warningName) TTS_DO_PRAGMA(GCC diagnostic ignored #warningName)
#define TTS_DISABLE_WARNING_SHADOW       TTS_DISABLE_WARNING(-Wshadow)
#define TTS_DISABLE_WARNING_CRT_SECURE
#else
#define TTS_DISABLE_WARNING_PUSH
#define TTS_DISABLE_WARNING_POP
#define TTS_DISABLE_WARNING_SHADOW
#define TTS_DISABLE_WARNING_CRT_SECURE
#endif
#if defined(_MSC_VER)
#define TTS_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#else
#define TTS_NO_UNIQUE_ADDRESS [[no_unique_address]]
#endif
#if defined(_MSC_VER)
#define TTS_NOINLINE __declspec(noinline)
#elif defined(__NVCOMPILER)
#define TTS_NOINLINE
#else
#define TTS_NOINLINE __attribute__((noinline))
#endif
#ifndef TTS_FUNCTION
#define TTS_FUNCTION TTS_UNIQUE(tts_function)
#endif
#ifndef TTS_REGISTRATION
#define TTS_REGISTRATION TTS_UNIQUE(tts_registration)
#endif
#define TTS_UNIQUE3(ID, LINE) ID##LINE
#define TTS_UNIQUE2(ID, LINE) TTS_UNIQUE3(ID, LINE)
#define TTS_UNIQUE(ID)        TTS_UNIQUE2(ID, __COUNTER__)
#define TTS_CAT(x, y)         TTS_CAT_I(x, y)
#define TTS_CAT_I(x, y)       x##y
#define TTS_STRING(...)       TTS_STRING_((__VA_ARGS__))
#define TTS_STRING__(...)     #__VA_ARGS__
#define TTS_STRING_(TXT)      TTS_STRING__ TXT
#define TTS_COUNT(...)        TTS_COUNT_(__VA_ARGS__, 7, 6, 5, 4, 3, 2, 1, 0)
#define TTS_COUNT_(A0, A1, A2, A3, A4, A5, A6, A7, ...) A7
#define TTS_ARG0()
#define TTS_ARG1(A0)                         auto&& A0
#define TTS_ARG2(A0, A1)                     auto &&A0, auto &&A1
#define TTS_ARG3(A0, A1, A2)                 TTS_ARG2(A0, A1), auto&& A2
#define TTS_ARG4(A0, A1, A2, A3)             TTS_ARG3(A0, A1, A2), auto&& A3
#define TTS_ARG5(A0, A1, A2, A3, A4)         TTS_ARG4(A0, A1, A2, A3), auto&& A4
#define TTS_ARG6(A0, A1, A2, A3, A4, A5)     TTS_ARG5(A0, A1, A2, A3, A4), auto&& A5
#define TTS_ARG7(A0, A1, A2, A3, A4, A5, A6) TTS_ARG6(A0, A1, A2, A3, A4, A5), auto&& A6
#define TTS_ARG(...)                         TTS_CAT(TTS_ARG, TTS_COUNT(__VA_ARGS__))(__VA_ARGS__)
#define TTS_VAL(x)                           x
#define TTS_REVERSE_1(a)                     (a)
#define TTS_REVERSE_2(a, b)                  (b, a)
#define TTS_REVERSE_3(a, b, c)               (c, b, a)
#define TTS_REVERSE_4(a, b, c, d)            (d, c, b, a)
#define TTS_REVERSE_5(a, b, c, d, e)         (e, d, c, b, a)
#define TTS_REVERSE_6(a, b, c, d, e, f)      (f, e, d, c, b, a)
#define TTS_REVERSE_7(a, b, c, d, e, f, g)   (g, f, e, d, c, b, a)
#define TTS_REVERSE_IMPL(N, ...)             TTS_VAL(TTS_REVERSE_##N(__VA_ARGS__))
#define TTS_REVERSE_(N, ...)                 TTS_REVERSE_IMPL(N, __VA_ARGS__)
#define TTS_REVERSE(...)                     TTS_REVERSE_(TTS_COUNT(__VA_ARGS__), __VA_ARGS__)
#define TTS_REMOVE_PARENS(x)                 TTS_EVAL((TTS_REMOVE_PARENS_I x), x)
#define TTS_IS_PARENTHESIZED(x)              TTS_IS_PARENTHESIZED_I((TTS_REMOVE_PARENS_I x))
#define TTS_IS_PARENTHESIZED_I(test)         TTS_IS_PARENTHESIZED_II(TTS_TEST_ARITY test)
#define TTS_IS_PARENTHESIZED_II(arity)       TTS_CAT(TTS_IS_PARENTHESIZED_, arity)
#define TTS_IS_PARENTHESIZED_1               0
#define TTS_IS_PARENTHESIZED_2               1
#define TTS_REMOVE_PARENS_I(...)             1, 1
#define TTS_APPLY(macro, args)               TTS_APPLY_I(macro, args)
#define TTS_APPLY_I(macro, args)             macro args
#define TTS_EVAL_I(test, x)                  TTS_MAYBE_STRIP_PARENS(TTS_TEST_ARITY test, x)
#define TTS_EVAL(test, x)                    TTS_EVAL_I(test, x)
#define TTS_TEST_ARITY(...)                  TTS_APPLY(TTS_TEST_ARITY_I, (__VA_ARGS__, 2, 1))
#define TTS_TEST_ARITY_I(a, b, c, ...)       c
#define TTS_MAYBE_STRIP_PARENS(cond, x)      TTS_MAYBE_STRIP_PARENS_I(cond, x)
#define TTS_MAYBE_STRIP_PARENS_I(cond, x)    TTS_CAT(TTS_MAYBE_STRIP_PARENS_, cond)(x)
#define TTS_MAYBE_STRIP_PARENS_1(x)          x
#define TTS_MAYBE_STRIP_PARENS_2(x)          TTS_APPLY(TTS_MAYBE_STRIP_PARENS_2_I, x)
#define TTS_MAYBE_STRIP_PARENS_2_I(...)      __VA_ARGS__
#if defined(__clang__) && !defined(__APPLE__) && __clang_major__ >= 22
#pragma clang diagnostic ignored "-Wc2y-extensions"
#endif
namespace tts::_
{
  template<typename Signature> struct erased;
  template<typename R, typename... Args> struct erased<R(Args...)>
  {
    using signature_t = R (*)(void*, Args...);
    using cleanup_t   = void (*)(void*);
    erased()          = default;
    erased(R (*f)(Args...))
        : payload {reinterpret_cast<void*>(f)}
        , cleanup {destroy_nothing}
        , invoker {invoke_ptr}
    {
    }
    template<typename Function>
    erased(Function f)
        : payload {new Function {TTS_MOVE(f)}}
        , cleanup {destroy<Function>}
        , invoker {invoke<Function>}
    {
    }
    erased(erased&& other) noexcept
        : payload {other.payload}
        , cleanup {other.cleanup}
        , invoker {other.invoker}
    {
      other.payload = nullptr;
    }
    erased& operator=(erased&& other) noexcept
    {
      if(payload) cleanup(payload);
      payload       = other.payload;
      cleanup       = other.cleanup;
      invoker       = other.invoker;
      other.payload = nullptr;
      return *this;
    }
    erased(erased const&)            = delete;
    erased& operator=(erased const&) = delete;
    ~erased()
    {
      if(payload) cleanup(payload);
    }
    R operator()(Args... args) const
    {
      assert(payload);
      return invoker(payload, args...);
    }
    explicit operator bool() const
    {
      return payload != nullptr;
    }
    void*       payload = nullptr;
    cleanup_t   cleanup = nullptr;
    signature_t invoker = nullptr;
  private:
    template<typename T> static R invoke(void* data, Args... args)
    {
      return (*static_cast<T*>(data))(args...);
    }
    static R invoke_ptr(void* data, Args... args)
    {
      return reinterpret_cast<R (*)(Args...)>(data)(args...);
    }
    template<typename T> static void destroy(void* data)
    {
      delete static_cast<T*>(data);
    }
    static void destroy_nothing(void*)
    {
    }
  };
  using callable = erased<void()>;
}
namespace tts::_
{
  using abort_handler                  = erased<void(int)>;
  inline callable      abort_epilogue  = {};
  inline abort_handler abort_action    = {};
  inline int           abort_exit_code = 1;
  [[noreturn]] inline void exit_now()
  {
    fflush(stdout);
    fflush(stderr);
    std::_Exit(abort_exit_code);
  }
  [[noreturn]] inline void perform_abort(int reason)
  {
    if(abort_epilogue) abort_epilogue();
    if(abort_action) abort_action(reason);
    exit_now();
  }
}
namespace tts
{
  template<typename Handler> inline _::abort_handler set_abort_handler(Handler h)
  {
    _::abort_handler previous = TTS_MOVE(_::abort_action);
    _::abort_action           = _::abort_handler {TTS_MOVE(h)};
    return previous;
  }
}
namespace tts
{
  template<typename T> class buffer
  {
    static constexpr bool over_aligned = alignof(T) > alignof(std::max_align_t);
    static T* allocate(std::size_t n) noexcept
    {
      if constexpr(over_aligned)
        return static_cast<T*>(
        ::operator new(sizeof(T) * n, std::align_val_t {alignof(T)}, std::nothrow));
      else return static_cast<T*>(malloc(sizeof(T) * n));
    }
    static void deallocate(T* p) noexcept
    {
      if constexpr(over_aligned) ::operator delete(p, std::align_val_t {alignof(T)});
      else free(p);
    }
  public:
    buffer()
        : size_(0)
        , capacity_(0)
        , data_(nullptr)
    {
    }
    explicit buffer(std::size_t n)
        : buffer()
    {
      if(n > 0)
      {
        data_ = allocate(n);
        assert(data_ && "tts::buffer out of memory");
        size_     = n;
        capacity_ = n;
        for(std::size_t i = 0; i < n; ++i)
          new(data_ + i) T();
      }
    }
    buffer(std::size_t n, T val)
        : buffer()
    {
      if(n > 0)
      {
        data_ = allocate(n);
        assert(data_ && "tts::buffer out of memory");
        size_     = n;
        capacity_ = n;
        for(std::size_t i = 0; i < n; ++i)
          new(data_ + i) T(val);
      }
    }
    buffer(std::initializer_list<T> init)
        : buffer()
    {
      std::size_t n = init.size();
      if(n > 0)
      {
        data_ = allocate(n);
        assert(data_ && "tts::buffer out of memory");
        size_         = n;
        capacity_     = n;
        std::size_t i = 0;
        for(auto const& v: init)
          new(data_ + (i++)) T(v);
      }
    }
    ~buffer()
    {
      if(data_)
      {
        if constexpr(!std::is_trivially_destructible_v<T>)
        {
          for(std::size_t i = 0; i < size_; ++i)
            (data_ + i)->~T();
        }
        deallocate(data_);
      }
    }
    buffer(buffer const& other)
        : buffer()
    {
      if(other.size_ > 0)
      {
        data_ = allocate(other.size_);
        assert(data_ && "tts::buffer out of memory");
        size_     = other.size_;
        capacity_ = other.size_;
        for(std::size_t i = 0; i < size_; ++i)
          new(data_ + i) T(other.data_[ i ]);
      }
    }
    buffer(buffer&& other) noexcept
        : buffer()
    {
      swap(other);
    }
    buffer& operator=(buffer const& other)
    {
      buffer local(other);
      swap(local);
      return *this;
    }
    buffer& operator=(buffer&& other) noexcept
    {
      buffer local(TTS_MOVE(other));
      swap(local);
      return *this;
    }
    void push_back(T const& value)
    {
      ensure_capacity(size_ + 1);
      new(data_ + size_++) T(value);
    }
    void push_back(T&& value)
    {
      ensure_capacity(size_ + 1);
      new(data_ + size_++) T(TTS_MOVE(value));
    }
    template<typename... Args> void emplace_back(Args&&... args)
    {
      ensure_capacity(size_ + 1);
      new(data_ + size_++) T(TTS_FWD(args)...);
    }
    T const& operator[](std::size_t i) const
    {
      return data_[ i ];
    }
    T& operator[](std::size_t i)
    {
      return data_[ i ];
    }
    T const* data() const
    {
      return data_;
    }
    T* data()
    {
      return data_;
    }
    decltype(auto) begin() const
    {
      return data_;
    }
    decltype(auto) begin()
    {
      return data_;
    }
    decltype(auto) end() const
    {
      return data_ + size_;
    }
    decltype(auto) end()
    {
      return data_ + size_;
    }
    bool empty() const noexcept
    {
      return size_ == 0;
    }
    std::size_t size() const noexcept
    {
      return size_;
    }
    std::size_t capacity() const noexcept
    {
      return capacity_;
    }
    void swap(buffer& other) noexcept
    {
      std::swap(size_, other.size_);
      std::swap(capacity_, other.capacity_);
      std::swap(data_, other.data_);
    }
  private:
    std::size_t size_;
    std::size_t capacity_;
    T*          data_;
    void        ensure_capacity(std::size_t new_capacity)
    {
      if(new_capacity > capacity_)
      {
        assert(capacity_ <= std::numeric_limits<std::size_t>::max() / 2 &&
               "tts::buffer requested capacity overflows size_t");
        std::size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
        while(new_cap < new_capacity)
        {
          assert(new_cap <= std::numeric_limits<std::size_t>::max() / 2 &&
                 "tts::buffer requested capacity overflows size_t");
          new_cap *= 2;
        }
        auto new_data = allocate(new_cap);
        assert(new_data && "tts::buffer out of memory");
        for(std::size_t i = 0; i < size_; ++i)
        {
          new(new_data + i) T(TTS_MOVE(data_[ i ]));
          if constexpr(!std::is_trivially_destructible_v<T>)
            (data_ + i)->~T();
        }
        deallocate(data_);
        data_     = new_data;
        capacity_ = new_cap;
      }
    }
  };
}
namespace tts::_
{
  template<typename T>
  concept stream = requires(T& os) {
    { os.copyfmt(os) };
    { os.fill(0) };
  };
  template<typename T>
  concept string = requires(T const& s) {
    typename T::size_type;
    typename T::value_type;
    { s[ 0 ] } -> std::convertible_to<typename T::value_type>;
    { s.data() } -> std::convertible_to<typename T::value_type const*>;
    { s.size() } -> std::same_as<typename T::size_type>;
    { s.find_first_of(typename T::value_type {}) } -> std::same_as<typename T::size_type>;
  };
  template<typename T>
  concept optional = requires(T const& o) {
    typename T::value_type;
    { o.has_value() } -> std::convertible_to<bool>;
    { o.value() } -> std::convertible_to<typename T::value_type>;
    { o.value_or(0) };
  };
  template<typename T>
  concept sequence = requires(T const& s) {
    { s.begin() };
    { s.end() };
  };
}
#include <cstdarg>
TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE
namespace tts
{
  struct text
  {
    text() = default;
    TTS_NOINLINE explicit text(char const* ptr)
        : text()
    {
      if(ptr)
      {
        std::size_t len = strlen(ptr);
        if(len > 0)
        {
          data_ = reinterpret_cast<char*>(malloc(len + 1));
          if(data_)
          {
            size_ = len;
            memcpy(data_, ptr, size_);
            data_[ size_ ] = '\0';
          }
        }
      }
    }
    template<int = 0>
    TTS_NOINLINE explicit text(char const* format, ...)
        : text()
    {
      va_list args;
      va_list probe;
      va_start(args, format);
      va_copy(probe, args);
      int len = vsnprintf(nullptr, 0, format, probe);
      va_end(probe);
      if(len > 0)
      {
        auto sz = static_cast<std::size_t>(len);
        data_   = reinterpret_cast<char*>(malloc(sz + 1));
        if(data_)
        {
          size_ = sz;
          vsnprintf(data_, size_ + 1, format, args);
        }
      }
      va_end(args);
    }
    TTS_NOINLINE text(text const& other)
        : text()
    {
      if(other.size_ > 0 && other.data_)
      {
        data_ = reinterpret_cast<char*>(malloc(other.size_ + 1));
        if(data_)
        {
          size_ = other.size_;
          memcpy(data_, other.data_, size_);
          data_[ size_ ] = '\0';
        }
      }
    }
    text(text&& other) noexcept
        : text()
    {
      swap(other);
    }
    TTS_NOINLINE text& operator=(text const& other)
    {
      text local(other);
      swap(local);
      return *this;
    }
    text& operator=(text&& other) noexcept
    {
      text local(std::move(other));
      swap(local);
      return *this;
    }
    TTS_NOINLINE ~text()
    {
      if(data_) free(data_);
    }
    void swap(text& o) noexcept
    {
      std::swap(o.data_, data_);
      std::swap(o.size_, size_);
    }
    TTS_NOINLINE text& operator+=(text const& other)
    {
      text local {"%.*s%.*s", size_, data(), other.size_, other.data()};
      swap(local);
      return *this;
    }
    TTS_NOINLINE text& operator+=(char const* other)
    {
      if(other)
      {
        text local {"%.*s%s", size_, data(), other};
        swap(local);
      }
      return *this;
    }
    TTS_NOINLINE text operator+(text const& other) const
    {
      text local(*this);
      return local += other;
    }
    template<_::stream OS> friend OS& operator<<(OS& os, text const& t)
    {
      if(t.data_)
      {
        for(size_t i = 0; i < t.size_; ++i)
          os << t.data_[ i ];
      }
      return os;
    }
    bool is_empty() const
    {
      return size_ == 0;
    }
    size_t size() const
    {
      return size_;
    }
    [[nodiscard]] char const* data() const
    {
      return data_ ? data_ : "";
    }
    decltype(auto) begin() const
    {
      return data_;
    }
    decltype(auto) begin()
    {
      return data_;
    }
    decltype(auto) end() const
    {
      return data_ + size_;
    }
    decltype(auto) end()
    {
      return data_ + size_;
    }
    TTS_NOINLINE friend bool operator==(text const& a, text const& b) noexcept
    {
      if(a.size_ != b.size_) return false;
      if(a.is_empty()) return true;
      return strcmp(a.data_, b.data_) == 0;
    }
    TTS_NOINLINE friend bool operator==(text const& a, char const* b) noexcept
    {
      if(a.is_empty()) return b[ 0 ] == '\0';
      return strcmp(a.data_, b) == 0;
    }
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
    template<std::size_t N> friend auto operator<=>(text const& a, char const (&b)[ N ]) noexcept
    {
      return a <=> text {b};
    }
  private:
    char*  data_ = nullptr;
    size_t size_ = 0;
  };
  TTS_NOINLINE inline text operator+(text const& lhs, char const* rhs)
  {
    text that(lhs);
    return that += rhs;
  }
  TTS_NOINLINE inline text operator+(char const* lhs, text const& rhs)
  {
    text that(lhs);
    return that += rhs;
  }
  inline namespace literals
  {
    inline auto operator""_txt(char const* ptr, std::size_t sz)
    {
      return text("%.*s", sz, ptr);
    }
  }
}
TTS_DISABLE_WARNING_POP
namespace tts
{
  using nanoseconds = unsigned long long;
  using counter = unsigned long long;
}
namespace tts::_
{
  struct verbosity
  {
    bool verbose = false;
    bool quiet   = false;
  };
  inline verbosity current_verbosity = {};
  inline void set_verbose(bool verbose)
  {
    current_verbosity.verbose = verbose;
  }
  inline void set_quiet(bool quiet)
  {
    current_verbosity.quiet = quiet;
  }
  struct scoped_verbosity
  {
    scoped_verbosity() = default;
    explicit scoped_verbosity(verbosity state)
    {
      set_verbose(state.verbose);
      set_quiet(state.quiet);
    }
    ~scoped_verbosity()
    {
      current_verbosity = saved;
    }
    scoped_verbosity(scoped_verbosity const&)            = delete;
    scoped_verbosity& operator=(scoped_verbosity const&) = delete;
    scoped_verbosity(scoped_verbosity&&)                 = delete;
    scoped_verbosity& operator=(scoped_verbosity&&)      = delete;
    verbosity         saved                              = current_verbosity;
  };
}
namespace tts
{
  enum class outcome
  {
    success,
    failure,
    invalid
  };
  struct output_sink
  {
    virtual void write(text const& t) = 0;
    virtual void flush()
    {
    }
    virtual void test_started([[maybe_unused]] text const& title)
    {
    }
    virtual void assertion_failed([[maybe_unused]] text const& location,
                                  [[maybe_unused]] text const& message,
                                  [[maybe_unused]] bool        fatal)
    {
    }
    virtual void test_finished([[maybe_unused]] text const& title,
                               [[maybe_unused]] bool        passed,
                               [[maybe_unused]] bool        invalid,
                               [[maybe_unused]] nanoseconds duration_ns)
    {
    }
    virtual void suite_finished([[maybe_unused]] counter fail_count,
                                [[maybe_unused]] counter invalid_count)
    {
    }
    virtual void suite_metric([[maybe_unused]] outcome kind,
                              [[maybe_unused]] counter count,
                              [[maybe_unused]] counter total)
    {
    }
    virtual void suite_aborted([[maybe_unused]] text const& reason,
                               [[maybe_unused]] counter     not_run)
    {
    }
    virtual void finish()
    {
    }
    virtual ~output_sink() = default;
  };
  struct stdout_sink : output_sink
  {
    void write(text const& t) override
    {
      fputs(t.data(), stdout);
    }
    void flush() override
    {
      fflush(stdout);
    }
  };
  struct gathering_sink : output_sink
  {
    void write(text const& t) override
    {
      buffer_ += t;
    }
    text const& content() const
    {
      return buffer_;
    }
    void dump(output_sink& target)
    {
      target.write(buffer_);
      clear();
    }
    void dump()
    {
      stdout_sink target;
      dump(target);
    }
    void clear()
    {
      buffer_ = text {};
    }
  private:
    text buffer_;
  };
  class output_handler
  {
  public:
    explicit output_handler(output_sink& s = default_sink())
        : sink_(&s)
    {
    }
    void write(text const& t)
    {
      sink_->write(t);
    }
    TTS_NOINLINE void write(char const* s)
    {
      sink_->write(text(s));
    }
    template<typename... Args> void write(char const* format, Args const&... args)
    {
      sink_->write(text(format, args...));
    }
    TTS_NOINLINE void writeln(text const& t = text {})
    {
      sink_->write(t);
      sink_->write(text("\n"));
    }
    TTS_NOINLINE void writeln(char const* s)
    {
      writeln(text(s));
    }
    template<typename... Args> void writeln(char const* format, Args const&... args)
    {
      writeln(text(format, args...));
    }
    void flush()
    {
      sink_->flush();
    }
    void test_started(text const& name)
    {
      sink_->test_started(name);
    }
    void assertion_failed(text const& location, text const& message, bool fatal)
    {
      sink_->assertion_failed(location, message, fatal);
    }
    void test_finished(text const& name, bool passed, bool invalid, nanoseconds duration_ns)
    {
      sink_->test_finished(name, passed, invalid, duration_ns);
    }
    void suite_finished(counter fail_count, counter invalid_count)
    {
      sink_->suite_finished(fail_count, invalid_count);
    }
    void suite_metric(outcome kind, counter count, counter total)
    {
      sink_->suite_metric(kind, count, total);
    }
    void suite_aborted(text const& reason, counter not_run)
    {
      sink_->suite_aborted(reason, not_run);
    }
    void finish()
    {
      sink_->finish();
    }
    void sink(output_sink& s)
    {
      sink_ = &s;
    }
    output_sink& sink() const
    {
      return *sink_;
    }
    static stdout_sink& default_sink()
    {
      static stdout_sink that = {};
      return that;
    }
  private:
    output_sink* sink_;
  };
  namespace _
  {
    inline output_handler current_output {};
  }
  inline output_handler& output()
  {
    return _::current_output;
  }
  class scoped_sink
  {
  public:
    explicit scoped_sink(output_sink& s)
    {
      output().sink(s);
    }
    ~scoped_sink()
    {
      output().sink(saved_);
    }
    scoped_sink(scoped_sink const&)            = delete;
    scoped_sink& operator=(scoped_sink const&) = delete;
    scoped_sink(scoped_sink&&)                 = delete;
    scoped_sink& operator=(scoped_sink&&)      = delete;
  private:
    output_sink& saved_ = output().sink();
  };
}
namespace tts::_
{
  TTS_NOINLINE inline void separator(bool printable = true)
  {
    if(printable)
      ::tts::output().writeln(
      "--------------------------------------------------------------------------------");
  }
}
TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE
namespace tts::_
{
  struct option
  {
    option() = default;
    explicit option(char const* arg)
        : token(arg)
        , position(-1)
    {
      assert(arg && "Token cannot be null");
      auto it  = strchr(arg, '=');
      position = it ? static_cast<int>(it - token) : static_cast<int>(strlen(token));
    }
    option(char const* name, char const* value)
        : token(name)
        , position(static_cast<int>(strlen(name)))
        , env_value(value)
    {
      assert(name && "Name cannot be null");
      assert(value && "Value cannot be null");
    }
    bool has_flag(char const* f) const
    {
      assert(f && "Flag cannot be null");
      if(position == -1) return false;
      int len = static_cast<int>(strlen(f));
      if(len > position) return false;
      return strncmp(token, f, static_cast<size_t>(position)) == 0;
    }
    bool is_valid() const
    {
      return position > 0;
    }
    char const* raw_value() const
    {
      if(!is_valid()) return nullptr;
      if(env_value) return env_value;
      return token[ position ] == '=' ? token + position + 1 : nullptr;
    }
    template<typename T> TTS_NOINLINE T get(T const& def = T {}) const
    {
      char const* raw = raw_value();
      if(!raw) return def;
      if constexpr(std::integral<T>)
      {
        double v    = 0;
        char   rest = '\0';
        if(strpbrk(raw, ".eExX") && sscanf(raw, "%lf%c", &v, &rest) == 1 && v > -9e18 && v < 9e18)
          return static_cast<T>(static_cast<std::intmax_t>(v));
      }
      T   that = {};
      int n    = 0;
      if constexpr(std::signed_integral<T>)
      {
        std::intmax_t v {};
        n    = sscanf(raw, "%jd", &v);
        that = static_cast<T>(v);
      }
      else if constexpr(std::integral<T>)
      {
        std::uintmax_t v {};
        n    = sscanf(raw, "%ju", &v);
        that = static_cast<T>(v);
      }
      else if constexpr(std::floating_point<T>)
      {
        double v {};
        n    = sscanf(raw, "%lf", &v);
        that = static_cast<T>(v);
      }
      else
      {
        static_assert(
        requires { T {raw}; },
        "[TTS] An option is read as an integer, as a floating-point value, or as a "
        "type built from a text, such as tts::text.");
        n    = 1;
        that = T {raw};
      }
      return n == 1 ? that : def;
    }
    char const* token     = "";
    int         position  = -1;
    char const* env_value = nullptr;
  };
  TTS_NOINLINE inline text env_var_name(char const* flag)
  {
    if(!flag || flag[ 0 ] != '-' || flag[ 1 ] != '-' || flag[ 2 ] == '\0') return text {};
    char buffer[ 64 ] = "TTS_";
    std::size_t pos   = 4;
    for(char const* p = flag + 2; *p; ++p)
    {
      if(pos >= sizeof(buffer) - 1) break;
      char c = *p;
      if(c == '-') c = '_';
      else if(c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
      buffer[ pos++ ] = c;
    }
    buffer[ pos ] = '\0';
    return text {buffer};
  }
  template<std::same_as<char const*>... Flags>
  TTS_NOINLINE option
  find_option(int argc, char const** argv, bool* read, Flags... fs)
  {
    char const* flags[] = {fs...};
    for(int i = 1; i < argc; ++i)
    {
      option o(argv[ i ]);
      for(auto f: flags)
      {
        if(!o.has_flag(f)) continue;
        if(read)
        {
#if defined(_OPENMP)
#pragma omp critical(tts_read_options)
#endif
          read[ i ] = true;
        }
        return o;
      }
    }
    for(auto f: flags)
    {
      auto name = env_var_name(f);
      if(name.is_empty()) continue;
      if(char const* value = getenv(name.data())) return option {f, value};
    }
    return option {};
  }
}
namespace tts
{
  struct options
  {
    bool operator[](char const* f) const
    {
      return find(f).is_valid();
    }
    template<std::same_as<char const*>... Flags> bool operator()(Flags... fs) const
    {
      return find(fs...).is_valid();
    }
    template<typename T, std::same_as<char const*>... Flags> TTS_NOINLINE T value(Flags... fs) const
    {
      T that = {};
      if(auto o = find(fs...); o.is_valid()) that = o.template get<T>(that);
      return that;
    }
    template<typename T, std::same_as<char const*>... Flags>
    TTS_NOINLINE T value(T that, Flags... fs) const
    {
      if(auto o = find(fs...); o.is_valid()) that = o.template get<T>(that);
      return that;
    }
    bool is_valid() const
    {
      return argc && argv != nullptr;
    }
    int          argc;
    char const** argv;
    bool*        read = nullptr;
  private:
    template<std::same_as<char const*>... Flags> _::option find(Flags... fs) const
    {
      return _::find_option(argc, argv, read, fs...);
    }
  };
  namespace _
  {
    inline options      current_arguments = {0, nullptr};
    inline buffer<bool> read_arguments    = {};
    inline int          current_seed      = -1;
  }
  TTS_NOINLINE inline void initialize(int argc, char const** argv)
  {
    if(_::current_arguments.is_valid()) return;
    _::read_arguments    = buffer<bool>(static_cast<std::size_t>(argc));
    _::current_arguments = options {argc, argv, _::read_arguments.data()};
  }
}
namespace tts
{
  inline options const& arguments()
  {
    return _::current_arguments;
  }
  TTS_NOINLINE inline int random_seed(int base_seed = -1)
  {
    if(_::current_seed == -1)
    {
      auto s = arguments().value(base_seed, "--seed");
      if(s == -1) s = static_cast<int>(time(nullptr));
      _::current_seed = s;
    }
    return _::current_seed;
  }
  inline bool is_verbose()
  {
    return _::current_verbosity.verbose;
  }
  inline bool is_quiet()
  {
    return _::current_verbosity.quiet;
  }
  inline bool is_detailed()
  {
    return is_verbose() && !is_quiet();
  }
}
TTS_DISABLE_WARNING_POP
namespace tts::_
{
  enum class option_value
  {
    none,
    text,
    shard,
    integer,
    number
  };
  struct known_option
  {
    char const*  name;
    char const*  shortcut = nullptr;
    option_value value    = option_value::none;
    char const*  expected = "";
    long long    least    = 0;
    long long    most     = 0;
  };
  inline constexpr long long    integer_max     = std::numeric_limits<long long>::max() - 1;
  inline constexpr long long    int_max         = std::numeric_limits<int>::max();
  inline constexpr long long    int_min         = std::numeric_limits<int>::min();
  inline constexpr known_option known_options[] =
  {
    {"--help"          , "-h"},
    {"--hex"           , "-x"},
    {"--scientific"    , "-s"},
    {"--verbose"       , "-v"},
    {"--quiet"         , "-q"},
    {"--dump"          , "-d"},
    {"--dry"           },
    {"--no-crash-guard"},
    {"--allow-empty"   },
    {"--capture"       , nullptr, option_value::text   , "a path"},
    {"--sink"          , nullptr, option_value::text   , "the name of a sink"},
    {"--shard"         , nullptr, option_value::shard  , "i/n with 0 <= i < n"},
    {"--timeout"       , nullptr, option_value::integer, "a non-negative integer"  , 0, integer_max / 1'000'000},
    {"--precision"     , nullptr, option_value::integer, "a non-negative integer"  , 0, int_max},
    {"--seed"          , nullptr, option_value::integer, "a 32-bit integer"        , int_min, int_max},
    {"--loop"          , nullptr, option_value::integer, "a positive integer"      , 1, integer_max},
    {"--epochs"        , nullptr, option_value::integer, "an integer"              , -integer_max, integer_max},
    {"--warmup"        , nullptr, option_value::integer, "an integer"              , -integer_max, integer_max},
    {"--repetitions"   , nullptr, option_value::integer, "an integer"              , -integer_max, integer_max},
    {"--ulpmax"        , nullptr, option_value::number , "a number"},
    {"--valmin"        , nullptr, option_value::number , "a number"},
    {"--valmax"        , nullptr, option_value::number , "a number"}
  };
  TTS_NOINLINE inline bool is_known(option const& o)
  {
    for(auto const& k: known_options)
    {
      if(o.has_flag(k.name) || (k.shortcut && o.has_flag(k.shortcut))) return true;
    }
    return false;
  }
  TTS_NOINLINE inline void warn_unknown_options(options const& args)
  {
    if(!args.read) return;
    for(int i = 1; i < args.argc; ++i)
    {
      if(args.argv[ i ][ 0 ] != '-' || args.read[ i ] || is_known(option {args.argv[ i ]}))
        continue;
      ::tts::output().writeln("Warning: unknown option '%s', see --help", args.argv[ i ]);
    }
  }
}
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <profileapi.h>
#else
#include <time.h>
#endif
namespace tts::_
{
  TTS_NOINLINE inline nanoseconds now_ns()
  {
#if defined(_WIN32)
    LARGE_INTEGER freq;
    LARGE_INTEGER count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    return static_cast<nanoseconds>(static_cast<double>(count.QuadPart) * 1e9 /
                                    static_cast<double>(freq.QuadPart));
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<nanoseconds>(ts.tv_sec) * 1'000'000'000ULL +
           static_cast<nanoseconds>(ts.tv_nsec);
#endif
  }
  TTS_NOINLINE inline ::tts::text format_duration(double duration_ns)
  {
    if(duration_ns < 999.5) return ::tts::text {"%.0f ns", duration_ns};
    if(duration_ns < 999'999.5) return ::tts::text {"%.3f us", duration_ns / 1'000.0};
    if(duration_ns < 999'999'500.0) return ::tts::text {"%.3f ms", duration_ns / 1'000'000.0};
    return ::tts::text {"%.3f s", duration_ns / 1'000'000'000.0};
  }
}
namespace tts::_
{
  struct env
  {
    void start_case()
    {
      case_count++;
      case_start_ns = now_ns();
    }
    nanoseconds end_case()
    {
      auto duration_ns   = now_ns() - case_start_ns;
      total_duration_ns += duration_ns;
      return duration_ns;
    }
    void pass()
    {
      test_count++;
      success_count++;
    }
    void fail()
    {
      test_count++;
      failure_count++;
    }
    void fatal()
    {
      test_count++;
      failure_count++;
      fatal_count++;
    }
    void invalid()
    {
      test_count++;
      invalid_count++;
    }
    void unexpected()
    {
      unexpected_count++;
    }
    TTS_NOINLINE int report(counter fails, counter invalids) const
    {
      auto  case_txt = case_count == 1 ? "" : "s";
      auto  test_txt = test_count == 1 ? "" : "s";
      auto  pass_txt = success_count > 1 ? "es" : "";
      auto  fail_txt = failure_count > 1 ? "s" : "";
      auto  inv_txt  = invalid_count > 1 ? "s" : "";
      auto& out      = ::tts::output();
      out.suite_finished(failure_count, invalid_count);
      ::tts::_::separator();
      out.write("Results: %llu case%s, %llu check%s ", case_count, case_txt, test_count, test_txt);
      if(success_count != 0)
      {
        out.suite_metric(::tts::outcome::success, success_count, test_count);
        out.write("- %llu/%llu (%2.2f%%) success%s ",
                  success_count,
                  test_count,
                  100.f * static_cast<float>(success_count) / static_cast<float>(test_count),
                  pass_txt);
      }
      if(failure_count != 0)
      {
        out.suite_metric(::tts::outcome::failure, failure_count, test_count);
        out.write("- %llu/%llu (%2.2f%%) failure%s ",
                  failure_count,
                  test_count,
                  100.f * static_cast<float>(failure_count) / static_cast<float>(test_count),
                  fail_txt);
      }
      if(invalid_count != 0)
      {
        out.suite_metric(::tts::outcome::invalid, invalid_count, test_count);
        out.write("- %llu/%llu (%2.2f%%) invalid%s ",
                  invalid_count,
                  test_count,
                  100.f * static_cast<float>(invalid_count) / static_cast<float>(test_count),
                  inv_txt);
      }
      out.writeln();
      double avg_duration_ns =
      case_count ? static_cast<double>(total_duration_ns) / static_cast<double>(case_count) : 0.0;
      out.writeln("Total Time: %s - %s/case",
                  ::tts::_::format_duration(static_cast<double>(total_duration_ns)).data(),
                  ::tts::_::format_duration(avg_duration_ns).data());
      ::tts::_::warn_unknown_options(::tts::arguments());
      if(test_count == 0 && !::tts::arguments()("--allow-empty") && !::tts::arguments()("--shard"))
        return 1;
      if(!fails && !invalids) return unexpected_count == 0 ? 0 : 1;
      else return (failure_count == fails && invalid_count == invalids) ? 0 : 1;
    }
    counter     case_count        = 0;
    counter     test_count        = 0;
    counter     success_count     = 0;
    counter     failure_count     = 0;
    counter     fatal_count       = 0;
    counter     invalid_count     = 0;
    counter     unexpected_count  = 0;
    nanoseconds total_duration_ns = 0;
    nanoseconds case_start_ns     = 0;
    bool        fail_status       = false;
    bool        invalid_status    = false;
  };
}
namespace tts
{
  inline _::env global_runtime       = {};
  inline bool   fatal_error_status   = false;
  inline bool   global_logger_status = false;
  inline int report(counter fails, counter invalids)
  {
    return global_runtime.report(fails, invalids);
  }
}
namespace tts::_
{
  class source_location
  {
  public:
    [[nodiscard]] TTS_NOINLINE static auto current(char const* file = __builtin_FILE(),
                                                   int         line = __builtin_LINE()) noexcept
    {
      int  offset = 0;
      auto slash  = strrchr(file, '/');
      auto bslash = strrchr(file, '\\');
      auto end    = (bslash && (!slash || bslash > slash)) ? bslash : slash;
      if(end) offset = static_cast<int>(end - file + 1);
      source_location that {};
      that.desc_ = text {"[%s:%d]", file + offset, line};
      return that;
    }
    decltype(auto) data() const
    {
      return desc_.data();
    }
    template<_::stream OS> friend OS& operator<<(OS& os, source_location const& s)
    {
      return os << s.desc_;
    }
  private:
    text desc_ {"[unknown:?]"};
  };
}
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
    operator text() const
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
  template<typename T> inline auto constexpr typename_ = _::typename_impl<T> {};
  template<typename T> constexpr auto name([[maybe_unused]] T const& t)
  {
    return typename_<T>;
  }
}
namespace tts
{
  template<typename... Ts> struct types
  {
    template<typename... Us> constexpr types<Ts..., Us...> operator+(types<Us...> const&) const
    {
      return {};
    }
  };
  template<typename... Ls> using concatenate = decltype((Ls {} + ... + types<> {}));
  template<typename... T> struct as_type_list
  {
    using type = types<T...>;
  };
  template<typename... T> struct as_type_list<types<T...>>
  {
    using type = types<T...>;
  };
  template<typename T>
    requires requires { typename T::types_list; }
  struct as_type_list<T>
  {
    using type = typename T::types_list;
  };
  template<typename... T> using as_type_list_t = typename as_type_list<T...>::type;
  template<typename L1, typename L2> struct cartesian_product;
  template<typename... Ts, typename... Us> struct cartesian_product<types<Ts...>, types<Us...>>
  {
    template<typename T> using product_row = types<types<T, Us>...>;
    using types_list                       = decltype((product_row<Ts> {} + ... + types<> {}));
  };
  template<typename L> struct cartesian_square : cartesian_product<L, L>
  {
  };
  template<template<typename> typename Pred, typename Type> struct filter
  {
    template<typename T>
    static constexpr std::conditional_t<Pred<T>::value, types<T>, types<>> filter_type()
    {
      return {};
    }
    template<typename... Ls> static constexpr auto filter_impl(types<Ls...>)
    {
      return (filter_type<Ls>() + ... + types<> {});
    }
    using types_list = decltype(filter_impl(Type {}));
  };
  template<typename T> struct type
  {
    template<_::stream OS> friend OS& operator<<(OS& os, type const&)
    {
      return os << typename_<T>;
    }
  };
  using real_types = types<double, float>;
  using int_types = types<std::int64_t, std::int32_t, std::int16_t, std::int8_t>;
  using uint_types = types<std::uint64_t, std::uint32_t, std::uint16_t, std::uint8_t>;
  using integral_types = types<std::int64_t,
                               std::int32_t,
                               std::int16_t,
                               std::int8_t,
                               std::uint64_t,
                               std::uint32_t,
                               std::uint16_t,
                               std::uint8_t>;
  using signed_types = types<double, float, std::int64_t, std::int32_t, std::int16_t, std::int8_t>;
  using arithmetic_types = types<double,
                                 float,
                                 std::int64_t,
                                 std::int32_t,
                                 std::int16_t,
                                 std::int8_t,
                                 std::uint64_t,
                                 std::uint32_t,
                                 std::uint16_t,
                                 std::uint8_t>;
}
namespace tts
{
  template<typename T> text as_text(T const& e);
  namespace _
  {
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
  template<typename T> struct display
  {
  };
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
namespace tts::_
{
  struct fatal_signal
  {
  };
  struct logger
  {
    explicit logger(bool status = true)
        : display(status)
        , done(false)
    {
    }
    template<typename Data> logger& operator<<(Data const& d)
    {
      if(display)
      {
        if(!done)
        {
          ::tts::output().write("     >> Additional information: \n     ");
          done = true;
        }
        ::tts::output().write(as_text(d));
      }
      return *this;
    }
    TTS_NOINLINE ~logger() noexcept(false)
    {
      if(display && done) ::tts::output().writeln();
      if(::tts::fatal_error_status) throw ::tts::_::fatal_signal();
    }
    bool display, done;
  };
}
namespace tts::_
{
  struct sink_entry
  {
    char const* name;
    ::tts::output_sink* (*build)(::tts::output_sink&);
    char const* extension = "txt";
  };
  template<typename Sink>::tts::output_sink* build_sink(::tts::output_sink& target)
  {
    constexpr bool valid =
    std::is_base_of_v<::tts::output_sink, Sink> && requires { Sink {target}; };
    static_assert(valid,
                  "[TTS] TTS_REGISTER_SINK takes a type derived from tts::output_sink that "
                  "overrides write and whose constructor takes a tts::output_sink&.");
    if constexpr(valid) return new Sink {target};
    else return nullptr;
  }
  inline buffer<sink_entry>& registered_sinks()
  {
    static buffer<sink_entry> that = {};
    return that;
  }
  TTS_NOINLINE inline bool register_sink(sink_entry const& s)
  {
    registered_sinks().push_back(s);
    return true;
  }
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_REGISTER_SINK(NAME, TYPE, ...)
#else
#define TTS_REGISTER_SINK(NAME, TYPE, ...)                                                         \
  [[maybe_unused]] static bool const TTS_REGISTRATION =                                            \
  ::tts::_::register_sink({NAME, &::tts::_::build_sink<TYPE> __VA_OPT__(, ) __VA_ARGS__})
#endif
namespace tts
{
  enum class expected_outcome
  {
    pass,
    xfail,
    may_fail,
    xinvalid
  };
}
namespace tts::_
{
  inline char const* current_test = "";
  inline text current_type = {};
  inline ::tts::expected_outcome current_tag  = expected_outcome::pass;
  inline char const*             current_file = "";
  inline int                     current_line = 0;
  struct tagged_id
  {
    char const*             name;
    ::tts::expected_outcome tag;
    nanoseconds             timeout_ns  = 0;
    bool                    timeout_set = false;
  };
  struct case_title
  {
    case_title(char const* id, char const* f, int l = __builtin_LINE())
        : name(id)
        , file(f)
        , line(l)
    {
    }
    case_title(tagged_id const& id, char const* f, int l = __builtin_LINE())
        : name(id.name)
        , tag(id.tag)
        , timeout_ns(id.timeout_ns)
        , timeout_set(id.timeout_set)
        , file(f)
        , line(l)
    {
    }
    char const*             name;
    ::tts::expected_outcome tag         = ::tts::expected_outcome::pass;
    nanoseconds             timeout_ns  = 0;
    bool                    timeout_set = false;
    char const*             file;
    int                     line;
  };
  inline char const* tag_name(::tts::expected_outcome tag)
  {
    using enum ::tts::expected_outcome;
    switch(tag)
    {
    case pass: return "PASS";
    case xfail: return "XFAIL";
    case may_fail: return "MAYFAIL";
    case xinvalid: return "XINVALID";
    }
    return "";
  }
  inline bool matches_tag(::tts::expected_outcome tag, bool passed, bool invalid)
  {
    using enum ::tts::expected_outcome;
    switch(tag)
    {
    case pass: return passed;
    case xfail: return !invalid && !passed;
    case may_fail: return !invalid;
    case xinvalid: return invalid;
    }
    return false;
  }
  inline bool abort_matches_tag(::tts::expected_outcome tag, bool fatal)
  {
    using enum ::tts::expected_outcome;
    return !fatal && (tag == xfail || tag == may_fail);
  }
  struct test : case_title
  {
    void operator()()
    {
      current_test = name;
      current_tag  = tag;
      current_file = file;
      current_line = line;
      behaviour();
    }
    static inline bool acknowledge(test&& f);
    tts::_::callable   behaviour;
    tts::text          types    = {};
    tts::text          contexts = {};
  };
  inline buffer<test>& suite()
  {
    static buffer<test> that = {};
    return that;
  }
  bool inline test::acknowledge(test&& f)
  {
    suite().emplace_back(TTS_MOVE(f));
    return true;
  }
}
namespace tts
{
  inline _::tagged_id expect_fail(char const* id)
  {
    return {id, expected_outcome::xfail};
  }
  inline _::tagged_id expect_fail(_::tagged_id const& id)
  {
    return {id.name, expected_outcome::xfail, id.timeout_ns, id.timeout_set};
  }
  inline _::tagged_id may_fail(char const* id)
  {
    return {id, expected_outcome::may_fail};
  }
  inline _::tagged_id may_fail(_::tagged_id const& id)
  {
    return {id.name, expected_outcome::may_fail, id.timeout_ns, id.timeout_set};
  }
  inline _::tagged_id expect_invalid(char const* id)
  {
    return {id, expected_outcome::xinvalid};
  }
  inline _::tagged_id expect_invalid(_::tagged_id const& id)
  {
    return {id.name, expected_outcome::xinvalid, id.timeout_ns, id.timeout_set};
  }
  inline _::tagged_id with_timeout(unsigned long long ms, char const* id)
  {
    return {id, expected_outcome::pass, ms * 1'000'000, true};
  }
  inline _::tagged_id with_timeout(unsigned long long ms, _::tagged_id const& id)
  {
    return {id.name, id.tag, ms * 1'000'000, true};
  }
}
#include <cstdio>
namespace tts::_
{
  TTS_DISABLE_WARNING_PUSH
  TTS_DISABLE_WARNING_CRT_SECURE
  class file_guard
  {
  public:
    file_guard() = default;
    explicit file_guard(FILE* f)
        : file_(f)
    {
    }
    file_guard(file_guard const&)            = delete;
    file_guard& operator=(file_guard const&) = delete;
    file_guard(file_guard&& other) noexcept
        : file_guard()
    {
      swap(other);
    }
    file_guard& operator=(file_guard&& other) noexcept
    {
      file_guard {TTS_MOVE(other)}.swap(*this);
      return *this;
    }
    ~file_guard()
    {
      close();
    }
    void swap(file_guard& other) noexcept
    {
      FILE* tmp   = file_;
      file_       = other.file_;
      other.file_ = tmp;
    }
    FILE* get() const
    {
      return file_;
    }
    explicit operator bool() const
    {
      return file_ != nullptr;
    }
  private:
    void close()
    {
      if(file_) fclose(file_);
      file_ = nullptr;
    }
    FILE* file_ = nullptr;
  };
  TTS_DISABLE_WARNING_POP
}
namespace tts::_
{
  inline auto as_int(float a)
  {
    return std::bit_cast<std::uint32_t>(a);
  }
  inline auto as_int(double a)
  {
    return std::bit_cast<std::uint64_t>(a);
  }
  template<typename T> inline auto bitinteger(T a) noexcept
  {
    auto ia             = as_int(a);
    using r_t           = decltype(ia);
    constexpr auto mask = r_t(1) << (sizeof(r_t) * 8 - 1);
    return ((ia & mask) == mask) ? mask - ia : ia;
  }
}
namespace tts::_
{
#if defined(__FAST_MATH__)
  constexpr auto is_nan(auto)
  {
    return false;
  }
  constexpr auto is_inf(auto)
  {
    return false;
  }
  constexpr auto is_unordered(auto, auto)
  {
    return false;
  }
#else
  template<typename T> constexpr auto is_nan(T x)
  {
    if constexpr(std::is_same_v<T, float>)
      return (std::bit_cast<std::uint32_t>(x) & 0x7FFFFFFFU) > 0x7F800000U;
    else if constexpr(std::is_same_v<T, double>)
      return (std::bit_cast<std::uint64_t>(x) & 0x7FFFFFFFFFFFFFFFULL) > 0x7FF0000000000000ULL;
#if defined(TTS_USE_STDMATH)
    else return ::isnan(x);
#else
    else return __builtin_isnan(x);
#endif
  }
  template<typename T> constexpr auto is_inf(T x)
  {
    if constexpr(std::is_same_v<T, float>)
      return (std::bit_cast<std::uint32_t>(x) & 0x7FFFFFFFU) == 0x7F800000U;
    else if constexpr(std::is_same_v<T, double>)
      return (std::bit_cast<std::uint64_t>(x) & 0x7FFFFFFFFFFFFFFFULL) == 0x7FF0000000000000ULL;
#if defined(TTS_USE_STDMATH)
    else return ::isinf(x);
#else
    else return __builtin_isinf(x);
#endif
  }
  constexpr auto is_unordered(auto x, auto y)
  {
    return is_nan(x) || is_nan(y);
  }
#endif
  constexpr auto min(auto x, auto y)
  {
    return x < y ? x : y;
  }
  constexpr auto max(auto x, auto y)
  {
    return x < y ? y : x;
  }
  constexpr auto abs(auto x)
  {
    return x < 0 ? -x : x;
  }
  template<typename T> constexpr bool signbit(T x)
  {
    if constexpr(!std::is_same_v<T, long double>) return (as_int(x) >> (sizeof(x) * 8 - 1)) != 0;
#if defined(TTS_USE_STDMATH)
    else return ::signbit(x);
#else
    else return __builtin_signbit(x) != 0;
#endif
  }
#if !defined(TTS_USE_STDMATH)
  inline double pow(double x, double y)
  {
    return __builtin_pow(x, y);
  }
  inline float pow(float x, float y)
  {
    return __builtin_powf(x, y);
  }
  inline long double pow(long double x, long double y)
  {
    return __builtin_powl(x, y);
  }
  inline double sqrt(double x)
  {
    return __builtin_sqrt(x);
  }
  inline float sqrt(float x)
  {
    return __builtin_sqrtf(x);
  }
  inline long double sqrt(long double x)
  {
    return __builtin_sqrtl(x);
  }
  inline double log10(double x)
  {
    return __builtin_log10(x);
  }
  inline float log10(float x)
  {
    return __builtin_log10f(x);
  }
  inline long double log10(long double x)
  {
    return __builtin_log10l(x);
  }
  inline double ceil(double x)
  {
    return __builtin_ceil(x);
  }
  inline float ceil(float x)
  {
    return __builtin_ceilf(x);
  }
  inline long double ceil(long double x)
  {
    return __builtin_ceill(x);
  }
  inline double log2(double x)
  {
    return __builtin_log2(x);
  }
  inline float log2(float x)
  {
    return __builtin_log2f(x);
  }
  inline long double log2(long double x)
  {
    return __builtin_log2l(x);
  }
  inline long double frexp(long double x, int* e)
  {
    return __builtin_frexpl(x, e);
  }
  inline long double ldexp(long double x, int e)
  {
    return __builtin_ldexpl(x, e);
  }
#else
  inline double pow(double x, double y)
  {
    return ::pow(x, y);
  }
  inline float pow(float x, float y)
  {
    return ::powf(x, y);
  }
  inline long double pow(long double x, long double y)
  {
    return ::powl(x, y);
  }
  inline double sqrt(double x)
  {
    return ::sqrt(x);
  }
  inline float sqrt(float x)
  {
    return ::sqrtf(x);
  }
  inline long double sqrt(long double x)
  {
    return ::sqrtl(x);
  }
  inline double log10(double x)
  {
    return ::log10(x);
  }
  inline float log10(float x)
  {
    return ::log10f(x);
  }
  inline long double log10(long double x)
  {
    return ::log10l(x);
  }
  inline double ceil(double x)
  {
    return ::ceil(x);
  }
  inline float ceil(float x)
  {
    return ::ceilf(x);
  }
  inline long double ceil(long double x)
  {
    return ::ceill(x);
  }
  inline double log2(double x)
  {
    return ::log2(x);
  }
  inline float log2(float x)
  {
    return ::log2f(x);
  }
  inline long double log2(long double x)
  {
    return ::log2l(x);
  }
  inline long double frexp(long double x, int* e)
  {
    return ::frexpl(x, e);
  }
  inline long double ldexp(long double x, int e)
  {
    return ::ldexpl(x, e);
  }
#endif
  constexpr std::size_t log2(std::size_t n)
  {
    return n ? static_cast<std::size_t>(std::bit_width(n) - 1) : std::size_t {0};
  }
  template<typename T> T exp10(T a)
  {
    return tts::_::pow(T(10), a);
  }
}
namespace tts
{
  namespace _
  {
    inline thread_local std::uint64_t prng_state = 0x853c49e6748fea9bULL;
    constexpr std::uint64_t           mix(std::uint64_t z) noexcept
    {
      z += 0x9e3779b97f4a7c15ULL;
      z  = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
      z  = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
      return z ^ (z >> 31);
    }
    inline std::uint64_t next_random()
    {
      return mix(std::exchange(prng_state, prng_state + 0x9e3779b97f4a7c15ULL));
    }
    template<std::integral T> T roll(T M, T N)
    {
      if(M == N) return M;
      if(M > N) std::swap(M, N);
      using U   = std::make_unsigned_t<T>;
      auto diff = static_cast<U>(static_cast<U>(N) - static_cast<U>(M));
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
    template<std::floating_point T> T roll(T M, T N)
    {
      if(M == N) return M;
      if(M > N) std::swap(M, N);
      T uniform_01 =
      static_cast<T>(next_random()) / static_cast<T>(std::numeric_limits<std::uint64_t>::max());
      return (T(1.0) - uniform_01) * M + uniform_01 * N;
    }
    template<std::integral T> T roll_random(T mini, T maxi)
    {
      return _::roll(mini, maxi);
    }
    template<std::floating_point T> T rolling_floor(T mini, T maxi)
    {
      constexpr T smvlp = std::numeric_limits<T>::min();
      constexpr T eps   = std::numeric_limits<T>::epsilon();
      if(mini != smvlp) return mini;
      if(maxi == 1) return eps;
      if(maxi > 1) return max(T(1) / _::sqrt(maxi), mini);
      return mini;
    }
    template<std::floating_point T> T roll_random(T mini, T maxi)
    {
      constexpr T smvlp     = std::numeric_limits<T>::min();
      constexpr T valmax    = std::numeric_limits<T>::max();
      constexpr T quiet_nan = std::numeric_limits<T>::quiet_NaN();
      if(mini == maxi) return mini;
      if(mini == 0) mini = smvlp;
      if(maxi == 0) maxi = -smvlp;
      if(_::is_inf(mini) && mini < 0) mini = -valmax;
      if(_::is_inf(maxi) && maxi > 0) maxi = valmax;
      if(mini < 0 && maxi > 0)
      {
        if(_::roll(mini, maxi) > 0) return roll_random(smvlp, maxi);
        else return -roll_random(smvlp, -mini);
      }
      T value = {};
      if(mini > 0)
      {
        mini      = rolling_floor(mini, maxi);
        T log_min = _::log10(mini);
        T log_max = _::log10(maxi);
        T log_val = _::roll(log_min, log_max);
        value     = _::exp10(log_val);
      }
      else if(maxi < 0)
      {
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
  inline void set_random_seed(std::uint64_t seed)
  {
    _::prng_state = seed;
  }
  template<typename T> T random_value(T mini, T maxi)
  {
    return _::roll_random(mini, maxi);
  }
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CUSTOM_DRIVER_FUNCTION
#define TTS_MAIN
#endif
#if !defined(TTS_CUSTOM_DRIVER_FUNCTION)
#define TTS_CUSTOM_DRIVER_FUNCTION main
namespace tts::_
{
  inline constexpr bool use_main = true;
}
#else
namespace tts::_
{
  inline constexpr bool use_main = false;
}
#endif
#if defined(TTS_MAIN)
namespace tts::_
{
  inline ::tts::counter remaining_tests = 0;
  TTS_NOINLINE inline void
  report_abort(char const* headline, char const* reason, char const* detail)
  {
    ::tts::global_runtime.end_case();
    ::tts::global_runtime.fatal();
    if(!abort_matches_tag(current_tag, ::tts::fatal_error_status))
      ::tts::global_runtime.unexpected();
    ::tts::output().writeln(headline);
    ::tts::output().suite_aborted(::tts::text {"%s: %s", reason, detail}, remaining_tests);
    ::tts::output().writeln("@@ ABORTING DUE TO %s @@ - %llu case%s not run",
                            reason,
                            remaining_tests,
                            remaining_tests == 1 ? "" : "s");
    int verdict     = ::tts::report(0, 0);
    abort_exit_code = remaining_tests == 0 ? verdict : 1;
    ::tts::output().finish();
  }
}
#if defined(__EMSCRIPTEN__)
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <csignal>
#else
#include <csignal>
#endif
namespace tts::_
{
  inline bool crash_guard_enabled()
  {
    static bool that = !::tts::arguments()("--no-crash-guard");
    return that;
  }
  TTS_NOINLINE inline void report_crash(char const* cause,
                                        void const* address)
  {
    ::tts::text detail =
    address ? ::tts::text {"%s at %p", cause, address} : ::tts::text {"%s", cause};
    ::tts::text line {"TEST: '%s' - @@ CRASHED @@ %s", current_test, detail.data()};
    report_abort(line.data(), "CRASH", detail.data());
  }
}
#if defined(__EMSCRIPTEN__)
namespace tts::_
{
  struct crash_guard
  {
  };
}
#elif defined(_WIN32)
namespace tts::_
{
  inline LONG WINAPI crash_filter(PEXCEPTION_POINTERS info)
  {
    auto        code  = info->ExceptionRecord->ExceptionCode;
    char const* cause = nullptr;
    switch(code)
    {
    case EXCEPTION_ACCESS_VIOLATION: cause = "access violation"; break;
    case EXCEPTION_STACK_OVERFLOW: cause = "stack overflow"; break;
    case EXCEPTION_INT_DIVIDE_BY_ZERO: cause = "integer divide by zero"; break;
    case EXCEPTION_ILLEGAL_INSTRUCTION: cause = "illegal instruction"; break;
    default: return EXCEPTION_CONTINUE_SEARCH;
    }
    static bool reporting = false;
    if(reporting) exit_now();
    reporting = true;
    report_crash(cause, info->ExceptionRecord->ExceptionAddress);
    perform_abort(static_cast<int>(code));
  }
  inline constexpr int         crash_signals[] = {
                                                  SIGSEGV,
                                                  SIGFPE,
                                                  SIGILL,
                                                  SIGABRT};
  inline constexpr std::size_t crash_signal_count =
  sizeof(crash_signals) / sizeof(crash_signals[ 0 ]);
  inline char const* signal_name(int sig)
  {
    switch(sig)
    {
    case SIGSEGV: return "SIGSEGV";
    case SIGFPE: return "SIGFPE";
    case SIGILL: return "SIGILL";
    case SIGABRT: return "SIGABRT";
    default: return "signal";
    }
  }
}
extern "C"
{
  [[noreturn]] inline void tts_crash_on_signal(int sig)
  {
    static bool reporting = false;
    if(reporting) ::tts::_::exit_now();
    reporting = true;
    ::tts::_::report_crash(::tts::_::signal_name(sig), nullptr);
    ::tts::_::perform_abort(sig);
  }
}
namespace tts::_
{
  inline bool stack_reserve_ready()
  {
    static bool const that = []
    {
      ULONG guarantee = 64u * 1024u;
      return SetThreadStackGuarantee(&guarantee) != 0;
    }();
    return that;
  }
  struct crash_guard
  {
    TTS_NOINLINE crash_guard()
    {
      if(!armed_) return;
      stack_reserve_ready();
      handle_ = AddVectoredExceptionHandler(1, &crash_filter);
      for(std::size_t i = 0; i < crash_signal_count; ++i)
        previous_[ i ] = signal(crash_signals[ i ], &tts_crash_on_signal);
    }
    TTS_NOINLINE ~crash_guard()
    {
      if(!armed_) return;
      if(handle_) RemoveVectoredExceptionHandler(handle_);
      for(std::size_t i = 0; i < crash_signal_count; ++i)
        if(previous_[ i ] && previous_[ i ] != SIG_ERR) signal(crash_signals[ i ], previous_[ i ]);
    }
    crash_guard(crash_guard const&)            = delete;
    crash_guard& operator=(crash_guard const&) = delete;
    PVOID        handle_                       = nullptr;
    using handler_t                            = void (*)(int);
    handler_t previous_[ crash_signal_count ]  = {};
    bool      armed_                           = crash_guard_enabled();
  };
}
#else
namespace tts::_
{
  inline constexpr int         crash_signals[] = {
                                                  SIGSEGV,
                                                  SIGBUS,
                                                  SIGFPE,
                                                  SIGILL,
                                                  SIGABRT};
  inline constexpr std::size_t crash_signal_count =
  sizeof(crash_signals) / sizeof(crash_signals[ 0 ]);
  inline char const* signal_name(int sig)
  {
    switch(sig)
    {
    case SIGSEGV: return "SIGSEGV";
    case SIGBUS: return "SIGBUS";
    case SIGFPE: return "SIGFPE";
    case SIGILL: return "SIGILL";
    case SIGABRT: return "SIGABRT";
    default: return "signal";
    }
  }
}
extern "C"
{
  [[noreturn]] inline void
  tts_crash_handler(int sig, siginfo_t* info, void*)
  {
    static sig_atomic_t volatile reporting = 0;
    if(reporting)
    {
      signal(sig, SIG_DFL);
      raise(sig);
      ::tts::_::exit_now();
    }
    reporting = 1;
    ::tts::_::report_crash(::tts::_::signal_name(sig), sig == SIGABRT ? nullptr : info->si_addr);
    ::tts::_::perform_abort(sig);
  }
}
namespace tts::_
{
  inline bool alternate_stack_ready()
  {
    alignas(16) static char buffer[ 64u * 1024u ] = {};
    static bool const       that                  = []
    {
      stack_t alt  = {};
      alt.ss_sp    = buffer;
      alt.ss_size  = sizeof(buffer);
      alt.ss_flags = 0;
      return sigaltstack(&alt, nullptr) == 0;
    }();
    return that;
  }
  struct crash_guard
  {
    TTS_NOINLINE crash_guard()
    {
      if(!armed_) return;
      struct sigaction action = {};
      action.sa_sigaction     = &tts_crash_handler;
      action.sa_flags         = SA_SIGINFO | (alternate_stack_ready() ? SA_ONSTACK : 0);
      sigemptyset(&action.sa_mask);
      for(std::size_t i = 0; i < crash_signal_count; ++i)
        sigaction(crash_signals[ i ], &action, &previous_[ i ]);
    }
    TTS_NOINLINE ~crash_guard()
    {
      if(!armed_) return;
      for(std::size_t i = 0; i < crash_signal_count; ++i)
        sigaction(crash_signals[ i ], &previous_[ i ], nullptr);
    }
    crash_guard(crash_guard const&)            = delete;
    crash_guard& operator=(crash_guard const&) = delete;
  private:
    struct sigaction previous_[ crash_signal_count ] = {};
    bool             armed_                          = crash_guard_enabled();
  };
}
#endif
#if defined(__EMSCRIPTEN__)
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <csignal>
#include <sys/time.h>
#endif
namespace tts::_
{
  inline nanoseconds              watchdog_ns = 0;
  TTS_NOINLINE inline nanoseconds default_timeout_ns()
  {
    static nanoseconds that = ::tts::arguments().value<unsigned long long>("--timeout") * 1'000'000;
    return that;
  }
  TTS_NOINLINE inline void report_timeout()
  {
    ::tts::text detail {"still running after %s",
                        format_duration(static_cast<double>(watchdog_ns)).data()};
    ::tts::text line {"TEST: '%s' - @@ TIMEOUT @@ %s", current_test, detail.data()};
    report_abort(line.data(), "TIMEOUT", detail.data());
  }
}
#if defined(__EMSCRIPTEN__)
namespace tts::_
{
  struct watchdog
  {
    explicit watchdog(nanoseconds)
    {
    }
  };
}
#elif defined(_WIN32)
namespace tts::_
{
  inline VOID CALLBACK watchdog_expired(PVOID, BOOLEAN)
  {
    static bool reporting = false;
    if(reporting) exit_now();
    reporting = true;
    report_timeout();
    perform_abort(0);
  }
  struct watchdog
  {
    TTS_NOINLINE explicit watchdog(nanoseconds ns)
    {
      if(!ns) return;
      watchdog_ns = ns;
      CreateTimerQueueTimer(&timer_,
                            nullptr,
                            &watchdog_expired,
                            nullptr,
                            static_cast<DWORD>(ns / 1'000'000u),
                            0,
                            WT_EXECUTEINTIMERTHREAD);
    }
    TTS_NOINLINE ~watchdog()
    {
      if(timer_) DeleteTimerQueueTimer(nullptr, timer_, INVALID_HANDLE_VALUE);
    }
    watchdog(watchdog const&)            = delete;
    watchdog& operator=(watchdog const&) = delete;
    HANDLE    timer_                     = nullptr;
  };
}
#else
extern "C"
{
  [[noreturn]] inline void tts_watchdog_expired(int)
  {
    static bool reporting = false;
    if(reporting) ::tts::_::exit_now();
    reporting = true;
    ::tts::_::report_timeout();
    ::tts::_::perform_abort(0);
  }
}
namespace tts::_
{
  struct watchdog
  {
    TTS_NOINLINE explicit watchdog(nanoseconds ns)
    {
      if(!ns) return;
      watchdog_ns             = ns;
      struct sigaction action = {};
      action.sa_handler       = &tts_watchdog_expired;
      action.sa_flags         = 0;
      sigemptyset(&action.sa_mask);
      sigaction(SIGALRM, &action, &previous_);
      itimerval deadline {};
      deadline.it_value.tv_sec  = static_cast<time_t>(ns / 1'000'000'000u);
      deadline.it_value.tv_usec = static_cast<suseconds_t>((ns % 1'000'000'000u) / 1000u);
      setitimer(ITIMER_REAL, &deadline, nullptr);
      armed_ = true;
    }
    TTS_NOINLINE ~watchdog()
    {
      if(!armed_) return;
      itimerval off {};
      setitimer(ITIMER_REAL, &off, nullptr);
      sigaction(SIGALRM, &previous_, nullptr);
    }
    watchdog(watchdog const&)            = delete;
    watchdog& operator=(watchdog const&) = delete;
  private:
    struct sigaction previous_ = {};
    bool             armed_    = false;
  };
}
#endif
namespace tts::_
{
#if defined(_WIN32)
  inline bool ends_directory_part(char c)
  {
    return c == '/' || c == '\\' || c == ':';
  }
#else
  inline bool ends_directory_part(char c)
  {
    return c == '/';
  }
#endif
  TTS_NOINLINE inline std::size_t
  length_without(char const* suffix, char const* name, std::size_t length)
  {
    std::size_t const count = strlen(suffix);
    if(length <= count) return length;
    char const* last = name + length - count;
    for(std::size_t i = 0; i < count; ++i)
    {
      char const c = last[ i ];
      if((c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c) != suffix[ i ]) return length;
    }
    return length - count;
  }
  TTS_NOINLINE inline ::tts::text program_name(char const* program)
  {
    char const* base = program ? program : "";
    for(char const* p = base; *p; ++p)
      if(ends_directory_part(*p)) base = p + 1;
    std::size_t length = strlen(base);
    length             = length_without(".js", base, length);
    length             = length_without(".exe", base, length);
    return length == 0 ? ::tts::text {"tts"} : ::tts::text {"%.*s", static_cast<int>(length), base};
  }
}
namespace tts::_
{
  struct shard_spec
  {
    bool         active = false;
    unsigned int index  = 0;
    unsigned int total  = 1;
    bool         selects(std::size_t position) const
    {
      return !active || (position % total == index);
    }
    std::size_t count(std::size_t suite_size) const
    {
      if(!active) return suite_size;
      if(suite_size <= index) return 0;
      return (suite_size - index - 1) / total + 1;
    }
  };
  TTS_DISABLE_WARNING_PUSH
  TTS_DISABLE_WARNING_CRT_SECURE
  TTS_NOINLINE inline shard_spec parse_shard(char const* raw, bool& ok)
  {
    unsigned int i    = 0;
    unsigned int n    = 0;
    char         rest = '\0';
    bool const   dash = strchr(raw, '-') != nullptr;
    ok                = !dash && sscanf(raw, "%u/%u%c", &i, &n, &rest) == 2 && i < n;
    return ok ? shard_spec {true, i, n} : shard_spec {};
  }
  TTS_NOINLINE inline shard_spec selected_shard()
  {
    ::tts::text raw = ::tts::arguments().value<::tts::text>("--shard");
    bool        ok  = true;
    return raw.is_empty() ? shard_spec {} : parse_shard(raw.data(), ok);
  }
  TTS_DISABLE_WARNING_POP
}
namespace tts::_
{
  TTS_NOINLINE inline ::tts::text capture_file_path(::tts::text const& path,
                                                    char const*        program,
                                                    char const*        extension,
                                                    shard_spec const&  shard)
  {
    if(path.is_empty() || path.data()[ path.size() - 1 ] != '/') return path;
    ::tts::text file {"%s%s", path.data(), program_name(program).data()};
    if(shard.active) file += ::tts::text {".shard%u", shard.index};
    file += ::tts::text {".%s", extension};
    return file;
  }
  struct shared_sink : ::tts::output_sink
  {
    shared_sink(::tts::output_sink& installed, ::tts::output_sink& capture)
        : installed_(&installed)
        , capture_(&capture)
    {
    }
    void write(::tts::text const& t) override
    {
      installed_->write(t);
      capture_->write(t);
    }
    void flush() override
    {
      installed_->flush();
    }
    void test_started(::tts::text const& name) override
    {
      installed_->test_started(name);
    }
    void
    assertion_failed(::tts::text const& location, ::tts::text const& message, bool fatal) override
    {
      installed_->assertion_failed(location, message, fatal);
    }
    void test_finished(::tts::text const& name,
                       bool               passed,
                       bool               invalid,
                       ::tts::nanoseconds duration_ns) override
    {
      installed_->test_finished(name, passed, invalid, duration_ns);
    }
    void suite_finished(::tts::counter fail_count, ::tts::counter invalid_count) override
    {
      installed_->suite_finished(fail_count, invalid_count);
    }
    void suite_metric(::tts::outcome kind, ::tts::counter count, ::tts::counter total) override
    {
      installed_->suite_metric(kind, count, total);
    }
    void suite_aborted(::tts::text const& reason, ::tts::counter not_run) override
    {
      installed_->suite_aborted(reason, not_run);
    }
    void finish() override
    {
      installed_->finish();
    }
  private:
    ::tts::output_sink* installed_;
    ::tts::output_sink* capture_;
  };
}
namespace tts::_
{
  TTS_NOINLINE inline bool is_integer(char const* value, long long least, long long most)
  {
    char*     end = nullptr;
    long long v   = strtoll(value, &end, 10);
    return end != value && *end == '\0' && v >= least && v <= most;
  }
  TTS_NOINLINE inline bool is_number(char const* value)
  {
    char*  end = nullptr;
    double v   = strtod(value, &end);
    return end != value && *end == '\0' && !is_nan(v);
  }
  TTS_NOINLINE inline bool is_shard(char const* value)
  {
    bool ok = false;
    parse_shard(value, ok);
    return ok;
  }
  TTS_NOINLINE inline bool accepts(known_option const& k, char const* value)
  {
    using enum option_value;
    switch(k.value)
    {
    case none: return true;
    case text: return *value != '\0';
    case shard: return is_shard(value);
    case integer: return is_integer(value, k.least, k.most);
    case number: return is_number(value);
    }
    return false;
  }
  TTS_NOINLINE inline ::tts::text invalid_option(options const& args)
  {
    for(auto const& k: known_options)
    {
      option o = find_option(args.argc, args.argv, nullptr, k.name);
      if(!o.is_valid()) continue;
      char const* raw   = o.raw_value();
      char const* value = raw ? raw : "";
      if(!(o.env_value && *value == '\0') && !accepts(k, value))
      {
        ::tts::text name = o.env_value ? env_var_name(k.name) : ::tts::text {k.name};
        return ::tts::text {"Invalid %s value '%s', expected %s", name.data(), value, k.expected};
      }
      if(k.value == option_value::none || o.env_value) continue;
      for(int i = 1; i < args.argc; ++i)
      {
        option      other(args.argv[ i ]);
        char const* again = other.raw_value() ? other.raw_value() : "";
        if(other.has_flag(k.name) && strcmp(again, value) != 0)
          return ::tts::text {"Option %s given twice, '%s' and '%s'", k.name, value, again};
      }
    }
    return {};
  }
}
namespace tts
{
  struct colorized_sink : output_sink
  {
    explicit colorized_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }
    void write(text const& t) override
    {
      char const* s = t.data();
      if(strcmp(s, "\n") == 0)
      {
        if(color_applied_) target_->write(text {"\033[0m"});
        color_applied_ = false;
        target_->write(t);
        return;
      }
      if(active_color_ && !color_applied_)
      {
        target_->write(text {active_color_});
        color_applied_ = true;
      }
      target_->write(t);
      if(revert_to_)
      {
        active_color_  = revert_to_;
        color_applied_ = false;
        revert_to_     = nullptr;
      }
    }
    void test_started([[maybe_unused]] text const& name) override
    {
      set_color(nullptr);
    }
    void assertion_failed([[maybe_unused]] text const& location,
                          [[maybe_unused]] text const& message,
                          [[maybe_unused]] bool        fatal) override
    {
      set_color("\033[31m");
    }
    void test_finished([[maybe_unused]] text const& name,
                       bool                         passed,
                       bool                         invalid,
                       [[maybe_unused]] nanoseconds duration_ns) override
    {
      if(invalid) set_color("\033[33m");
      else if(passed) set_color("\033[32m");
      else set_color(nullptr);
    }
    void suite_finished([[maybe_unused]] counter fail_count,
                        [[maybe_unused]] counter invalid_count) override
    {
      set_color("\033[1m");
    }
    void suite_metric(outcome                  kind,
                      [[maybe_unused]] counter count,
                      [[maybe_unused]] counter total) override
    {
      using enum outcome;
      revert_to_ = active_color_;
      switch(kind)
      {
      case success: set_color("\033[1;32m"); break;
      case failure: set_color("\033[1;31m"); break;
      case invalid: set_color("\033[1;33m"); break;
      }
    }
    void suite_aborted(text const&, counter) override
    {
      set_color("\033[31m");
    }
    void flush() override
    {
      target_->flush();
    }
  private:
    void set_color(char const* color)
    {
      active_color_  = color;
      color_applied_ = false;
    }
    output_sink* target_;
    char const*  active_color_  = nullptr;
    bool         color_applied_ = false;
    char const*  revert_to_     = nullptr;
  };
}
namespace tts
{
  struct diagnostics_sink : output_sink
  {
    explicit diagnostics_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }
    void write(text const& t) override
    {
      target_->write(t);
    }
    void assertion_failed(text const& location, text const& message, bool fatal) override
    {
      char const* loc = location.data();
      std::size_t len = strlen(loc);
      target_->write(text {"%.*s: %s: %s\n",
                           static_cast<int>(len - 2),
                           loc + 1,
                           fatal ? "fatal error" : "error",
                           message.data()});
    }
    void flush() override
    {
      target_->flush();
    }
  private:
    output_sink* target_;
  };
}
TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE
namespace tts::_
{
  TTS_NOINLINE inline ::tts::text json_escape(::tts::text const& t)
  {
    ::tts::text out;
    for(char c: t)
    {
      switch(c)
      {
      case '"': out += R"(\")"; break;
      case '\\': out += R"(\\)"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if(static_cast<unsigned char>(c) < 0x20)
          out += ::tts::text {"\\u%04x", static_cast<unsigned>(static_cast<unsigned char>(c))};
        else out += ::tts::text {"%c", c};
        break;
      }
    }
    return out;
  }
}
namespace tts
{
  struct json_sink : output_sink
  {
    explicit json_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }
    void write(text const&) override
    {
    }
    void test_started(text const& name) override
    {
      name_     = name;
      start_ns_ = _::now_ns();
    }
    void assertion_failed(text const& location, text const& message, bool fatal) override
    {
      char const* loc      = location.data();
      std::size_t len      = strlen(loc);
      auto        stripped = text {"%.*s", static_cast<int>(len - 2), loc + 1};
      char const* colon    = strrchr(stripped.data(), ':');
      text        file =
      colon ? text {"%.*s", static_cast<int>(colon - stripped.data()), stripped.data()} : stripped;
      int line = 0;
      if(colon) sscanf(colon + 1, "%d", &line);
      if(!current_failures_.is_empty()) current_failures_ += ",";
      current_failures_ += text {R"({"location":{"file":"%s","line":%d},"message":"%s",)"
                                 R"("fatal":%s})",
                                 _::json_escape(file).data(),
                                 line,
                                 _::json_escape(message).data(),
                                 fatal ? "true" : "false"};
    }
    void
    test_finished(text const& name, bool passed, bool invalid, nanoseconds duration_ns) override
    {
      char const* status = "failed";
      if(invalid)
      {
        status = "invalid";
        ++invalid_count_;
      }
      else if(passed)
      {
        status = "passed";
        ++passed_count_;
      }
      else ++failed_count_;
      add(name, status, !_::matches_tag(_::current_tag, passed, invalid), duration_ns, text {});
    }
    void suite_aborted(text const& reason, counter not_run) override
    {
      not_run_count_ = not_run;
      ++aborted_count_;
      add(name_,
          "aborted",
          !_::abort_matches_tag(_::current_tag, ::tts::fatal_error_status),
          _::now_ns() - start_ns_,
          text {R"("reason":"%s",)", _::json_escape(reason).data()});
    }
    TTS_NOINLINE text render() const
    {
      counter total = passed_count_ + failed_count_ + invalid_count_ + aborted_count_;
      return text {R"({"tests":[%s],"summary":{"total":%llu,"passed":%llu,"failed":%llu,)"
                   R"("invalid":%llu,"aborted":%llu,"not_run":%llu,"unexpected":%llu,)"
                   R"("duration_ns":%llu}})",
                   body_.data(),
                   total,
                   passed_count_,
                   failed_count_,
                   invalid_count_,
                   aborted_count_,
                   not_run_count_,
                   unexpected_count_,
                   total_duration_ns_};
    }
    TTS_NOINLINE void dump(output_sink& target)
    {
      target.write(render());
      clear();
    }
    TTS_NOINLINE void dump()
    {
      stdout_sink target;
      dump(target);
    }
    TTS_NOINLINE void clear()
    {
      body_              = text {};
      current_failures_  = text {};
      passed_count_      = 0;
      failed_count_      = 0;
      invalid_count_     = 0;
      aborted_count_     = 0;
      not_run_count_     = 0;
      unexpected_count_  = 0;
      total_duration_ns_ = 0;
    }
    void finish() override
    {
      dump(*target_);
    }
  private:
    TTS_NOINLINE void add(text const& name,
                          char const* status,
                          bool        unexpected,
                          nanoseconds duration_ns,
                          text const& reason)
    {
      if(unexpected) ++unexpected_count_;
      total_duration_ns_ += duration_ns;
      if(!body_.is_empty()) body_ += ",";
      body_             += text {R"({"name":"%s","status":"%s","expected":"%s","unexpected":%s,)"
                                 R"("duration_ns":%llu,%s"failures":[%s]})",
                                 _::json_escape(name).data(),
                                 status,
                                 _::tag_name(_::current_tag),
                                 unexpected ? "true" : "false",
                                 duration_ns,
                                 reason.data(),
                                 current_failures_.data()};
      current_failures_  = text {};
    }
    output_sink* target_;
    text         body_;
    text         current_failures_;
    text         name_;
    nanoseconds  start_ns_          = 0;
    counter      passed_count_      = 0;
    counter      failed_count_      = 0;
    counter      invalid_count_     = 0;
    counter      aborted_count_     = 0;
    counter      not_run_count_     = 0;
    counter      unexpected_count_  = 0;
    nanoseconds  total_duration_ns_ = 0;
  };
}
TTS_DISABLE_WARNING_POP
namespace tts::_
{
  TTS_NOINLINE inline ::tts::text xml_escape(::tts::text const& t)
  {
    ::tts::text out;
    for(char c: t)
    {
      switch(c)
      {
      case '&': out += "&amp;"; break;
      case '<': out += "&lt;"; break;
      case '>': out += "&gt;"; break;
      case '"': out += "&quot;"; break;
      case '\'': out += "&apos;"; break;
      default:
        if(static_cast<unsigned char>(c) >= 0x20 || c == '\t' || c == '\n' || c == '\r')
          out += ::tts::text {"%c", c};
        break;
      }
    }
    return out;
  }
}
namespace tts
{
  struct junit_sink : output_sink
  {
    explicit junit_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }
    void write(text const&) override
    {
    }
    void test_started(text const& name) override
    {
      name_     = name;
      start_ns_ = _::now_ns();
    }
    void assertion_failed(text const&           location,
                          text const&           message,
                          [[maybe_unused]] bool fatal) override
    {
      char const* loc = location.data();
      std::size_t len = strlen(loc);
      if(!current_failures_.is_empty()) current_failures_ += "&#10;";
      current_failures_ +=
      text {"%.*s: %s", static_cast<int>(len - 2), loc + 1, _::xml_escape(message).data()};
      if(first_failure_.is_empty()) first_failure_ = _::xml_escape(message);
    }
    void
    test_finished(text const& name, bool passed, bool invalid, nanoseconds duration_ns) override
    {
      auto        tag     = _::current_tag;
      char const* outcome = "failed";
      if(invalid) outcome = "invalid";
      else if(passed) outcome = "passed";
      if(tag == expected_outcome::pass)
      {
        if(invalid)
        {
          char const* reason = ::tts::global_runtime.invalid_status ? "invalid" : "no check";
          add_failure(name, duration_ns, text {reason}, false);
        }
        else if(!passed) add_failure(name, duration_ns, first_failure_, false);
        else add(name, duration_ns, text {});
      }
      else if(_::matches_tag(tag, passed, invalid))
      {
        if(passed) add(name, duration_ns, text {});
        else add_skipped(name, duration_ns, text {"%s, tagged %s", outcome, _::tag_name(tag)});
      }
      else
      {
        add_failure(name, duration_ns, text {"%s, tagged %s", outcome, _::tag_name(tag)}, false);
      }
    }
    void suite_aborted(text const& reason, counter not_run) override
    {
      not_run_count_   = not_run;
      auto duration_ns = _::now_ns() - start_ns_;
      auto escaped     = _::xml_escape(reason);
      if(_::abort_matches_tag(_::current_tag, ::tts::fatal_error_status))
      {
        add_skipped(name_,
                    duration_ns,
                    text {"aborted, tagged %s: %s", _::tag_name(_::current_tag), escaped.data()});
      }
      else add_failure(name_, duration_ns, escaped, true);
    }
    TTS_NOINLINE text render() const
    {
      double seconds = static_cast<double>(total_duration_ns_) / 1'000'000'000.0;
      text   properties;
      if(not_run_count_ != 0)
        properties = text {R"(    <properties><property name="not_run" value="%llu"/></properties>)"
                           "\n",
                           not_run_count_};
      return text {"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                   R"(<testsuites><testsuite name="%s" tests="%llu" failures="%llu" errors="%llu")"
                   R"( skipped="%llu" time="%.6f">)"
                   "\n%s%s  </testsuite></testsuites>\n",
                   suite_name().data(),
                   tests_count_,
                   failures_count_,
                   errors_count_,
                   skipped_count_,
                   seconds,
                   properties.data(),
                   body_.data()};
    }
    TTS_NOINLINE void dump(output_sink& target)
    {
      target.write(render());
      clear();
    }
    TTS_NOINLINE void dump()
    {
      stdout_sink target;
      dump(target);
    }
    TTS_NOINLINE void clear()
    {
      body_              = text {};
      current_failures_  = text {};
      first_failure_     = text {};
      tests_count_       = 0;
      failures_count_    = 0;
      errors_count_      = 0;
      skipped_count_     = 0;
      not_run_count_     = 0;
      total_duration_ns_ = 0;
    }
    void finish() override
    {
      dump(*target_);
    }
  private:
    TTS_NOINLINE static text suite_name()
    {
      auto const& args = ::tts::arguments();
      return _::xml_escape(_::program_name(args.is_valid() ? args.argv[ 0 ] : nullptr));
    }
    TTS_NOINLINE void add(text const& name, nanoseconds duration_ns, text const& child)
    {
      ++tests_count_;
      total_duration_ns_ += duration_ns;
      body_ += text {R"(    <testcase name="%s" classname="%s" file="%s" line="%d" time="%.6f")",
                     _::xml_escape(name).data(),
                     suite_name().data(),
                     _::xml_escape(text {_::current_file}).data(),
                     _::current_line,
                     static_cast<double>(duration_ns) / 1'000'000'000.0};
      if(child.is_empty()) body_ += "/>\n";
      else body_ += text {">%s</testcase>\n", child.data()};
      current_failures_ = text {};
      first_failure_    = text {};
    }
    TTS_NOINLINE void add_skipped(text const& name, nanoseconds duration_ns, text const& message)
    {
      ++skipped_count_;
      if(current_failures_.is_empty())
        add(name, duration_ns, text {R"(<skipped message="%s"/>)", message.data()});
      else
        add(
        name,
        duration_ns,
        text {R"(<skipped message="%s">%s</skipped>)", message.data(), current_failures_.data()});
    }
    TTS_NOINLINE void
    add_failure(text const& name, nanoseconds duration_ns, text const& message, bool error)
    {
      char const* element = error ? "error" : "failure";
      if(error) ++errors_count_;
      else ++failures_count_;
      add(
      name,
      duration_ns,
      text {
      R"(<%s message="%s">%s</%s>)", element, message.data(), current_failures_.data(), element});
    }
    output_sink* target_;
    text         body_;
    text         current_failures_;
    text         first_failure_;
    text         name_;
    nanoseconds  start_ns_          = 0;
    counter      tests_count_       = 0;
    counter      failures_count_    = 0;
    counter      errors_count_      = 0;
    counter      skipped_count_     = 0;
    counter      not_run_count_     = 0;
    nanoseconds  total_duration_ns_ = 0;
  };
}
namespace tts
{
  struct tap_sink : output_sink
  {
    explicit tap_sink(output_sink& target = output_handler::default_sink())
        : target_(&target)
    {
    }
    void write(text const&) override
    {
    }
    void test_started(text const& name) override
    {
      name_ = name;
    }
    void test_finished(text const&                  name,
                       bool                         passed,
                       [[maybe_unused]] bool        invalid,
                       [[maybe_unused]] nanoseconds duration_ns) override
    {
      add(passed, name);
    }
    void suite_aborted(text const& reason, counter not_run) override
    {
      add(false, name_);
      not_run_  = not_run;
      body_    += text {"Bail out! %s\n", reason.data()};
    }
    TTS_NOINLINE text render() const
    {
      return text {"TAP version 13\n1..%llu\n", count_ + not_run_} + body_;
    }
    TTS_NOINLINE void dump(output_sink& target)
    {
      target.write(render());
      clear();
    }
    TTS_NOINLINE void dump()
    {
      stdout_sink target;
      dump(target);
    }
    TTS_NOINLINE void clear()
    {
      body_    = text {};
      count_   = 0;
      not_run_ = 0;
    }
    void finish() override
    {
      dump(*target_);
    }
  private:
    TTS_NOINLINE void add(bool passed, text const& name)
    {
      ++count_;
      body_ += text {"%s %llu - ", passed ? "ok" : "not ok", count_};
      for(char c: name)
      {
        if(c == '#' || c == '\\') body_ += text {"\\%c", c};
        else if(c == '\n' || c == '\r') body_ += " ";
        else body_ += text {"%c", c};
      }
      if(_::current_tag != expected_outcome::pass)
        body_ += text {" # TODO %s", _::tag_name(_::current_tag)};
      body_ += "\n";
    }
    output_sink* target_;
    text         body_;
    text         name_;
    counter      count_   = 0;
    counter      not_run_ = 0;
  };
}
namespace tts::_
{
  inline constexpr sink_entry built_in_sinks[] =
  { {"colored"    , &build_sink<::tts::colorized_sink>          }
  , {"tap"        , &build_sink<::tts::tap_sink>        , "tap" }
  , {"diagnostics", &build_sink<::tts::diagnostics_sink>        }
  , {"json"       , &build_sink<::tts::json_sink>       , "json"}
  , {"junit"      , &build_sink<::tts::junit_sink>      , "xml" }
  };
  struct sink_table
  {
    TTS_NOINLINE sink_table()
    {
      for(auto const& s: built_in_sinks)
        add(s);
      for(auto const& s: registered_sinks())
        add(s);
    }
    TTS_NOINLINE void add(sink_entry const& s)
    {
      auto const* known = find(::tts::text {s.name});
      if(!known) entries.push_back(s);
      else if(known->build != s.build || strcmp(known->extension, s.extension) != 0)
        duplicate = s.name;
    }
    TTS_NOINLINE sink_entry const* find(::tts::text const& name) const
    {
      for(auto const& s: entries)
        if(name == s.name) return &s;
      return nullptr;
    }
    TTS_NOINLINE ::tts::text names() const
    {
      ::tts::text that;
      for(auto const& s: entries)
        that += ::tts::text {that.is_empty() ? "%s" : ", %s", s.name};
      return that;
    }
    TTS_NOINLINE ::tts::text error(::tts::text const& name) const
    {
      if(duplicate) return ::tts::text {"Two sinks are registered as '%s'", duplicate};
      if(name.is_empty() || find(name)) return {};
      return ::tts::text {
      "Unknown --sink value '%s', expected one of: %s", name.data(), names().data()};
    }
    buffer<sink_entry> entries   = {};
    char const*        duplicate = nullptr;
  };
}
namespace tts::_
{
  inline constexpr auto usage_text =
  R"(
Flags:
  -h, --help        Display this help message
  -x, --hex         Print the floating results in hexfloat mode
  -s, --scientific  Print the floating results in scientific mode
  -v, --verbose     Display tests results regardless of their status.
  -q, --quiet       Display only the seed and the summary of the run.
  --allow-empty     Do not fail when the test suite registers no test.
  --dry             Print registered test names without running them.
  --no-crash-guard  Leave a crash to the system instead of naming the case that caused it.
Parameters:
  --precision=arg   Set the precision for displaying floating point values
  --seed=arg        Set the seed of the random generator (default is the time in seconds)
  --capture=path    Capture this run's output and write it to path instead of stdout,
                    or into the directory path when it ends with /
  --shard=i/n       Only run the tests in shard i of n (0 <= i < n), for CI parallelization
  --sink=name       Format the output as name, one of: %s
  --timeout=arg     Kill the run when a case is still going after arg milliseconds
Range specifics Parameters:
  --loop=arg        Repeat each range check arg times
  --ulpmax=arg      Replace the ULP bound of every range check by arg
  --valmax=arg      Generate tts::sweep, tts::sample, and tts::randoms at arg or below
  --valmin=arg      Generate tts::sweep, tts::sample, and tts::randoms at arg or above
Benchmark Parameters:
  -d, --dump        Append the ns/elem of the rows of each benchmark to <title>.csv
  --dump=prefix     Same, to <prefix><title>.csv
  --epochs=arg      Measure arg epochs in each repetition of each function
  --warmup=arg      Run arg warmup passes before the first epoch of each function
  --repetitions=arg Measure each function arg times
)";
  TTS_NOINLINE inline int usage(char const* name, ::tts::text const& sinks)
  {
    printf("TTS Unit Tests Driver\nUsage: %s [OPTION...]", name);
    printf(usage_text, sinks.data());
    return 0;
  }
}
TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE
int TTS_CUSTOM_DRIVER_FUNCTION([[maybe_unused]] int argc, [[maybe_unused]] char const** argv)
{
  ::tts::initialize(argc, argv);
  ::tts::_::sink_table const sinks;
  if(::tts::arguments()("-h", "--help")) return ::tts::_::usage(argv[ 0 ], sinks.names());
  ::tts::text sink_name = ::tts::arguments().value<::tts::text>("--sink");
  if constexpr(!::tts::_::use_main) sink_name = ::tts::text {};
  ::tts::text error = ::tts::_::invalid_option(::tts::arguments());
  if(error.is_empty()) error = sinks.error(sink_name);
  if(!error.is_empty())
  {
    ::tts::output().writeln(error);
    ::tts::global_runtime.unexpected();
    return 1;
  }
  auto const* selected = sink_name.is_empty() ? nullptr : sinks.find(sink_name);
  auto        shard    = ::tts::_::selected_shard();
  if constexpr(!::tts::_::use_main) shard.active = false;
  if(::tts::arguments()("--dry"))
  {
    std::size_t position = 0;
    for(auto const& t: ::tts::_::suite())
    {
      if(!shard.selects(position++)) continue;
      ::tts::text line {t.name};
      if(!t.types.is_empty()) line += " <" + t.types + ">";
      if(!t.contexts.is_empty()) line += " [" + t.contexts + "]";
      ::tts::output().writeln(line);
    }
    return 0;
  }
  ::tts::_::set_verbose(::tts::arguments()("-v", "--verbose"));
  ::tts::_::set_quiet(::tts::arguments()("-q", "--quiet"));
  ::tts::text capture_path =
  ::tts::_::capture_file_path(::tts::arguments().value<::tts::text>("--capture"),
                              argc > 0 ? argv[ 0 ] : nullptr,
                              selected ? selected->extension : "txt",
                              shard);
  ::tts::_::file_guard capture_file;
  if(!capture_path.is_empty())
  {
    capture_file = ::tts::_::file_guard {fopen(capture_path.data(), "w")};
    if(!capture_file)
    {
      ::tts::output().writeln("Unable to open '%s' for writing (--capture)", capture_path.data());
      return 1;
    }
  }
  ::tts::output_sink& installed_sink = ::tts::output().sink();
  ::tts::gathering_sink capture_sink;
  ::tts::output_sink& capture_target = capture_file ? static_cast<::tts::output_sink&>(capture_sink)
                                                    : ::tts::output_handler::default_sink();
  ::tts::output_sink* selected_sink  = selected ? selected->build(capture_target) : nullptr;
  ::tts::_::shared_sink shared_candidate {installed_sink, capture_sink};
  if(selected_sink) ::tts::output().sink(*selected_sink);
  else if(bool const custom_sink = &installed_sink != &::tts::output_handler::default_sink();
          capture_file && custom_sink)
    ::tts::output().sink(shared_candidate);
  else if(capture_file) ::tts::output().sink(capture_sink);
  auto        nb_tests   = shard.count(::tts::_::suite().size());
  std::size_t done_tests = 0;
  auto        seed       = ::tts::random_seed();
  ::tts::set_random_seed(static_cast<std::uint64_t>(seed));
  ::tts::output().writeln(
  "Random seed: %d (rerun with --seed=%d to reproduce this run)", seed, seed);
  if(shard.active)
    ::tts::output().writeln("Shard: %u/%u (%zu test%s selected)",
                            shard.index,
                            shard.total,
                            nb_tests,
                            nb_tests > 1 ? "s" : "");
  ::tts::_::abort_epilogue =
  ::tts::_::callable {[ &capture_file, &capture_sink, &installed_sink ]()
                      {
                        if(capture_file)
                        {
                          ::tts::output().sink(installed_sink);
                          fputs(capture_sink.content().data(),
                                capture_file.get());
                          fflush(capture_file.get());
                        }
                      }};
  try
  {
    std::size_t position = 0;
    for(auto& t: ::tts::_::suite())
    {
      if(!shard.selects(position++)) continue;
      auto test_count                      = ::tts::global_runtime.test_count;
      auto failure_count                   = ::tts::global_runtime.failure_count;
      ::tts::global_runtime.fail_status    = false;
      ::tts::global_runtime.invalid_status = false;
      ::tts::output().test_started(::tts::text {t.name});
      if(!::tts::is_quiet()) ::tts::output().writeln("TEST: '%s'", t.name);
      ::tts::output().flush();
      ::tts::_::remaining_tests = nb_tests - done_tests - 1;
      ::tts::global_runtime.start_case();
      {
        [[maybe_unused]] ::tts::_::crash_guard guard {};
        [[maybe_unused]] ::tts::_::watchdog    deadline {
        t.timeout_set ? t.timeout_ns : ::tts::_::default_timeout_ns()};
        t();
      }
      auto duration_ns = ::tts::global_runtime.end_case();
      done_tests++;
      bool invalid =
      (test_count == ::tts::global_runtime.test_count) || ::tts::global_runtime.invalid_status;
      bool passed = !invalid && (failure_count == ::tts::global_runtime.failure_count);
      bool matches_expectation = ::tts::_::matches_tag(t.tag, passed, invalid);
      if(invalid) ::tts::global_runtime.invalid();
      if(!matches_expectation) ::tts::global_runtime.unexpected();
      ::tts::output().test_finished(::tts::text {t.name}, passed, invalid, duration_ns);
      ::tts::text duration_txt = ::tts::_::format_duration(static_cast<double>(duration_ns));
      if(t.tag != ::tts::expected_outcome::pass && !matches_expectation)
      {
        if(!::tts::is_quiet())
          ::tts::output().writeln("TEST: '%s' - ** UNEXPECTED ** (tagged %s) (%s)",
                                  t.name,
                                  ::tts::_::tag_name(t.tag),
                                  duration_txt.data());
        ::tts::output().flush();
      }
      else if(invalid)
      {
        if(!::tts::is_quiet())
        {
          char const* what = ::tts::global_runtime.invalid_status ? "INVALID" : "EMPTY";
          ::tts::text line = ::tts::is_verbose()
                             ? ::tts::text {"  [!!]: %s TEST CASE (%s)", what, duration_txt.data()}
                             : ::tts::text {"  [!!]: %s TEST CASE", what};
          ::tts::output().writeln(line);
        }
        ::tts::output().flush();
      }
      else if(passed)
      {
        if(!::tts::is_quiet())
        {
          ::tts::text line =
          ::tts::is_verbose()
          ? ::tts::text {"TEST: '%s' - [PASSED] (%s)", t.name, duration_txt.data()}
          : ::tts::text {"TEST: '%s' - [PASSED]", t.name};
          ::tts::output().writeln(line);
        }
        ::tts::output().flush();
      }
      else if(::tts::is_verbose() && !::tts::is_quiet())
      {
        ::tts::output().writeln("TEST: '%s' - (%s)", t.name, duration_txt.data());
        ::tts::output().flush();
      }
    }
  }
  catch(::tts::_::fatal_signal&)
  {
    ::tts::global_runtime.end_case();
    ::tts::global_runtime.unexpected();
    ::tts::output().suite_aborted(::tts::text {"EARLY FAILURE"}, ::tts::_::remaining_tests);
    if(!::tts::is_quiet())
      ::tts::output().writeln("@@ ABORTING DUE TO EARLY FAILURE @@ - %llu case%s not run",
                              ::tts::_::remaining_tests,
                              ::tts::_::remaining_tests == 1 ? "" : "s");
  }
  int exit_code = 0;
  if constexpr(::tts::_::use_main)
  {
    exit_code = ::tts::report(0, 0);
    ::tts::output().finish();
  }
  if(selected_sink || capture_file) ::tts::output().sink(installed_sink);
  delete selected_sink;
  if(capture_file) fputs(capture_sink.content().data(), capture_file.get());
  return exit_code;
}
TTS_DISABLE_WARNING_POP
#endif
namespace tts::_
{
  TTS_NOINLINE inline void report_type_hint(::tts::text const& type)
  {
    if(!::tts::is_verbose() && !type.is_empty())
      ::tts::output().writeln(">  With <T = %s>", type.data());
  }
  TTS_NOINLINE inline void report_pass(char const* location, char const* message)
  {
    if(::tts::is_detailed())
    {
      ::tts::output().writeln("  [+] %s : %s", location, message);
    }
  }
  TTS_NOINLINE inline void
  report_fail(char const* location, char const* message, ::tts::text const& type)
  {
    report_type_hint(type);
    ::tts::output().assertion_failed(::tts::text {location}, ::tts::text {message}, false);
    if(!::tts::is_quiet())
    {
      ::tts::output().writeln("  [X] %s : ** FAILURE ** : %s", location, message);
    }
  }
  TTS_NOINLINE inline void
  report_fatal(char const* location, char const* message, ::tts::text const& type)
  {
    report_type_hint(type);
    ::tts::output().assertion_failed(::tts::text {location}, ::tts::text {message}, true);
    ::tts::output().writeln("  [@] %s : @@ FATAL @@ : %s", location, message);
  }
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_PASS(...)
#else
#define TTS_PASS(...)                                                                              \
  do                                                                                               \
  {                                                                                                \
    ::tts::global_runtime.pass();                                                                  \
    ::tts::_::report_pass(::tts::_::source_location::current().data(),                             \
                          ::tts::text {__VA_ARGS__}.data());                                       \
  } while(0)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_FAIL(...)
#else
#define TTS_FAIL(...)                                                                              \
  do                                                                                               \
  {                                                                                                \
    ::tts::global_runtime.fail();                                                                  \
    if(!::tts::global_runtime.fail_status) ::tts::global_runtime.fail_status = true;               \
    ::tts::_::report_fail(::tts::_::source_location::current().data(),                             \
                          ::tts::text {__VA_ARGS__}.data(),                                        \
                          ::tts::_::current_type);                                                 \
  } while(0)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_FATAL(...)
#else
#define TTS_FATAL(...)                                                                             \
  do                                                                                               \
  {                                                                                                \
    ::tts::global_runtime.fail();                                                                  \
    if(!::tts::global_runtime.fail_status) ::tts::global_runtime.fail_status = true;               \
    ::tts::_::report_fatal(::tts::_::source_location::current().data(),                            \
                           ::tts::text {__VA_ARGS__}.data(),                                       \
                           ::tts::_::current_type);                                                \
    ::tts::fatal_error_status = true;                                                              \
    [[maybe_unused]] ::tts::_::logger _local_tts_fail_hard {};                                     \
  } while(0)
#endif
namespace tts::_
{
  struct check_site
  {
    char const* file    = "";
    int         line    = 0;
    bool        fatal   = false;
    char const* lhs     = "";
    char const* op      = "";
    char const* rhs     = "";
    char const* negated = "";
  };
  inline bool check_passed()
  {
    ::tts::global_runtime.pass();
    return ::tts::is_detailed();
  }
  TTS_NOINLINE inline void check_report(check_site const& site, ::tts::text const& message)
  {
    report_pass(source_location::current(site.file, site.line).data(), message.data());
  }
  TTS_NOINLINE inline logger check_failed(check_site const& site, ::tts::text const& message)
  {
    ::tts::global_runtime.fail();
    if(!::tts::global_runtime.fail_status) ::tts::global_runtime.fail_status = true;
    auto location = source_location::current(site.file, site.line);
    if(site.fatal)
    {
      report_fatal(location.data(), message.data(), current_type);
      ::tts::fatal_error_status = true;
      [[maybe_unused]] logger local_tts_fail_hard {};
    }
    else
    {
      report_fail(location.data(), message.data(), current_type);
    }
    return logger {};
  }
}
#define TTS_CHECK_SITE(FAILURE, LHS, OP, RHS, NEGATED)                                             \
  ::tts::_::check_site                                                                             \
  {                                                                                                \
    __builtin_FILE(), __builtin_LINE(), TTS_IS_FATAL_##FAILURE, LHS, OP, RHS, NEGATED              \
  }
#define TTS_IS_FATAL_TTS_FAIL  false
#define TTS_IS_FATAL_TTS_FATAL true
namespace tts::_
{
  struct probed_operands
  {
    std::size_t ordinal;
    text        lhs;
    text        rhs;
    bool        holds = false;
  };
  struct runtime_context
  {
    runtime_context& operator()()
    {
      return *this;
    }
    template<typename Message>
    TTS_NOINLINE logger pass(check_site const& site, Message const& message)
    {
      if(probing) return probed_verdict(true);
      ++ordinal;
      if(check_passed()) check_report(site, message());
      return logger {false};
    }
    template<typename Message>
    TTS_NOINLINE logger fail(check_site const& site, Message const& message)
    {
      if(probing) return probed_verdict(false);
      ++ordinal;
      return check_failed(site, message());
    }
    template<typename A, typename B> TTS_NOINLINE void operands(A const& a, B const& b)
    {
      if(!probing || !wanted(ordinal)) return;
      probed.emplace_back(ordinal, as_text(a), as_text(b));
    }
    TTS_NOINLINE logger probed_verdict(bool holds)
    {
      if(!probed.empty() && probed[ probed.size() - 1 ].ordinal == ordinal)
        probed[ probed.size() - 1 ].holds = holds;
      ++ordinal;
      return logger {false};
    }
    bool wanted(std::size_t which) const
    {
      for(std::size_t i = 0; i < wanted_count; ++i)
        if(wanted_ordinals[ i ] == which) return true;
      return false;
    }
    probed_operands const* probed_at(std::size_t which) const
    {
      for(auto const& p: probed)
        if(p.ordinal == which) return &p;
      return nullptr;
    }
    std::size_t             ordinal         = 0;
    bool                    probing         = false;
    std::size_t const*      wanted_ordinals = nullptr;
    std::size_t             wanted_count    = 0;
    buffer<probed_operands> probed          = {};
  };
  inline runtime_context current_runtime = {};
  struct constant_logger
  {
    template<typename Data> constexpr constant_logger& operator<<(Data const&)
    {
      return *this;
    }
  };
  struct constant_failure
  {
    check_site  site    = {};
    std::size_t ordinal = 0;
  };
  struct constant_context
  {
    static constexpr std::size_t capacity = 64;
    constexpr constant_context&  operator()()
    {
      return *this;
    }
    template<typename Message> constexpr constant_logger pass(check_site const&, Message const&)
    {
      ++passes;
      return {};
    }
    template<typename Message>
    constexpr constant_logger fail(check_site const& site, Message const&)
    {
      if(failures < capacity) failed[ failures ] = {site, passes + failures};
      ++failures;
      return {};
    }
    template<typename A, typename B> constexpr void operands(A const&, B const&) const
    {
    }
    std::size_t      passes             = 0;
    std::size_t      failures           = 0;
    constant_failure failed[ capacity ] = {};
  };
  struct direct
  {
    static constexpr void apply(auto& body, auto& ctx)
    {
      body(ctx);
    }
  };
  template<typename T> struct with_type
  {
    static constexpr void apply(auto& body, auto& ctx)
    {
      body(ctx, type<T> {});
    }
  };
  template<typename Body, typename Maker = direct> constexpr constant_context evaluate()
  {
    constant_context result {};
    Body             body {};
    Maker::apply(body, result);
    return result;
  }
  template<typename Body, typename Maker = direct>
  concept constant_evaluable =
  requires { typename std::integral_constant<std::size_t, evaluate<Body, Maker>().passes>; };
  template<typename Body, typename Maker>
  inline constexpr constant_context constant_outcome = evaluate<Body, Maker>();
  template<typename Body, typename Maker, std::size_t Recorded> struct failed_ordinals
  {
    static constexpr auto make()
    {
      struct
      {
        std::size_t at[ Recorded ] = {};
      } that {};
      for(std::size_t i = 0; i < Recorded; ++i)
        that.at[ i ] = constant_outcome<Body, Maker>.failed[ i ].ordinal;
      return that;
    }
    static constexpr auto value = make();
  };
  TTS_NOINLINE inline text constant_failure_message(check_site const&      site,
                                                    probed_operands const* probed)
  {
    if(site.op[ 0 ] == '\0') return text {"Constant evaluation: %s evaluates to false.", site.lhs};
    if(probed)
      return text {"Constant evaluation: %s %s %s is false, at run time %s %s %s.",
                   site.lhs,
                   site.op,
                   site.rhs,
                   probed->lhs.data(),
                   probed->holds ? site.op : site.negated,
                   probed->rhs.data()};
    return text {"Constant evaluation: %s %s %s is false.", site.lhs, site.op, site.rhs};
  }
  struct runtime_t
  {
    static constexpr char const*                                               name = "runtime";
    template<typename Maker = direct, bool = false, typename Body> static void run(Body body)
    {
      current_runtime.ordinal = 0;
      Maker::apply(body, current_runtime);
    }
  };
  struct constant_t
  {
    static constexpr char const* name = "constant";
    template<typename Maker = direct, bool Probe = false, typename Body> static void run(Body body)
    {
      constexpr constant_context const& outcome = constant_outcome<Body, Maker>;
      if(::tts::is_detailed())
        ::tts::output().writeln(">  In constant evaluation, %zu check%s passed",
                                outcome.passes,
                                outcome.passes > 1 ? "s" : "");
      for(std::size_t i = 0; i < outcome.passes; ++i)
        ::tts::global_runtime.pass();
      constexpr auto recorded =
      outcome.failures < constant_context::capacity ? outcome.failures : constant_context::capacity;
      if constexpr(recorded == 0) return;
      else
      {
        if constexpr(Probe)
        {
          constexpr auto const& ordinals  = failed_ordinals<Body, Maker, recorded>::value;
          current_runtime.probing         = true;
          current_runtime.wanted_ordinals = ordinals.at;
          current_runtime.wanted_count    = recorded;
          current_runtime.ordinal         = 0;
          Maker::apply(body, current_runtime);
          current_runtime.probing = false;
        }
        for(std::size_t i = 0; i < recorded; ++i)
        {
          auto const& failure = outcome.failed[ i ];
          check_failed(
          failure.site,
          constant_failure_message(failure.site, current_runtime.probed_at(failure.ordinal)));
        }
        current_runtime.probed = {};
        if(outcome.failures > recorded)
          check_failed(outcome.failed[ recorded - 1 ].site,
                       text {"Constant evaluation: %zu more failure%s past the %zu recorded.",
                             outcome.failures - recorded,
                             outcome.failures - recorded > 1 ? "s" : "",
                             recorded});
      }
    }
  };
  template<typename T>
  concept context = std::same_as<T, runtime_t> || std::same_as<T, constant_t>;
  template<typename... Contexts>
  inline constexpr bool has_runtime = (std::same_as<Contexts, runtime_t> || ...);
}
namespace tts
{
  inline constexpr _::runtime_t runtime = {};
  inline constexpr _::constant_t constant = {};
}
inline ::tts::_::runtime_context& local_tts_ctx()
{
  return ::tts::_::current_runtime;
}
namespace tts::_
{
  template<std::size_t N>
  using sized_unsigned_t =
  std::conditional_t<N == 1, std::uint8_t,
  std::conditional_t<N == 2, std::uint16_t,
  std::conditional_t<N == 4, std::uint32_t,
  std::conditional_t<N == 8, std::uint64_t, void>>>>;
  template<typename T, bool Signed = false>
  using sized_integer_t = std::conditional_t<Signed,
                                             std::make_signed_t<sized_unsigned_t<sizeof(T)>>,
                                             sized_unsigned_t<sizeof(T)>>;
}
namespace tts
{
#if defined(TTS_DOXYGEN_INVOKED)
  template<typename T> struct enumeration
  {
    static constexpr std::uint64_t last;
    static constexpr std::uint64_t index(T v) noexcept;
    static constexpr T value(std::uint64_t i) noexcept;
  };
#else
  template<typename T> struct enumeration;
#endif
  template<std::integral T>
    requires(!std::same_as<T, bool>)
  struct enumeration<T>
  {
  private:
    using u_t                 = _::sized_integer_t<T>;
    static constexpr u_t flip = std::is_signed_v<T> ? u_t(u_t(~u_t(0)) / 2 + 1) : u_t(0);
  public:
    static constexpr std::uint64_t last = u_t(~u_t(0));
    static constexpr std::uint64_t index(T v) noexcept
    {
      return u_t(u_t(v) ^ flip);
    }
    static constexpr T value(std::uint64_t i) noexcept
    {
      return T(u_t(u_t(i) ^ flip));
    }
  };
  template<> struct enumeration<bool>
  {
    static constexpr std::uint64_t last = 1;
    static constexpr std::uint64_t index(bool v) noexcept
    {
      return v ? 1 : 0;
    }
    static constexpr bool value(std::uint64_t i) noexcept
    {
      return i != 0;
    }
  };
  template<std::floating_point T>
    requires(sizeof(T) == 4 || sizeof(T) == 8)
  struct enumeration<T>
  {
  private:
    using u_t                 = _::sized_integer_t<T>;
    static constexpr u_t inf  = std::bit_cast<u_t>(std::numeric_limits<T>::infinity());
    static constexpr u_t sign = u_t(u_t(~u_t(0)) / 2 + 1);
  public:
    static constexpr std::uint64_t last = 2 * std::uint64_t(inf) + 1;
    static constexpr std::uint64_t index(T v) noexcept
    {
      auto b = std::bit_cast<u_t>(v);
      return b & sign ? inf - (b ^ sign) : inf + 1 + std::uint64_t(b);
    }
    static constexpr T value(std::uint64_t i) noexcept
    {
      return std::bit_cast<T>(u_t(i <= inf ? sign | (inf - i) : i - inf - 1));
    }
  };
}
namespace tts
{
  namespace _
  {
    template<typename T, typename V> struct builtin_conversion
    {
      static auto from(V const& v)
      {
        return static_cast<T>(v);
      }
    };
  }
  template<typename T, typename V> struct conversion
  {
  };
  template<typename T, typename V> auto convert_as(V const& v, type<T> const&)
  {
    if constexpr(requires { conversion<T, V>::from(v); }) return conversion<T, V>::from(v);
    else
    {
      static_assert(
      !requires { conversion<T, V>::from; },
      "[TTS] tts::conversion<T, V>::from does not accept a value of type V.");
      return _::builtin_conversion<T, V>::from(v);
    }
  }
  template<tts::_::sequence Seq, typename U> struct rebuild;
  template<template<typename, typename...> typename Seq, typename T, typename... S, typename U>
  struct rebuild<Seq<T, S...>, U>
  {
    using type = Seq<U, S...>;
  };
  template<template<typename, std::size_t> typename Seq, typename T, std::size_t N, typename U>
  struct rebuild<Seq<T, N>, U>
  {
    using type = Seq<U, N>;
  };
  template<typename T> auto produce(type<T> const& t, auto g, auto... others);
}
namespace tts::_
{
  template<typename T> struct builtin_generation
  {
    static auto make(auto g, auto... others)
    {
      return g(tts::type<T> {}, others...);
    }
  };
  template<sequence T> struct builtin_generation<T>
  {
    static auto make(auto g, auto... args)
    {
      using elmt_type  = std::remove_cvref_t<decltype(*begin(tts::_::declval<T>()))>;
      using value_type = decltype(produce(tts::type<elmt_type> {}, g, 0, 0ULL, args...));
      typename rebuild<T, value_type>::type that;
      auto                                  b  = begin(that);
      auto                                  e  = end(that);
      std::ptrdiff_t                        sz = e - b;
      for(std::ptrdiff_t i = 0; i < sz; ++i)
      {
        *b++ = produce(tts::type<value_type> {}, g, i, sz, args...);
      }
      return that;
    }
  };
}
namespace tts
{
  template<typename T> struct generation
  {
  };
  template<typename T> auto produce(type<T> const&, auto g, auto... others)
  {
    if constexpr(requires { generation<T>::make(g, others...); })
    {
      return generation<T>::make(g, others...);
    }
    else
    {
      static_assert(
      !requires { generation<T>::make; },
      "[TTS] tts::generation<T>::make does not accept the generator.");
      return _::builtin_generation<T>::make(g, others...);
    }
  }
  template<typename T> struct base_type
  {
    using type = T;
  };
  template<typename T> using base_type_t = typename base_type<T>::type;
  template<typename T> struct boolean_type
  {
    using type = bool;
  };
  template<typename T> using boolean_type_t = typename boolean_type<T>::type;
  namespace _
  {
    struct empty_limits
    {
    };
    template<typename T> struct common_limits
    {
      using b_t = base_type_t<T>;
      static_assert(std::numeric_limits<b_t>::is_specialized,
                    "Base type must have std::numeric_limits specialized");
      T valmax = static_cast<T>(std::numeric_limits<b_t>::max());
      T valmin = static_cast<T>(std::numeric_limits<b_t>::lowest());
      T zero   = static_cast<T>(0);
      T one    = static_cast<T>(1);
    };
    template<typename T> struct float_limits
    {
      using b_t = base_type_t<T>;
      static constexpr b_t get_maxflint()
      {
        if constexpr(sizeof(b_t) == 4) return static_cast<b_t>(0x1p+24);
        else return static_cast<b_t>(0x1p+53);
      }
      T nan            = static_cast<T>(std::numeric_limits<b_t>::quiet_NaN());
      T inf            = static_cast<T>(std::numeric_limits<b_t>::infinity());
      T minf           = static_cast<T>(-std::numeric_limits<b_t>::infinity());
      T mzero          = static_cast<T>(-0.0);
      T maxflint       = static_cast<T>(get_maxflint());
      T mindenormal    = static_cast<T>(std::numeric_limits<b_t>::denorm_min());
      T smallestposval = static_cast<T>(std::numeric_limits<b_t>::min());
      T mone           = static_cast<T>(-1.0);
    };
  }
}
namespace tts::_
{
  template<typename T, bool Complete = false> struct bounded_range
  {
    T             lo;
    T             hi;
    std::uint64_t samples = 0;
  };
  struct whole_sweep
  {
    template<typename T> constexpr bounded_range<T, true> operator()(T lo, T hi) const
    {
      return {lo, hi};
    }
  };
  struct whole_sample
  {
    std::uint64_t samples;
  };
}
namespace tts
{
#if defined(TTS_DOXYGEN_INVOKED)
  template<typename T> struct limits_set
  {
    using type = T;
    T valmax;
    T valmin;
    T zero;
    T one;
    T nan;
    T inf;
    T minf;
    T mzero;
    T maxflint;
    T mindenormal;
    T smallestposval;
    T mone;
  };
#else
  template<typename T>
  struct limits_set
      : _::common_limits<T>
      , std::conditional_t<std::floating_point<base_type_t<T>>, _::float_limits<T>, _::empty_limits>
  {
    using type = T;
  };
#endif
  template<typename T> inline auto limits(tts::type<T>)
  {
    return limits_set<T> {};
  }
  template<typename T> struct value
  {
    constexpr explicit value(T v)
        : seed(v)
    {
    }
    template<typename D> D operator()(tts::type<D>, auto...) const
    {
      return ::tts::convert_as(seed, type<D> {});
    }
    T seed;
  };
  template<typename T, typename U = T> struct logicals
  {
    constexpr logicals(T v, U k)
        : start(v)
        , range(k)
    {
    }
    template<typename D> auto operator()(tts::type<D>) const
    {
      return ::tts::convert_as((start % range) == 0, type<tts::boolean_type_t<D>> {});
    }
    template<typename D> auto operator()(tts::type<D>, auto idx, auto...) const
    {
      return ::tts::convert_as(((start + idx) % range) == 0, type<tts::boolean_type_t<D>> {});
    }
    T start;
    U range;
  };
  template<typename T, typename U = T> struct ramp
  {
    constexpr explicit ramp(T s)
        : start(s)
        , step(1)
    {
    }
    constexpr ramp(T s, U st)
        : start(s)
        , step(st)
    {
    }
    template<typename D> D operator()(tts::type<D>, auto idx, auto...) const
    {
      return ::tts::convert_as(start + idx * step, type<D> {});
    }
    template<typename D> D operator()(tts::type<D>) const
    {
      return ::tts::convert_as(start, type<D> {});
    }
    T start;
    U step;
  };
  template<typename T, typename U = T> struct reverse_ramp
  {
    constexpr explicit reverse_ramp(T s)
        : start(s)
        , step(1)
    {
    }
    constexpr reverse_ramp(T s, U st)
        : start(s)
        , step(st)
    {
    }
    template<typename D, typename I> D operator()(tts::type<D>, I idx, auto sz, auto...) const
    {
      auto const rev = static_cast<I>(sz) - 1 - idx;
      return ::tts::convert_as(start + rev * step, type<D> {});
    }
    template<typename D> D operator()(tts::type<D>) const
    {
      return ::tts::convert_as(start, type<D> {});
    }
    T start;
    U step;
  };
  template<typename T, typename U = T> struct between
  {
    constexpr between(T first, U last)
        : first_(first)
        , last_(last)
    {
    }
    template<typename D> D operator()(tts::type<D>, auto idx, auto sz, auto...) const
    {
      auto w1 = ::tts::convert_as(first_, type<D> {});
      auto w2 = ::tts::convert_as(last_, type<D> {});
      if constexpr(std::integral<D> && sizeof(D) <= sizeof(unsigned long long))
      {
        if(sz <= 1) return w1;
        using wide_t       = unsigned long long;
        bool const   up    = w1 <= w2;
        wide_t const range = up ? static_cast<wide_t>(w2) - static_cast<wide_t>(w1)
                                : static_cast<wide_t>(w1) - static_cast<wide_t>(w2);
        wide_t const n     = static_cast<wide_t>(sz) - 1;
        auto const   i     = static_cast<wide_t>(idx);
        wide_t const shift = i * (range / n) + (i * (range % n)) / n;
        return static_cast<D>(up ? static_cast<wide_t>(w1) + shift
                                 : static_cast<wide_t>(w1) - shift);
      }
      else
      {
        D    step  = (sz - 1) ? static_cast<D>(::tts::convert_as(last_ - first_, type<D> {}) /
                                               ::tts::convert_as(sz - 1, type<D> {}))
                              : ::tts::convert_as(0, type<D> {});
        auto value = ::tts::convert_as(
        w1 + ::tts::convert_as(idx, type<D> {}) * ::tts::convert_as(step, type<D> {}), type<D> {});
        return (w1 <= w2) ? _::min(value, w2) : _::max(value, w2);
      }
    }
    template<typename D> D operator()(tts::type<D>) const
    {
      return ::tts::convert_as(first_, type<D> {});
    }
    T first_;
    U last_;
  };
  template<typename Mn, typename Mx> struct randoms
  {
    using random_type = void;
    constexpr randoms(Mn mn, Mx mx)
        : mini(mn)
        , maxi(mx)
    {
    }
    template<typename D> D operator()(tts::type<D> t, auto...)
    {
      check(t);
      return random_value(::tts::convert_as(mini, t), ::tts::convert_as(maxi, t));
    }
    template<typename D> void check(tts::type<D>) const
    {
      if constexpr(std::is_unsigned_v<D> && requires { mini >= 0; })
      {
        assert(mini >= 0 &&
               "Minimum value for unsigned type random generator must be non-negative");
      }
      if constexpr(std::is_unsigned_v<D> && requires { maxi >= 0; })
      {
        assert(maxi >= 0 &&
               "Maximum value for unsigned type random generator must be non-negative");
      }
    }
    Mn mini;
    Mx maxi;
  };
  template<typename G> struct is_randoms : std::false_type
  {
  };
  template<typename G>
    requires requires { typename G::random_type; }
  struct is_randoms<G> : std::true_type
  {
  };
  template<typename G>
  inline constexpr bool is_randoms_v = is_randoms<std::remove_cvref_t<G>>::value;
  struct random_bits
  {
    template<typename D> auto operator()(tts::type<D>, auto...)
    {
      using i_t = tts::_::sized_integer_t<tts::base_type_t<D>>;
      return tts::random_value<i_t>(0, std::numeric_limits<i_t>::max());
    }
  };
  struct random_shift
  {
    template<typename D> auto operator()(tts::type<D>, auto...) const
    {
      using i_t = tts::_::sized_integer_t<tts::base_type_t<D>>;
      return tts::random_value<i_t>(0, static_cast<i_t>(8 * sizeof(i_t) - 1));
    }
  };
  template<typename G> struct as_integer
  {
    constexpr explicit as_integer(G g)
        : generator_(g)
    {
    }
    template<typename D> auto operator()(tts::type<D>, auto... args)
    {
      using i_t = tts::_::sized_integer_t<tts::base_type_t<D>>;
      return generator_(tts::type<i_t> {}, args...);
    }
    G generator_;
  };
  template<typename G> struct as_signed_integer
  {
    constexpr explicit as_signed_integer(G g)
        : generator_(g)
    {
    }
    template<typename D> auto operator()(tts::type<D>, auto... args)
    {
      using i_t = tts::_::sized_integer_t<tts::base_type_t<D>, true>;
      tts::type<i_t> tgt {};
      return generator_(tgt, args...);
    }
    G generator_;
  };
  inline constexpr _::whole_sweep sweep = {};
  constexpr _::whole_sample sample(std::uint64_t n)
  {
    return {n};
  }
  template<typename T> constexpr _::bounded_range<T> sample(T lo, T hi, std::uint64_t n)
  {
    return {lo, hi, n};
  }
}
namespace tts::_
{
  struct capture
  {
    capture(case_title const& id)
        : title(id)
    {
    }
    auto operator+(auto body) const
    {
      return test::acknowledge({title, body});
    }
    case_title title;
  };
  template<typename... Contexts> inline text joined_context_names()
  {
    text out;
    ((out = (out.is_empty() ? out : out + ", ") + Contexts::name), ...);
    return out;
  }
  template<typename... Contexts> struct capture_within
  {
    case_title title;
    capture_within(case_title const& id, Contexts...)
        : title(id)
    {
    }
    friend auto operator+(capture_within const& self, auto body)
    {
      return test::acknowledge(
      {self.title,
       [ body ]() { (Contexts::template run<direct, has_runtime<Contexts...>>(body), ...); },
        {},
       joined_context_names<Contexts...>()});
    }
  };
  inline text joined_type_names()
  {
    return text {};
  }
  template<typename T, typename... Rest> inline text joined_type_names()
  {
    text out = typename_<T>;
    if constexpr(sizeof...(Rest) > 0)
    {
      out += ", ";
      out += joined_type_names<Rest...>();
    }
    return out;
  }
  template<typename... Types> struct captures
  {
    captures(case_title const& id)
        : title(id)
    {
    }
    auto operator+(auto body) const
    {
      return test::acknowledge(
      {title,
       [ body ]()
       {
         (
         ((current_type = typename_<Types>),
          (::tts::is_detailed()
           ? (::tts::output().writeln(">  With <T = %s>", current_type.data()), 0)
           : 0),
          body(type<Types>())),
         ...);
         current_type = text {""};
       },
       joined_type_names<Types...>()});
    }
    case_title title;
  };
  template<typename... Types> struct captures<types<Types...>> : captures<Types...>
  {
    using captures<Types...>::captures;
  };
  template<typename Generator>
    requires requires { typename Generator::types_list; }
  struct captures<Generator> : captures<typename Generator::types_list>
  {
    using captures<typename Generator::types_list>::captures;
  };
  template<typename Types, typename... Contexts> struct captures_within;
  template<typename... Types, typename... Contexts>
  struct captures_within<types<Types...>, Contexts...>
  {
    case_title                                      title;
    template<typename T, typename Body> static void process_type(Body body)
    {
      static_assert(std::is_invocable_v<Body&, runtime_context&, type<T>>,
                    "A case run in a context takes TTS_CONTEXT(...) as its parameter list.");
      current_type = typename_<T>;
      if(::tts::is_detailed()) ::tts::output().writeln(">  With <T = %s>", current_type.data());
      (Contexts::template run<with_type<T>, has_runtime<Contexts...>>(body), ...);
    }
    friend auto operator+(captures_within const& self, auto body)
    {
      return test::acknowledge({self.title,
                                [ body ]()
                                {
                                  (process_type<Types>(body), ...);
                                  current_type = text {""};
                                },
                                joined_type_names<Types...>(),
                                joined_context_names<Contexts...>()});
    }
  };
  template<typename... Types, typename... Contexts> auto within(case_title const& id, Contexts...)
  {
    return captures_within<as_type_list_t<Types...>, Contexts...> {id};
  }
  template<typename Types, auto... Generators> struct test_generators;
  template<typename... Type, auto... Generators>
  struct test_generators<types<Type...>, Generators...>
  {
    case_title title;
    test_generators(case_title const& id)
        : title(id)
    {
    }
    template<typename... Args> static void process_call(auto body, Args&&... args)
    {
      body(std::forward<Args>(args)...);
    }
    template<typename T> static void process_type(auto body)
    {
      current_type = typename_<T>;
      if(::tts::is_detailed()) ::tts::output().writeln(">  With <T = %s>", current_type.data());
      process_call(body, ::tts::produce(type<T> {}, Generators)...);
    }
    friend auto operator<<(test_generators tg, auto body)
    {
      return test::acknowledge({tg.title,
                                [ body ]() mutable
                                {
                                  (process_type<Type>(body), ...);
                                  current_type = text {""};
                                },
                                joined_type_names<Type...>()});
    }
  };
  struct refused_contexts
  {
    friend bool operator<<(refused_contexts, auto)
    {
      return false;
    }
  };
  template<typename... Contexts> auto refuse_contexts(auto, Contexts...)
  {
    static_assert(sizeof...(Contexts) == 0,
                  "TTS_CASE_WITH takes no context: its values are produced at run time.");
    return refused_contexts {};
  }
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CASE(ID)
#else
#define TTS_CASE_TITLE(ID) ::tts::_::case_title(ID, __FILE__)
#define TTS_CASE(...)      TTS_CASE_SPLIT(__VA_ARGS__)
#define TTS_CASE_SPLIT(FIRST, ...)                                                                 \
  TTS_CAT(TTS_CASE_, TTS_IS_PARENTHESIZED(FIRST))(FIRST __VA_OPT__(, ) __VA_ARGS__)
#define TTS_CASE_0(ID)                                                                             \
  [[maybe_unused]] static auto const TTS_CAT(case_, TTS_FUNCTION) =                                \
  ::tts::_::capture {TTS_CASE_TITLE(ID)} + +[]()
#define TTS_CASE_1(CONTEXTS, ID)                                                                   \
  [[maybe_unused]] static bool const TTS_CAT(case_, TTS_FUNCTION) =                                \
  ::tts::_::capture_within {TTS_CASE_TITLE(ID), TTS_REMOVE_PARENS(CONTEXTS)} +                     \
  [](TTS_CONTEXT())
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONTEXT(...)
#else
#define TTS_CONTEXT(...) [[maybe_unused]] auto& local_tts_ctx __VA_OPT__(, ) __VA_ARGS__
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CASE_IN(ID, ...)
#else
#define TTS_CASE_IN(ID, ...) TTS_CASE_1((__VA_ARGS__), ID)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CASE_TPL_IN(ID, TYPES, ...)
#else
#define TTS_CASE_TPL_IN(ID, TYPES, ...) TTS_CASE_TPL_1((__VA_ARGS__), ID, TTS_REMOVE_PARENS(TYPES))
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR(ID)
#else
#define TTS_CONSTEXPR(ID) (::tts::runtime, ::tts::constant), ID
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEVAL(ID)
#else
#define TTS_CONSTEVAL(ID) (::tts::constant), ID
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CASE_TPL(ID, ...)
#else
#define TTS_CASE_TPL(...) TTS_CASE_TPL_SPLIT(__VA_ARGS__)
#define TTS_CASE_TPL_SPLIT(FIRST, ...)                                                             \
  TTS_CAT(TTS_CASE_TPL_, TTS_IS_PARENTHESIZED(FIRST))(FIRST, __VA_ARGS__)
#define TTS_CASE_TPL_0(ID, ...)                                                                    \
  [[maybe_unused]] static bool const TTS_CAT(case_, TTS_FUNCTION) =                                \
  ::tts::_::captures<__VA_ARGS__> {TTS_CASE_TITLE(ID)} + []
#define TTS_CASE_TPL_1(CONTEXTS, ID, ...)                                                          \
  [[maybe_unused]] static bool const TTS_CAT(case_, TTS_FUNCTION) =                                \
  ::tts::_::within<__VA_ARGS__>(TTS_CASE_TITLE(ID), TTS_REMOVE_PARENS(CONTEXTS)) + []
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CASE_WITH(ID, TYPES, ...)
#else
#define TTS_CASE_WITH(...) TTS_CASE_WITH_SPLIT(__VA_ARGS__)
#define TTS_CASE_WITH_SPLIT(FIRST, ...)                                                            \
  TTS_CAT(TTS_CASE_WITH_, TTS_IS_PARENTHESIZED(FIRST))(FIRST, __VA_ARGS__)
#define TTS_CASE_WITH_0(ID, TYPES, ...)                                                            \
  [[maybe_unused]] static bool const TTS_CAT(case_, TTS_FUNCTION) =                                \
  ::tts::_::test_generators<::tts::as_type_list_t<TTS_REMOVE_PARENS(TYPES)>, __VA_ARGS__>(         \
  TTS_CASE_TITLE(ID))                                                                              \
  << []
#define TTS_CASE_WITH_1(CONTEXTS, ID, TYPES, ...)                                                  \
  [[maybe_unused]] static bool const TTS_CAT(case_, TTS_FUNCTION) =                                \
  ::tts::_::refuse_contexts(ID, TTS_REMOVE_PARENS(CONTEXTS)) << []
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_XFAIL(ID)
#else
#define TTS_TAG_WRAP(TAG, ...) TTS_TAG_WRAP_SPLIT(TAG, __VA_ARGS__)
#define TTS_TAG_WRAP_SPLIT(TAG, FIRST, ...)                                                        \
  TTS_CAT(TTS_TAG_WRAP_, TTS_IS_PARENTHESIZED(FIRST))(TAG, FIRST __VA_OPT__(, ) __VA_ARGS__)
#define TTS_TAG_WRAP_0(TAG, ID)           ::tts::TAG(ID)
#define TTS_TAG_WRAP_1(TAG, CONTEXTS, ID) CONTEXTS, ::tts::TAG(ID)
#define TTS_XFAIL(...)                    TTS_TAG_WRAP(expect_fail, __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_MAYFAIL(ID)
#else
#define TTS_MAYFAIL(...) TTS_TAG_WRAP(may_fail, __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_XINVALID(ID)
#else
#define TTS_XINVALID(...) TTS_TAG_WRAP(expect_invalid, __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TIMEOUT(MS, ID)
#else
#define TTS_TIMEOUT(MS, ...) TTS_TIMEOUT_SPLIT(MS, __VA_ARGS__)
#define TTS_TIMEOUT_SPLIT(MS, FIRST, ...)                                                          \
  TTS_CAT(TTS_TIMEOUT_, TTS_IS_PARENTHESIZED(FIRST))(MS, FIRST __VA_OPT__(, ) __VA_ARGS__)
#define TTS_TIMEOUT_0(MS, ID)           ::tts::with_timeout(MS, ID)
#define TTS_TIMEOUT_1(MS, CONTEXTS, ID) CONTEXTS, ::tts::with_timeout(MS, ID)
#endif
namespace tts::_
{
  template<typename Context>
  TTS_NOINLINE constexpr auto check_expect(Context&          ctx,
                                           bool              value,
                                           bool              expected,
                                           check_site const& site,
                                           char const*       kind = "Expression")
  {
    if(value == expected)
      return ctx.pass(site,
                      [ &kind, &site, &expected ]
                      {
                        return ::tts::text {
                        "%s: %s evaluates to %s.", kind, site.lhs, expected ? "true" : "false"};
                      });
    return ctx.fail(
    site,
    [ &kind, &site, &value ]
    { return ::tts::text {"%s: %s evaluates to %s.", kind, site.lhs, value ? "true" : "false"}; });
  }
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_EXPECT(EXPR, ...)
#else
#define TTS_EXPECT(EXPR, ...) TTS_EXPECT_##__VA_ARGS__(EXPR)
#endif
#define TTS_EXPECT_(EXPR)         TTS_EXPECT_IMPL((EXPR), TTS_FAIL)
#define TTS_EXPECT_REQUIRED(EXPR) TTS_EXPECT_IMPL((EXPR), TTS_FATAL)
#define TTS_EXPECT_IMPL(EXPR, FAILURE)                                                             \
  ::tts::_::check_expect(                                                                          \
  local_tts_ctx(),                                                                                 \
  static_cast<bool>(EXPR),                                                                         \
  true,                                                                                            \
  TTS_CHECK_SITE(FAILURE, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", "", ""))
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_EXPECT_NOT(EXPR, ...)
#else
#define TTS_EXPECT_NOT(EXPR, ...) TTS_EXPECT_NOT_##__VA_ARGS__(EXPR)
#endif
#define TTS_EXPECT_NOT_(EXPR)         TTS_EXPECT_NOT_IMPL(EXPR, TTS_FAIL)
#define TTS_EXPECT_NOT_REQUIRED(EXPR) TTS_EXPECT_NOT_IMPL(EXPR, TTS_FATAL)
#define TTS_EXPECT_NOT_IMPL(EXPR, FAILURE)                                                         \
  ::tts::_::check_expect(                                                                          \
  local_tts_ctx(),                                                                                 \
  static_cast<bool>(EXPR),                                                                         \
  false,                                                                                           \
  TTS_CHECK_SITE(FAILURE, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", "", ""))
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_EXPECT(EXPR, ...)
#else
#define TTS_CONSTEXPR_EXPECT(EXPR, ...) TTS_CEXPR_EXPECT_##__VA_ARGS__(EXPR)
#endif
#define TTS_CEXPR_EXPECT_(EXPR)         TTS_CEXPR_EXPECT_IMPL(EXPR, TTS_FAIL)
#define TTS_CEXPR_EXPECT_REQUIRED(EXPR) TTS_CEXPR_EXPECT_IMPL(EXPR, TTS_FATAL)
#define TTS_CEXPR_EXPECT_IMPL(EXPR, FAILURE)                                                       \
  ::tts::_::check_expect(local_tts_ctx(),                                                          \
                         std::bool_constant<static_cast<bool>(EXPR)>::value,                       \
                         true,                                                                     \
                         TTS_CHECK_SITE(FAILURE, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", "", ""), \
                         "Constant expression")
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_EXPECT_NOT(EXPR, ...)
#else
#define TTS_CONSTEXPR_EXPECT_NOT(EXPR, ...) TTS_CEXPR_EXPECT_NOT_##__VA_ARGS__(EXPR)
#endif
#define TTS_CEXPR_EXPECT_NOT_(EXPR)         TTS_CEXPR_EXPECT_NOT_IMPL(EXPR, TTS_FAIL)
#define TTS_CEXPR_EXPECT_NOT_REQUIRED(EXPR) TTS_CEXPR_EXPECT_NOT_IMPL(EXPR, TTS_FATAL)
#define TTS_CEXPR_EXPECT_NOT_IMPL(EXPR, FAILURE)                                                   \
  ::tts::_::check_expect(local_tts_ctx(),                                                          \
                         std::bool_constant<static_cast<bool>(EXPR)>::value,                       \
                         false,                                                                    \
                         TTS_CHECK_SITE(FAILURE, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", "", ""), \
                         "Constant expression")
namespace tts::_
{
  TTS_NOINLINE inline logger check_throw(bool caught, check_site const& site)
  {
    if(caught)
    {
      if(check_passed())
        check_report(site, ::tts::text {"Expected: %s throws %s.", site.lhs, site.rhs});
      return logger {false};
    }
    return check_failed(site, ::tts::text {"Expected: %s failed to throw %s.", site.lhs, site.rhs});
  }
  TTS_NOINLINE inline logger check_no_throw(bool caught, check_site const& site)
  {
    if(!caught)
    {
      if(check_passed()) check_report(site, ::tts::text {"Expected: %s does not throw.", site.lhs});
      return logger {false};
    }
    return check_failed(site, ::tts::text {"Expected: %s throws unexpectedly.", site.lhs});
  }
}
#define TTS_THROW_IMPL(EXPR, EXCEPTION, FAILURE)                                                   \
  ::tts::_::check_throw(                                                                           \
  [ & ]() -> bool                                                                                  \
  {                                                                                                \
    try                                                                                            \
    {                                                                                              \
      EXPR;                                                                                        \
    }                                                                                              \
    catch(EXCEPTION&)                                                                              \
    {                                                                                              \
      return true;                                                                                 \
    }                                                                                              \
    catch(...)                                                                                     \
    {                                                                                              \
    }                                                                                              \
    return false;                                                                                  \
  }(),                                                                                             \
  TTS_CHECK_SITE(                                                                                  \
  FAILURE, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", TTS_STRING(TTS_REMOVE_PARENS(EXCEPTION)), ""))
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_THROW(EXPR, EXCEPTION, ...)
#else
#define TTS_THROW(EXPR, EXCEPTION, ...) TTS_THROW_##__VA_ARGS__(EXPR, EXCEPTION)
#endif
#define TTS_THROW_(EXPR, EXCEPTION)         TTS_THROW_IMPL(EXPR, EXCEPTION, TTS_FAIL)
#define TTS_THROW_REQUIRED(EXPR, EXCEPTION) TTS_THROW_IMPL(EXPR, EXCEPTION, TTS_FATAL)
#define TTS_NO_THROW_IMPL(EXPR, FAILURE)                                                           \
  ::tts::_::check_no_throw(                                                                        \
  [ & ]() -> bool                                                                                  \
  {                                                                                                \
    try                                                                                            \
    {                                                                                              \
      EXPR;                                                                                        \
    }                                                                                              \
    catch(...)                                                                                     \
    {                                                                                              \
      return true;                                                                                 \
    }                                                                                              \
    return false;                                                                                  \
  }(),                                                                                             \
  TTS_CHECK_SITE(FAILURE, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", "", ""))
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_NO_THROW(EXPR, ...)
#else
#define TTS_NO_THROW(EXPR, ...) TTS_NO_THROW_##__VA_ARGS__(EXPR)
#endif
#define TTS_NO_THROW_(EXPR)         TTS_NO_THROW_IMPL(EXPR, TTS_FAIL)
#define TTS_NO_THROW_REQUIRED(EXPR) TTS_NO_THROW_IMPL(EXPR, TTS_FATAL)
namespace tts::_
{
  template<typename L, typename R> struct builtin_comparison
  {
    static constexpr bool equal(L const& l, R const& r)
    {
      static_assert(
      !requires { compare_equal(l, r); },
      "[TTS] tts::compare_equal is no longer a customization point. "
      "Specialize tts::comparison<L, R>::equal instead.");
      return l == r;
    }
    static constexpr bool less(L const& l, R const& r)
    {
      static_assert(
      !requires { compare_less(l, r); },
      "[TTS] tts::compare_less is no longer a customization point. "
      "Specialize tts::comparison<L, R>::less instead.");
      return l < r;
    }
    static bool bit_equal(L const& l, R const& r)
    {
      static_assert(sizeof(L) == sizeof(R), "Types must have the same size for bitwise comparison");
      return std::memcmp(&l, &r, sizeof(L)) == 0;
    }
  };
}
namespace tts
{
  template<typename L, typename R = L> struct comparison
  {
  };
}
namespace tts::_
{
  struct bit_eq_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      if constexpr(requires { comparison<L, R>::bit_equal(l, r); })
      {
        return comparison<L, R>::bit_equal(l, r);
      }
      else
      {
        static_assert(
        !requires { comparison<L, R>::bit_equal; },
        "[TTS] tts::comparison<L, R>::bit_equal does not accept the two operands.");
        return builtin_comparison<L, R>::bit_equal(l, r);
      }
    }
  };
  inline constexpr bit_eq_t bit_eq {};
  struct bit_neq_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      return !bit_eq(l, r);
    }
  };
  inline constexpr bit_neq_t bit_neq {};
  struct eq_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      if constexpr(requires { comparison<L, R>::equal(l, r); })
      {
        return comparison<L, R>::equal(l, r);
      }
      else
      {
        static_assert(
        !requires { comparison<L, R>::equal; },
        "[TTS] tts::comparison<L, R>::equal does not accept the two operands.");
        return builtin_comparison<L, R>::equal(l, r);
      }
    }
  };
  inline constexpr eq_t eq {};
  struct neq_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      return !eq(l, r);
    }
  };
  inline constexpr neq_t neq {};
  struct lt_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      if constexpr(requires { comparison<L, R>::less(l, r); })
      {
        return comparison<L, R>::less(l, r);
      }
      else
      {
        static_assert(
        !requires { comparison<L, R>::less; },
        "[TTS] tts::comparison<L, R>::less does not accept the two operands.");
        return builtin_comparison<L, R>::less(l, r);
      }
    }
  };
  inline constexpr lt_t lt {};
  struct le_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      return lt(l, r) || eq(l, r);
    }
  };
  inline constexpr le_t le {};
  struct gt_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      return !le(l, r);
    }
  };
  inline constexpr gt_t gt {};
  struct ge_t
  {
    template<typename L, typename R> constexpr bool operator()(L const& l, R const& r) const
    {
      return !lt(l, r);
    }
  };
  inline constexpr ge_t ge {};
}
namespace tts::_
{
  template<typename A, typename B>
  text relation_message(A const& a, B const& b, check_site const& site, char const* kind)
  {
    return ::tts::text {"%s: %s %s %s is false because %s %s %s.",
                        kind,
                        site.lhs,
                        site.op,
                        site.rhs,
                        ::tts::as_text(a).data(),
                        site.negated,
                        ::tts::as_text(b).data()};
  }
  template<typename A, typename B> text types_differ_message(check_site const& site)
  {
    return ::tts::text {"'%s %s %s' is false because '%.*s' is not '%.*s'.",
                        site.lhs,
                        site.op,
                        site.rhs,
                        ::tts::typename_<A>.size(),
                        ::tts::typename_<A>.data(),
                        ::tts::typename_<B>.size(),
                        ::tts::typename_<B>.data()};
  }
  template<typename Context, typename Relation, typename A, typename B>
  TTS_NOINLINE constexpr auto
  check_relation(Context& ctx, Relation relation, A const& a, B const& b, check_site const& site)
  {
    ctx.operands(a, b);
    if(relation(a, b))
      return ctx.pass(
      site,
      [ &site ]
      { return ::tts::text {"Expression: %s %s %s is true.", site.lhs, site.op, site.rhs}; });
    return ctx.fail(site, [ &a, &b, &site ] { return relation_message(a, b, site, "Expression"); });
  }
  template<typename A, typename B, typename Context>
  TTS_NOINLINE constexpr auto types_differ(Context& ctx, check_site const& site)
  {
    return ctx.fail(site, [ &site ] { return types_differ_message<A, B>(site); });
  }
  template<typename Context, typename Relation, typename A, typename B>
  TTS_NOINLINE constexpr auto check_typed_relation(Context&          ctx,
                                                   Relation          relation,
                                                   A const&          a,
                                                   B const&          b,
                                                   check_site const& site)
  {
    if constexpr(!std::same_as<A, B>) return types_differ<A, B>(ctx, site);
    else return check_relation(ctx, relation, a, b, site);
  }
  template<bool Holds, typename Context, typename A, typename B>
  TTS_NOINLINE constexpr auto
  check_constant_relation(Context& ctx, A const& a, B const& b, check_site const& site)
  {
    ctx.operands(a, b);
    if constexpr(Holds)
      return ctx.pass(site,
                      [ &site ]
                      {
                        return ::tts::text {
                        "Constant expression: %s %s %s is true.", site.lhs, site.op, site.rhs};
                      });
    else
      return ctx.fail(
      site, [ &a, &b, &site ] { return relation_message(a, b, site, "Constant expression"); });
  }
  template<bool Holds, typename Context, typename A, typename B>
  TTS_NOINLINE constexpr auto
  check_typed_constant_relation(Context& ctx, A const& a, B const& b, check_site const& site)
  {
    if constexpr(!std::same_as<A, B>) return types_differ<A, B>(ctx, site);
    else return check_constant_relation<Holds>(ctx, a, b, site);
  }
}
#define TTS_RELATION(A, B, OP, T, F, ...)     TTS_RELATION_##__VA_ARGS__(A, B, OP, T, F)
#define TTS_RELATION_(A, B, OP, T, F)         TTS_RELATION_IMPL(A, B, OP, T, F, TTS_FAIL)
#define TTS_RELATION_REQUIRED(A, B, OP, T, F) TTS_RELATION_IMPL(A, B, OP, T, F, TTS_FATAL)
#define TTS_RELATION_IMPL(A, B, OP, T, F, FAILURE)                                                 \
  ::tts::_::check_relation(local_tts_ctx(),                                                        \
                           ::tts::_::OP,                                                           \
                           A,                                                                      \
                           B,                                                                      \
                           TTS_CHECK_SITE(FAILURE, TTS_STRING(A), T, TTS_STRING(B), F))
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_BIT_EQUAL(LHS, RHS, ...)
#else
#define TTS_BIT_EQUAL(LHS, RHS, ...) TTS_RELATION(LHS, RHS, bit_eq, "==", "!=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_BIT_NOT_EQUAL(LHS, RHS, ...)
#else
#define TTS_BIT_NOT_EQUAL(LHS, RHS, ...) TTS_RELATION(LHS, RHS, bit_neq, "!=", "==", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_EQUAL(LHS, RHS, ...)
#else
#define TTS_EQUAL(LHS, RHS, ...) TTS_RELATION(LHS, RHS, eq, "==", "!=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_NOT_EQUAL(LHS, RHS, ...)
#else
#define TTS_NOT_EQUAL(LHS, RHS, ...) TTS_RELATION(LHS, RHS, neq, "!=", "==", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_LESS(LHS, RHS, ...)
#else
#define TTS_LESS(LHS, RHS, ...) TTS_RELATION(LHS, RHS, lt, "<", ">=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_GREATER(LHS, RHS, ...)
#else
#define TTS_GREATER(LHS, RHS, ...) TTS_RELATION(LHS, RHS, gt, ">", "<=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_LESS_EQUAL(LHS, RHS, ...)
#else
#define TTS_LESS_EQUAL(LHS, RHS, ...) TTS_RELATION(LHS, RHS, le, "<=", ">", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_GREATER_EQUAL(LHS, RHS, ...)
#else
#define TTS_GREATER_EQUAL(LHS, RHS, ...) TTS_RELATION(LHS, RHS, ge, ">=", "<", __VA_ARGS__)
#endif
#define TTS_TYPED_RELATION(A, B, OP, T, F, ...) TTS_TYPED_RELATION_##__VA_ARGS__(A, B, OP, T, F)
#define TTS_TYPED_RELATION_(A, B, OP, T, F)     TTS_TYPED_RELATION_IMPL(A, B, OP, T, F, TTS_FAIL)
#define TTS_TYPED_RELATION_REQUIRED(A, B, OP, T, F)                                                \
  TTS_TYPED_RELATION_IMPL(A, B, OP, T, F, TTS_FATAL)
#define TTS_TYPED_RELATION_IMPL(A, B, OP, T, F, FAILURE)                                           \
  ::tts::_::check_typed_relation(local_tts_ctx(),                                                  \
                                 ::tts::_::OP,                                                     \
                                 A,                                                                \
                                 B,                                                                \
                                 TTS_CHECK_SITE(FAILURE, TTS_STRING(A), T, TTS_STRING(B), F))
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TYPED_EQUAL(LHS, RHS, ...)
#else
#define TTS_TYPED_EQUAL(LHS, RHS, ...) TTS_TYPED_RELATION(LHS, RHS, eq, "==", "!=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TYPED_NOT_EQUAL(LHS, RHS, ...)
#else
#define TTS_TYPED_NOT_EQUAL(LHS, RHS, ...)                                                         \
  TTS_TYPED_RELATION(LHS, RHS, neq, "!=", "==", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TYPED_LESS(LHS, RHS, ...)
#else
#define TTS_TYPED_LESS(LHS, RHS, ...) TTS_TYPED_RELATION(LHS, RHS, lt, "<", ">=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TYPED_GREATER(LHS, RHS, ...)
#else
#define TTS_TYPED_GREATER(LHS, RHS, ...) TTS_TYPED_RELATION(LHS, RHS, gt, ">", "<=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TYPED_LESS_EQUAL(LHS, RHS, ...)
#else
#define TTS_TYPED_LESS_EQUAL(LHS, RHS, ...) TTS_TYPED_RELATION(LHS, RHS, le, "<=", ">", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TYPED_GREATER_EQUAL(LHS, RHS, ...)
#else
#define TTS_TYPED_GREATER_EQUAL(LHS, RHS, ...)                                                     \
  TTS_TYPED_RELATION(LHS, RHS, ge, ">=", "<", __VA_ARGS__)
#endif
#define TTS_CEXPR_RELATION(A, B, OP, T, F, ...) TTS_CEXPR_RELATION_##__VA_ARGS__(A, B, OP, T, F)
#define TTS_CEXPR_RELATION_(A, B, OP, T, F)     TTS_CEXPR_RELATION_IMPL(A, B, OP, T, F, TTS_FAIL)
#define TTS_CEXPR_RELATION_REQUIRED(A, B, OP, T, F)                                                \
  TTS_CEXPR_RELATION_IMPL(A, B, OP, T, F, TTS_FATAL)
#define TTS_CEXPR_RELATION_IMPL(A, B, OP, T, F, FAILURE)                                           \
  ::tts::_::check_constant_relation<(::tts::_::OP(A, B))>(                                         \
  local_tts_ctx(), A, B, TTS_CHECK_SITE(FAILURE, TTS_STRING(A), T, TTS_STRING(B), F))
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_EQUAL(LHS, RHS, ...)
#else
#define TTS_CONSTEXPR_EQUAL(LHS, RHS, ...) TTS_CEXPR_RELATION(LHS, RHS, eq, "==", "!=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_NOT_EQUAL(LHS, RHS, ...)
#else
#define TTS_CONSTEXPR_NOT_EQUAL(LHS, RHS, ...)                                                     \
  TTS_CEXPR_RELATION(LHS, RHS, neq, "!=", "==", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_LESS(LHS, RHS, ...)
#else
#define TTS_CONSTEXPR_LESS(LHS, RHS, ...) TTS_CEXPR_RELATION(LHS, RHS, lt, "<", ">=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_GREATER(LHS, RHS, ...)
#else
#define TTS_CONSTEXPR_GREATER(LHS, RHS, ...)                                                       \
  TTS_CEXPR_RELATION(LHS, RHS, gt, ">", "<=", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_LESS_EQUAL(LHS, RHS, ...)
#else
#define TTS_CONSTEXPR_LESS_EQUAL(LHS, RHS, ...)                                                    \
  TTS_CEXPR_RELATION(LHS, RHS, le, "<=", ">", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_CONSTEXPR_GREATER_EQUAL(LHS, RHS, ...)
#else
#define TTS_CONSTEXPR_GREATER_EQUAL(LHS, RHS, ...)                                                 \
  TTS_CEXPR_RELATION(LHS, RHS, ge, ">=", "<", __VA_ARGS__)
#endif
#define TTS_TYPED_CEXPR_RELATION(A, B, OP, T, F, ...)                                              \
  TTS_TYPED_CEXPR_RELATION_##__VA_ARGS__(A, B, OP, T, F)
#define TTS_TYPED_CEXPR_RELATION_(A, B, OP, T, F)                                                  \
  TTS_TYPED_CEXPR_RELATION_IMPL(A, B, OP, T, F, TTS_FAIL)
#define TTS_TYPED_CEXPR_RELATION_REQUIRED(A, B, OP, T, F)                                          \
  TTS_TYPED_CEXPR_RELATION_IMPL(A, B, OP, T, F, TTS_FATAL)
#define TTS_TYPED_CEXPR_RELATION_IMPL(A, B, OP, T, F, FAILURE)                                     \
  ::tts::_::check_typed_constant_relation<(::tts::_::OP(A, B))>(                                   \
  local_tts_ctx(), A, B, TTS_CHECK_SITE(FAILURE, TTS_STRING(A), T, TTS_STRING(B), F))
#define TTS_TYPED_CONSTEXPR_EQUAL(LHS, RHS, ...)                                                   \
  TTS_TYPED_CEXPR_RELATION(LHS, RHS, eq, "==", "!=", __VA_ARGS__)
#define TTS_TYPED_CONSTEXPR_NOT_EQUAL(LHS, RHS, ...)                                               \
  TTS_TYPED_CEXPR_RELATION(LHS, RHS, neq, "!=", "==", __VA_ARGS__)
#define TTS_TYPED_CONSTEXPR_LESS(LHS, RHS, ...)                                                    \
  TTS_TYPED_CEXPR_RELATION(LHS, RHS, lt, "<", ">=", __VA_ARGS__)
#define TTS_TYPED_CONSTEXPR_GREATER(LHS, RHS, ...)                                                 \
  TTS_TYPED_CEXPR_RELATION(LHS, RHS, gt, ">", "<=", __VA_ARGS__)
#define TTS_TYPED_CONSTEXPR_LESS_EQUAL(LHS, RHS, ...)                                              \
  TTS_TYPED_CEXPR_RELATION(LHS, RHS, le, "<=", ">", __VA_ARGS__)
#define TTS_TYPED_CONSTEXPR_GREATER_EQUAL(LHS, RHS, ...)                                           \
  TTS_TYPED_CEXPR_RELATION(LHS, RHS, ge, ">=", "<", __VA_ARGS__)
namespace tts::_
{
  template<typename T, typename R, typename Context>
  TTS_NOINLINE constexpr auto check_type(Context& ctx, check_site const& site, bool expression)
  {
    if constexpr(std::is_same_v<T, R>)
      return ctx.pass(
      site,
      [ &site, &expression ]
      {
        return expression ? ::tts::text {"Expression: '%s' is of type '%s'.", site.lhs, site.rhs}
                          : ::tts::text {"Type: '%s' is '%s'.", site.lhs, site.rhs};
      });
    else
      return ctx.fail(site,
                      [ &site, &expression ]
                      {
                        char const* format =
                        expression
                        ? "Expression: '%s' is not of type '%s' because '%.*s' is not '%.*s'."
                        : "Type: '%s' is not the same as '%s' because '%.*s' is not '%.*s'.";
                        return ::tts::text {format,
                                            site.lhs,
                                            site.rhs,
                                            ::tts::typename_<T>.size(),
                                            ::tts::typename_<T>.data(),
                                            ::tts::typename_<R>.size(),
                                            ::tts::typename_<R>.data()};
                      });
  }
  template<typename Context>
  TTS_NOINLINE constexpr auto
  check_compiles(Context& ctx, bool compiles, bool expected, check_site const& site)
  {
    if(compiles == expected)
      return ctx.pass(site,
                      [ &site, &compiles ]
                      {
                        return ::tts::text {compiles
                                            ? "Expression: '%s' compiles as expected."
                                            : "Expression: '%s' does not compile as expected.",
                                            site.lhs};
                      });
    return ctx.fail(site,
                    [ &site, &compiles ]
                    {
                      return ::tts::text {compiles
                                          ? "Expression: '%s' compiles unexpectedly."
                                          : "Expression: '%s' does not compile as expected.",
                                          site.lhs};
                    });
  }
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_TYPE_IS(TYPE, REF, ...)
#else
#define TTS_TYPE_IS(TYPE, REF, ...) TTS_TYPE_IS_##__VA_ARGS__(TYPE, REF)
#endif
#define TTS_TYPE_IS_(TYPE, REF)         TTS_TYPE_IS_IMPL(TYPE, REF, TTS_FAIL)
#define TTS_TYPE_IS_REQUIRED(TYPE, REF) TTS_TYPE_IS_IMPL(TYPE, REF, TTS_FATAL)
#define TTS_TYPE_IS_IMPL(TYPE, REF, FAILURE)                                                       \
  ::tts::_::check_type<TTS_REMOVE_PARENS(TYPE), TTS_REMOVE_PARENS(REF)>(                           \
  local_tts_ctx(),                                                                                 \
  TTS_CHECK_SITE(                                                                                  \
  FAILURE, TTS_STRING(TTS_REMOVE_PARENS(TYPE)), "", TTS_STRING(TTS_REMOVE_PARENS(REF)), ""),       \
  false)
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_EXPR_IS(EXPR, TYPE, ...)
#else
#define TTS_EXPR_IS(EXPR, TYPE, ...) TTS_EXPR_IS_##__VA_ARGS__(EXPR, TYPE)
#endif
#define TTS_EXPR_IS_(EXPR, TYPE)         TTS_EXPR_IS_IMPL(EXPR, TYPE, TTS_FAIL)
#define TTS_EXPR_IS_REQUIRED(EXPR, TYPE) TTS_EXPR_IS_IMPL(EXPR, TYPE, TTS_FATAL)
#define TTS_EXPR_IS_IMPL(EXPR, TYPE, FAILURE)                                                      \
  ::tts::_::check_type<decltype(TTS_REMOVE_PARENS(EXPR)), TTS_REMOVE_PARENS(TYPE)>(                \
  local_tts_ctx(),                                                                                 \
  TTS_CHECK_SITE(                                                                                  \
  FAILURE, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", TTS_STRING(TTS_REMOVE_PARENS(TYPE)), ""),      \
  true)
#define TTS_EXPECT_COMPILES_IMPL(EXPR, ...)                                                        \
  TTS_DISABLE_WARNING_PUSH                                                                         \
  TTS_DISABLE_WARNING_SHADOW                                                                       \
  [ & ](TTS_ARG(__VA_ARGS__))                                                                      \
  {                                                                                                \
    return ::tts::_::check_compiles(                                                               \
    local_tts_ctx(),                                                                               \
    requires TTS_REMOVE_PARENS(EXPR),                                                              \
    true,                                                                                          \
    TTS_CHECK_SITE(TTS_FAIL, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", "", ""));                    \
    TTS_DISABLE_WARNING_POP                                                                        \
  }(__VA_ARGS__)
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_EXPECT_COMPILES(Symbols, Expression, ...)
#else
#define TTS_EXPECT_COMPILES(...) TTS_VAL(TTS_EXPECT_COMPILES_IMPL TTS_REVERSE(__VA_ARGS__))
#endif
#define TTS_EXPECT_NOT_COMPILES_IMPL(EXPR, ...)                                                    \
  TTS_DISABLE_WARNING_PUSH                                                                         \
  TTS_DISABLE_WARNING_SHADOW                                                                       \
  [ & ](TTS_ARG(__VA_ARGS__))                                                                      \
  {                                                                                                \
    return ::tts::_::check_compiles(                                                               \
    local_tts_ctx(),                                                                               \
    requires TTS_REMOVE_PARENS(EXPR),                                                              \
    false,                                                                                         \
    TTS_CHECK_SITE(TTS_FAIL, TTS_STRING(TTS_REMOVE_PARENS(EXPR)), "", "", ""));                    \
    TTS_DISABLE_WARNING_POP                                                                        \
  }(__VA_ARGS__)
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_EXPECT_NOT_COMPILES(Symbols..., Expression, ...)
#else
#define TTS_EXPECT_NOT_COMPILES(...) TTS_VAL(TTS_EXPECT_NOT_COMPILES_IMPL TTS_REVERSE(__VA_ARGS__))
#endif
#include <limits>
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
  template<typename T, typename U> inline bool ieee_check(T const& a, U const& b)
  {
    if constexpr(std::is_same_v<T, U>) return _::dispatch_ieee(a, b);
    else if constexpr(std::is_floating_point_v<T>)
      return (a == b) || (_::is_nan(a) && _::is_nan(b));
    else return _::eq(a, b);
  }
}
namespace tts::_::measure
{
  struct absolute
  {
    template<typename A, typename B> static double of(A const& a, B const& b)
    {
      return ::tts::absolute_check(a, b);
    }
  };
  struct relative
  {
    template<typename A, typename B> static double of(A const& a, B const& b)
    {
      return ::tts::relative_check(a, b);
    }
  };
  struct ulp
  {
    template<typename A, typename B> static double of(A const& a, B const& b)
    {
      return ::tts::ulp_check(a, b);
    }
  };
}
namespace tts::_
{
  template<typename Measure, typename A, typename B, typename N>
  TTS_NOINLINE logger check_precision(A const&          a,
                                      B const&          b,
                                      N const&          n,
                                      char const*       unit,
                                      int               digits,
                                      check_site const& site)
  {
    double distance = Measure::of(a, b);
    if(distance <= n)
    {
      if(check_passed())
        check_report(site,
                     ::tts::text {"Expression: %s == %s within %.*g %s (over %.*g %s).",
                                  site.lhs,
                                  site.rhs,
                                  digits,
                                  distance,
                                  unit,
                                  digits,
                                  static_cast<double>(n),
                                  unit});
      return logger {false};
    }
    return check_failed(
    site,
    ::tts::text {"Expected: %s == %s but %s == %s within %.*g %s when %.*g %s were expected.",
                 site.lhs,
                 site.rhs,
                 ::tts::as_text(a).data(),
                 ::tts::as_text(b).data(),
                 digits,
                 distance,
                 unit,
                 digits,
                 static_cast<double>(n),
                 unit});
  }
  template<typename A, typename B>
  TTS_NOINLINE logger check_ieee(A const& a, B const& b, check_site const& site)
  {
    if(::tts::ieee_check(a, b))
    {
      if(check_passed())
        check_report(site, ::tts::text {"Expression: %s == %s.", site.lhs, site.rhs});
      return logger {false};
    }
    return check_failed(site,
                        ::tts::text {"Expression: %s == %s is false because %s != %s.",
                                     site.lhs,
                                     site.rhs,
                                     ::tts::as_text(a).data(),
                                     ::tts::as_text(b).data()});
  }
  TTS_NOINLINE inline logger check_percent_tolerance(double n, check_site const& site)
  {
    return check_failed(
    site,
    ::tts::text {
    "Tolerance %.*g reads as a percentage: TTS 4 compares a ratio, divide it by a hundred.", 8, n});
  }
}
#define TTS_PRECISION_IMPL(LHS, RHS, N, UNIT, MEASURE, PREC, FAILURE)                              \
  ::tts::_::check_precision<::tts::_::measure::MEASURE>(                                           \
  LHS, RHS, N, UNIT, PREC, TTS_CHECK_SITE(FAILURE, TTS_STRING(LHS), "", TTS_STRING(RHS), ""))
#define TTS_PRECISION(L, R, N, U, F, P, ...)     TTS_PRECISION_##__VA_ARGS__(L, R, N, U, F, P)
#define TTS_PRECISION_(L, R, N, U, F, P)         TTS_PRECISION_IMPL(L, R, N, U, F, P, TTS_FAIL)
#define TTS_PRECISION_REQUIRED(L, R, N, U, F, P) TTS_PRECISION_IMPL(L, R, N, U, F, P, TTS_FATAL)
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ABSOLUTE_EQUAL(L, R, N, ...)
#else
#define TTS_ABSOLUTE_EQUAL(L, R, N, ...) TTS_PRECISION(L, R, N, "unit", absolute, 8, __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_RELATIVE_EQUAL(L, R, N, ...)
#else
#define TTS_RELATIVE_EQUAL(L, R, N, ...)                                                           \
  (                                                                                                \
  ::tts::_::reads_as_percent<decltype(L)>(N)                                                       \
  ? TTS_PERCENT_TOLERANCE_##__VA_ARGS__(N)                                                         \
  : TTS_PRECISION(L, R, N, "rel", relative, 8, __VA_ARGS__))
#define TTS_PERCENT_TOLERANCE_(N)         TTS_PERCENT_TOLERANCE_IMPL(N, TTS_FAIL)
#define TTS_PERCENT_TOLERANCE_REQUIRED(N) TTS_PERCENT_TOLERANCE_IMPL(N, TTS_FATAL)
#define TTS_PERCENT_TOLERANCE_IMPL(N, FAILURE)                                                     \
  ::tts::_::check_percent_tolerance(static_cast<double>(N),                                        \
                                    TTS_CHECK_SITE(FAILURE, "", "", "", ""))
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ULP_EQUAL(L, R, N, ...)
#else
#define TTS_ULP_EQUAL(L, R, N, ...) TTS_PRECISION(L, R, N, "ULP", ulp, 2, __VA_ARGS__)
#endif
#define TTS_DO_IEEE_EQUAL_IMPL(LHS, RHS, FAILURE)                                                  \
  ::tts::_::check_ieee(                                                                            \
  LHS, RHS, TTS_CHECK_SITE(FAILURE, TTS_STRING(LHS), "", TTS_STRING(RHS), ""))
#define TTS_DO_IEEE_EQUAL(L, R, ...)     TTS_DO_IEEE_EQUAL_##__VA_ARGS__(L, R)
#define TTS_DO_IEEE_EQUAL_(L, R)         TTS_DO_IEEE_EQUAL_IMPL(L, R, TTS_FAIL)
#define TTS_DO_IEEE_EQUAL_REQUIRED(L, R) TTS_DO_IEEE_EQUAL_IMPL(L, R, TTS_FATAL)
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_IEEE_EQUAL(L, R, ...)
#else
#define TTS_IEEE_EQUAL(L, R, ...) TTS_DO_IEEE_EQUAL(L, R, __VA_ARGS__)
#endif
namespace tts::_
{
  template<typename T> constexpr auto size(T const& c) noexcept
  {
    if constexpr(requires { c.size(); }) return c.size();
    else if constexpr(requires { size(c); }) return size(c);
    else
    {
      static_assert(
      requires { c.size(); } || requires { size(c); },
      "[TTS] Container type must support .size() or ADL size()");
    }
  }
  template<typename T> constexpr auto begin(T const& c) noexcept
  {
    if constexpr(requires { c.begin(); }) return c.begin();
    else if constexpr(requires { begin(c); }) return begin(c);
    else
    {
      static_assert(
      requires { c.begin(); } || requires { begin(c); },
      "[TTS] Container type must support .begin() or ADL begin()");
    }
  }
  template<typename T> constexpr auto end(T const& c) noexcept
  {
    if constexpr(requires { c.end(); }) return c.end();
    else if constexpr(requires { end(c); }) return end(c);
    else
    {
      static_assert(
      requires { c.end(); } || requires { end(c); },
      "[TTS] Container type must support .end() or ADL end()");
    }
  }
  template<typename T, typename U> struct failure
  {
    std::size_t index;
    T           original;
    U           other;
  };
}
#define TTS_ALL_IMPL(SEQ1, SEQ2, OP, N, UNIT, FAILURE)                                             \
  [](auto const& local_tts_a, auto const& local_tts_b)                                             \
  {                                                                                                \
    if(tts::_::size(local_tts_b) != tts::_::size(local_tts_a))                                     \
    {                                                                                              \
      FAILURE("Expected: %s == %s but found %s elements instead of %s.",                           \
              TTS_STRING(SEQ1),                                                                    \
              TTS_STRING(SEQ2),                                                                    \
              ::tts::as_text(::tts::_::size(local_tts_a)).data(),                                  \
              ::tts::as_text(::tts::_::size(local_tts_b)).data());                                 \
      return ::tts::_::logger {};                                                                  \
    }                                                                                              \
                                                                                                   \
    auto        local_tts_ba = tts::_::begin(local_tts_a);                                         \
    auto        local_tts_bb = tts::_::begin(local_tts_b);                                         \
    auto        local_tts_ea = tts::_::end(local_tts_a);                                           \
                                                                                                   \
    std::size_t local_tts_i  = 0;                                                                  \
    ::tts::text local_tts_failures("");                                                            \
                                                                                                   \
    while(local_tts_ba != local_tts_ea)                                                            \
    {                                                                                              \
      auto local_tts_err = OP(*local_tts_ba, *local_tts_bb);                                       \
      if(local_tts_err > N)                                                                        \
      {                                                                                            \
        local_tts_failures += ::tts::text("      @[%ld] : %s and %s differs by %s %s.\n",          \
                                          local_tts_i++,                                           \
                                          ::tts::as_text(*local_tts_ba).data(),                    \
                                          ::tts::as_text(*local_tts_bb).data(),                    \
                                          ::tts::as_text(local_tts_err).data(),                    \
                                          UNIT);                                                   \
      }                                                                                            \
      local_tts_ba++;                                                                              \
      local_tts_bb++;                                                                              \
    }                                                                                              \
                                                                                                   \
    if(!local_tts_failures.is_empty())                                                             \
    {                                                                                              \
      FAILURE("Expected: %s == %s but found the following errors:\n%s",                            \
              TTS_STRING(SEQ1),                                                                    \
              TTS_STRING(SEQ2),                                                                    \
              local_tts_failures.data());                                                          \
      return ::tts::_::logger {};                                                                  \
    }                                                                                              \
                                                                                                   \
    ::tts::global_runtime.pass();                                                                  \
    return ::tts::_::logger {false};                                                               \
  }(SEQ1, SEQ2)
#define TTS_ALL(L, R, F, N, U, ...)     TTS_ALL_##__VA_ARGS__(L, R, F, N, U)
#define TTS_ALL_(L, R, F, N, U)         TTS_ALL_IMPL(L, R, F, N, U, TTS_FAIL)
#define TTS_ALL_REQUIRED(L, R, F, N, U) TTS_ALL_IMPL(L, R, F, N, U, TTS_FATAL)
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ALL_ABSOLUTE_EQUAL(L, R, N, ...)
#else
#define TTS_ALL_ABSOLUTE_EQUAL(L, R, N, ...)                                                       \
  TTS_ALL(L, R, ::tts::absolute_check, N, "unit", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ALL_RELATIVE_EQUAL(L, R, N, ...)
#else
#define TTS_ALL_RELATIVE_EQUAL(L, R, N, ...)                                                       \
  (                                                                                                \
  ::tts::_::reads_as_percent<decltype(*::tts::_::begin(L))>(N)                                     \
  ? TTS_PERCENT_TOLERANCE_##__VA_ARGS__(N)                                                         \
  : TTS_ALL(L, R, ::tts::relative_check, N, "rel", __VA_ARGS__))
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ALL_ULP_EQUAL(L, R, N, ...)
#else
#define TTS_ALL_ULP_EQUAL(L, R, N, ...) TTS_ALL(L, R, ::tts::ulp_check, N, "ULP", __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ALL_IEEE_EQUAL(L, R, ...)
#else
#define TTS_ALL_IEEE_EQUAL(L, R, ...) TTS_ALL_ULP_EQUAL(L, R, 0, __VA_ARGS__)
#endif
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ALL_EQUAL(L, R, ...)
#else
#define TTS_ALL_EQUAL(L, R, ...) TTS_ALL_ABSOLUTE_EQUAL(L, R, 0, __VA_ARGS__)
#endif
namespace tts::_
{
  struct section_guard
  {
    int&       id;
    int const& section;
    section_guard(int& id_, int const& section_, int& count)
        : id(id_)
        , section(section_)
    {
      if(section == 0) id = count++ - 1;
    }
    bool check(char const* desc)
    {
      if(id == section && desc && ::tts::is_verbose())
        ::tts::output().writeln("  And then: %s", desc);
      return id == section;
    }
  };
  struct only_once
  {
    bool     once = true;
    explicit operator bool()
    {
      bool result = once;
      once        = false;
      return result;
    }
  };
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_WHEN(STORY)
#else
#define TTS_WHEN(STORY)                                                                            \
  TTS_DISABLE_WARNING_PUSH                                                                         \
  TTS_DISABLE_WARNING_SHADOW(                                                                      \
  ::tts::is_verbose() ? (::tts::output().writeln("When      : %s", ::tts::text {STORY}.data()), 0) \
                      : 0);                                                                        \
  for(int tts_section = 0, tts_count = 1; tts_section < tts_count;                                 \
      tts_count -= 0 == tts_section++)                                                             \
    for(tts::_::only_once tts_only_once_setup {}; tts_only_once_setup;)                            \
      TTS_DISABLE_WARNING_POP                                                                      \

#endif
#define TTS_AND_THEN_IMPL(TTS_LOCAL_ID, MESSAGE)                                                   \
  TTS_DISABLE_WARNING_PUSH                                                                         \
  TTS_DISABLE_WARNING_SHADOW                                                                       \
  static int TTS_LOCAL_ID = 0;                                                                     \
  if(::tts::_::section_guard(TTS_LOCAL_ID, tts_section, tts_count).check(MESSAGE))                 \
    for(int tts_section = 0, tts_count = 1; tts_section < tts_count;                               \
        tts_count -= 0 == tts_section++)                                                           \
      for(tts::_::only_once tts__only_once_section {}; tts__only_once_section;)                    \
        TTS_DISABLE_WARNING_POP                                                                    \

#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_AND_THEN(MESSAGE)
#else
#define TTS_AND_THEN(MESSAGE) TTS_AND_THEN_IMPL(TTS_UNIQUE(id), MESSAGE)
#endif
namespace tts
{
  namespace _
  {
    struct primary_adapter
    {
    };
  }
  template<typename T> struct adapter : _::primary_adapter
  {
    using element_type                = T;
    static constexpr std::size_t size = 1;
    static T                     load(T const* src) noexcept
    {
      return *src;
    }
    static void store(T const& v, T* dst) noexcept
    {
      *dst = v;
    }
  };
  namespace _
  {
    template<std::size_t I, typename T> struct leaf
    {
      TTS_NO_UNIQUE_ADDRESS T value;
    };
    template<typename Seq, typename... Ts> struct pack_base;
    template<std::size_t... Is, typename... Ts>
    struct pack_base<std::index_sequence<Is...>, Ts...> : leaf<Is, Ts>...
    {
      explicit pack_base(Ts... ts)
          : leaf<Is, Ts> {static_cast<Ts&&>(ts)}...
      {
      }
    };
    template<typename... Ts> struct pack : pack_base<std::index_sequence_for<Ts...>, Ts...>
    {
      using pack_base<std::index_sequence_for<Ts...>, Ts...>::pack_base;
    };
    template<typename... Ts> pack(Ts...) -> pack<Ts...>;
    template<std::size_t I, typename T> constexpr T& get(leaf<I, T>& l) noexcept
    {
      return l.value;
    }
    template<std::size_t I, typename T> constexpr T const& get(leaf<I, T> const& l) noexcept
    {
      return l.value;
    }
    template<typename T>
    concept tuple_result =
    std::is_base_of_v<primary_adapter, adapter<T>> && requires { std::tuple_size<T>::value; };
    template<typename T> struct result_members
    {
      using type                         = types<T>;
      static constexpr std::size_t count = 1;
      static constexpr std::size_t size  = adapter<T>::size;
    };
    template<tuple_result T> struct result_members<T>
    {
      template<std::size_t... Is>
      static types<std::decay_t<std::tuple_element_t<Is, T>>...> list(std::index_sequence<Is...>);
      using type = decltype(list(std::make_index_sequence<std::tuple_size<T>::value> {}));
      static constexpr std::size_t count = std::tuple_size<T>::value;
      static constexpr std::size_t size  = adapter<std::decay_t<std::tuple_element_t<0, T>>>::size;
    };
    template<std::size_t I, typename T> decltype(auto) result_member(T const& r)
    {
      if constexpr(tuple_result<T>) return get<I>(r);
      else return (r);
    }
    template<std::size_t Size, typename... Ms, typename... Rs>
    constexpr bool members_match(types<Ms...>, types<Rs...>)
    {
      if constexpr(sizeof...(Ms) != sizeof...(Rs)) return false;
      else
        return (
        (adapter<Ms>::size == Size && std::is_same_v<typename adapter<Ms>::element_type, Rs>) &&
        ...);
    }
    inline std::size_t power(std::size_t r, std::size_t n) noexcept
    {
      std::size_t p = 1;
      for(std::size_t k = 0; k < n; ++k)
        p *= r;
      return p;
    }
    inline std::size_t last_bucket_less(std::size_t nb_buckets, double ulp) noexcept
    {
      if(ulp <= 1.5) return static_cast<std::size_t>(_::ceil(ulp * 2));
      if(_::is_inf(ulp)) return nb_buckets - 1;
      auto steps =
      static_cast<std::size_t>(std::bit_width(static_cast<std::size_t>(_::ceil(ulp)) - 1));
      return _::min(nb_buckets - 2, steps + 4);
    }
    template<typename T>
    TTS_NOINLINE void show_group(T const* p, std::size_t group_size, std::size_t mark)
    {
      if(group_size == 1) ::tts::output().write(::tts::as_text(*p));
      else
      {
        ::tts::output().write("{");
        for(std::size_t k = 0; k < group_size; ++k)
          ::tts::output().write(k == mark ? " *%s*" : " %s", ::tts::as_text(p[ k ]).data());
        ::tts::output().write(" }");
      }
    }
    template<std::size_t... Ks, typename... As>
    TTS_NOINLINE void
    show_inputs(pack_base<std::index_sequence<Ks...>, buffer<As>...> const& inputs,
                std::size_t                                                 i,
                std::size_t                                                 group_size)
    {
      char const* lead = "";
      (
      (::tts::output().write(lead),
       show_group(get<Ks>(inputs).data() + i - i % group_size, group_size, i % group_size),
       lead = ", "),
      ...);
    }
    template<typename... Ts> TTS_NOINLINE void show_call(char const* name, types<Ts...>)
    {
      char const* lead = "";
      ::tts::output().write("%s(", name);
      (
      (::tts::output().write(lead), ::tts::output().write(::tts::text(typename_<Ts>)), lead = ", "),
      ...);
      ::tts::output().write(")");
    }
    template<std::size_t... Ks, typename... Gs>
    TTS_NOINLINE void
    show_generators(pack_base<std::index_sequence<Ks...>, Gs...> const& generators,
                    char const*                                         spelling,
                    ::tts::text const&                                  narrowed)
    {
      char const* lead = "";
      if constexpr((described<Gs> && ...))
        (
        (::tts::output().write(lead),
         ::tts::output().write(::tts::as_text(get<Ks>(generators))),
         lead = ", "),
        ...);
      else ::tts::output().write(spelling);
      ::tts::output().writeln(narrowed);
    }
    template<typename T, typename... As> struct member_scan
    {
      static constexpr std::size_t nb_buckets = 2 + 1 + 16;
      explicit member_scan(std::size_t group_size)
          : expected(group_size)
          , found(group_size)
          , inputs {buffer<As>(nb_buckets * group_size)...}
          , first_expected(nb_buckets * group_size)
          , first_found(nb_buckets * group_size)
      {
      }
      template<std::size_t... Ks>
      void tally(pack_base<std::index_sequence<Ks...>, buffer<As>...> const& group)
      {
        std::size_t group_size = expected.size();
        for(std::size_t e = 0; e < group_size; ++e)
        {
          auto ulp = ::tts::ulp_check(expected[ e ], found[ e ]);
          auto b   = last_bucket_less(nb_buckets, ulp);
          max_ulp  = _::max(max_ulp, ulp);
          if(counts[ b ]++ == 0)
          {
            marks[ b ] = e;
            for(std::size_t k = 0; k < group_size; ++k)
            {
              first_expected[ b * group_size + k ] = expected[ k ];
              first_found[ b * group_size + k ]    = found[ k ];
              ((get<Ks>(inputs)[ b * group_size + k ] = get<Ks>(group)[ k ]), ...);
            }
          }
        }
        nb_ulps += group_size;
      }
      TTS_NOINLINE void merge(member_scan const& next)
      {
        for(std::size_t b = 0; b < nb_buckets; ++b)
        {
          if(counts[ b ] == 0 && next.counts[ b ] != 0)
            take_sample(b, next, std::index_sequence_for<As...> {});
          counts[ b ] += next.counts[ b ];
        }
        nb_ulps += next.nb_ulps;
        max_ulp  = _::max(max_ulp, next.max_ulp);
      }
      template<std::size_t... Ks>
      void take_sample(std::size_t b, member_scan const& next, std::index_sequence<Ks...>)
      {
        std::size_t group_size = expected.size();
        marks[ b ]             = next.marks[ b ];
        for(std::size_t k = b * group_size; k < (b + 1) * group_size; ++k)
        {
          first_expected[ k ] = next.first_expected[ k ];
          first_found[ k ]    = next.first_found[ k ];
          ((get<Ks>(inputs)[ k ] = get<Ks>(next.inputs)[ k ]), ...);
        }
      }
      TTS_NOINLINE void print() const
      {
        ::tts::output().writeln(
        "%-16s%-16s%-16s%-16s", "Max ULP", "Count (#)", "Ratio Sum (%)", "Samples");
        _::separator();
        std::size_t group_size = expected.size();
        double      ratio      = 0.;
        for(std::size_t b = 0; b < nb_buckets; ++b)
        {
          if(counts[ b ] == 0) continue;
          double ulps  = 0;
          ratio       += (100. * static_cast<double>(counts[ b ])) / static_cast<double>(nb_ulps);
          if(b <= 3) ulps = static_cast<double>(b) / 2.0;
          else if(b == nb_buckets - 1) ulps = std::numeric_limits<double>::infinity();
          else ulps = 1 << (b - 4);
          ::tts::output().write("%-16.1f%-16zu%-16gInput:      ", ulps, counts[ b ], ratio);
          show_inputs(inputs, b * group_size + marks[ b ], group_size);
          ::tts::output().writeln();
          ::tts::output().write("%48sFound:      ", "");
          show_group(first_found.data() + b * group_size, group_size, marks[ b ]);
          ::tts::output().writeln();
          ::tts::output().write("%48sinstead of: ", "");
          show_group(first_expected.data() + b * group_size, group_size, marks[ b ]);
          ::tts::output().writeln();
          _::separator();
        }
      }
      buffer<T>           expected;
      buffer<T>           found;
      pack<buffer<As>...> inputs;
      buffer<T>           first_expected;
      buffer<T>           first_found;
      buffer<std::size_t> counts  = buffer<std::size_t>(nb_buckets, std::size_t {0});
      buffer<std::size_t> marks   = buffer<std::size_t>(nb_buckets, std::size_t {0});
      std::size_t         nb_ulps = 0;
      double              max_ulp = 0.;
    };
    template<typename... Rs, typename... As>
    pack<member_scan<Rs, As...>...> make_scans(types<Rs...>, types<As...>, std::size_t group_size)
    {
      return pack<member_scan<Rs, As...>...> {member_scan<Rs, As...>(group_size)...};
    }
    template<std::size_t... Js, typename... Ms, typename F>
    void for_each_member(pack_base<std::index_sequence<Js...>, Ms...>& results, F f)
    {
      (f(get<Js>(results), std::integral_constant<std::size_t, Js> {}), ...);
    }
    template<typename T> struct ranks
    {
      T operator()(type<T>, auto i, auto n, auto...) const
      {
        using e_t = enumeration<T>;
        auto idx  = static_cast<std::uint64_t>(i);
        auto sz   = static_cast<std::uint64_t>(n);
        if(idx == 0) return e_t::value(first);
        if(idx + 1 == sz) return e_t::value(first + span);
        std::uint64_t w = span / sz;
        std::uint64_t r = span % sz;
        return e_t::value(first + idx * w + _::min(idx, r) +
                          mix(idx ^ salt) % (w + (idx < r ? 1 : 0)));
      }
      std::uint64_t first;
      std::uint64_t span;
      std::uint64_t samples;
      std::uint64_t salt;
    };
    template<typename G> inline constexpr bool     is_ranks           = false;
    template<typename T> inline constexpr bool     is_ranks<ranks<T>> = true;
    template<typename P> inline constexpr bool     swept              = false;
    template<typename... Gs> inline constexpr bool swept<pack<Gs...>> = (is_ranks<Gs> && ...);
    template<typename G> inline constexpr bool     is_bounded_range   = false;
    template<typename T, bool Complete>
    inline constexpr bool                      is_bounded_range<bounded_range<T, Complete>> = true;
    template<typename G> inline constexpr bool is_sample = std::is_same_v<G, whole_sample>;
    template<typename T> inline constexpr bool is_sample<bounded_range<T>> = true;
    TTS_NOINLINE inline void report_note(check_site const& site, ::tts::text const& message)
    {
      if(!::tts::is_quiet())
        ::tts::output().writeln(
        "  [!] %s : %s", source_location::current(site.file, site.line).data(), message.data());
    }
    template<typename T> T option_bound(T end, bool lower, bool& empty)
    {
      char const* flag = lower ? "--valmin" : "--valmax";
      if constexpr(std::is_floating_point_v<T>) return ::tts::arguments().value(end, flag);
      else
      {
        ::tts::text raw   = ::tts::arguments().value(::tts::text {}, flag);
        char*       rest  = nullptr;
        double      value = strtod(raw.data(), &rest);
        if(rest == raw.data() || _::is_nan(value)) return end;
        value                   = lower ? _::ceil(value) : -_::ceil(-value);
        constexpr double two_64 = 18446744073709551616.;
        using limits            = std::numeric_limits<T>;
        bool          negative  = value < 0;
        double        distance  = _::abs(value);
        std::uint64_t magnitude = strtoull(raw.data(), &rest, 10);
        if(negative) magnitude = 0 - magnitude;
        if(*rest != '\0')
          magnitude = distance < two_64 ? static_cast<std::uint64_t>(distance)
                                        : std::numeric_limits<std::uint64_t>::max();
        std::uint64_t most = negative ? 0 - static_cast<std::uint64_t>(limits::lowest())
                                      : static_cast<std::uint64_t>(limits::max());
        if(distance > two_64 || magnitude > most)
        {
          empty = empty || negative != lower;
          return end;
        }
        return static_cast<T>(negative ? 0 - magnitude : magnitude);
      }
    }
    template<typename A, typename G>
    auto bind_generator(type<A>           t,
                        G const&          g,
                        check_site const& site,
                        int               arg,
                        ::tts::text&      narrowed,
                        bool&             none,
                        bool&             skip)
    {
      using e_t = enumeration<A>;
      auto note = [ &site, &narrowed, arg ](A lo, A hi, bool empty)
      {
        if(empty)
          report_note(site,
                      ::tts::text {"--valmin and --valmax leave no value of argument %d, so the "
                                   "check makes no call",
                                   arg});
        else
        {
          ::tts::text range {"[%s, %s]", ::tts::as_text(lo).data(), ::tts::as_text(hi).data()};
          report_note(
          site, ::tts::text {"--valmin and --valmax narrow argument %d to %s", arg, range.data()});
          narrowed += ::tts::text {", argument %d narrowed to %s", arg, range.data()};
        }
      };
      auto over = [ &note, &none ]<typename V>(V lo, V hi, std::uint64_t n)
      {
        using v_t  = enumeration<V>;
        auto a     = _::min(v_t::index(lo), v_t::index(hi));
        auto b     = _::max(v_t::index(lo), v_t::index(hi));
        auto first = a;
        auto last  = b;
        bool empty = false;
        if constexpr(std::is_arithmetic_v<V>)
        {
          first = _::max(a, v_t::index(option_bound(v_t::value(a), true, empty)));
          last  = _::min(b, v_t::index(option_bound(v_t::value(b), false, empty)));
        }
        empty = empty || first > last;
        if(empty || first != a || last != b) note(v_t::value(first), v_t::value(last), empty);
        none = none || empty;
        return ranks<V> {first, empty ? 0 : last - first, n, _::next_random()};
      };
      if constexpr(is_sample<G>) skip = skip || g.samples == 0;
      if constexpr(std::is_same_v<G, whole_sweep>)
        return over(e_t::value(0), e_t::value(e_t::last), 0);
      else if constexpr(std::is_same_v<G, whole_sample>)
        return over(e_t::value(0), e_t::value(e_t::last), g.samples);
      else if constexpr(is_bounded_range<G>)
        return over(::tts::convert_as(g.lo, t), ::tts::convert_as(g.hi, t), g.samples);
      else if constexpr(is_randoms_v<G> && std::is_arithmetic_v<A>)
      {
        g.check(t);
        A lo = ::tts::convert_as(g.mini, t);
        A hi = ::tts::convert_as(g.maxi, t);
        if(hi < lo) std::swap(lo, hi);
        bool empty = false;
        A    l     = _::max(lo, option_bound(lo, true, empty));
        A    h     = _::min(hi, option_bound(hi, false, empty));
        empty      = empty || h < l;
        if(empty || l != lo || h != hi) note(l, h, empty);
        none = none || empty;
        return randoms<A, A> {l, h};
      }
      else return g;
    }
    template<typename... As, std::size_t... Ks, typename... Gs>
    auto bind_generators(types<As...>,
                         std::index_sequence<Ks...>,
                         pack<Gs...> const& generators,
                         check_site const&  site,
                         ::tts::text&       narrowed,
                         bool&              none,
                         bool&              skip)
    {
      return pack {bind_generator(type<As> {},
                                  get<(sizeof...(Gs) == 1 ? 0 : Ks)>(generators),
                                  site,
                                  static_cast<int>(Ks) + 1,
                                  narrowed,
                                  none,
                                  skip)...};
    }
    template<typename G> std::size_t side_of(G const& g, std::size_t side)
    {
      if constexpr(is_ranks<G>)
      {
        std::uint64_t all = g.span + 1;
        std::uint64_t n   = g.samples && (all == 0 || g.samples < all) ? g.samples : all;
        return n > std::numeric_limits<std::size_t>::max() ? 0 : static_cast<std::size_t>(n);
      }
      else return side;
    }
    template<std::size_t... Ks, typename... Gs>
    std::size_t layout_of(pack_base<std::index_sequence<Ks...>, Gs...> const& generators,
                          std::size_t*                                        sides)
    {
      constexpr std::size_t others = (std::size_t {!is_ranks<Gs>} + ... + 0);
      std::size_t           side   = 1;
      if constexpr(others > 0)
      {
        while(power(side, others) < 4096)
          ++side;
      }
      ((sides[ Ks ] = side_of(get<Ks>(generators), side)), ...);
      std::size_t calls = 1;
      for(std::size_t k = 0; k < sizeof...(Gs); ++k)
      {
        if(sides[ k ] == 0 || calls > std::numeric_limits<std::size_t>::max() / sides[ k ])
          return 0;
        calls *= sides[ k ];
      }
      return calls;
    }
    template<std::size_t... Ks, typename... As, typename... Gs>
    void fill_group(pack_base<std::index_sequence<Ks...>, buffer<As>...>& group,
                    pack<Gs...> const&                                    generators,
                    std::size_t const*                                    sides,
                    std::size_t                                           first)
    {
      for(std::size_t e = 0; e < get<0>(group).size(); ++e)
      {
        std::size_t i = first + e;
        std::size_t idx[ sizeof...(As) ];
        for(std::size_t k = sizeof...(As); k-- > 0;)
        {
          idx[ k ]  = i % sides[ k ];
          i        /= sides[ k ];
        }
        (
        (get<Ks>(group)[ e ] = ::tts::produce(type<As> {},
                                              get<Ks>(generators),
                                              static_cast<std::ptrdiff_t>(idx[ Ks ]),
                                              static_cast<std::ptrdiff_t>(sides[ Ks ]))),
        ...);
      }
    }
    template<typename F, std::size_t... Ks, typename... As>
    auto call_reference(F&                                                          f,
                        pack_base<std::index_sequence<Ks...>, buffer<As>...> const& inputs,
                        std::size_t                                                 i)
    {
      return f(get<Ks>(inputs)[ i ]...);
    }
    template<typename... Ws, typename F, std::size_t... Ks, typename... As>
    auto call_challenger(types<Ws...>,
                         F&                                                          f,
                         pack_base<std::index_sequence<Ks...>, buffer<As>...> const& inputs)
    {
      return f(adapter<Ws>::load(get<Ks>(inputs).data())...);
    }
    template<typename... Ws, typename S, typename G, typename RefFun, typename NewFun>
    void scan_group(types<Ws...>, S& results, G const& group, RefFun& reference, NewFun& challenger)
    {
      for(std::size_t e = 0; e < get<0>(group).size(); ++e)
      {
        auto res = call_reference(reference, group, e);
        for_each_member(results,
                        [ &res, e ](auto& m, auto j) { m.expected[ e ] = result_member<j>(res); });
      }
      auto res = call_challenger(types<Ws...> {}, challenger, group);
      for_each_member(results,
                      [ &res ](auto& m, auto j)
                      {
                        auto const& v = result_member<j>(res);
                        adapter<std::decay_t<decltype(v)>>::store(v, m.found.data());
                      });
      for_each_member(results, [ &group ](auto& m, auto) { m.tally(group); });
    }
    template<typename T>
    concept legacy_adapter = requires { &adapter<T>::retrieve; };
    template<typename... As,
             typename... Ws,
             typename... Gs,
             typename RefFun,
             typename NewFun,
             typename... Us>
    TTS_NOINLINE void
    check_ulp_range(types<As...>,
                    types<Ws...>,
                    pack<Gs...> const& generators,
                    RefFun             reference,
                    NewFun             challenger,
                    pack<Us...> const& bounds,
                    check_site const&  site,
                    char const*        spelling)
    {
      static_assert(sizeof...(As) == sizeof...(Ws),
                    "[TTS] TTS_ULP_RANGE_CHECK needs one challenger type per reference type.");
      static_assert((!legacy_adapter<Ws> && ...),
                    "[TTS] tts::adapter<T>::run and retrieve are no longer the protocol. "
                    "Define element_type, size, load, and store instead.");
      static_assert(sizeof...(Gs) == 1 || sizeof...(Gs) == sizeof...(As),
                    "[TTS] TTS_ULP_RANGE_CHECK needs one generator per argument, or one for all.");
      using ref_result                 = std::decay_t<std::invoke_result_t<RefFun, As...>>;
      using new_result                 = std::decay_t<std::invoke_result_t<NewFun, Ws...>>;
      using ref_members                = typename result_members<ref_result>::type;
      constexpr std::size_t group_size = result_members<new_result>::size;
      constexpr std::size_t members    = result_members<ref_result>::count;
      static_assert(((adapter<Ws>::size == group_size) && ...),
                    "[TTS] TTS_ULP_RANGE_CHECK needs every challenger type and its result to "
                    "hold the same number of elements.");
      static_assert((std::is_same_v<typename adapter<Ws>::element_type, As> && ...),
                    "[TTS] TTS_ULP_RANGE_CHECK needs every challenger type to hold elements of "
                    "its reference type.");
      static_assert(
      members_match<group_size>(typename result_members<new_result>::type {}, ref_members {}),
      "[TTS] TTS_ULP_RANGE_CHECK needs the challenger result to hold elements of the "
      "reference result type, member by member for a tuple.");
      static_assert(sizeof...(Us) == 1 || sizeof...(Us) == members,
                    "[TTS] TTS_ULP_RANGE_CHECK needs one bound per member of the result, or one "
                    "for all.");
      ::tts::text narrowed;
      bool        none    = false;
      bool        skip    = false;
      auto        bounded = bind_generators(
      types<As...> {}, std::index_sequence_for<As...> {}, generators, site, narrowed, none, skip);
      if(skip) return;
      if(none)
      {
        if(check_passed())
          check_report(
          site, ::tts::text {"Expression: %s similar to %s, on no value", site.rhs, site.lhs});
        return;
      }
      std::size_t sides[ sizeof...(As) ];
      std::size_t calls = layout_of(bounded, sides);
      if(calls == 0 || calls > std::numeric_limits<std::size_t>::max() - group_size)
      {
        check_failed(
        site,
        ::tts::text {
        "Expecting: %s similar to %s over more calls than std::size_t holds", site.rhs, site.lhs});
        return;
      }
      std::size_t count      = (calls + group_size - 1) / group_size * group_size;
      std::size_t repetition = ::tts::arguments().value(std::size_t {1}, "--loop");
      std::size_t groups     = count / group_size;
      using scans            = decltype(make_scans(ref_members {}, types<As...> {}, group_size));
      constexpr bool reseed  = swept<decltype(bounded)>;
      std::uint64_t  base    = reseed ? _::next_random() : 0;
      std::uint64_t  resume  = _::prng_state;
#if defined(_OPENMP)
      std::size_t threads =
      swept<decltype(bounded)> ? static_cast<std::size_t>(omp_get_max_threads()) : 1;
      std::size_t slices = threads == 1 ? 1 : _::min(groups, std::size_t {16} * threads);
#else
      std::size_t slices = 1;
#endif
      auto scan = [ &reference,
                    &challenger,
                    &bounded,
                    sizes = static_cast<std::size_t const*>(sides),
                    repetition,
                    base ](std::size_t from, std::size_t to)
      {
        scans               slice = make_scans(ref_members {}, types<As...> {}, group_size);
        pack<buffer<As>...> group {buffer<As>(group_size)...};
        for(std::size_t k = from; k < to; ++k)
        {
          if(reseed) _::prng_state = _::mix(base + k);
          fill_group(group, bounded, sizes, k * group_size);
          for(std::size_t r = 0; r < repetition; ++r)
            scan_group(types<Ws...> {}, slice, group, reference, challenger);
        }
        return slice;
      };
      buffer<scans> partial(slices, make_scans(ref_members {}, types<As...> {}, group_size));
#if defined(_OPENMP)
#pragma omp parallel for schedule(dynamic) if(slices > 1)
#endif
      for(int s = 0; s < static_cast<int>(slices); ++s)
      {
        auto u       = static_cast<std::size_t>(s);
        partial[ u ] = scan(groups / slices * u + _::min(u, groups % slices),
                            groups / slices * (u + 1) + _::min(u + 1, groups % slices));
      }
      if constexpr(reseed) _::prng_state = resume;
      scans& results = partial[ 0 ];
      for(std::size_t s = 1; s < slices; ++s)
        for_each_member(results,
                        [ &next = partial[ s ] ](auto& m, auto j) { m.merge(get<j()>(next)); });
      std::size_t failed  = members;
      double      limit   = 0.;
      double      found   = 0.;
      double      largest = 0.;
      for_each_member(results,
                      [ &bounds, &failed, &limit, &found, &largest ](auto const& m, auto j)
                      {
                        double l = ::tts::arguments().value(
                        static_cast<double>(get<sizeof...(Us) == 1 ? 0 : j()>(bounds)), "--ulpmax");
                        largest = _::max(largest, m.max_ulp);
                        if(failed == members && !(m.max_ulp <= l))
                        {
                          failed = j;
                          limit  = l;
                          found  = m.max_ulp;
                        }
                      });
      if(::tts::is_detailed() || (failed != members && !::tts::is_quiet()))
      {
        ::tts::output().write("Comparing: ");
        show_call(site.lhs, types<As...> {});
        ::tts::output().write(" with ");
        show_call(site.rhs, types<Ws...> {});
        ::tts::output().write(" using ");
        show_generators(generators, spelling, narrowed);
        for_each_member(results,
                        [](auto const& m, auto j)
                        {
                          if constexpr(tuple_result<ref_result>)
                            ::tts::output().writeln("Member %d of the result",
                                                    static_cast<int>(j()));
                          m.print();
                        });
      }
      if(failed == members)
      {
        if(check_passed())
          check_report(
          site,
          ::tts::text {
          "Expression: %s similar to %s, at most %g ULP apart", site.rhs, site.lhs, largest});
      }
      else
      {
        ::tts::text member;
        if constexpr(tuple_result<ref_result>)
          member = ::tts::text {" on member %d of the result", static_cast<int>(failed)};
        check_failed(
        site,
        ::tts::text {"Expecting: %s similar to %s within %g ULP%s but found: %g ULP instead",
                     site.rhs,
                     site.lhs,
                     limit,
                     member.data(),
                     found});
      }
    }
  }
}
#if defined(TTS_DOXYGEN_INVOKED)
#define TTS_ULP_RANGE_CHECK(Producer, RefType, NewType, RefFunc, NewFunc, ...)
#else
#define TTS_ULP_RANGE_CHECK(Producer, RefType, NewType, RefFunc, NewFunc, ...)                     \
  ::tts::_::check_ulp_range(                                                                       \
  ::tts::as_type_list_t<TTS_REMOVE_PARENS(RefType)> {},                                            \
  ::tts::as_type_list_t<TTS_REMOVE_PARENS(NewType)> {},                                            \
  ::tts::_::pack {TTS_REMOVE_PARENS(Producer)},                                                    \
  RefFunc,                                                                                         \
  NewFunc,                                                                                         \
  ::tts::_::pack {__VA_ARGS__},                                                                    \
  TTS_CHECK_SITE(TTS_FAIL, TTS_STRING(RefFunc), "", TTS_STRING(NewFunc), ""),                      \
  TTS_STRING(TTS_REMOVE_PARENS(Producer)))
#endif
#include <compare>
namespace tts
{
  struct version_type
  {
    int major;
    int minor;
    friend constexpr auto operator<=>(version_type, version_type) = default;
  };
  inline constexpr version_type version {4, 1};
  inline constexpr char const* codename = "V.I. Warshawski";
}
