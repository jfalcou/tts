//======================================================================================================================
//! @file
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <tts/engine/program.hpp>
#include <tts/engine/shard.hpp>
#include <tts/tools/output.hpp>
#include <tts/tools/text.hpp>

namespace tts::_
{
  inline char const* capture_extension(::tts::text const& sink_name)
  {
    if(sink_name == "junit") return "xml";
    if(sink_name == "json") return "json";
    if(sink_name == "tap") return "tap";
    return "txt";
  }

  inline ::tts::text capture_file_path(::tts::text const& path,
                                       char const*        program,
                                       ::tts::text const& sink_name,
                                       shard_spec const&  shard)
  {
    if(path.is_empty() || path.data()[ path.size() - 1 ] != '/') return path;

    ::tts::text file {"%s%s", path.data(), program_name(program).data()};
    if(shard.active) file += ::tts::text {".shard%u", shard.index};
    file += ::tts::text {".%s", capture_extension(sink_name)};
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
