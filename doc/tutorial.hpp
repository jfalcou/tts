#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  tts101  Getting Started
//!
//! @tableofcontents
//!
//! A unit test checks one behavior of a software component. **TTS** builds unit tests as
//! executables: an executable contains test cases, and each test case performs checks. The
//! executable runs every test case and reports the outcome of each check.
//!
//! @section tuto-test-case Test Case
//!
//! A test case is a function that performs the checks of one behavior. **TTS** defines it with
//! one of two macros:
//!
//! - @ref TTS_CASE defines a single function.
//! - @ref TTS_CASE_TPL defines a family of functions from a template and a list of types, and the
//!   template parameter `T` names the type inside the test case.
//!
//! Each macro takes a string that describes the test case. The body of a test case is the body of
//! a lambda that the macro registers, which is why it ends with `};`.
//!
//! The translation unit that defines @ref TTS_MAIN before including `tts/tts.hpp` receives the
//! `main` function of the executable, which **TTS** generates. The test cases of an executable can
//! sit in several translation units, and only one of them defines @ref TTS_MAIN.
//!
//! The first test case below performs no check:
//!
//! @code
//! #define TTS_MAIN
//! #include <tts/tts.hpp>
//!
//! TTS_CASE("An empty test case")
//! {
//! };
//! @endcode
//!
//! @section tuto-run Build and Run
//!
//! Build the file with a C++20 compiler, the `include` directory of **TTS** on the
//! [include path](@ref setup), and run the executable:
//!
//! @code{sh}
//! $ g++ -std=c++20 -I tts/include first.cpp -o first
//! $ ./first
//! Random seed: 1797445249 (rerun with --seed=1797445249 to reproduce this run)
//! TEST: 'An empty test case'
//!   [!!]: EMPTY TEST CASE
//! --------------------------------------------------------------------------------
//! Results: 1 case, 1 check - 1/1 (100.00%) invalid
//! Total Time: 3.261 us - 3.261 us/case
//! @endcode
//!
//! The first line gives the seed of the random generator that the data generators of **TTS** use.
//!
//! The `Results:` line gives the number of test cases that ran and the number of checks they
//! performed, followed by the share of these checks that passed, failed, or are invalid. An
//! outcome that no check has is left out. The `Total Time:` line gives the duration of the run and
//! its mean per test case.
//!
//! A test case that performs no check is invalid: it adds one invalid check to the `Results:`
//! line, and the executable exits with 1.
//!
//! @section tuto-macro Testing Macros
//!
//! Each testing macro of **TTS** performs one check inside a test case and reports whether it
//! passed or failed. The test case below replaces the first one and performs two checks with the
//! macro @ref TTS_EXPECT. Built and run as above, the executable counts two checks in one test
//! case:
//!
//! @code
//! #define TTS_MAIN
//! #include <tts/tts.hpp>
//!
//! TTS_CASE("Two checks in one test case")
//! {
//!   TTS_EXPECT(true);
//!   TTS_EXPECT(1 + 1 == 2);
//! };
//! @endcode
//!
//! @code{sh}
//! $ ./first
//! Random seed: 1797445250 (rerun with --seed=1797445250 to reproduce this run)
//! TEST: 'Two checks in one test case'
//! TEST: 'Two checks in one test case' - [PASSED]
//! --------------------------------------------------------------------------------
//! Results: 1 case, 2 checks - 2/2 (100.00%) successes
//! Total Time: 5.806 us - 5.806 us/case
//! @endcode
//!
//! A check that passes prints nothing by default, and [`--verbose`](@ref cli) prints every check.
//! A check that fails prints its location and its expression, and the executable exits with 1.
//! The test case goes on after a failed check.
//!
//! The other [testing macros](@ref tts_reference) [compare two values](@ref TTS_EQUAL) and print
//! both when they differ, check that floating-point values are equal within a
//! [tolerance](@ref test-precision), or check types, sequences, and exceptions.
//!
//! <div class="section_buttons">
//!
//! | Previous               | Next |
//! |:-----------------------|-----:|
//! | [Setup](@ref setup)    |      |
//!
//! </div>
//==================================================================================================
