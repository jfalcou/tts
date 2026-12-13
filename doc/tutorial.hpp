#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
/**
  @page  tts101  Getting Started

  @tableofcontents

  Unit Tests are usually organised into **scenarios** that test the specific behaviour of a software component.
  Such scenarios are usually implemented in separate executables. Each scenario is decomposed into **test suites**,
  i.e., a group of related tests verifying that the software component correctly services the current scenario.
  Test suites are themselves composed of at least one test case.

  With **TTS**, this decomposition (scenario/suite/test) is supported by various macros.

  Let's dive into the details of how **TTS** manages and reports tests.

  @section tuto-test-case Specify a Test Case

  Test cases are functions performing repeatable, minimal operations able to unambiguously capture a function or class
  behaviour and assess its correctness. In **TTS**, a test case can be defined either as:

  + a single function defined by the @ref TTS_CASE macro. In this case, the test function will be run and proceed
  to every test it contains.

  + a family of functions generated from a template function and a sequence of types via the @ref TTS_CASE_TPL macro.
  Inside the test case itself, the template type is accessible through the template parameter `T`.

  In both cases, the test case is defined with a unique string description. Additionally, good testing practices
  recommend using fine-grained test cases to simplify test management.

  @code
  #define TTS_MAIN  // No need for main()
  #include <tts/tts.hpp>

  TTS_CASE( "Make a simple test suite" )
  {
    // This test case is empty and thus will be reported as invalid
  };
  @endcode

  Notice the `#define TTS_MAIN` line. This is used to notify **TTS** that the current translation unit will contain
  the **TTS** main entry point. You can use **TTS** in multiple translation units, but only one of them must have the
  @ref TTS_MAIN macro enabled.

  In the output of the executable, the `Results:` line gives the number of test cases that ran and the number of checks
  they performed, followed by the share of these checks that passed, failed, or are invalid. An outcome that no check has
  is left out. The `Total Time:` line gives the duration of the run and its mean per test case.

  An empty test case is an error in itself. **TTS** enforces an **Empty Suite Is An Error** rule that applies at the test
  case level: any test case that performs no check is reported as invalid, adds one invalid check to the `Results:` line,
  and makes the executable exit with 1.

  @section tuto-macro Testing Macros

  Most of the **TTS** components are available as macros that perform usual test operations and report their successes
  or failures to the test suite manager directly from within a test case. Let's amend our initial test by adding two calls
  to @ref TTS_EXPECT, which the `Results:` line then counts as two checks of one test case:

  @code
  #define TTS_MAIN  // No need for main()
  #include <tts/tts.hpp>

  TTS_CASE( "Make a simple test suite" )
  {
    TTS_EXPECT( true );
    TTS_EXPECT( 1 + 1 == 2 );
  };
  @endcode

  A check that passes prints nothing by default, and [`--verbose`](@ref cli) displays every check. The other
  [testing macros](@ref tts_reference) compare two values, check that floating-point values are equal within a
  [tolerance](@ref test-precision), or check types, sequences, and exceptions.
**/
//==================================================================================================
