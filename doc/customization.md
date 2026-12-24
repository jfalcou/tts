Customizing TTS Behavior {#customize}
========================

@tableofcontents

# Test driver {#customize-driver}

**TTS** defines `main` in the translation unit that defines @ref TTS_MAIN, and that `main` runs
every test case. A program may need its own `main`, for instance to set up a library or a device
before the tests. It then defines @ref TTS_CUSTOM_DRIVER_FUNCTION to the name of a function, which
runs the tests instead of the generated `main`. The unit still defines @ref TTS_MAIN, which
defines that function in place of `main`. The test cases are written as usual. The program's
`main` does its own work, calls the function named by @ref TTS_CUSTOM_DRIVER_FUNCTION with `argc`
and `argv`, and returns the result of @ref tts::report. `tts::report(fails, invalids)` prints the
run summary and returns the program's exit code:

- 0 if the run has exactly `fails` failed checks and `invalids` invalid cases, and 1 otherwise.
  A case is invalid if it runs no check. The failed checks include the checks of cases tagged
  @ref TTS_XFAIL or @ref TTS_MAYFAIL.
- with `tts::report(0, 0)`, 0 if the outcome of every case matches its tag, so a failure in a
  case tagged @ref TTS_XFAIL does not change the exit code.
- 1 in both forms if no case ran, unless `--allow-empty` is given.

This custom driver prints a line before it runs the tests:

@godbolt{doc/entry_point.cpp,snippet}

The [crash guard and the deadlines](@ref customize-abort) apply under a custom driver, while
`--shard` and `--sink` have no effect there. A custom driver's `main` can install its own
tts::output_sink instead, which then receives the whole run output. `--capture` leaves that sink
in place and also writes the run output to the file.

A sink that accumulates its report, such as tts::json_sink, is dumped by `main` once the tests
have run, or once a @ref TTS_FATAL failure has ended the run. After a crash or a timeout, the
process exits without returning to `main`. **TTS** then calls the sink's `finish` member, which
writes the report that `main` would have written.

# Crashed and stuck runs {#customize-abort}

## Crashes

A test case that crashes cannot resume. **TTS** then:

- names the case and reports it through the sinks,
- counts the cases left as not run and writes the summary,
- exits with 1.

The output already printed stays.

The **TTS** crash guard covers these signals:

- under POSIX, `SIGSEGV`, `SIGBUS`, `SIGFPE`, `SIGILL`, and `SIGABRT`, which a failed `assert`
  in the code under test raises,
- under Windows, the access violations, the stack overflows, the integer divisions by zero, and
  the illegal instructions.

Under Emscripten, the guard is compiled out. `--no-crash-guard` leaves those signals to the
system, for a debugger or for a sanitizer's stack trace, and `TTS_NO_CRASH_GUARD` in the
environment has the same effect.

A crash in a case tagged @ref TTS_XFAIL or @ref TTS_MAYFAIL is the expected end of that case.
The run then exits with 0 when no case is left to run and the outcome of every other case
matches its tag, and with 1 otherwise. A case that raises `SIGSEGV` under @ref TTS_XFAIL ends
the run before the case that follows it, so the run exits with 1:

@godbolt{doc/crash.cpp,snippet}

## Abort handler

tts::set_abort_handler installs a function that runs just before a crashed or stuck run exits.
The function receives the crash signal as its argument, or 0 if a deadline stopped the run. A
run that ends normally does not call it. A test binary that has to handle an abrupt stop in its
own way installs one, from a test case or from a custom driver's `main`.
tts::set_abort_handler returns the handler installed before, which is empty if there was none:

@godbolt{doc/abort_handler.cpp,snippet}

## Deadlines

A case that hangs cannot resume either, and its name is known inside the process alone.
`--timeout=<ms>` gives every case a deadline in milliseconds, and so does `TTS_TIMEOUT` in the
environment. The run stops at a case past its deadline as at a crash, and the abort handler
receives 0.

Under POSIX, the deadline is an interval timer, so a case blocked in a system call is still
interrupted. Under Windows, it is a timer queue, and under Emscripten, it is compiled out.

@ref TTS_TIMEOUT sets the deadline of one case in milliseconds, and a deadline of 0 exempts the
case from the global one:

@godbolt{doc/timeout.cpp,snippet}

@warning Code under test that uses `SIGALRM` conflicts with the deadline under POSIX.

# Display of values {#customize-display}

**TTS** displays a value in a report as text:

- a floating-point value or an integer through a `printf` format, which `--precision`, `-x`, and
  `-s` change,
- a `bool` as `true` or `false`, and a string between single quotes,
- a `std::optional` or a sequence through its contents, and a pointer as its address and type,
- a value of any other type as the type's name and the value's bytes.

The report of a failed check on a value whose type is outside this list gives the type's name
and the value's bytes:

@godbolt{doc/display-unknown.cpp,snippet}

A specialization of tts::display defines a static `render` member, which returns the tts::text
of a value, and **TTS** then displays the type through it. A free function `to_text` is no
longer a customization point: when **TTS** displays a value of a type for which a `to_text`
overload exists, the compilation fails with an error that names tts::display.

tts::as_text builds the text of a value with the command-line display options. A `render` member
can join the texts that tts::as_text builds for each data member of the type:

@godbolt{doc/custom-display.cpp,snippet1}

A tts::text can also be built from a `printf` format and its arguments, where `%%u` matches an
`unsigned int`:

@godbolt{doc/custom-display.cpp,snippet2}

@warning The command-line display options, such as `-x` and `-s`, do not apply to a text built
from a format.

# Equality and ordering {#customize-comparison}

The **TTS** equality checks compare with `operator==`, and the ordering checks with `operator<`.
A specialization of tts::comparison replaces either for a pair of types. The trait takes the
types of both operands, in the order of the check. The second defaults to the first, so the
specialization for two operands of one type names that type once. A member left out of the
specialization keeps its default. An overload of a free function `compare_equal` or
`compare_less` is a compilation error where a check would call it.

The `equal` member replaces `operator==` in the equality checks:

@godbolt{doc/comparators.cpp,snippet1}

The `less` member replaces `operator<` in the ordering checks. @ref TTS_LESS and @ref
TTS_GREATER_EQUAL call `less` alone, while @ref TTS_LESS_EQUAL and @ref TTS_GREATER call `less`
and `equal`, so a type without `operator==` defines both members:

@godbolt{doc/comparators.cpp,snippet2}

@ref TTS_BIT_EQUAL and @ref TTS_BIT_NOT_EQUAL compare with the `bit_equal` member, which
defaults to a `memcmp` of the whole object. A type whose storage has padding, such as a SIMD
register wider than all its lanes together, has bytes that no operation writes. `bit_equal` is
then specialized for that type:

@godbolt{doc/comparators.cpp,snippet3}

# Precision measures {#customize-precision}

The precision checks call the static members of tts::precision:

- `ulp`, `relative`, and `absolute` return a distance as a `double`, and the check passes when
  the distance is at most its bound.
- `ieee` returns whether two values are equal or both NaN.

A specialization defines some of these members, and a member left out keeps its default.

A member can convert its operands to a type that **TTS** already measures, and call
tts::ulp_check, tts::relative_check, tts::absolute_check, or tts::ieee_check on them. A ratio of
two `int`, for instance, can be converted to `float`. Divided in `double`, it gives a `float` that
depends on the value of the ratio alone, since `double` represents every `int` exactly.

An overload of the free functions `ulp_distance`, `relative_distance`, `absolute_distance`, or
`ieee_equal` is a compilation error where a check would call it.

## ULP distance

The `ulp` member measures the distance that @ref TTS_ULP_EQUAL, @ref TTS_ALL_ULP_EQUAL, and
@ref TTS_ULP_RANGE_CHECK use. The **TTS** [ULP distance](rationale.html#ulp-computing) is half
the number of steps between two floats. The ratios 1 and \f$1 + 10\epsilon\f$ are ten steps apart,
and thus 5 ULP apart:

@godbolt{doc/precision_ulp.cpp,snippet}

## IEEE comparison

The `ieee` member returns, for @ref TTS_IEEE_EQUAL, whether two values are equal or both NaN.
Compared as `float`, two ratios that round to the same `float` are equal:

@godbolt{doc/precision_ieee.cpp,snippet}

## Relative distance

The `relative` member measures the distance that @ref TTS_RELATIVE_EQUAL and
@ref TTS_ALL_RELATIVE_EQUAL use. tts::relative_check returns
\f$|a - b| / \max(1, |a|, |b|)\f$. For values of magnitude 1 or more, this is a relative
distance, where 0.01 is one percent. Below 1, it is an absolute distance:

@godbolt{doc/precision_relative.cpp,snippet}

## Absolute distance

The `absolute` member measures the distance that @ref TTS_ABSOLUTE_EQUAL and
@ref TTS_ALL_ABSOLUTE_EQUAL "TTS_ALL_ABSOLUTE_EQUAL" use:

@godbolt{doc/precision_absolute.cpp,snippet}

# Data generators {#customize-generator}

## Generators

@ref TTS_CASE_WITH and @ref TTS_ULP_RANGE_CHECK take their values from data generators, with one
generator per argument of the case. A generator is a callable object that returns the value of a
given position:

```cpp
template<typename T>
T operator()(tts::type<T> target, auto index, auto count);
```

- `target` is the type of the value, as a tts::type.
- `index` is the position of the value, from 0, passed as a `std::ptrdiff_t`.
- `count` is the number of values, passed as a `std::ptrdiff_t`.

For a scalar argument of @ref TTS_CASE_WITH, **TTS** calls the generator with `target` alone. For
a sequence, it calls the generator once per element, with the three arguments.

@ref TTS_CASE_WITH takes its generators as template arguments. In C++, a template argument of
class type has public data members and a `constexpr` constructor, and a generator therefore has
both. **TTS** copies the generator before each value, so no state passes from one value to the
next. This generator returns 1 at every multiple of its period, and -1 elsewhere:

@godbolt{doc/generator.cpp,snippet}

## Values of a user-defined type

A generator written for a type returns its values from an `operator()` that takes the tts::type
of that type.

The **TTS** generators, such as tts::ramp and tts::value, build arithmetic values.
A user-defined type takes its values from them through a specialization of tts::generation,
whose static `make` member builds a value from the generator. A type without a specialization
keeps the default, which calls the generator for a scalar and fills a sequence element by
element. Only the type being built selects the specialization of tts::generation. The `make`
member receives the generator first. It then receives nothing when it builds a scalar, and the
element index and the sequence size when it builds an element of a sequence. To build a random
value differently from a value computed from the index, `make` tests tts::is_randoms, which is
true for tts::randoms and the classes derived from it, and false for the other generators.

This specialization builds a percentage from an integer and clamps it to [0, 100]:

@godbolt{doc/generation.cpp,snippet}

## Bounds of a generator

A generator's bounds are converted to the type under test by tts::conversion, which casts a
plain value. A specialization of tts::conversion converts a bound of a user-defined type to a
value of the type under test. A bound written once in a case then gives a value for each type the
case runs on.

tts::produce builds a value through tts::generation, and tts::convert_as converts a bound
through tts::conversion. **TTS** calls both by their qualified names, such as `tts::produce`. An
overload of `produce` or `convert_as` declared in another namespace is thus never called, and its
declaration compiles without an error.

This specialization converts a bound to the largest value of each type:

@godbolt{doc/conversion.cpp,snippet}
