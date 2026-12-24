//======================================================================================================================
/*
  SPDX-FileCopyrightText: TTS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/tts.hpp>

namespace tts::test
{
  struct event_sink : tts::output_sink
  {
    void write(tts::text const& t) override
    {
      text   += t;
      events += "write " + t + "\n";
    }

    void flush() override
    {
      events += "flush\n";
    }

    void test_started(tts::text const& name) override
    {
      events += "test_started " + name + "\n";
    }

    void assertion_failed(tts::text const& location, tts::text const& message, bool fatal) override
    {
      events += "assertion_failed " + location + " " + message + (fatal ? " fatal\n" : "\n");
    }

    void test_finished(tts::text const& name, bool passed, bool invalid, tts::nanoseconds) override
    {
      events +=
      "test_finished " + name + (passed ? " passed" : "") + (invalid ? " invalid\n" : "\n");
    }

    void suite_finished(tts::counter, tts::counter) override
    {
      events += "suite_finished\n";
    }

    void suite_metric(tts::outcome, tts::counter, tts::counter) override
    {
      events += "suite_metric\n";
    }

    void suite_aborted(tts::text const& reason, tts::counter not_run) override
    {
      events += tts::text {"suite_aborted %s, %llu not run\n", reason.data(), not_run};
    }

    void finish() override
    {
      events += "finish\n";
    }

    bool logged(char const* what) const
    {
      return std::strstr(events.data(), what) != nullptr; // NOSONAR - contains() is C++23
    }

    tts::text text;
    tts::text events;
  };

  TTS_DISABLE_WARNING_PUSH
  TTS_DISABLE_WARNING_CRT_SECURE
  inline tts::text take_file(char const* path)
  {
    tts::text content;
    FILE*     f = fopen(path, "r"); // NOSONAR
    if(!f) return content;

    char buffer[ 256 ] = {}; // NOSONAR - avoids std::string
    while(fgets(buffer, sizeof(buffer), f))
      content += buffer;

    fclose(f);
    remove(path);
    return content;
  }
  TTS_DISABLE_WARNING_POP
}
