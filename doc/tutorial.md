Tutorial {#tutorial}
========

@tableofcontents

A unit test is a test of one behavior of a software component. **TTS** builds unit tests as
executables: an executable contains test cases, and each test case performs checks. The
executable runs every test case and reports the outcome of each check.

# Test Case {#tuto-test-case}

A test case is a function that performs the checks of one behavior. **TTS** defines it with
one of two macros:

- @ref TTS_CASE defines a single function.
- @ref TTS_CASE_TPL defines a family of functions from a template and a list of types, and the
  template parameter `T` names the type inside the test case.

Each macro takes a string that describes the test case. The body of a test case is the body of
a lambda that the macro registers, which is why it ends with `};`.

**TTS** generates the executable's `main` function in the translation unit that defines
@ref TTS_MAIN before including `tts/tts.hpp`. An executable's test cases can be defined in several
translation units, while only a single unit defines @ref TTS_MAIN.

A test case with an empty body performs no check:

```cpp
#define TTS_MAIN
#include <tts/tts.hpp>

TTS_CASE("An empty test case")
{
};
```

# Build and Run {#tuto-run}

Build the file with a C++20 compiler whose [include path](@ref setup) has the **TTS** `include`
directory, and run the executable:

```bash
$ g++ -std=c++20 -I tts/include first.cpp -o first
$ ./first
Random seed: 1797445249 (rerun with --seed=1797445249 to reproduce this run)
TEST: 'An empty test case'
  [!!]: EMPTY TEST CASE
--------------------------------------------------------------------------------
Results: 1 case, 1 check - 1/1 (100.00%) invalid
Total Time: 3.261 us - 3.261 us/case
```

The first line gives the seed of the random generator that the **TTS** data generators use. The
`Results:` line gives the number of test cases that ran and the number of checks they performed.
The line then gives a percentage of these checks for each outcome: passed, failed, or invalid.
An outcome with no checks is left out. The `Total Time:` line gives the duration of
the run and its mean per test case.

A test case that performs no check is invalid: it adds one invalid check to the `Results:`
line, and the executable exits with 1.

# Testing Macros {#tuto-macro}

Each **TTS** testing macro performs a single check inside a test case and reports whether it
passed or failed. A test case with two calls to the macro @ref TTS_EXPECT performs two checks.
Replace the empty test case with such a test case, then build and run the file as above. The
executable counts two checks in a single test case:

```cpp
#define TTS_MAIN
#include <tts/tts.hpp>

TTS_CASE("Two checks in one test case")
{
  TTS_EXPECT(true);
  TTS_EXPECT(1 + 1 == 2);
};
```

```bash
$ ./first
Random seed: 1797445250 (rerun with --seed=1797445250 to reproduce this run)
TEST: 'Two checks in one test case'
TEST: 'Two checks in one test case' - [PASSED]
--------------------------------------------------------------------------------
Results: 1 case, 2 checks - 2/2 (100.00%) successes
Total Time: 5.806 us - 5.806 us/case
```

A check that passes prints nothing by default, and [`--verbose`](@ref cli) prints every check.
A check that fails prints its location and its expression, and the executable exits with 1.
The test case also goes on after a failed check.

The other testing macros cover:

- the [comparison of two values](@ref TTS_EQUAL), with both values printed when they differ.
- the equality of floating-point values within a [tolerance](@ref test-precision).
- types, sequences, and exceptions.

<div class="section_buttons">

| Previous                   | Next |
|:---------------------------|-----:|
| [Installation](@ref setup) |      |

</div>
