//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION tagged_sinks_main
#include <tts/tts.hpp>

TTS_CASE(TTS_XFAIL("Failing case tagged XFAIL"))
{
  TTS_EXPECT(1 == 2);
};

TTS_CASE(TTS_XFAIL("Passing case tagged XFAIL"))
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE(TTS_XFAIL("Empty case tagged XFAIL"))
{};

TTS_CASE(TTS_MAYFAIL("Failing case tagged MAYFAIL"))
{
  TTS_EXPECT(1 == 2);
};

TTS_CASE(TTS_MAYFAIL("Passing case tagged MAYFAIL"))
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE(TTS_XINVALID("Empty case tagged XINVALID"))
{};

TTS_CASE(TTS_XINVALID("Checking case tagged XINVALID"))
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE(TTS_XFAIL("Known bug #12"))
{
  TTS_EXPECT(1 == 2);
};

namespace
{
  bool has(tts::text const& content, char const* what)
  {
    return strstr(content.data(), what) != nullptr; // NOSONAR - contains() is C++23
  }

  template<typename Sink> tts::text run(Sink& sink, int argc, char const** argv)
  {
    {
      tts::scoped_sink scope(sink);
      tagged_sinks_main(argc, argv);
    }

    tts::gathering_sink target;
    sink.dump(target);
    return target.content();
  }

  bool check_tap(int argc, char const** argv)
  {
    tts::tap_sink tap;
    auto          content = run(tap, argc, argv);

    return has(content, "not ok 1 - Failing case tagged XFAIL # TODO XFAIL\n") &&
           has(content, "ok 2 - Passing case tagged XFAIL # TODO XFAIL\n") &&
           has(content, "not ok 3 - Empty case tagged XFAIL # TODO XFAIL\n") &&
           has(content, "not ok 4 - Failing case tagged MAYFAIL # TODO MAYFAIL\n") &&
           has(content, "ok 5 - Passing case tagged MAYFAIL # TODO MAYFAIL\n") &&
           has(content, "not ok 6 - Empty case tagged XINVALID # TODO XINVALID\n") &&
           has(content, "ok 7 - Checking case tagged XINVALID # TODO XINVALID\n") &&
           has(content, "not ok 8 - Known bug \\#12 # TODO XFAIL\n");
  }

  bool check_json(int argc, char const** argv)
  {
    tts::json_sink json;
    auto           before  = tts::global_runtime.unexpected_count;
    auto           content = run(json, argc, argv);
    auto           summary =
    tts::text {R"("summary":{"total":8,"passed":3,"failed":3,"invalid":2,"aborted":0,)"
               R"("not_run":0,"unexpected":%llu,)",
               tts::global_runtime.unexpected_count - before};

    return has(content,
               R"({"name":"Failing case tagged XFAIL","status":"failed","expected":"XFAIL",)"
               R"("unexpected":false,)") &&
           has(content,
               R"({"name":"Passing case tagged XFAIL","status":"passed","expected":"XFAIL",)"
               R"("unexpected":true,)") &&
           has(content,
               R"({"name":"Empty case tagged XFAIL","status":"invalid","expected":"XFAIL",)"
               R"("unexpected":true,)") &&
           has(content,
               R"({"name":"Failing case tagged MAYFAIL","status":"failed","expected":"MAYFAIL",)"
               R"("unexpected":false,)") &&
           has(content,
               R"({"name":"Passing case tagged MAYFAIL","status":"passed","expected":"MAYFAIL",)"
               R"("unexpected":false,)") &&
           has(content,
               R"({"name":"Empty case tagged XINVALID","status":"invalid","expected":"XINVALID",)"
               R"("unexpected":false,)") &&
           has(content,
               R"({"name":"Checking case tagged XINVALID","status":"passed",)"
               R"("expected":"XINVALID","unexpected":true,)") &&
           has(content, summary.data()) && has(content, R"("unexpected":3,)");
  }

  bool check_junit(int argc, char const** argv)
  {
    tts::junit_sink junit;
    auto            content = run(junit, argc, argv);

    return has(content, R"(tests="8" failures="3" errors="0" skipped="4")") &&
           has(
           content,
           R"(<skipped message="failed, tagged XFAIL">tagged_sinks.cpp:14: Expression: 1 == 2)") &&
           has(content, R"(<failure message="passed, tagged XFAIL"></failure>)") &&
           has(content, R"(<failure message="invalid, tagged XFAIL"></failure>)") &&
           has(content, R"(<skipped message="failed, tagged MAYFAIL">)") &&
           has(content,
               R"(<testcase name="Passing case tagged MAYFAIL")"
               R"( classname="Passing case tagged MAYFAIL" time=")") &&
           has(content, R"(<skipped message="invalid, tagged XINVALID"/>)") &&
           has(content, R"(<failure message="passed, tagged XINVALID"></failure>)");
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
