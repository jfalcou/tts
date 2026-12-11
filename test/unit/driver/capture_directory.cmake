##======================================================================================================================
##  TTS - Tiny Test System
##  Copyright : TTS Contributors & Maintainers
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## Runs EXE with a sink, a shard, and a capture directory, then reads the report it names.
file(REMOVE_RECURSE "${DIR}")
file(MAKE_DIRECTORY "${DIR}")

execute_process(COMMAND "${EXE}" --sink=junit "--capture=${DIR}/" --shard=0/2 RESULT_VARIABLE RC)
if(NOT RC EQUAL 0)
  message(FATAL_ERROR "capture_directory: ${EXE} exited with ${RC}")
endif()

get_filename_component(STEM "${EXE}" NAME)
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
