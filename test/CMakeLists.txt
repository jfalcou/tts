##======================================================================================================================
##  TTS - Tiny Test System
##  Copyright : TTS Contributors & Maintainers
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
copa_setup_test_targets()
set(TEST_ROOT "${CMAKE_SOURCE_DIR}/test")

##======================================================================================================================
## Test for TTS infrastructure code
##======================================================================================================================
copa_make_single_unit(
  INTERFACE tts_test
  FILES unit/infrastructure/bitcast.cpp
        unit/infrastructure/buffer.cpp
        unit/infrastructure/callable.cpp
        unit/infrastructure/display.cpp
        unit/infrastructure/options.cpp
        unit/infrastructure/output.cpp
        unit/infrastructure/text.cpp
        unit/infrastructure/typename.cpp
        unit/infrastructure/main.cpp
  ROOT ${TEST_ROOT}
  NAME unit.infrastructure.basic.cpp)

copa_make_single_unit(
  INTERFACE tts_test
  FILES unit/infrastructure/random.cpp
  ROOT ${TEST_ROOT}
  NAME unit.infrastructure.random.cpp)

copa_make_single_unit(
  INTERFACE tts_test
  FILES unit/infrastructure/failure.cpp
  ROOT ${TEST_ROOT}
  NAME unit.infrastructure.failure.cpp)

## Replaces the global operator new and delete, so it cannot share an executable with other units
copa_make_single_unit(
  INTERFACE tts_test
  FILES unit/infrastructure/replaced_new.cpp
  ROOT ${TEST_ROOT}
  NAME unit.infrastructure.replaced_new.cpp)

## valgrind serves operator new itself unless told to leave the one an executable defines
set_property(TEST unit.infrastructure.replaced_new.exe APPEND
             PROPERTY ENVIRONMENT "VALGRIND_OPTS=--soname-synonyms=somalloc=nouserintercepts")

if(TTS_BENCHMARKS)
  copa_make_single_unit(
    INTERFACE tts_test
    EXTERNALS tts::benchmarks
    FILES unit/benchmarks/counts.cpp
          unit/benchmarks/csv.cpp
          unit/benchmarks/inputs.cpp
          unit/benchmarks/measurement.cpp
          unit/benchmarks/run.cpp
          unit/benchmarks/table.cpp
          unit/benchmarks/traits.cpp
          unit/benchmarks/main.cpp
    ROOT ${TEST_ROOT}
    NAME unit.benchmarks.runner.cpp)

  copa_make_unit(
    QUIET
    INTERFACE tts_test
    EXTERNALS tts::benchmarks
    FILES unit/doc/benchmarks/batch.cpp
          unit/doc/benchmarks/calls.cpp
          unit/doc/benchmarks/convert.cpp
          unit/doc/benchmarks/counts.cpp
          unit/doc/benchmarks/environment.cpp
          unit/doc/benchmarks/flops.cpp
          unit/doc/benchmarks/hypot.cpp
          unit/doc/benchmarks/inputs.cpp
          unit/doc/benchmarks/measurement.cpp
          unit/doc/benchmarks/traits.cpp
          unit/doc/benchmarks/types.cpp
    ROOT ${TEST_ROOT})
endif()

##======================================================================================================================
## Test for TTS tests
##======================================================================================================================
copa_make_single_unit(
  INTERFACE tts_test
  DEPENDENCIES unit.infrastructure.exe
  FILES unit/basic/main.cpp unit/basic/exceptions.cpp unit/basic/expect.cpp unit/basic/expect_not.cpp
        unit/basic/when.cpp
  ROOT ${TEST_ROOT}
  NAME unit.basic.cpp)

copa_make_single_unit(
  INTERFACE tts_test
  DEPENDENCIES unit.infrastructure.exe
  FILES unit/precision/main.cpp
        unit/precision/absolute.cpp
        unit/precision/enumeration.cpp
        unit/precision/ieee.cpp
        unit/precision/range.cpp
        unit/precision/range_arguments.cpp
        unit/precision/range_narrowing.cpp
        unit/precision/range_results.cpp
        unit/precision/range_sample.cpp
        unit/precision/range_seed.cpp
        unit/precision/range_sweep.cpp
        unit/precision/relative.cpp
        unit/precision/sequence.cpp
        unit/precision/ulp.cpp
  ROOT ${TEST_ROOT}
  NAME unit.precision.cpp)

copa_make_single_unit(
  INTERFACE tts_test
  DEPENDENCIES unit.infrastructure.exe
  FILES unit/relation/main.cpp
        unit/relation/bit_equal.cpp
        unit/relation/comparison.cpp
        unit/relation/equal.cpp
        unit/relation/greater.cpp
        unit/relation/greater_equal.cpp
        unit/relation/less.cpp
        unit/relation/less_equal.cpp
        unit/relation/not_equal.cpp
  ROOT ${TEST_ROOT}
  NAME unit.relation.cpp)

copa_make_single_unit(
  INTERFACE tts_test
  DEPENDENCIES unit.infrastructure.exe
  FILES unit/generator/main.cpp unit/generator/customization.cpp unit/generator/generator.cpp unit/generator/limits.cpp
        unit/generator/types.cpp
  ROOT ${TEST_ROOT}
  NAME unit.generator.cpp)

find_package(OpenMP COMPONENTS CXX)
if(OpenMP_CXX_FOUND)
  copa_make_single_unit(
    INTERFACE tts_test
    DEPENDENCIES unit.infrastructure.exe
    FILES unit/threads/threads.cpp
    ROOT ${TEST_ROOT}
    NAME unit.threads.cpp)
  target_link_libraries(unit.threads.exe PRIVATE OpenMP::OpenMP_CXX)
endif()

##======================================================================================================================
## Test for TTS driver, options and sinks - one executable per file as each installs its own driver
##======================================================================================================================
copa_glob_unit(
  QUIET
  PATTERN "unit/driver/*.cpp"
  RELATIVE ${TEST_ROOT}
  INTERFACE tts_test
  DEPENDENCIES unit.infrastructure.exe)

## crash.cpp brings its own process down on purpose and always exits 1, so its verdict is the line
## its handler prints. Under emscripten the guard is compiled out and 77 marks the test skipped.
set_tests_properties(unit.driver.crash.exe PROPERTIES SKIP_RETURN_CODE 77 PASS_REGULAR_EXPRESSION
                                                      "CRASH ATTRIBUTION OK")

set_tests_properties(unit.driver.crash_sinks.exe PROPERTIES SKIP_RETURN_CODE 77 PASS_REGULAR_EXPRESSION
                                                            "CRASH SINKS OK")

set_tests_properties(unit.driver.capture_crash.exe PROPERTIES SKIP_RETURN_CODE 77 PASS_REGULAR_EXPRESSION
                                                              "CAPTURE CRASH OK")

## timeout.cpp hangs on purpose until its own deadline kills it, and always exits 1, so its verdict
## is the line its handler prints. Under emscripten there is no process timer and 77 marks it skipped.
set_tests_properties(unit.driver.timeout.exe PROPERTIES SKIP_RETURN_CODE 77 PASS_REGULAR_EXPRESSION
                                                        "TIMEOUT ATTRIBUTION OK" TIMEOUT 30)

if(NOT CMAKE_CROSSCOMPILING OR DEFINED CMAKE_CROSSCOMPILING_CMD)
  add_test(
    NAME unit.driver.capture_directory.report
    COMMAND
      ${CMAKE_COMMAND} "-DEXE=$<TARGET_FILE:unit.driver.capture_directory.exe>" "-DRUNNER=${CMAKE_CROSSCOMPILING_CMD}"
      "-DDIR=${CMAKE_CURRENT_BINARY_DIR}/capture_directory" -P "${TEST_ROOT}/unit/driver/capture_directory.cmake")
endif()

##======================================================================================================================
## Test for the sinks a program registers - two units register them, and the driver runs with options
##======================================================================================================================
copa_make_single_unit(
  INTERFACE tts_test
  DEPENDENCIES unit.infrastructure.exe
  FILES unit/registered_sink/main.cpp unit/registered_sink/second_unit.cpp
  ROOT ${TEST_ROOT}
  NAME unit.registered_sink.cpp)

if(NOT CMAKE_CROSSCOMPILING OR DEFINED CMAKE_CROSSCOMPILING_CMD)
  add_test(
    NAME unit.registered_sink.options
    COMMAND
      ${CMAKE_COMMAND} "-DEXE=$<TARGET_FILE:unit.registered_sink.exe>" "-DRUNNER=${CMAKE_CROSSCOMPILING_CMD}"
      "-DDIR=${CMAKE_CURRENT_BINARY_DIR}/registered_sink" "-DEMSCRIPTEN=${EMSCRIPTEN}" -P
      "${TEST_ROOT}/unit/registered_sink/options.cmake")
endif()

##======================================================================================================================
## Units that must fail to compile: the CTest entry builds the excluded target and passes when the
## build prints the diagnostic. Serial, since two builds in one tree would write the same ninja
## files at once.
##======================================================================================================================
function(tts_expect_compile_failure source diagnostic)
  get_filename_component(stem ${source} NAME_WE)
  set(test "ill_formed.${stem}")
  add_executable(${test} EXCLUDE_FROM_ALL ${TEST_ROOT}/ill_formed/${source})
  target_link_libraries(${test} PRIVATE tts_test)
  add_test(NAME ${test} COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target ${test})
  set_tests_properties(${test} PROPERTIES PASS_REGULAR_EXPRESSION "${diagnostic}" RUN_SERIAL TRUE)
endfunction()

tts_expect_compile_failure(constexpr_runtime_call.cpp "constant")
tts_expect_compile_failure(consteval_precision_check.cpp "constant")
tts_expect_compile_failure(template_case_without_context.cpp "takes TTS_CONTEXT")
tts_expect_compile_failure(generated_case_context.cpp "TTS_CASE_WITH takes no context")
tts_expect_compile_failure(range_challenger_count.cpp "one challenger type per reference type")
tts_expect_compile_failure(range_legacy_adapter.cpp "no longer the protocol")
tts_expect_compile_failure(range_generator_count.cpp "one generator per argument")
tts_expect_compile_failure(range_group_size.cpp "the same number of elements")
tts_expect_compile_failure(range_element_type.cpp "hold elements of its reference type")
tts_expect_compile_failure(range_result_type.cpp "member by member for a tuple")
tts_expect_compile_failure(range_bound_count.cpp "one bound per member of the result")
tts_expect_compile_failure(registered_sink_type.cpp "TTS_REGISTER_SINK takes a type")

##======================================================================================================================
## Test for TTS Documentation
##======================================================================================================================
file(GLOB_RECURSE TTS_DOC_UNITS CONFIGURE_DEPENDS RELATIVE ${TEST_ROOT} "${TEST_ROOT}/unit/doc/*.cpp")
list(FILTER TTS_DOC_UNITS EXCLUDE REGEX "^unit/doc/benchmarks/")
copa_make_unit(
  QUIET
  INTERFACE tts_test
  FILES ${TTS_DOC_UNITS}
  ROOT ${TEST_ROOT})

if(NOT EMSCRIPTEN)
  set_tests_properties(unit.doc.crash.exe PROPERTIES PASS_REGULAR_EXPRESSION
                                                     "ABORTING DUE TO CRASH @@ - 1 case not run")
endif()

if(NOT CMAKE_CROSSCOMPILING OR DEFINED CMAKE_CROSSCOMPILING_CMD)
  add_test(NAME unit.doc.register_sink.report COMMAND ${CMAKE_CROSSCOMPILING_CMD}
                                                      $<TARGET_FILE:unit.doc.register_sink.exe> --sink=outcome)
  set_tests_properties(unit.doc.register_sink.report
                       PROPERTIES PASS_REGULAR_EXPRESSION "PASS: Sum of two integers\nPASS: Product of two integers")
endif()
