//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include <tts/tts.hpp>

TTS_CASE("A capture path without a final separator stays the file it names")
{
  TTS_EQUAL(
  tts::_::capture_file_path(tts::text {"reports/run.xml"}, "bin/unit.exe", tts::text {"junit"}, {}),
  tts::text {"reports/run.xml"});
};

TTS_CASE("A capture directory takes the executable name and the extension of the sink")
{
  TTS_EQUAL(tts::_::capture_file_path(
            tts::text {"reports/"}, "/build/unit/unit.driver.sinks.exe", tts::text {"junit"}, {}),
            tts::text {"reports/unit.driver.sinks.xml"});

  TTS_EQUAL(tts::_::capture_file_path(tts::text {"reports/"}, "./suite", tts::text {"json"}, {}),
            tts::text {"reports/suite.json"});

  TTS_EQUAL(tts::_::capture_file_path(tts::text {"reports/"}, "suite", tts::text {"tap"}, {}),
            tts::text {"reports/suite.tap"});

  TTS_EQUAL(tts::_::capture_file_path(tts::text {"reports/"}, "suite", tts::text {}, {}),
            tts::text {"reports/suite.txt"});
};

TTS_CASE("A capture path ending with a backslash stays a file")
{
  TTS_EQUAL(
  tts::_::capture_file_path(tts::text {"reports\\"}, "suite.exe", tts::text {"junit"}, {}),
  tts::text {"reports\\"});
};

#if defined(_WIN32)
TTS_CASE(
"A capture directory reads the executable name past the separators and the drive of Windows")
{
  TTS_EQUAL(tts::_::capture_file_path(
            tts::text {"reports/"}, "C:\\build\\SUITE.EXE", tts::text {"junit"}, {}),
            tts::text {"reports/SUITE.xml"});

  TTS_EQUAL(
  tts::_::capture_file_path(tts::text {"reports/"}, "C:suite.exe", tts::text {"json"}, {}),
  tts::text {"reports/suite.json"});
};
#endif

TTS_CASE("A capture directory strips .exe in any case")
{
  TTS_EQUAL(
  tts::_::capture_file_path(tts::text {"reports/"}, "bin/SUITE.EXE", tts::text {"tap"}, {}),
  tts::text {"reports/SUITE.tap"});

  TTS_EQUAL(
  tts::_::capture_file_path(tts::text {"reports/"}, "bin/suite.exec", tts::text {"tap"}, {}),
  tts::text {"reports/suite.exec.tap"});
};

TTS_CASE("A capture directory strips the .js of an executable linked by emscripten")
{
  TTS_EQUAL(
  tts::_::capture_file_path(tts::text {"reports/"}, "/bin/suite.exe.js", tts::text {"junit"}, {}),
  tts::text {"reports/suite.xml"});

  TTS_EQUAL(tts::_::capture_file_path(tts::text {"reports/"}, "suite.js", tts::text {"json"}, {}),
            tts::text {"reports/suite.json"});

  TTS_EQUAL(tts::_::capture_file_path(tts::text {"reports/"}, ".js", tts::text {"json"}, {}),
            tts::text {"reports/.js.json"});
};

TTS_CASE("A capture directory names the shard of the run")
{
  tts::_::shard_spec shard {true, 2, 4};

  TTS_EQUAL(
  tts::_::capture_file_path(tts::text {"reports/"}, "suite.exe", tts::text {"junit"}, shard),
  tts::text {"reports/suite.shard2.xml"});
};

TTS_CASE("A capture directory falls back to tts without a program name")
{
  TTS_EQUAL(tts::_::capture_file_path(tts::text {"reports/"}, nullptr, tts::text {"json"}, {}),
            tts::text {"reports/tts.json"});

  TTS_EQUAL(tts::_::capture_file_path(tts::text {"reports/"}, "bin/", tts::text {"json"}, {}),
            tts::text {"reports/tts.json"});
};
