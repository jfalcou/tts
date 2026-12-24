Built-in Output Sinks {#output-sinks}
=====================

@tableofcontents

# Overview

In **TTS**, all output of a test suite is sent to the currently installed output sink. A sink is
an object derived from @ref tts::output_sink. A program can define and install its own sink (see
@ref tools-output and the `tts::gathering_sink` example).

**TTS** also provides five predefined sinks, in `include/tts/sinks/`. They are available through
`#include <tts/tts.hpp>` in the translation unit that defines @ref TTS_MAIN. Any other translation
unit that constructs such a sink must include `<tts/sinks/sinks.hpp>`.

These sinks are implemented with the structured hooks of @ref tts::output_sink, and never parse
the text printed by `tts::stdout_sink`. The hooks are `test_started()`, `assertion_failed()`,
`test_finished()`, `suite_finished()`, `suite_metric()`, and `suite_aborted()`. Their output is
therefore not affected by `-v` or `-q`. Neither the per-type breakdown of @ref TTS_CASE_TPL nor
the sub-scenarios of @ref TTS_WHEN and @ref TTS_AND_THEN are reflected in the output of these
sinks, since neither has a dedicated hook.

Each sink is run on a sample suite of four cases:

- the first case passes.
- the second case is invalid, since its body is empty.
- the third case fails.
- the fourth case fails as well, but is tagged @ref TTS_XFAIL "TTS_XFAIL".

```cpp
TTS_CASE("Check that expectation can be met")
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE("Check invalid detection")
{
};

TTS_CASE("Check that expectation fails")
{
  TTS_EXPECT(1 == 2);
};

TTS_CASE(TTS_XFAIL("Check a known failure"))
{
  TTS_EXPECT(2 == 3);
};
```

@note If the executable is a plain @ref TTS_MAIN binary (without a custom driver), the option
`--sink=name` can be used to install any predefined sink without additional C++ code:
`--sink=colored`, `--sink=tap`, `--sink=diagnostics`, `--sink=json`, or `--sink=junit`. This
option can be combined with `--capture=path`. For example, `--sink=tap --capture=report.tap`
redirects the TAP output to that file instead of the standard output, separately from anything
the cases themselves print. `--sink=junit --capture=reports/` generates `reports/my_test.xml` for
the executable `my_test`.
Like `--shard`, `--sink` has no effect if the executable uses @ref TTS_CUSTOM_DRIVER_FUNCTION,
since the custom driver already manages its own sink. Every option is documented in the
[command-line reference](@ref cli).

# Simple Format Sinks

`colorized_sink`, `tap_sink`, and `diagnostics_sink` produce plain, line-oriented text.

## %tts::colorized_sink

### Description

`colorized_sink` wraps a target sink (`tts::output_handler::default_sink()` by default). ANSI
escape sequences color the passing, failing, and invalid lines and the `Results: ...` summary.
Everything else is forwarded unchanged to the target.

The sink is opt-in, since ANSI escapes may not be rendered usefully by every terminal or CI log.
On Windows, the colors can be displayed only if the host console has Virtual Terminal Processing
enabled. Most modern terminals already have this processing enabled.

### Manual Usage

```cpp
tts::colorized_sink colorized;
tts::output().sink(colorized);

// ... run the test suite ...
```

### CLI Flag

`./my_test --sink=colored`

### Example

With this sink, the sample suite produces the following output:

@htmlonly
<pre class="fragment">Random seed: 1 (rerun with --seed=1 to reproduce this run)
TEST: 'Check that expectation can be met'
<span class="ansi-green">TEST: 'Check that expectation can be met' - [PASSED]</span>
TEST: 'Check invalid detection'
<span class="ansi-yellow">  [!!]: EMPTY TEST CASE</span>
TEST: 'Check that expectation fails'
<span class="ansi-red">  [X] [expect.cpp:15] : ** FAILURE ** : Expression: 1 == 2 evaluates to false.</span>
TEST: 'Check a known failure'
<span class="ansi-red">  [X] [expect.cpp:20] : ** FAILURE ** : Expression: 2 == 3 evaluates to false.</span>
<span class="ansi-bold">--------------------------------------------------------------------------------
Results: 4 cases, 4 checks <span class="ansi-green">- 1/4 (25.00%) success </span><span class="ansi-red">- 2/4 (50.00%) failures </span><span class="ansi-yellow">- 1/4 (25.00%) invalid </span>
Total Time: 14.581 us - 3.645 us/case</span></pre>
@endhtmlonly

## %tts::tap_sink

### Description

[TAP](https://testanything.org/) (Test Anything Protocol) is a simple, language-agnostic text
format for test results. CI dashboards and test harnesses commonly support this format.

`tap_sink` records a line per @ref TTS_CASE whenever `test_finished()` is called. The line is
`ok N - name` if the case passed, and `not ok N - name` otherwise. If a case is tagged
@ref TTS_XFAIL, @ref TTS_MAYFAIL, or @ref TTS_XINVALID, its line ends with `# TODO` and its tag, as
in `not ok 4 - name # TODO XFAIL`. `dump()` then transmits these lines to the target, preceded by
the `TAP version 13` line and the `1..N` plan line.

If a case aborts the run, the output differs in two respects:

- that case's line is `not ok`, followed by `Bail out!` and the reason for the abort.
- the plan line also counts any cases that the abort leaves unrun, which have no line of their
  own.

@warning The verdict of a TAP consumer such as `prove` can differ from the executable's exit
code, which is the verdict of **TTS**. A @ref TTS_XFAIL case whose checks all pass makes
the executable exit with 1, while the consumer passes its line, which ends with `# TODO`. A
@ref TTS_XFAIL case that crashes as the last case of the run makes the executable exit with 0,
while the consumer fails the run on its `Bail out!` line.

### Manual Usage

```cpp
tts::tap_sink tap;
tts::output().sink(tap);

// ... run the test suite ...

tap.dump(); // stream the TAP-formatted report to stdout
```

### CLI Flag

`./my_test --sink=tap`

If the option is given, `dump()` does not have to be called by the program, since it is called
automatically once the run finishes.

### Example

TAP has no third state, so an invalid case receives a `not ok` line, like a genuine failure.
With this sink, the sample suite produces the following output:

```bash
TAP version 13
1..4
ok 1 - Check that expectation can be met
not ok 2 - Check invalid detection
not ok 3 - Check that expectation fails
not ok 4 - Check a known failure # TODO XFAIL
```

## %tts::diagnostics_sink

### Description

`diagnostics_sink` wraps a target sink and forwards every message unchanged. For each failed
assertion, the sink also prints a diagnostic line:

- if the failure is not fatal, the line is `path:line: error: message`.
- if the failure is fatal, the line is `path:line: fatal error: message`.

An editor or an IDE with a GCC- or Clang-style problem matcher can use this line to move
directly to the failed assertion. For example, VS Code's C/C++ extension provides `$gcc`, and
Vim has quickfix.

`assertion_failed()` is called before an assertion's failure text is written, so the diagnostic
line is printed first. It is printed even if `-q` suppresses the failure text itself.

### Manual Usage

```cpp
tts::diagnostics_sink diagnostics;
tts::output().sink(diagnostics);

// ... run the test suite ...
```

### CLI Flag

`./my_test --sink=diagnostics`

### Example

With this sink, each failing case of the sample suite prints its diagnostic line, immediately
followed by its usual line. The output of the passing and invalid cases is unchanged, since
`assertion_failed()` is not called for them:

```bash
expect.cpp:15: error: Expression: 1 == 2 evaluates to false.
  [X] [expect.cpp:15] : ** FAILURE ** : Expression: 1 == 2 evaluates to false.
expect.cpp:20: error: Expression: 2 == 3 evaluates to false.
  [X] [expect.cpp:20] : ** FAILURE ** : Expression: 2 == 3 evaluates to false.
```

# Structured Format Sinks

Unlike the simple sinks, which print independent lines, @ref tts::json_sink and
@ref tts::junit_sink assemble their output into a single well-formed document with its own schema. The
document is written to the target only after the entire run has finished, by `dump()` or
`finish()`, and not incrementally.

## %tts::json_sink

### Description

`json_sink` accumulates a JSON object per @ref TTS_CASE, and a `summary` that counts the cases by
status. The counts are updated as cases finish, rather than derived from the suite's raw
assertion totals. The number of entries in `tests` is therefore always equal to `summary.total`.

`tts::_::json_escape()` escapes the strings, so that no JSON library has to be used, in
keeping with @ref compile-time.

### Schema

The document is a single object with two fields:

| Field      | Type            | Description |
| ---------- | --------------- | ----------------------------------------------------------------- |
| `tests`    | array of object | An entry for each @ref TTS_CASE that ran, in run order. |
| `summary`  | object          | Aggregate counts over every entry in `tests`. |

Each entry in `tests`:

| Field          | Type            | Description |
| -------------- | --------------- | ------------------------------------------------------------- |
| `name`         | string          | The case's ID, exactly as given to @ref TTS_CASE. |
| `status`       | string          | One of `"passed"`, `"failed"`, `"invalid"` (registered no assertion at all), `"aborted"` (ended the run on a @ref TTS_FATAL failure, a crash, or a timeout). |
| `expected`     | string          | The case's tag: `"PASS"` for an untagged case, and otherwise `"XFAIL"`, `"MAYFAIL"`, or `"XINVALID"`, as set by @ref TTS_XFAIL, @ref TTS_MAYFAIL, or @ref TTS_XINVALID. |
| `unexpected`   | boolean         | `true` if the way the case ended does not match its tag. |
| `duration_ns`  | integer         | Wall-clock time the case took to run, in nanoseconds. |
| `reason`       | string          | The reason for the abort, as passed to @ref tts::output_sink::suite_aborted. Present only if `status` is `"aborted"`. |
| `failures`     | array of object | An entry for each failing or fatal assertion. Empty if no assertion failed, as in a case ended by a crash or a timeout. |

Each entry in a `failures` array:

| Field       | Type    | Description |
| ----------- | ------- | ------------------------------------------------------------------------ |
| `location`  | object  | Source location of the assertion, as a `file` and a `line`. |
| `message`   | string  | The assertion's failure message. |
| `fatal`     | boolean | `true` if the assertion is a @ref TTS_FATAL, which aborts the run. |

`location`:

| Field   | Type    | Description |
| ------- | ------- | ---------------------------------------------------------------------------- |
| `file`  | string  | Source file name, as reported in the human-readable output (basename only). |
| `line`  | integer | Line number within `file`. |

`summary`:

| Field          | Type    | Description |
| -------------- | ------- | ------------------------------------------------------------------- |
| `total`        | integer | Number of entries in `tests` (`passed` + `failed` + `invalid` + `aborted`). |
| `passed`       | integer | Number of cases whose `status` is `"passed"`. |
| `failed`       | integer | Number of cases whose `status` is `"failed"`. |
| `invalid`      | integer | Number of cases whose `status` is `"invalid"`. |
| `aborted`      | integer | Number of cases whose `status` is `"aborted"`, at most one. |
| `not_run`      | integer | Number of cases that an abort leaves unrun, absent from `total`. |
| `unexpected`   | integer | Number of cases whose `unexpected` is `true`. |
| `duration_ns`  | integer | Sum of every case's `duration_ns`. |

If a case aborts the run, the subsequent cases are not run, and are absent from `tests`. `not_run`
counts them.

### Manual Usage

```cpp
tts::json_sink json;
tts::output().sink(json);

// ... run the test suite ...

json.dump(); // stream the JSON report to stdout
```

### CLI Flag

`./my_test --sink=json`

### Example

With `--sink=json`, the sample suite produces the following document, reformatted for
readability:

```json
{
  "tests": [
    {
      "name": "Check that expectation can be met",
      "status": "passed",
      "expected": "PASS",
      "unexpected": false,
      "duration_ns": 917,
      "failures": []
    },
    {
      "name": "Check invalid detection",
      "status": "invalid",
      "expected": "PASS",
      "unexpected": true,
      "duration_ns": 68,
      "failures": []
    },
    {
      "name": "Check that expectation fails",
      "status": "failed",
      "expected": "PASS",
      "unexpected": true,
      "duration_ns": 11030,
      "failures": [
        {
          "location": {
            "file": "expect.cpp",
            "line": 15
          },
          "message": "Expression: 1 == 2 evaluates to false.",
          "fatal": false
        }
      ]
    },
    {
      "name": "Check a known failure",
      "status": "failed",
      "expected": "XFAIL",
      "unexpected": false,
      "duration_ns": 9294,
      "failures": [
        {
          "location": {
            "file": "expect.cpp",
            "line": 20
          },
          "message": "Expression: 2 == 3 evaluates to false.",
          "fatal": false
        }
      ]
    }
  ],
  "summary": {
    "total": 4,
    "passed": 1,
    "failed": 2,
    "invalid": 1,
    "aborted": 0,
    "not_run": 0,
    "unexpected": 2,
    "duration_ns": 21309
  }
}
```

## %tts::junit_sink

### Description

`junit_sink` writes the run as JUnit XML, the de facto standard test report format. Jenkins,
GitLab CI, CircleCI, Azure DevOps, Bitbucket Pipelines, and most other CI dashboards can read this
format. GitHub Actions parses the report through a separate action, such as `dorny/test-reporter` or
`mikepenz/action-junit-report`. Such an action is the standard way to convert JUnit XML to inline
PR annotations.

Every @ref TTS_CASE becomes a `<testcase>` inside a single `<testsuite>`. As in
@ref tts::json_sink, the counts are accumulated from `test_finished()` directly, rather than
derived from the suite's raw assertion totals.

### Schema

`<testsuites>` wraps a single `<testsuite>`:

| Attribute   | Description |
| ----------- | ------------------------------------------------------------------------------- |
| `name`      | Name of the executable, without its directory and its `.exe` or `.js` suffix. |
| `tests`     | Total number of `<testcase>` entries. |
| `failures`  | Number of `<testcase>` entries that have a `<failure>` child. |
| `errors`    | Number of `<testcase>` entries that have an `<error>` child, at most one. |
| `skipped`   | Number of `<testcase>` entries that have a `<skipped>` child. |
| `time`      | Sum of every case's elapsed time, in seconds. |

If an abort leaves cases unrun, the `<testsuite>` starts with a `<properties>` element. Its
property `not_run` gives the number of unrun cases.

Each `<testcase>`:

| Attribute/child | Description |
| --------------- | --------------------------------------------------------------------------- |
| `name`          | The case's ID, exactly as given to @ref TTS_CASE. |
| `classname`     | Name of the executable, as in `<testsuite>`. |
| `file`          | Path of the case's source file, as given to the compiler. |
| `line`          | Line of the macro that defines the case. |
| `time`          | Elapsed time for this case, in seconds. |

A `<testcase>` has at most one child, which depends on how the case ended:

| End of the case                              | Child |
| -------------------------------------------- | -------------------------------------------------- |
| passed, untagged or matching its tag         | None: a self-closing `<testcase .../>`. |
| failed, untagged                             | `<failure>`, whose `message` is the first failure's message. |
| registered no check, untagged                | `<failure>`, whose `message` is `no check`. |
| invalid after a check, untagged              | `<failure>`, whose `message` is `invalid`. |
| failed or registered no check, matching its tag | `<skipped>`, with a `message` such as `failed, tagged XFAIL`. |
| against its tag                              | `<failure>`, with a `message` such as `passed, tagged XFAIL`. |
| aborted the run, matching its tag            | `<skipped>`, whose `message` is `aborted, tagged XFAIL: ` followed by the reason for the abort. |
| aborted the run, otherwise                   | `<error>`, whose `message` is the reason for the abort, as passed to @ref tts::output_sink::suite_aborted. |

A crash or a timeout matches the @ref TTS_XFAIL and @ref TTS_MAYFAIL tags. A @ref TTS_FATAL
failure does not match any tag.

The text of a child lists every failing assertion of the case, including the fatal one, on
separate lines. Each line has the form `%file:line: message`, where the file name excludes its
directory.

If a case aborts the run, the subsequent cases are not run, and are absent from the document.

### Manual Usage

```cpp
tts::junit_sink junit;
tts::output().sink(junit);

// ... run the test suite ...

junit.dump(); // stream the JUnit XML report to stdout
```

### CLI Flag

`./my_test --sink=junit`

### Example

With `--sink=junit`, the sample suite produces the following document, reformatted for
readability:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<testsuites>
  <testsuite name="my_test" tests="4" failures="2" errors="0" skipped="1" time="0.000021">
    <testcase name="Check that expectation can be met" classname="my_test"
              file="/home/ci/test/expect.cpp" line="4" time="0.000001"/>
    <testcase name="Check invalid detection" classname="my_test"
              file="/home/ci/test/expect.cpp" line="9" time="0.000000">
      <failure message="no check"></failure>
    </testcase>
    <testcase name="Check that expectation fails" classname="my_test"
              file="/home/ci/test/expect.cpp" line="13" time="0.000011">
      <failure message="Expression: 1 == 2 evaluates to false.">
        expect.cpp:15: Expression: 1 == 2 evaluates to false.
      </failure>
    </testcase>
    <testcase name="Check a known failure" classname="my_test"
              file="/home/ci/test/expect.cpp" line="18" time="0.000009">
      <skipped message="failed, tagged XFAIL">
        expect.cpp:20: Expression: 2 == 3 evaluates to false.
      </skipped>
    </testcase>
  </testsuite>
</testsuites>
```

## Aborted Run

A @ref TTS_FATAL failure, a crash, or a timeout ends the run on the case being executed. The
following suite ends on its second case:

```cpp
TTS_CASE("Check that expectation can be met")
{
  TTS_EXPECT(1 == 1);
};

TTS_CASE("Check a fatal failure")
{
  TTS_FATAL("Unrecoverable state");
};

TTS_CASE("Check never run")
{
  TTS_EXPECT(1 == 1);
};
```

If no `--sink` is given, the console reports the number of cases not run. A failure, a crash, or a
timeout that ends the run is counted as a failed check:

```bash
Random seed: 1 (rerun with --seed=1 to reproduce this run)
TEST: 'Check that expectation can be met'
TEST: 'Check that expectation can be met' - [PASSED]
TEST: 'Check a fatal failure'
  [@] [abort.cpp:11] : @@ FATAL @@ : Unrecoverable state
@@ ABORTING DUE TO EARLY FAILURE @@ - 1 case not run
--------------------------------------------------------------------------------
Results: 2 cases, 2 checks - 1/2 (50.00%) success - 1/2 (50.00%) failure
Total Time: 29.115 us - 14.557 us/case
```

`--sink=tap` prints:

```bash
TAP version 13
1..3
ok 1 - Check that expectation can be met
not ok 2 - Check a fatal failure
Bail out! EARLY FAILURE
```

`--sink=json` produces the following document, reformatted for readability:

```json
{
  "tests": [
    {
      "name": "Check that expectation can be met",
      "status": "passed",
      "expected": "PASS",
      "unexpected": false,
      "duration_ns": 2631,
      "failures": []
    },
    {
      "name": "Check a fatal failure",
      "status": "aborted",
      "expected": "PASS",
      "unexpected": true,
      "duration_ns": 26484,
      "reason": "EARLY FAILURE",
      "failures": [
        {
          "location": {
            "file": "abort.cpp",
            "line": 11
          },
          "message": "Unrecoverable state",
          "fatal": true
        }
      ]
    }
  ],
  "summary": {
    "total": 2,
    "passed": 1,
    "failed": 0,
    "invalid": 0,
    "aborted": 1,
    "not_run": 1,
    "unexpected": 1,
    "duration_ns": 29115
  }
}
```

`--sink=junit` produces the following document, reformatted for readability:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<testsuites>
  <testsuite name="my_test" tests="2" failures="0" errors="1" skipped="0" time="0.000024">
    <properties>
      <property name="not_run" value="1"/>
    </properties>
    <testcase name="Check that expectation can be met" classname="my_test"
              file="/home/ci/test/abort.cpp" line="4" time="0.000003"/>
    <testcase name="Check a fatal failure" classname="my_test"
              file="/home/ci/test/abort.cpp" line="9" time="0.000022">
      <error message="EARLY FAILURE">
        abort.cpp:11: Unrecoverable state
      </error>
    </testcase>
  </testsuite>
</testsuites>
```

# Registered Sinks

A program can register a custom report format with @ref TTS_REGISTER_SINK, which takes the
format name and a type derived from tts::output_sink. `--sink` can then select the format by
that name, while the program still uses the `main` that @ref TTS_MAIN generates and defines no
`main` of its own.

The sink's constructor takes a `tts::output_sink&`, which is the report destination. This
destination writes to the standard output, or to the `--capture` file at the end of the run.

The members of tts::output_sink are called as follows:

- the run's text is passed to `write()`. If a sink writes a report of its own, its `write()`
  can be left empty.
- the events are passed to the other members of tts::output_sink.
- if a sink accumulates its report, the report is written in `finish()`, which is also called
  after a crash or a timeout.

In the following example, the sink registered as `outcome` prints the outcome of each test case
on a separate line and leaves out the text that **TTS** writes during the run:

@godbolt{doc/register_sink.cpp,snippet}

`--sink=outcome` prints:

```bash
PASS: The sum of 1 and 1 equals 2
PASS: The product of 2 and 3 equals 6
```
