##======================================================================================================================
##  TTS - Tiny Test System
##  Copyright : TTS Contributors & Maintainers
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## Runs EXE through RUNNER, if any, with the sink, the shard, and the capture directory in the
## environment, then reads the report it names.
file(REMOVE_RECURSE "${DIR}")
file(MAKE_DIRECTORY "${DIR}")

set(ENV{TTS_SINK} junit)
set(ENV{TTS_CAPTURE} "${DIR}/")
set(ENV{TTS_SHARD} 0/2)
execute_process(COMMAND ${RUNNER} "${EXE}" RESULT_VARIABLE RC)
if(NOT RC EQUAL 0)
  message(FATAL_ERROR "capture_directory: ${EXE} exited with ${RC}")
endif()

get_filename_component(STEM "${EXE}" NAME)
string(REGEX REPLACE "\\.js$" "" STEM "${STEM}")
string(REGEX REPLACE "\\.[eE][xX][eE]$" "" STEM "${STEM}")
set(REPORT "${DIR}/${STEM}.shard0.xml")

if(NOT EXISTS "${REPORT}")
  file(GLOB WRITTEN "${DIR}/*")
  message(FATAL_ERROR "capture_directory: no ${REPORT}, the directory has: ${WRITTEN}")
endif()

file(READ "${REPORT}" CONTENT)
if(NOT CONTENT MATCHES "<testsuite ")
  message(FATAL_ERROR "capture_directory: ${REPORT} is no JUnit report")
endif()

file(REMOVE_RECURSE "${DIR}")
