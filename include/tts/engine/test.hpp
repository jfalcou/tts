//======================================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tools/buffer.hpp>
#include <tts/tools/clock.hpp>
#include <tts/tools/erased.hpp>
#include <tts/tools/text.hpp>

namespace tts
{
  //====================================================================================================================
  /**
    @brief What a given @ref TTS_CASE is expected to produce.

    Defaults to `pass` for a plain @ref TTS_CASE. Set to anything else by wrapping the case's ID in
    @ref TTS_XFAIL, @ref TTS_MAYFAIL or @ref TTS_XINVALID.
  **/
  //====================================================================================================================
  enum class expected_outcome
  {
    pass,     ///< The case is expected to pass, like a plain untagged @ref TTS_CASE.
    xfail,    ///< The case is expected to fail - if it passes instead, that's reported.
    may_fail, ///< The case may pass or fail, either is accepted - only an empty case is reported.
    xinvalid  ///< The case is expected to be empty (register no assertion at all).
  };
}

namespace tts::_
{

  inline char const* current_test = "";

  // Name of the type a template case is running on, empty outside one.
  inline text current_type = {}; // NOSONAR - a template case sets it on each type

  // The abort path reads it to tell a crash nobody wanted from one a case was tagged for.
  inline ::tts::expected_outcome current_tag  = expected_outcome::pass; // NOSONAR - set per case

  inline char const*             current_file = ""; // NOSONAR - set per case
  inline int                     current_line = 0;  // NOSONAR - set per case

  // Carries a TTS_XFAIL/TTS_MAYFAIL/TTS_XINVALID tag without changing TTS_CASE(ID)'s call shape.
  struct tagged_id
  {
    char const*             name;
    ::tts::expected_outcome tag;
    nanoseconds             timeout_ns  = 0;
    bool                    timeout_set = false;
  };

  struct case_title
  {
    case_title(char const* id, // NOSONAR - a title converts from what the user writes
               char const* f = __builtin_FILE(),
               int         l = __builtin_LINE())
        : name(id)
        , file(f)
        , line(l)
    {
    }
    case_title(tagged_id const& id, // NOSONAR - a title converts from what the user writes
               char const*      f = __builtin_FILE(),
               int              l = __builtin_LINE())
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
    return ""; // NOSONAR - unreachable, expected_outcome only ever holds one of the 4 cases above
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
    return false; // NOSONAR - unreachable, every enumerator returns above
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

  // Global tests suite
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
  /// Tags a @ref TTS_CASE's ID as expected to fail - see @ref TTS_XFAIL.
  inline _::tagged_id expect_fail(char const* id)
  {
    return {id, expected_outcome::xfail};
  }

  /// Tags an already tagged ID as expected to fail, keeping whatever deadline it carries.
  inline _::tagged_id expect_fail(_::tagged_id const& id)
  {
    return {id.name, expected_outcome::xfail, id.timeout_ns, id.timeout_set};
  }

  /// Tags a @ref TTS_CASE's ID as allowed to pass or fail - see @ref TTS_MAYFAIL.
  inline _::tagged_id may_fail(char const* id)
  {
    return {id, expected_outcome::may_fail};
  }

  /// Tags an already tagged ID as allowed to fail, keeping whatever deadline it carries.
  inline _::tagged_id may_fail(_::tagged_id const& id)
  {
    return {id.name, expected_outcome::may_fail, id.timeout_ns, id.timeout_set};
  }

  /// Tags a @ref TTS_CASE's ID as expected to be empty - see @ref TTS_XINVALID.
  inline _::tagged_id expect_invalid(char const* id)
  {
    return {id, expected_outcome::xinvalid};
  }

  /// Tags an already tagged ID as expected to be empty, keeping whatever deadline it carries.
  inline _::tagged_id expect_invalid(_::tagged_id const& id)
  {
    return {id.name, expected_outcome::xinvalid, id.timeout_ns, id.timeout_set};
  }

  /// Gives a @ref TTS_CASE's ID a deadline in milliseconds - see @ref TTS_TIMEOUT.
  inline _::tagged_id with_timeout(unsigned long long ms, char const* id)
  {
    return {id, expected_outcome::pass, ms * 1'000'000, true};
  }

  /// Gives an already tagged ID a deadline, keeping its tag - see @ref TTS_TIMEOUT.
  inline _::tagged_id with_timeout(unsigned long long ms, _::tagged_id const& id)
  {
    return {id.name, id.tag, ms * 1'000'000, true};
  }
}
