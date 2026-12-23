//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#define TTS_CUSTOM_DRIVER_FUNCTION junit_report_main
#include <tts/tts.hpp>
#include <array>
#include <source_location>

TTS_CASE("Case without a check")
{
// Empty on purpose: the report gives the case as a failure
};

TTS_CASE("Case marked invalid after a check")
{
  TTS_EXPECT(1 == 1);
  tts::global_runtime.invalid_status = true;
};

constexpr int plain_line = std::source_location::current().line() + 1;
TTS_CASE("Plain case")
{
  TTS_EXPECT(1 == 1);
};

constexpr int tagged_line = std::source_location::current().line() + 1;
TTS_CASE(TTS_TIMEOUT(60'000, TTS_XINVALID("Tagged case")))
{
// Empty on purpose: the case is tagged TTS_XINVALID
};

constexpr int template_line = std::source_location::current().line() + 1;
TTS_CASE_TPL("Template case", int, float)
<typename T>(tts::type<T>)
{
  TTS_EXPECT(sizeof(T) == 4);
};

constexpr int context_line = std::source_location::current().line() + 1;
TTS_CASE(TTS_CONSTEXPR("Case in two contexts"))
{
  TTS_EXPECT(1 == 1);
};

constexpr int template_context_line = std::source_location::current().line() + 1;
TTS_CASE_TPL(TTS_CONSTEXPR("Template case in two contexts"), int, float)
<typename T>(TTS_CONTEXT(tts::type<T>))
{
  TTS_EXPECT(sizeof(T) == 4);
};

constexpr int generated_line = std::source_location::current().line() + 1;
TTS_CASE_WITH("Generated case", (int, float), tts::value(1))
(auto v)
{
  TTS_EXPECT(v == 1);
};

namespace
{
  bool has(tts::text const& content, char const* what)
  {
    bool const found = strstr(content.data(), what) != nullptr; // NOSONAR
    if(!found) puts(what);
    return found;
  }

  bool is_at(tts::text const& content, char const* name, int line)
  {
    char const*     path = __FILE__; // NOSONAR - the macros give this path
    tts::text const expected {
    R"(<testcase name="%s" classname="suite" file="%s" line="%d" time=")", name, path, line};
    return has(content, expected.data());
  }
}

int main(int, char const**)
{
  std::array<char const*, 1> arguments {"bin/suite.exe"};
  ::tts::initialize(1, arguments.data());

  tts::junit_sink junit;
  {
    tts::scoped_sink scope(junit);
    junit_report_main(1, arguments.data());
  }

  tts::gathering_sink target;
  junit.dump(target);
  auto const& content = target.content();

  bool        ok =
  has(content, R"(<testsuite name="suite" tests="8" failures="2" errors="0" skipped="1")");
  ok = has(content, R"(><failure message="no check"></failure></testcase>)") && ok;
  ok = has(content, R"(><failure message="invalid"></failure></testcase>)") && ok;
  ok = is_at(content, "Plain case", plain_line) && ok;
  ok = is_at(content, "Tagged case", tagged_line) && ok;
  ok = is_at(content, "Template case", template_line) && ok;
  ok = is_at(content, "Case in two contexts", context_line) && ok;
  ok = is_at(content, "Template case in two contexts", template_context_line) && ok;
  ok = is_at(content, "Generated case", generated_line) && ok;

  if(!ok) puts(content.data());
  return ok ? 0 : 1;
}
