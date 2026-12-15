##======================================================================================================================
##  TTS - Tiny Test System
##  Copyright : TTS Contributors & Maintainers
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## Runs EXE through RUNNER, if any, with the options of each check, then reads its output and the
## report of the sink it registers. emscripten has neither a crash guard nor static destructors.
file(REMOVE_RECURSE "${DIR}")
file(MAKE_DIRECTORY "${DIR}")

set(NAMES "colored, tap, diagnostics, json, junit, events, plain")

## Runs EXE with the remaining arguments, and stops on another exit code or on an output without OUTPUT.
function(expect_run CODE OUTPUT)
  execute_process(COMMAND ${RUNNER} "${EXE}" ${ARGN} RESULT_VARIABLE RC OUTPUT_VARIABLE OUT)
  string(FIND "${OUT}" "${OUTPUT}" POSITION)
  if(NOT RC EQUAL CODE OR POSITION EQUAL -1)
    message(FATAL_ERROR "registered_sink: ${EXE} ${ARGN} exited with ${RC} and printed: ${OUT}")
  endif()
endfunction()

## Stops when the report that EXE wrote in DIR does not match CONTENT.
function(expect_report CONTENT)
  get_filename_component(STEM "${EXE}" NAME)
  string(REGEX REPLACE "\\.js$" "" STEM "${STEM}")
  string(REGEX REPLACE "\\.[eE][xX][eE]$" "" STEM "${STEM}")
  file(READ "${DIR}/${STEM}.log" REPORT)
  if(NOT REPORT MATCHES "${CONTENT}")
    message(FATAL_ERROR "registered_sink: ${STEM}.log has: ${REPORT}")
  endif()
endfunction()

expect_run(0 "one of: ${NAMES}\n" --help)
expect_run(1 "Unknown --sink value 'bogus', expected one of: ${NAMES}\n" --sink=bogus --dry)
expect_run(0 "started Case that crashes on demand\nfinished\n" --sink=events)

expect_run(0 "" --sink=events "--capture=${DIR}/")
expect_report("started Case that crashes on demand\nfinished\n$")

if(NOT EMSCRIPTEN)
  expect_run(0 "finished\nafter main\n" --sink=events)
  expect_run(1 "" --sink=events "--capture=${DIR}/" --crash)
  expect_report("started Case that crashes on demand\naborted\nfinished\n$")
endif()

file(REMOVE_RECURSE "${DIR}")
