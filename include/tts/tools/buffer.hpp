//======================================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/preprocessor.hpp>

namespace tts
{
  //======================================================================================================================
  //! @public
  //! @ingroup tools-benchmarks
  //! @brief Sequence container of dynamic size whose elements are stored contiguously.
  //!
  //! `tts::buffer` provides a subset of the interface of `std::vector`, iteration by a range-based
  //! for loop included.
  //!
  //! @note `tts::buffer` storage is allocated with `malloc`, so that the allocations of **TTS** do
  //! not go through a replaced global `operator new`. For an element type whose alignment exceeds
  //! that of `std::max_align_t`, the storage is allocated with the aligned form of `operator new`.
  //!
  //! @tparam T Type of the elements.
  //!
  //! @groupheader{Example}
  //! @snippet benchmarks/inputs.cpp snippet
  //======================================================================================================================
  template<typename T> class buffer
  {
    // eve::wide and friends are over-aligned; malloc only promises alignof(std::max_align_t)
    static constexpr bool over_aligned = alignof(T) > alignof(std::max_align_t);

    // malloc keeps the test registry out of the operator new and delete a test may replace
    static T* allocate(std::size_t n) noexcept
    {
      if constexpr(over_aligned)
        return static_cast<T*>(
        ::operator new(sizeof(T) * n, std::align_val_t {alignof(T)}, std::nothrow));
      else return static_cast<T*>(malloc(sizeof(T) * n)); // NOSONAR - test may replace new
    }

    static void deallocate(T* p) noexcept
    {
      if constexpr(over_aligned) ::operator delete(p, std::align_val_t {alignof(T)});
      else free(p); // NOSONAR - test may replace delete
    }

  public:
    //! @brief Constructs an empty buffer.
    buffer()
        : size_(0)
        , capacity_(0)
        , data_(nullptr)
    {
    }

    //! @brief Constructs a buffer of `n` value-initialized elements.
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

    //! @brief Constructs a buffer of `n` copies of `val`.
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

    //! @brief Constructs a buffer from the elements of `init`, in order.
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
            (data_ + i)->~T(); // NOSONAR - T may be non-trivial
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

    //! @brief Appends a copy of `value`, doubling the capacity when the buffer is full.
    void push_back(T const& value)
    {
      ensure_capacity(size_ + 1);
      new(data_ + size_++) T(value);
    }

    //! @brief Appends `value` by move, doubling the capacity when the buffer is full.
    void push_back(T&& value)
    {
      ensure_capacity(size_ + 1);
      new(data_ + size_++) T(TTS_MOVE(value));
    }

    //! @brief Appends an element constructed from `args`, doubling the capacity when the buffer is
    //!        full.
    template<typename... Args> void emplace_back(Args&&... args)
    {
      ensure_capacity(size_ + 1);
      new(data_ + size_++) T(TTS_FWD(args)...);
    }

    //! @brief Returns the element at index `i`, which must be less than size().
    T const& operator[](std::size_t i) const
    {
      return data_[ i ];
    }
    //! @brief Returns the element at index `i`, which must be less than size().
    T& operator[](std::size_t i)
    {
      return data_[ i ];
    }

    //! @brief Returns a pointer to the underlying storage.
    T const* data() const
    {
      return data_;
    }
    //! @brief Returns a pointer to the underlying storage.
    T* data()
    {
      return data_;
    }

    //! @brief Returns a pointer to the first element.
    decltype(auto) begin() const
    {
      return data_;
    }
    //! @brief Returns a pointer to the first element.
    decltype(auto) begin()
    {
      return data_;
    }
    //! @brief Returns a pointer one past the last element.
    decltype(auto) end() const
    {
      return data_ + size_;
    }
    //! @brief Returns a pointer one past the last element.
    decltype(auto) end()
    {
      return data_ + size_;
    }

    //! @brief Returns whether the buffer is empty.
    bool empty() const noexcept
    {
      return size_ == 0;
    }
    //! @brief Returns the number of elements.
    std::size_t size() const noexcept
    {
      return size_;
    }
    //! @brief Returns the number of elements the current storage has room for.
    std::size_t capacity() const noexcept
    {
      return capacity_;
    }

    //! @brief Exchanges the contents of two buffers in constant time.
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
            (data_ + i)->~T(); // NOSONAR - T may be non-trivial
        }

        deallocate(data_);
        data_     = new_data;
        capacity_ = new_cap;
      }
    }
  };
}
