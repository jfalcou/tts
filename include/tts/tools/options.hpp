//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once
#include <tts/tools/buffer.hpp>
#include <tts/tools/output.hpp>
#include <tts/tools/preprocessor.hpp>

TTS_DISABLE_WARNING_PUSH
TTS_DISABLE_WARNING_CRT_SECURE

namespace tts::_
{
  struct option
  {
    option() = default;

    // Parses a raw CLI argument, e.g. "--capture=report.txt" or "--verbose".
    explicit option(char const* arg)
        : token(arg)
        , position(-1)
    {
      assert(arg && "Token cannot be null");
      auto it  = strchr(arg, '=');
      position = it ? static_cast<int>(it - token) : static_cast<int>(strlen(token)); // NOSONAR
    }

    // Wraps an already-split name/value pair (e.g. a flag and the environment variable value
    // standing in for it) - no '='-parsing needed, name and value are independent pointers.
    option(char const* name, char const* value)
        : token(name)
        , position(static_cast<int>(strlen(name))) // NOSONAR
        , env_value(value)
    {
      assert(name && "Name cannot be null");
      assert(value && "Value cannot be null");
    }

    bool has_flag(char const* f) const
    {
      assert(f && "Flag cannot be null");
      if(position == -1) return false;

      int len = static_cast<int>(strlen(f)); // NOSONAR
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

  // Derives "TTS_<NAME>" from a long-form flag like "--shard" (-> "TTS_SHARD") or
  // "--allow-empty" (-> "TTS_ALLOW_EMPTY"). Returns an empty text for short flags (single
  // dash, e.g. "-v") since those don't map to a sensible environment variable name.
  TTS_NOINLINE inline text env_var_name(char const* flag)
  {
    if(!flag || flag[ 0 ] != '-' || flag[ 1 ] != '-' || flag[ 2 ] == '\0') return text {};

    char buffer[ 64 ] = "TTS_"; // NOSONAR - avoids std::string, this project avoids that header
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
  find_option(int argc, char const** argv, bool* read, Flags... fs) // NOSONAR - no <span>
  {
    char const* flags[] = {fs...}; // NOSONAR - <array> costs compile time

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

    // No matching CLI flag: fall back to a TTS_<FLAG_NAME> environment variable, if set.
    // CLI always takes precedence over the environment.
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
  //====================================================================================================================
  /**
    @defgroup tools-config Configuration Utilities
  **/
  //====================================================================================================================

  //====================================================================================================================
  /**
    @ingroup tools-config
    @public
    @brief Command line arguments lightweight processor

    @see option

    @groupheader{Example}

    @code
    #define TTS_MAIN  // No need for main()
    #include <tts/tts.hpp>

    TTS_CASE( "CLI test - flag" )
    {
      // Will fail if the test is not called via
      //  ./mytest.exe --pass--the-test or ./mytest.exe -W
      TTS_EXPECT( (tts::arguments()("--pass--the-test","-W")) );

      // Will fail if the test is not called via
      //  ./mytest.exe --at_last
      TTS_EXPECT( tts::arguments()["--at_last"] );
    };

    TTS_CASE( "CLI test - setting" )
    {
      // Will fail if the test is not called via ./mytest.exe --xxx=13.37
      TTS_EQUAL( tts::arguments().value<double>("--xxx"), 13.37);

      // Will fail if the test is not called via ./mytest.exe --www=9 or ./mytest.exe -zzz=9
      TTS_EQUAL( (tts::arguments().value(0,"--www","-zzz")), 9);
    };
    @endcode
  **/
  //====================================================================================================================
  struct options
  {
    /// Checks if the flag `f` is set on the command line
    bool operator[](char const* f) const
    {
      return find(f).is_valid();
    }

    /// Checks if qny flag `fs` is set on the command line
    template<std::same_as<char const*>... Flags> bool operator()(Flags... fs) const
    {
      return find(fs...).is_valid();
    }

    /// Returns a value of type `T` if a flag matches any of the strings in `fs` or `T{}` otherwise
    template<typename T, std::same_as<char const*>... Flags> TTS_NOINLINE T value(Flags... fs) const
    {
      T that = {};
      if(auto o = find(fs...); o.is_valid()) that = o.template get<T>(that);
      return that;
    }

    /// Returns a value of type `T` if a flag matches any of the strings in `fs` or `that` otherwise
    template<typename T, std::same_as<char const*>... Flags>
    TTS_NOINLINE T value(T that, Flags... fs) const
    {
      if(auto o = find(fs...); o.is_valid()) that = o.template get<T>(that);
      return that;
    }

    /// Checks if current options set is not empty
    bool is_valid() const
    {
      return argc && argv != nullptr;
    }

    int          argc;
    char const** argv;
    bool*        read = nullptr; // NOSONAR - reading an option marks it through a const object

  private:
    template<std::same_as<char const*>... Flags> _::option find(Flags... fs) const
    {
      return _::find_option(argc, argv, read, fs...);
    }
  };

  namespace _
  {
    inline options      current_arguments = {0, nullptr};
    inline buffer<bool> read_arguments    = {}; // NOSONAR - initialize sizes it
    inline int          current_seed      = -1;
  }

  //====================================================================================================================
  /**
    @defgroup tts_initialize tts::initialize
    @ingroup customization-points
    @brief Stores the command-line arguments that tts::arguments returns
  **/
  //====================================================================================================================
  /**
    @ingroup tts_initialize

    This function is to be called when writing a custom entry point.

    @param argc Number of command-line arguments fetched from `main`
    @param argv Command-line arguments pointer fetched from `main`

    @see TTS_CUSTOM_DRIVER_FUNCTION
  **/
  //====================================================================================================================
  TTS_NOINLINE inline void initialize(int argc, char const** argv)
  {
    if(_::current_arguments.is_valid()) return;

    _::read_arguments    = buffer<bool>(static_cast<std::size_t>(argc));
    _::current_arguments = options {argc, argv, _::read_arguments.data()};
  }
}

namespace tts
{
  //====================================================================================================================
  /**
      @defgroup tts_arguments tts::arguments
      @ingroup tools-config
      @brief Returns the command-line arguments of the run
  **/
  //====================================================================================================================
  /**
      @ingroup tts_arguments
      @public

      @return The pre-processed command-line arguments as a reference to a tts::options instance.
      @see options
  **/
  //====================================================================================================================
  inline options const& arguments()
  {
    return _::current_arguments;
  }

  //====================================================================================================================
  /**
    @defgroup tts_random_seed tts::random_seed
    @ingroup tools-random
    @brief Returns the random seed of the run
  **/
  //====================================================================================================================
  /**
    @ingroup tts_random_seed
    @public

    On the first call, the seed is the value of `--seed`, or `base_seed` without the option. A seed
    of -1 is replaced by the current time. Every later call returns the same seed.

    @param base_seed  Seed to use without `--seed`.
    @return The random seed of the run.

    @groupheader{Example}
    @snippet doc/random_seed.cpp snippet
  **/
  //====================================================================================================================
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

  //====================================================================================================================
  /**
    @defgroup tts_is_verbose tts::is_verbose
    @ingroup tools-config
    @brief Returns whether verbose mode is enabled
  **/
  //====================================================================================================================
  /**
    @ingroup tts_is_verbose
    @public

    @return `true` if verbose mode is enabled, `false` otherwise.
            Verbose mode is enabled when the `--verbose` or `-v` command line argument is provided.
  **/
  //====================================================================================================================
  inline bool is_verbose()
  {
    return _::current_verbosity.verbose;
  }

  //====================================================================================================================
  /**
    @defgroup tts_is_quiet tts::is_quiet
    @ingroup tools-config
    @brief Returns whether quiet mode is enabled
  **/
  //====================================================================================================================
  /**
    @ingroup tts_is_quiet
    @public

    @return `true` if quiet mode is enabled, `false` otherwise.
            Quiet mode is enabled when the `--quiet` or `-q` command line argument is provided.
  **/
  //====================================================================================================================
  inline bool is_quiet()
  {
    return _::current_verbosity.quiet;
  }

  //====================================================================================================================
  /**
    @defgroup tts_is_detailed tts::is_detailed
    @ingroup tools-config
    @brief Returns whether verbose mode is enabled and quiet mode is not
  **/
  //====================================================================================================================
  /**
    @ingroup tts_is_detailed
    @public

    @return `true` if verbose mode is enabled and quiet mode is not, `false` otherwise. This is the
            condition under which extra detail lines - like passing test confirmations or type
            hints - get reported: quiet mode always takes precedence over verbose mode.
  **/
  //====================================================================================================================
  inline bool is_detailed()
  {
    return is_verbose() && !is_quiet();
  }
}

TTS_DISABLE_WARNING_POP
