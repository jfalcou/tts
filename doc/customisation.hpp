#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page  customize Customizing TTS Behavior
//!
//! @tableofcontents
//!
//! @section customize-driver Test driver
//!
//! **TTS** defines `main` in the translation unit that defines @ref TTS_MAIN, and that `main` runs
//! every test case. A program with a `main` of its own, such as one that sets up a library or a
//! device before the tests, defines @ref TTS_CUSTOM_DRIVER_FUNCTION to the name of the function
//! that runs the tests in its place. The unit still defines @ref TTS_MAIN, which then defines that
//! function in place of `main`.
//!
//! The test cases are written as usual. The `main` of the program does its own work, calls the
//! function named by @ref TTS_CUSTOM_DRIVER_FUNCTION with `argc` and `argv`, and returns the result
//! of @ref tts::report.
//!
//! `tts::report(fails, invalids)` prints the summary of the run and returns the exit code of the
//! program:
//!
//! - 0 when the run has exactly `fails` failed checks and `invalids` invalid cases, and 1 otherwise.
//!   A case is invalid when it runs no check. The failed checks include those of a case tagged
//!   @ref TTS_XFAIL or @ref TTS_MAYFAIL.
//! - with `tts::report(0, 0)`, 0 when the outcome of every case matches its tag, so that a failure
//!   in a case tagged @ref TTS_XFAIL does not count.
//! - 1 in both forms when no case ran, unless `--allow-empty` is given.
//!
//! The [crash guard and the deadlines](@ref customize-abort) apply under a custom driver, while
//! `--shard` and `--sink` have no effect there. This driver prints a line before it runs the tests:
//!
//! @snippet doc/entry_point.cpp snippet
//!
//! The `main` of a custom driver can install a tts::output_sink of its own, which then receives the
//! whole run. `--capture` leaves that sink in place and writes the text of the run to the file as
//! well.
//!
//! A sink that accumulates its report, such as tts::json_sink, is dumped by `main` once the tests
//! have run, or once a @ref TTS_FATAL failure has ended the run. After a crash or a timeout, the
//! process exits without returning to `main`, and **TTS** calls the `finish` member of the sink,
//! which writes the report in its place.
//!
//! @section customize-abort Crashed and stuck runs
//!
//! ## Crashes
//!
//! A test case that crashes cannot resume. **TTS** then:
//!
//! - names the case and reports it through the sinks,
//! - counts the cases left as not run and writes the summary,
//! - exits with 1.
//!
//! The output already printed stays.
//!
//! The guard of **TTS** covers these signals:
//!
//! - under POSIX, `SIGSEGV`, `SIGBUS`, `SIGFPE`, `SIGILL`, and `SIGABRT`, which a failed `assert`
//!   in the code under test raises,
//! - under Windows, the access violations, the stack overflows, the integer divisions by zero, and
//!   the illegal instructions.
//!
//! Under emscripten, the guard is compiled out. `--no-crash-guard` leaves those signals to the
//! system, for a debugger or for the stack trace of a sanitizer, and so does `TTS_NO_CRASH_GUARD`
//! in the environment.
//!
//! A crash in a case tagged @ref TTS_XFAIL or @ref TTS_MAYFAIL is the expected end of that case.
//! The run then exits with 0 when no case is left to run and the outcome of every other case
//! matches its tag, and with 1 otherwise. A case that raises `SIGSEGV` under @ref TTS_XFAIL ends
//! the run before the case that follows it, so the run exits with 1:
//!
//! @snippet doc/crash.cpp snippet
//!
//! ## Abort handler
//!
//! tts::set_abort_handler installs a function that runs just before a crashed or stuck run exits,
//! with the signal that brought the run down, or 0 when a deadline stopped it. A run that ends
//! normally does not call it. A test binary that has to handle an abrupt stop in its own way
//! installs one, from a test case or from the `main` of a custom driver.
//!
//! tts::set_abort_handler returns the handler installed before, which is empty when there was none:
//!
//! @snippet doc/abort_handler.cpp snippet
//!
//! ## Deadlines
//!
//! A case that hangs cannot resume either, and its name is known inside the process alone.
//! `--timeout=<ms>` gives every case a deadline in milliseconds, and so does `TTS_TIMEOUT` in the
//! environment. The run stops at a case past its deadline as at a crash, and the abort handler
//! receives 0.
//!
//! Under POSIX, the deadline is an interval timer, so a case blocked in a system call is still
//! interrupted. Under Windows, it is a timer queue, and under emscripten, it is compiled out.
//!
//! @ref TTS_TIMEOUT sets the deadline of one case in milliseconds, and a deadline of 0 exempts the
//! case from the global one:
//!
//! @snippet doc/timeout.cpp snippet
//!
//! @warning Code under test that uses `SIGALRM` conflicts with the deadline under POSIX.
//!
//! @section customize-display Display of values
//!
//! **TTS** displays a value in a report as text:
//!
//! - a floating-point value or an integer through a `printf` format, which `--precision`, `-x`, and
//!   `-s` change,
//! - a `bool` as `true` or `false`, and a string between single quotes,
//! - a `std::optional` or a sequence through its contents, and a pointer as its address and type,
//! - any other type as its name and its bytes.
//!
//! The report of a failed check on a type outside this list gives the name of the type and its
//! bytes:
//!
//! @snippet doc/display-unknown.cpp snippet
//!
//! A specialization of tts::display defines a static `render` member, which returns the tts::text
//! of a value, and **TTS** then displays the type through it. An overload of a free function
//! `to_text` is a compilation error where **TTS** would display the value.
//!
//! tts::as_text builds the text of a value with the display options of the command line, and a
//! `render` member joins the texts of the members of its type:
//!
//! @snippet doc/custom-display.cpp snippet1
//!
//! A tts::text can also be built from a `printf` format and its arguments, where `%%u` matches an
//! `unsigned int`:
//!
//! @snippet doc/custom-display.cpp snippet2
//!
//! @warning The display options of the command line, such as `-x` and `-s`, do not apply to a text
//! built from a format.
//!
//! @section customize-comparison Equality and ordering
//!
//! The equality checks of **TTS** compare with `operator==`, and its ordering checks with
//! `operator<`. A specialization of tts::comparison replaces either for a pair of types.
//!
//! The trait takes the types of both operands, in the order of the check. The second defaults to
//! the first, so the specialization for two operands of one type names that type once. A member
//! left out of the specialization keeps its default. An overload of a free function `compare_equal`
//! or `compare_less` is a compilation error where a check would call it.
//!
//! The `equal` member replaces `operator==` in the equality checks:
//!
//! @snippet doc/comparators.cpp snippet1
//!
//! The `less` member replaces `operator<` in the ordering checks. @ref TTS_LESS and @ref
//! TTS_GREATER_EQUAL call `less` alone, while @ref TTS_LESS_EQUAL and @ref TTS_GREATER call `less`
//! and `equal`, so a type without `operator==` defines both members:
//!
//! @snippet doc/comparators.cpp snippet2
//!
//! @ref TTS_BIT_EQUAL and @ref TTS_BIT_NOT_EQUAL compare with the `bit_equal` member, which
//! defaults to a `memcmp` of the whole object. A type whose storage has padding, such as a SIMD
//! register wider than its lanes, has bytes that no operation writes, and specializes `bit_equal`:
//!
//! @snippet doc/comparators.cpp snippet3
//!
//! @section customize-precision Precision measures
//!
//! The precision checks call the static members of tts::precision:
//!
//! - `ulp`, `relative`, and `absolute` return a distance as a `double`, and the check passes when
//!   the distance is at most its bound.
//! - `ieee` returns whether two values are equal or both NaN.
//!
//! A specialization defines some of these members, and a member left out keeps its default.
//!
//! A member can convert the type to one that **TTS** already measures, such as a ratio to a
//! `float`, and call tts::ulp_check, tts::relative_check, tts::absolute_check, or tts::ieee_check.
//! A ratio of two `int` divided in `double` gives a `float` that depends on the value of the ratio
//! alone, since `double` represents every `int` exactly.
//!
//! An overload of the free functions `ulp_distance`, `relative_distance`, `absolute_distance`, or
//! `ieee_equal` is a compilation error where a check would call it.
//!
//! ## ULP distance
//!
//! The `ulp` member measures the distance of @ref TTS_ULP_EQUAL, @ref TTS_ALL_ULP_EQUAL, and @ref
//! TTS_ULP_RANGE_CHECK. The [ULP distance](rationale.html#ulp-computing) of **TTS** is half the
//! number of steps between two floats. The ratios 1 and \f$1 + 10\epsilon\f$ are ten steps apart,
//! and thus 5 ULP apart:
//!
//! @snippet doc/precision_ulp.cpp snippet
//!
//! ## IEEE comparison
//!
//! The `ieee` member returns, for @ref TTS_IEEE_EQUAL, whether two values are equal or both NaN.
//! Through a `float`, two ratios that round to the same `float` are equal:
//!
//! @snippet doc/precision_ieee.cpp snippet
//!
//! ## Relative distance
//!
//! The `relative` member measures the distance of @ref TTS_RELATIVE_EQUAL and @ref
//! TTS_ALL_RELATIVE_EQUAL. tts::relative_check returns \f$|a - b| / \max(1, |a|, |b|)\f$. For
//! values of magnitude 1 or more, this is a relative distance, where 0.01 is one percent. Below 1,
//! it is an absolute distance:
//!
//! @snippet doc/precision_relative.cpp snippet
//!
//! ## Absolute distance
//!
//! The `absolute` member measures the distance of @ref TTS_ABSOLUTE_EQUAL and @ref
//! TTS_ALL_ABSOLUTE_EQUAL "TTS_ALL_ABSOLUTE_EQUAL":
//!
//! @snippet doc/precision_absolute.cpp snippet
//!
//! @section customize-generator Data generators
//!
//! ## Generators
//!
//! @ref TTS_CASE_WITH and @ref TTS_ULP_RANGE_CHECK take their values from data generators, with one
//! generator per argument of the case. A generator is a callable object that returns the value of a
//! given position:
//!
//! @code
//! template<typename T>
//! T operator()(tts::type<T> target, auto index, auto count);
//! @endcode
//!
//! - `target` is the type of the value, as a tts::type.
//! - `index` is the position of the value, from 0, passed as a `std::ptrdiff_t`.
//! - `count` is the number of values, passed as a `std::ptrdiff_t`.
//!
//! **TTS** calls the generator of a scalar argument of @ref TTS_CASE_WITH with `target` alone, and
//! the generator of a sequence with the three arguments, once per element.
//!
//! @ref TTS_CASE_WITH takes its generators as template arguments. In C++, a template argument of
//! class type has public data members and a `constexpr` constructor, and a generator therefore has
//! both. **TTS** copies the generator before each value, so no state passes from one value to the
//! next. This generator returns 1 at every multiple of its period, and -1 elsewhere:
//!
//! @snippet doc/generator.cpp snippet
//!
//! ## Values of a user-defined type
//!
//! A generator written for a type returns its values from an `operator()` that takes the tts::type
//! of that type. The generators of **TTS**, such as tts::ramp and tts::value, build arithmetic
//! values. A user-defined type takes its values from them through a specialization of
//! tts::generation, whose static `make` member builds a value from the generator. A type without a
//! specialization keeps the default, which hands a scalar to the generator and fills a sequence
//! element by element.
//!
//! A specialization of tts::generation is selected by the type being built alone. Its `make`
//! receives the generator first, then nothing for a scalar argument, or the index and the count of
//! the element when the value fills a sequence. tts::is_randoms distinguishes a tts::randoms from
//! the other generators by its type, for a `make` that builds a random value differently from the
//! value of a position.
//!
//! This specialization builds a percentage from an integer and clamps it to [0, 100]:
//!
//! @snippet doc/generation.cpp snippet
//!
//! ## Bounds of a generator
//!
//! The bounds of a generator go through tts::conversion, which casts a plain value to the type
//! under test. A specialization of tts::conversion reads a bound of a type of its own as a value of
//! the type under test, so that a bound written once in a case gives a value for each type the case
//! runs on.
//!
//! tts::produce builds a value through tts::generation, and tts::convert_as reads a bound through
//! tts::conversion. **TTS** calls both with their namespace, as `tts::produce`. An overload of
//! `produce` or `convert_as` declared in another namespace is thus never called, and its
//! declaration compiles without an error.
//!
//! This specialization reads a bound as the largest value of each type:
//!
//! @snippet doc/conversion.cpp snippet
//==================================================================================================
