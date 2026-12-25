##======================================================================================================================
##  SPDX-FileCopyrightText: TTS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================

##======================================================================================================================
## Take the dependencies from the environment, without CPM
##======================================================================================================================
option(TTS_EXTERNAL_DEPENDENCIES "Take dependencies from the environment instead of fetching them" OFF)
option(TTS_BENCHMARKS "Activate tts::benchmarks" OFF)

if(TTS_EXTERNAL_DEPENDENCIES)
  if(NOT COPACABANA_SOURCE_DIR)
    message(FATAL_ERROR "[${PROJECT_NAME}] - dependencies from the environment need COPACABANA_SOURCE_DIR")
  endif()
  if(TTS_BENCHMARKS)
    find_path(TTS_NANOBENCH_INCLUDE_DIR nanobench.h REQUIRED)
  endif()
  return()
endif()

include(${CMAKE_CURRENT_LIST_DIR}/CPM.cmake)

##======================================================================================================================
## Retrieve dependencies
##======================================================================================================================
CPMAddPackage(
  NAME COPACABANA
  GITHUB_REPOSITORY jfalcou/copacabana
  VERSION 10.1.0
  GIT_TAG 75dcc3689fa103359d9df13b024ca84d3b3b0b4d)

if(TTS_BENCHMARKS)
  CPMAddPackage(
    NAME nanobench
    VERSION 4.6.0
    GITHUB_REPOSITORY martinus/nanobench
    GIT_TAG b709728dba4df0356d467abfb0ba20781a8031c0
    DOWNLOAD_ONLY YES)
  set(TTS_NANOBENCH_INCLUDE_DIR "${nanobench_SOURCE_DIR}/src/include")
endif()
