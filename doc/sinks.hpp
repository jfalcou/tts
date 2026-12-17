#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
/**
  @page  output-sinks Built-in Output Sinks

  @tableofcontents

  # Overview

  TTS has an extensible @ref tts::output_sink customization point (see @ref tools-output and the
  `tts::gathering_sink` example) - everything a test suite prints goes through whichever sink is
  currently installed. Beyond writing your own, TTS ships a small set of ready-to-use sinks under
  `include/tts/sinks/`, available through `#include <tts/tts.hpp>` in the translation unit that
  defines @ref TTS_MAIN. Any other translation unit that builds one includes
  `<tts/sinks/sinks.hpp>`.

  All five draw from @ref tts::output_sink's structured hooks (`test_started()`,
  `assertion_failed()`, `test_finished()`, `suite_finished()`, `suite_metric()`,
  `suite_aborted()`) rather than by parsing the text `tts::stdout_sink` prints, so they stay
  correct regardless of `-v`/`-q`. None of them currently reflect @ref TTS_CASE_TPL's per-type
  breakdown or @ref TTS_WHEN / @ref TTS_AND_THEN sub-scenarios, since those don't have their own
  hook.

  Every "Example" below runs this same sample suite - one passing case, one invalid (empty)
  case, one failing case, and one failing case tagged @ref TTS_XFAIL "TTS_XFAIL":

  @code{cpp}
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
  @endcode

  @note On a plain @ref TTS_MAIN binary (no custom driver), the `--sink=name` CLI flag installs
  any of the five below without writing any C++ at all - `--sink=colored`, `--sink=tap`,
  `--sink=diagnostics`, `--sink=json`, or `--sink=junit`. It composes with `--capture=path`:
  `--sink=tap --capture=report.tap` writes TAP-formatted output to the file instead of stdout,
  apart from anything the cases themselves print, and `--sink=junit --capture=reports/` writes
  `reports/my_test.xml` for the executable `my_test`. Like `--shard`, it's a no-op for binaries
  using a @ref TTS_CUSTOM_DRIVER_FUNCTION, which already manages its own sink - see @ref cli for
  the full flag reference.

  # Simple Format Sinks

  Each of these produces plain, line-oriented text - as opposed to a structured-format sink like
  @ref tts::json_sink or @ref tts::junit_sink below, which each assemble a single well-formed
  document with its own schema instead of just lines of text.

  ## %tts::colorized_sink

  ### Effect

  Wraps a target sink (`tts::output_handler::default_sink()` by default), coloring pass/fail/
  invalid lines and the `Results: ...` summary with ANSI escapes - forwarding everything else
  unchanged. Opt-in: not every terminal or CI log renders ANSI escapes usefully, and on Windows
  it additionally depends on the host console having Virtual Terminal Processing enabled (most
  modern terminals already do).

  ### Manual Usage

  @code{cpp}
  tts::colorized_sink colorized;
  tts::output().sink(colorized);

  // ... run the test suite ...
  @endcode

  ### CLI Flag

  `./my_test --sink=colored`

  ### Example

  Running the sample suite above then looks like this:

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

  ### Effect

  [TAP](https://testanything.org/) (Test Anything Protocol) is a simple, language-agnostic text
  format for reporting test results, understood by many CI dashboards and test harnesses.
  `tts::tap_sink` listens to `test_finished()` and accumulates one `ok N - name` /
  `not ok N - name` line per @ref TTS_CASE, then `dump()` streams them out preceded by the
  `TAP version 13` line and the `1..N` plan line.

  A case tagged @ref TTS_XFAIL, @ref TTS_MAYFAIL, or @ref TTS_XINVALID ends its line with
  `# TODO` and its tag, as in `not ok 4 - name # TODO XFAIL`. The case that aborts the run reads
  `not ok`, followed by `Bail out!` and the reason of the abort. The plan line also counts the cases
  that the abort leaves unrun, which have no line of their own.

  @warning The verdict of a TAP consumer such as `prove` can differ from the exit code of the
  executable, which is the verdict of **TTS**. A @ref TTS_XFAIL case whose checks all pass makes
  the executable exit with 1, while the consumer passes its line, which ends with `# TODO`. A
  @ref TTS_XFAIL case that crashes as the last case of the run makes the executable exit with 0,
  while the consumer fails the run on its `Bail out!` line.

  ### Manual Usage

  @code{cpp}
  tts::tap_sink tap;
  tts::output().sink(tap);

  // ... run the test suite ...

  tap.dump(); // stream the TAP-formatted report to stdout
  @endcode

  ### CLI Flag

  `./my_test --sink=tap` - `dump()` then happens automatically once the run finishes.

  ### Example

  Running the sample suite above, `tap.dump()` prints - note that TAP has no third state, so
  the invalid case comes out indistinguishable from a genuine failure:

  @code{sh}
  TAP version 13
  1..4
  ok 1 - Check that expectation can be met
  not ok 2 - Check invalid detection
  not ok 3 - Check that expectation fails
  not ok 4 - Check a known failure # TODO XFAIL
  @endcode

  ## %tts::diagnostics_sink

  ### Effect

  Wraps a target sink, forwarding every message unchanged, and additionally prints one
  `path:line: error: message` / `path:line: fatal error: message` line per failing/fatal
  assertion, so editors/IDEs with a GCC/Clang-style problem matcher (VS Code's C/C++ extension
  provides `$gcc`, vim has quickfix, ...) can jump straight to it. `assertion_failed()` fires
  before its corresponding text, so the diagnostic line prints first; it still fires under `-q`,
  when that raw line is itself suppressed.

  ### Manual Usage

  @code{cpp}
  tts::diagnostics_sink diagnostics;
  tts::output().sink(diagnostics);

  // ... run the test suite ...
  @endcode

  ### CLI Flag

  `./my_test --sink=diagnostics`

  ### Example

  Running the sample suite above, each failing case prints the diagnostic line, immediately
  followed by its usual one - the passing and invalid cases are unaffected, since neither
  triggers `assertion_failed()`:

  @code{sh}
  expect.cpp:15: error: Expression: 1 == 2 evaluates to false.
    [X] [expect.cpp:15] : ** FAILURE ** : Expression: 1 == 2 evaluates to false.
  expect.cpp:20: error: Expression: 2 == 3 evaluates to false.
    [X] [expect.cpp:20] : ** FAILURE ** : Expression: 2 == 3 evaluates to false.
  @endcode

  # Structured Format Sinks

  Unlike the simple sinks above, each of these assembles its output into a single well-formed
  document with its own schema instead of printing independent lines - so they only ever produce
  output once the whole run has finished, via `dump()` or `finish()`, never incrementally.

  ## %tts::json_sink

  ### Effect

  Accumulates one JSON object per @ref TTS_CASE, plus a `summary` counting the cases by status -
  counted directly as cases finish, not from the suite's raw assertion totals, so the number of
  entries in `tests` always matches `summary.total`. No JSON library involved: escaping is
  hand-rolled in `tts::_::json_escape()`, in keeping with @ref compile-time.

  ### Schema

  The document is a single object with two fields:

  Field      | Type            | Description
  ---------- | --------------- | -----------------------------------------------------------------
  `tests`    | array of object | One entry per @ref TTS_CASE that ran, in run order.
  `summary`  | object          | Aggregate counts over every entry in `tests`.

  Each entry in `tests`:

  Field          | Type            | Description
  -------------- | --------------- | -------------------------------------------------------------
  `name`         | string          | The case's ID, exactly as given to @ref TTS_CASE.
  `status`       | string          | One of `"passed"`, `"failed"`, `"invalid"` (registered no assertion at all), `"aborted"` (ended the run on a @ref TTS_FATAL failure, a crash, or a timeout).
  `expected`     | string          | The tag of the case: `"PASS"`, or `"XFAIL"`, `"MAYFAIL"`, or `"XINVALID"` as set by @ref TTS_XFAIL, @ref TTS_MAYFAIL, or @ref TTS_XINVALID.
  `unexpected`   | boolean         | `true` if the tag of the case does not accept how it ended.
  `duration_ns`  | integer         | Wall-clock time the case took to run, in nanoseconds.
  `reason`       | string          | The reason of the abort, as @ref tts::output_sink::suite_aborted receives it. Present only if `status` is `"aborted"`.
  `failures`     | array of object | One entry per failing/fatal assertion. Empty when no assertion failed, as in a case that a crash or a timeout ends.

  Each entry in a `failures` array:

  Field       | Type    | Description
  ----------- | ------- | ------------------------------------------------------------------------
  `location`  | object  | Where the assertion is, split into `file`/`line` (see below).
  `message`   | string  | The assertion's failure message.
  `fatal`     | boolean | `true` if this came from @ref TTS_FATAL, which aborts the run.

  `location`:

  Field   | Type    | Description
  ------- | ------- | ----------------------------------------------------------------------------
  `file`  | string  | Source file name, as reported in the human-readable output (basename only).
  `line`  | integer | Line number within `file`.

  `summary`:

  Field          | Type    | Description
  -------------- | ------- | -------------------------------------------------------------------
  `total`        | integer | Number of entries in `tests` (`passed` + `failed` + `invalid` + `aborted`).
  `passed`       | integer | Number of cases with `status: "passed"`.
  `failed`       | integer | Number of cases with `status: "failed"`.
  `invalid`      | integer | Number of cases with `status: "invalid"`.
  `aborted`      | integer | Number of cases with `status: "aborted"`, at most one.
  `not_run`      | integer | Number of cases that an abort leaves unrun, absent from `total`.
  `unexpected`   | integer | Number of cases with `unexpected: true`.
  `duration_ns`  | integer | Sum of every case's `duration_ns`.

  The cases after an aborted one never run, and are absent from `tests`. `not_run` counts them.

  ### Manual Usage

  @code{cpp}
  tts::json_sink json;
  tts::output().sink(json);

  // ... run the test suite ...

  json.dump(); // stream the JSON report to stdout
  @endcode

  ### CLI Flag

  `./my_test --sink=json`

  ### Example

  Running the sample suite above via `--sink=json` produces (pretty-printed here for
  readability):

  @code{json}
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
  @endcode

  ## %tts::junit_sink

  ### Effect

  Renders the run as JUnit XML, the de facto standard test-report format consumed by Jenkins,
  GitLab CI, CircleCI, Azure DevOps, Bitbucket Pipelines and most CI dashboards - including
  GitHub Actions itself via a separate report-parsing action (e.g. `dorny/test-reporter`,
  `mikepenz/action-junit-report`), which is the standard way JUnit XML turns into inline PR
  annotations. Every @ref TTS_CASE becomes one `<testcase>` inside a single `<testsuite>`,
  counted from `test_finished()` directly rather than the suite's raw assertion totals, exactly
  like @ref tts::json_sink.

  ### Schema

  `<testsuites>` wraps a single `<testsuite>`:

  Attribute   | Description
  ----------- | -------------------------------------------------------------------------------
  `name`      | Name of the executable, without its directory and its `.exe` or `.js` suffix.
  `tests`     | Total number of `<testcase>` entries.
  `failures`  | Number of `<testcase>` entries with a `<failure>` child.
  `errors`    | Number of `<testcase>` entries with an `<error>` child, at most one.
  `skipped`   | Number of `<testcase>` entries with a `<skipped>` child.
  `time`      | Sum of every case's elapsed time, in seconds.

  After an abort that leaves cases unrun, the `<testsuite>` starts with a `<properties>` element,
  whose property `not_run` gives the number of these cases.

  Each `<testcase>`:

  Attribute/child | Description
  --------------- | ---------------------------------------------------------------------------
  `name`          | The case's ID, exactly as given to @ref TTS_CASE.
  `classname`     | Name of the executable, as in `<testsuite>`.
  `file`          | Path of the source file of the case, as given to the compiler.
  `line`          | Line of the macro that defines the case.
  `time`          | Elapsed time for this case, in seconds.

  A `<testcase>` has at most one child, which depends on how the case ended:

  End of the case                              | Child
  -------------------------------------------- | --------------------------------------------------
  passed, untagged or as its tag accepts       | None: a self-closing `<testcase .../>`.
  failed, untagged                             | `<failure>`, its `message` the first failure's message.
  registered no check, untagged                | `<failure>`, its `message` `no check`.
  invalid after a check, untagged              | `<failure>`, its `message` `invalid`.
  failed or registered no check, as its tag accepts | `<skipped>`, its `message` such as `failed, tagged XFAIL`.
  against its tag                              | `<failure>`, its `message` such as `passed, tagged XFAIL`.
  aborted the run, as its tag accepts          | `<skipped>`, its `message` `aborted, tagged XFAIL: ` and the reason of the abort.
  aborted the run, otherwise                   | `<error>`, its `message` the reason of the abort, as @ref tts::output_sink::suite_aborted receives it.

  @ref TTS_XFAIL and @ref TTS_MAYFAIL accept a crash or a timeout. No tag accepts a @ref TTS_FATAL
  failure.

  The text of a child is every failing assertion of the case, the fatal one included, as
  `%file:line: message` with the file name without its directory, one per line. The cases after
  an aborted one never run, and are absent from the document.

  ### Manual Usage

  @code{cpp}
  tts::junit_sink junit;
  tts::output().sink(junit);

  // ... run the test suite ...

  junit.dump(); // stream the JUnit XML report to stdout
  @endcode

  ### CLI Flag

  `./my_test --sink=junit`

  ### Example

  Running the sample suite above via `--sink=junit` produces (pretty-printed here for
  readability):

  @code{xml}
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
  @endcode

  ## Aborted Run

  A @ref TTS_FATAL failure, a crash, or a timeout ends the run on the case where it happens. This
  suite ends on its second case:

  @code{cpp}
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
  @endcode

  Without `--sink`, the console gives the number of cases not run. It counts the failure, the crash, or
  the timeout that ends the run as one failed check:

  @code{sh}
  Random seed: 1 (rerun with --seed=1 to reproduce this run)
  TEST: 'Check that expectation can be met'
  TEST: 'Check that expectation can be met' - [PASSED]
  TEST: 'Check a fatal failure'
    [@] [abort.cpp:11] : @@ FATAL @@ : Unrecoverable state
  @@ ABORTING DUE TO EARLY FAILURE @@ - 1 case not run
  --------------------------------------------------------------------------------
  Results: 2 cases, 2 checks - 1/2 (50.00%) success - 1/2 (50.00%) failure
  Total Time: 29.115 us - 14.557 us/case
  @endcode

  `--sink=tap` prints:

  @code{sh}
  TAP version 13
  1..3
  ok 1 - Check that expectation can be met
  not ok 2 - Check a fatal failure
  Bail out! EARLY FAILURE
  @endcode

  `--sink=json` produces (pretty-printed here for readability):

  @code{json}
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
  @endcode

  `--sink=junit` produces (pretty-printed here for readability):

  @code{xml}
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
  @endcode

  # Registered Sinks

  A program adds a report format of its own with @ref TTS_REGISTER_SINK, which takes the name of the
  format and a type derived from tts::output_sink. `--sink` then selects it by that name, and the
  program keeps the `main` of @ref TTS_MAIN.

  The constructor of the sink receives the destination of the report, which writes to the standard
  output, or to the file of `--capture` at the end of the run. The text of the run goes through
  `write()`, and the events through the other members of tts::output_sink. A sink that writes a report
  of its own leaves `write()` empty. A sink that accumulates its report writes it in `finish()`, which
  is also called after a crash or a timeout.

  This sink prints the outcome of each test case on one line:

  @snippet doc/register_sink.cpp snippet

  `--sink=outcome` prints:

  @code{sh}
  PASS: Sum of two integers
  PASS: Product of two integers
  @endcode
**/
//==================================================================================================
