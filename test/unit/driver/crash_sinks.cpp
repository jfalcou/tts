//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION crash_sinks_main
#include <tts/tts.hpp>

#if !defined(__EMSCRIPTEN__)
#include <csignal>

TTS_CASE("Passing case before the crash")
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE(TTS_XFAIL("Case tagged XFAIL crashing"))
{
  TTS_EXPECT(1 == 2);
  std::raise(SIGSEGV);
};

TTS_CASE("Case never run")
{
  TTS_EXPECT(1 == 1);
};

namespace
{
  struct fan_out_sink : tts::output_sink
  {
    void write(tts::text const&) override
    {
      // The three structured sinks below build their documents from the hooks alone.
    }

    void test_started(tts::text const& name) override
    {
      tap.test_started(name);
      json.test_started(name);
      junit.test_started(name);
    }

    void assertion_failed(tts::text const& location, tts::text const& message, bool fatal) override
    {
      tap.assertion_failed(location, message, fatal);
      json.assertion_failed(location, message, fatal);
      junit.assertion_failed(location, message, fatal);
    }

    void test_finished(tts::text const& name,
                       bool             passed,
                       bool             invalid,
                       tts::nanoseconds duration_ns) override
    {
      tap.test_finished(name, passed, invalid, duration_ns);
      json.test_finished(name, passed, invalid, duration_ns);
      junit.test_finished(name, passed, invalid, duration_ns);
    }

    void suite_aborted(tts::text const& reason, tts::counter not_run) override
    {
      tap.suite_aborted(reason, not_run);
      json.suite_aborted(reason, not_run);
      junit.suite_aborted(reason, not_run);
    }

    tts::tap_sink   tap;
    tts::json_sink  json;
    tts::junit_sink junit;
  };

  bool has(tts::text const& content, char const* what)
  {
    return strstr(content.data(), what) != nullptr; // NOSONAR - contains() is C++23
  }

  template<typename Sink> tts::text dumped(Sink& sink)
  {
    tts::gathering_sink target;
    sink.dump(target);
    return target.content();
  }

  bool crashed_as_expected(fan_out_sink& sink, int reason)
  {
    auto tap   = dumped(sink.tap);
    auto json  = dumped(sink.json);
    auto junit = dumped(sink.junit);

    return reason == SIGSEGV && ::tts::_::abort_exit_code == 1 &&
           has(tap,
               "1..3\nok 1 - Passing case before the crash\n"
               "not ok 2 - Case tagged XFAIL crashing # TODO XFAIL\nBail out! CRASH: SIGSEGV") &&
           has(json,
               R"({"name":"Case tagged XFAIL crashing","status":"aborted","expected":"XFAIL",)"
               R"("unexpected":false,)") &&
           has(json, R"("reason":"CRASH: SIGSEGV)") &&
           has(json,
               R"("total":2,"passed":1,"failed":0,"invalid":0,"aborted":1,)"
               R"("not_run":1,"unexpected":0,)") &&
           has(junit, R"(tests="2" failures="0" errors="0" skipped="1")") &&
           has(junit, R"(<property name="not_run" value="1"/>)") &&
           has(junit, R"(<skipped message="aborted, tagged XFAIL: CRASH: SIGSEGV)") &&
           has(junit, R"(>crash_sinks.cpp:21: Expression: 1 == 2 evaluates to false.</skipped>)") &&
           !has(tap, "Case never run") && !has(json, "Case never run") &&
           !has(junit, "Case never run");
  }
}
#endif

int main([[maybe_unused]] int argc, [[maybe_unused]] char const** argv)
{
#if defined(__EMSCRIPTEN__)
  return 77;
#else
  ::tts::initialize(argc, argv);

  static fan_out_sink sink;

  ::tts::set_abort_handler(
  [](int reason)
  {
    if(crashed_as_expected(sink, reason)) std::puts("CRASH SINKS OK");
  });

  ::tts::scoped_sink scope(sink);
  crash_sinks_main(argc, argv);

  return 1;
#endif
}
