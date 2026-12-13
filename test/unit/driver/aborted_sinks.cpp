//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION aborted_sinks_main
#include <tts/tts.hpp>

TTS_CASE("Passing case before the abort")
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE("Case aborting the suite")
{
  TTS_EXPECT(1 == 2);
  TTS_FATAL("boom");
};

TTS_CASE("Case never run")
{
  TTS_EXPECT(1 == 1);
};

namespace
{
  bool has(tts::text const& content, char const* what)
  {
    return strstr(content.data(), what) != nullptr; // NOSONAR - contains() is C++23
  }

  template<typename Sink> tts::text run(Sink& sink, int argc, char const** argv)
  {
    tts::fatal_error_status = false;

    {
      tts::scoped_sink scope(sink);
      aborted_sinks_main(argc, argv);
    }

    tts::gathering_sink target;
    sink.dump(target);
    return target.content();
  }

  bool check_tap(int argc, char const** argv)
  {
    tts::tap_sink tap;
    auto          content = run(tap, argc, argv);

    return has(content,
               "TAP version 13\n1..3\nok 1 - Passing case before the abort\n"
               "not ok 2 - Case aborting the suite\nBail out! EARLY FAILURE\n") &&
           !has(content, "Case never run");
  }

  bool check_json(int argc, char const** argv)
  {
    tts::json_sink json;
    auto           content = run(json, argc, argv);

    return has(content,
               R"({"name":"Case aborting the suite","status":"aborted","expected":"PASS",)"
               R"("unexpected":true,)") &&
           has(content, R"("reason":"EARLY FAILURE","failures":[{)") &&
           has(content, R"("message":"Expression: 1 == 2 evaluates to false.","fatal":false})") &&
           has(content, R"("fatal":true}]})") &&
           has(content,
               R"("summary":{"total":2,"passed":1,"failed":0,"invalid":0,"aborted":1,)"
               R"("not_run":1,"unexpected":1,)") &&
           !has(content, "Case never run");
  }

  bool check_junit(int argc, char const** argv)
  {
    tts::junit_sink junit;
    auto            content = run(junit, argc, argv);

    return has(content, R"(tests="2" failures="0" errors="1" skipped="0")") &&
           has(content, R"(<properties><property name="not_run" value="1"/></properties>)") &&
           has(content,
               R"(<testcase name="Case aborting the suite" classname="Case aborting the suite")") &&
           has(content, R"(<error message="EARLY FAILURE">aborted_sinks.cpp:)") &&
           !has(content, "Case never run");
  }
}

int main(int argc, char const** argv)
{
  ::tts::initialize(argc, argv);

  bool ok = check_tap(argc, argv);
  ok      = check_json(argc, argv) && ok;
  ok      = check_junit(argc, argv) && ok;

  return ok ? 0 : 1;
}
