//==================================================================================================
/*
  TTS - Tiny Test System
  Copyright : TTS Contributors & Maintainers
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
// Must not compile: a registered sink whose constructor takes no tts::output_sink&.
// build error: TTS_REGISTER_SINK takes a type derived from tts::output_sink that overrides write and whose constructor takes a tts::output_sink&.
#define TTS_MAIN
#include <tts/tts.hpp>

struct silent_sink : tts::output_sink
{
  void write(tts::text const&) override
  {
    // Empty on purpose: the sink prints nothing.
  }
};

TTS_REGISTER_SINK("silent", silent_sink);
