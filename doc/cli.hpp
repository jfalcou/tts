#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
/**
  @page  cli Command Line Interface

  @tableofcontents

  # Environment Variable Fallback

  Every long-form option below (`--xxx` or `--xxx=value`) can also be set via a matching
  `TTS_XXX` environment variable instead of a command line flag - derived by uppercasing the
  flag name and replacing `-` with `_`. Short forms (`-v`, `-q`, ...) have no environment
  variable equivalent. A CLI flag always takes precedence over its environment variable when
  both are set.

  A flag that takes no value is turned on whenever its variable is defined, whatever the
  variable contains: `TTS_VERBOSE=0` turns `--verbose` on. `--dump` takes an optional prefix, and
  reads it from its variable: `TTS_DUMP=out/` stands for `--dump=out/`, and an empty
  `TTS_DUMP` for `--dump`.

  This exists mainly for CI systems where the test command itself is fixed (e.g. `ctest`
  invokes every registered binary through a command line set once at configure time) and
  cannot easily template a different flag value per parallel job, but can set a different
  environment variable per job instead:

  @code{sh}
  TTS_SHARD=0/4 ./my_test   # same as ./my_test --shard=0/4
  @endcode

  Environment Variable | Equivalent Option
  --------------------- | -----------------
  `TTS_HELP`            | `--help` / `-h`
  `TTS_HEX`             | `--hex` / `-x`
  `TTS_SCIENTIFIC`      | `--scientific` / `-s`
  `TTS_VERBOSE`         | `--verbose` / `-v`
  `TTS_QUIET`           | `--quiet` / `-q`
  `TTS_DRY`             | `--dry`
  `TTS_NO_CRASH_GUARD`  | `--no-crash-guard`
  `TTS_ALLOW_EMPTY`     | `--allow-empty`
  `TTS_CAPTURE`         | `--capture=path`
  `TTS_SHARD`           | `--shard=i/n`
  `TTS_SINK`            | `--sink=name`
  `TTS_TIMEOUT`         | `--timeout=N`
  `TTS_PRECISION`       | `--precision=N`
  `TTS_SEED`            | `--seed=N`
  `TTS_LOOP`            | `--loop=N`
  `TTS_ULPMAX`          | `--ulpmax=N`
  `TTS_VALMIN`          | `--valmin=N`
  `TTS_VALMAX`          | `--valmax=N`
  `TTS_DUMP`            | `--dump[=prefix]` / `-d[=prefix]`
  `TTS_EPOCHS`          | `--epochs=N`
  `TTS_WARMUP`          | `--warmup=N`
  `TTS_REPETITIONS`     | `--repetitions=N`

  # Errors in Options

  An option that receives a wrong value stops the run before its first test, with exit code 1. The
  message names the option, or its environment variable, and the value it expects:

  @code{sh}
  $ ./my_test --loop=2^10
  Invalid --loop value '2^10', expected a positive integer

  $ TTS_LOOP=2^10 ./my_test
  Invalid TTS_LOOP value '2^10', expected a positive integer
  @endcode

  An option given on the command line without the value it requires is an error as well. An empty
  environment variable does not set an option that takes a value.

  An option given twice on the command line with two different values stops the run the same way:

  @code{sh}
  $ ./my_test --sink=json --sink=tap
  Option --sink given twice, 'json' and 'tap'
  @endcode

  A test reads options of its own through @ref tts::arguments. An option that is neither in the
  tables below nor read by a test gives a warning after the summary, and the exit code is unchanged:

  @code{sh}
  $ ./my_test --epoch=3
  ...
  Warning: unknown option '--epoch=3', see --help
  @endcode

  Under `--shard`, the options of the tests in the other shards give this warning. The `json`,
  `junit`, and `tap` sinks do not report it.

  # Display Options

  The following options modify how the tests are run and the results displayed.

  Options         | Shortcut | Description
  --------------- | -------- | ---------------------------------------------------------------
  `--help`        | `-h`     | Display the list of supported options `./my_test --help`
  `--hex`         | `-x`     | Display the compared values, integers included, as hexadecimal. `./my_test --hex`
  `--precision=N` |          | Set the number of digits of a displayed floating-point value, as counted by tts::as_text. `./my_test --precision=12`
  `--scientific`  | `-s`     | Display floating point values in scientific notation. `./my_test --scientific`
  `--verbose`     | `-v`     | Display tests results regardless of their status, and their duration. `./my_test --verbose`
  `--quiet`       | `-q`     | Print only the seed and the summary of the run. `./my_test --quiet`

  Under `--hex`, a distance, a tolerance, or a count stays in decimal.

  # Execution Control
  These options change what actually gets run and how results are reported, mostly useful for
  CI integration. Those options have no short form.

  Options           | Description
  ----------------- | -----------------------------------------------------------------------
  `--dry`           | Print registered test names without running them. `./my_test --dry`
  `--allow-empty`   | Do not fail when the test suite registers no test. `./my_test --allow-empty`
  `--no-crash-guard` | Leave crashes to the system - see @ref customize-abort. `./my_test --no-crash-guard`
  `--capture=path`  | Capture this run's output and write it to `path` instead of stdout, or into the directory `path` when it ends with `/`. `./my_test --capture=report.txt`
  `--shard=i/n`     | Only run the tests in shard `i` of `n` (`0 <= i < n`). `./my_test --shard=1/3`
  `--sink=name`     | Format output as `name` (`colored`, `tap`, `diagnostics`, `json`, `junit`, or a sink registered by @ref TTS_REGISTER_SINK) - see @ref output-sinks. `./my_test --sink=tap`
  `--timeout=N`     | Give every case a deadline of `N` milliseconds - see @ref customize-abort. `./my_test --timeout=5000`

  @note A `--capture` path that ends with `/` names an existing directory. The executable writes
  `<name>.<extension>` there:
  - `<name>` is the last component of `argv[0]`, without its `.js` and `.exe` suffixes.
  - `.shard<i>` follows the name under `--shard=i/n`.
  - `<extension>` is `xml` for `--sink=junit`, `json` for `--sink=json`, and `tap` for
    `--sink=tap`. The default is `txt`. A sink registered by @ref TTS_REGISTER_SINK takes
    its extension from the macro.

  A relative path starts from the working directory of each executable. Two executables of the
  same name in different directories write the same file. Each executable of a CTest run writes
  its own report from one setting:

  @code{sh}
  mkdir -p reports
  TTS_SINK=junit TTS_CAPTURE=$PWD/reports/ ctest
  @endcode

  A sink installed by the `main` of a @ref TTS_CUSTOM_DRIVER_FUNCTION still receives the run under
  `--capture`, and the file receives its text.

  @note `--shard=i/n` partitions tests by registration index, round-robin (test at index `k`
  belongs to shard `k % n`), not by contiguous blocks - this keeps shards balanced even when
  slow tests cluster together in source order. A shard landing on zero tests (e.g. `n` larger
  than the suite's size) does not fail the run: `--shard` implicitly behaves like
  `--allow-empty` for that case. It composes with `--dry`, which then only lists the tests
  that shard would actually run. Like `--sink`, it is a no-op for binaries using a
  @ref TTS_CUSTOM_DRIVER_FUNCTION - those typically assert a fixed, whole-suite fail/invalid
  count via `tts::report(fails, invalids)` from outside the driver loop, and round-robin
  partitioning has no way to know how many of that fixed total fall in a given shard, so
  shard-filtering them could spuriously pass or fail. See #187 for a possible future per-test
  expected-outcome mechanism that would lift this restriction.

  @note `--dry` only prints what is known without running any test: registered @ref TTS_CASE /
  @ref TTS_CASE_TPL / @ref TTS_CASE_WITH names, plus their types for the latter two, and the
  contexts given by @ref TTS_CONSTEXPR, @ref TTS_CONSTEVAL, @ref TTS_CASE_IN, or
  @ref TTS_CASE_TPL_IN. It cannot list @ref TTS_WHEN / @ref TTS_AND_THEN sub-scenarios, since those
  only exist as runtime control flow inside a test's body - which `--dry` never executes. For
  example, given:

  @code{cpp}
  TTS_CASE_TPL("Check stack behavior", std::int32_t, double)
  <typename T>(::tts::type<T>)
  {
    TTS_WHEN("a stack of T is empty")
    {
      TTS_AND_THEN("push increases its size") { };
      TTS_AND_THEN("pop is a no-op")          { };
    };
  };
  @endcode

  `./my_test --dry` prints the case name with its types, but the `WHEN`/`AND_THEN`
  sub-scenarios stay invisible:

  @code{sh}
  Check stack behavior <int, double>
  @endcode

  When @ref TTS_CONSTEXPR wraps the title of this case, its two contexts follow its types:

  @code{sh}
  Check stack behavior <int, double> [runtime, constant]
  @endcode

  # WebAssembly Tests

  An executable linked by emscripten keeps its files in memory, and has its own environment. Under
  Node.js, the files of `--capture` and `--dump` are then lost when the run ends, and the `TTS_XXX`
  variables have no effect.

  The link option
  [`-sNODERAWFS=1`](https://emscripten.org/docs/tools_reference/settings_reference.html#noderawfs)
  gives the executable the files of the host and, from emscripten 4.0.21, its environment variables:

  @code{cmake}
  target_link_options(my_test PRIVATE -sNODERAWFS=1)
  @endcode

  @warning An executable linked with this option runs under Node.js alone, not in a browser.

  # Tests Parameters
  These options are provided to control the specifics of the tests parameters. Those
  options require a value and have no short form.

  Options          | Description
  ---------------- | -----------------------------------------------------------------------
  `--seed=N`       | Set the seed of the random generator. The default is the time in seconds. Two runs started in the same second draw the same values. `./my_test --seed=42`

  # Range Parameters
  This set of options controls the specifics of the range check tests. Those
  options require a value and have no short form.

  Options      | Description
  ------------ | -----------------------------------------------------------------------
  `--loop=N`   | Repeat each range check `N` times. `./my_test --loop=100`
  `--ulpmax=N` | Replace the ULP bound of every range check by `N`. `./my_test --ulpmax=4`
  `--valmin=N` | Raise the lower bound of tts::sweep, tts::sample, and tts::randoms in range checks to `N`, when `N` is higher. `./my_test --valmin=-100`
  `--valmax=N` | Lower the upper bound of tts::sweep, tts::sample, and tts::randoms in range checks to `N`, when `N` is lower. `./my_test --valmax=1000`

  `--valmin` and `--valmax` are converted to the type of the generated values:
  - for an integer type, `--valmin` is rounded up and `--valmax` is rounded down.
  - if `--valmin` is below the smallest value of the type, or `--valmax` above the largest, the
    bound has no effect.
  - if `--valmin` is above the largest value or above `--valmax`, or `--valmax` below the smallest
    value, the range is empty.
  - a check over an empty range passes without calling the tested function.

  # Benchmark Parameters
  These options control the [benchmarks](@ref tools-benchmarks).

  Options            | Shortcut | Description
  ------------------ | -------- | ---------------------------------------------------------------
  `--dump[=prefix]`  | `-d[=prefix]` | Append a line with the `ns/elem` of the rows of each benchmark to `<prefix><title>.csv`, in a directory that must exist. Without a prefix, the files are in the working directory. `./my_bench --dump=out/`
  `--epochs=N`       |          | Measure `N` epochs in each repetition of each function, overriding the count given to the benchmark. An even `N` is raised to `N + 1`. `./my_bench --epochs=21`
  `--warmup=N`       |          | Run `N` warmup passes over the buffers before the first epoch of each function, overriding the count given to the benchmark. `./my_bench --warmup=10`
  `--repetitions=N`  |          | Measure each function `N` times, overriding the count given to the benchmark. An even `N` is raised to `N + 1`. `./my_bench --repetitions=9`

**/
//==================================================================================================
