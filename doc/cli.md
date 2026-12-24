Command Line Interface {#cli}
======================

@tableofcontents

# Environment Variable Fallback

## Names and values

Every long-form option (`--xxx` or `--xxx=value`) can also be set by a matching `TTS_XXX`
environment variable instead of a command-line flag. To form the variable name, the flag name
is converted to uppercase and each `-` is replaced with `_`. Short forms (`-v`, `-q`, ...)
cannot be set through the environment. If a flag and its variable are both set, the flag
takes precedence.

A flag that takes no value is turned on whenever its variable is defined, whatever the variable
contains: `TTS_VERBOSE=0` turns `--verbose` on. `--dump` takes an optional prefix, which **TTS**
reads from `TTS_DUMP`. `TTS_DUMP=out/` is equivalent to `--dump=out/`, and an empty `TTS_DUMP` is
equivalent to `--dump`.

## Use in CI

The variables are mainly for CI systems whose test command is fixed. For example, `ctest` runs
every registered executable through a command line that is set once at configure time. Such a
system cannot easily pass a different flag value to each parallel job, but it can set a different
environment variable for each job:

```bash
TTS_SHARD=0/4 ./my_test   # same as ./my_test --shard=0/4
```

## Variables

| Environment Variable | Equivalent Option |
| --------------------- | ----------------- |
| `TTS_HELP`            | `--help` / `-h` |
| `TTS_HEX`             | `--hex` / `-x` |
| `TTS_SCIENTIFIC`      | `--scientific` / `-s` |
| `TTS_VERBOSE`         | `--verbose` / `-v` |
| `TTS_QUIET`           | `--quiet` / `-q` |
| `TTS_DRY`             | `--dry` |
| `TTS_NO_CRASH_GUARD`  | `--no-crash-guard` |
| `TTS_ALLOW_EMPTY`     | `--allow-empty` |
| `TTS_CAPTURE`         | `--capture=path` |
| `TTS_SHARD`           | `--shard=i/n` |
| `TTS_SINK`            | `--sink=name` |
| `TTS_TIMEOUT`         | `--timeout=N` |
| `TTS_PRECISION`       | `--precision=N` |
| `TTS_SEED`            | `--seed=N` |
| `TTS_LOOP`            | `--loop=N` |
| `TTS_ULPMAX`          | `--ulpmax=N` |
| `TTS_VALMIN`          | `--valmin=N` |
| `TTS_VALMAX`          | `--valmax=N` |
| `TTS_DUMP`            | `--dump[=prefix]` / `-d[=prefix]` |
| `TTS_EPOCHS`          | `--epochs=N` |
| `TTS_WARMUP`          | `--warmup=N` |
| `TTS_REPETITIONS`     | `--repetitions=N` |

# Errors in Options

## Wrong values

An option that receives a wrong value stops the run (exit code 1) before its first test. The
message names the option or its environment variable, and the form that a valid value must have:

```bash
$ ./my_test --loop=2^10
Invalid --loop value '2^10', expected a positive integer

$ TTS_LOOP=2^10 ./my_test
Invalid TTS_LOOP value '2^10', expected a positive integer
```

An option that requires a value is an error as well if it is given on the command line without
one. Empty environment variables do not set the options that take a value.

## Options given twice

If an option is given twice on the command line with two different values, the run stops the same
way:

```bash
$ ./my_test --sink=json --sink=tap
Option --sink given twice, 'json' and 'tap'
```

## Unknown options

Options are unknown when **TTS** does not define them and no test reads them through
@ref tts::arguments. Each unknown option gives a warning after the summary, and the exit code is
unchanged:

```bash
$ ./my_test --epoch=3
...
Warning: unknown option '--epoch=3', see --help
```

Under `--shard`, the options read only by the tests of other shards also give this warning. The
`json`, `junit`, and `tap` sinks do not report it.

# Display Options

The display options set what a run prints and how the values are formatted.

| Options         | Shortcut | Description |
| --------------- | -------- | --------------------------------------------------------------- |
| `--help`        | `-h`     | Display the list of supported options. `./my_test --help` |
| `--hex`         | `-x`     | Display the compared values, integers included, as hexadecimal. `./my_test --hex` |
| `--precision=N` |          | Set the number of digits of a displayed floating-point value, as counted by tts::as_text. `./my_test --precision=12` |
| `--scientific`  | `-s`     | Display floating-point values in scientific notation. `./my_test --scientific` |
| `--verbose`     | `-v`     | Display the result and the duration of every test, whatever its status. `./my_test --verbose` |
| `--quiet`       | `-q`     | Print only the seed and the run summary. `./my_test --quiet` |

Under `--hex`, a distance, a tolerance, or a count stays in decimal.

# Execution Control

These options select the tests that run and the report format. They are mostly used in CI and
have no short form.

| Options           | Description |
| ----------------- | ----------------------------------------------------------------------- |
| `--dry`           | Print registered test names without running them. `./my_test --dry` |
| `--allow-empty`   | Do not fail when the test suite registers no test. `./my_test --allow-empty` |
| `--no-crash-guard` | Leave crashes to the system, without the [crash guard](@ref customize-abort). `./my_test --no-crash-guard` |
| `--capture=path`  | Capture the run output and write it to `path` instead of stdout, or into the directory `path` when it ends with `/`. `./my_test --capture=report.txt` |
| `--shard=i/n`     | Only run the tests in shard `i` of `n` (`0 <= i < n`). `./my_test --shard=1/3` |
| `--sink=name`     | Format the output with the [sink](@ref output-sinks) `name`: `colored`, `tap`, `diagnostics`, `json`, `junit`, or a sink registered by @ref TTS_REGISTER_SINK. `./my_test --sink=tap` |
| `--timeout=N`     | Give every case a [deadline](@ref customize-abort) of `N` milliseconds. `./my_test --timeout=5000` |

Under `--capture`, a sink that the `main` of a @ref TTS_CUSTOM_DRIVER_FUNCTION installs still
receives every write, and that sink's text is written to the file.

## Notes

### Capture to a directory

A `--capture` path that ends with `/` names a directory, which must already exist. The executable
writes `<name>.<extension>` there:
- `<name>` is the last component of `argv[0]`, without its `.js` and `.exe` suffixes.
- `.shard` and the shard index `i` follow the name under `--shard=i/n`, as in
  `my_test.shard2.xml`.
- `<extension>` is `xml` for `--sink=junit`, `json` for `--sink=json`, and `tap` for
  `--sink=tap`. The default is `txt`. A sink registered by @ref TTS_REGISTER_SINK takes
  its extension from the macro.

A relative path is resolved from each executable's working directory. Since `<name>` drops the
directories of `argv[0]`, two executables of the same name write the same file in a given directory.
With a directory path, each executable of a CTest run can write its own report from one setting:

```bash
mkdir -p reports
TTS_SINK=junit TTS_CAPTURE=$PWD/reports/ ctest
```

### Shards

`--shard=i/n` assigns the tests to shards by registration index, round-robin: the test at index
`k` is in shard `k % n`. The shards are not contiguous blocks, so they stay balanced even if slow
tests are grouped together in the source.

A shard with no tests (for example, if `n` is larger than the number of tests) does not fail the
run, since `--shard` behaves like `--allow-empty` in that case. With `--dry`, `--shard` lists only
the tests that the shard would run.

Like `--sink`, `--shard` has no effect on an executable that uses a
@ref TTS_CUSTOM_DRIVER_FUNCTION. Such an executable usually checks a fixed count of failures and
invalid tests for the whole suite, with a call to `tts::report(fails, invalids)` outside the driver
loop. The share of that count in each shard is unknown under a round-robin partition, so a sharded
run could pass or fail wrongly. A possible fix is an expected outcome per test, which is discussed
in issue #187.

### Dry run

`--dry` prints what can be known without running any test:
- the names of the registered @ref TTS_CASE, @ref TTS_CASE_TPL, and @ref TTS_CASE_WITH cases.
- the types of each @ref TTS_CASE_TPL and @ref TTS_CASE_WITH case.
- the contexts given by @ref TTS_CONSTEXPR, @ref TTS_CONSTEVAL, @ref TTS_CASE_IN, or
  @ref TTS_CASE_TPL_IN.

`--dry` does not list the @ref TTS_WHEN and @ref TTS_AND_THEN sub-scenarios. They exist only as
control flow inside a test's body, and `--dry` never runs that body.

#### Example

The case `Check stack behavior` has two @ref TTS_AND_THEN sub-scenarios nested in a
@ref TTS_WHEN block:

```cpp
TTS_CASE_TPL("Check stack behavior", std::int32_t, double)
<typename T>(::tts::type<T>)
{
  TTS_WHEN("a stack of T is empty")
  {
    TTS_AND_THEN("push increases its size") { };
    TTS_AND_THEN("pop is a no-op")          { };
  };
};
```

`./my_test --dry` prints the case name with its types, and no `WHEN` or `AND_THEN` sub-scenario:

```bash
Check stack behavior <int, double>
```

If @ref TTS_CONSTEXPR wraps the title `"Check stack behavior"`, `--dry` prints the case's two
contexts after the types:

```bash
Check stack behavior <int, double> [runtime, constant]
```

# WebAssembly Tests

An executable linked with Emscripten keeps its files in memory and has its own environment. Under
Node.js, the `--capture` and `--dump` files are then lost when the run ends, and the `TTS_XXX`
variables have no effect.

The link option
[`-sNODERAWFS=1`](https://emscripten.org/docs/tools_reference/settings_reference.html#noderawfs)
gives the executable access to the host file system. From Emscripten 4.0.21, it also gives the
executable the host's environment variables:

```cmake
target_link_options(my_test PRIVATE -sNODERAWFS=1)
```

@warning An executable linked with this option runs under Node.js alone, not in a browser.

# Test Parameters

Each test parameter has to be given a value, and has no short form.

| Options          | Description |
| ---------------- | ----------------------------------------------------------------------- |
| `--seed=N`       | Set the random generator seed. The default is the current time, in seconds since the Unix epoch. Two runs started in the same second draw the same values. `./my_test --seed=42` |

# Range Parameters

The range parameters set the repetitions, the ULP bound, and the value bounds of every range
check. Each of them has to be given a value, and has no short form.

| Options      | Description |
| ------------ | ----------------------------------------------------------------------- |
| `--loop=N`   | Repeat each range check `N` times. `./my_test --loop=100` |
| `--ulpmax=N` | Replace the ULP bound of every range check by `N`. `./my_test --ulpmax=4` |
| `--valmin=N` | Raise the lower bound of tts::sweep, tts::sample, and tts::randoms in range checks to `N`, if `N` is higher. `./my_test --valmin=-100` |
| `--valmax=N` | Lower the upper bound of tts::sweep, tts::sample, and tts::randoms in range checks to `N`, if `N` is lower. `./my_test --valmax=1000` |

## Notes

`--valmin` and `--valmax` are converted to the type of the generated values:
- for an integer type, `--valmin` is rounded up and `--valmax` is rounded down.
- if `--valmin` is below the smallest value of the type, or `--valmax` above the largest, the
  bound has no effect.
- if `--valmin` is above the largest value or above `--valmax`, or `--valmax` below the smallest
  value, the range is empty.
- a check over an empty range passes without calling the tested function.

# Benchmark Parameters

These options control the [benchmarks](@ref tools-benchmarks).

| Options            | Shortcut | Description |
| ------------------ | -------- | --------------------------------------------------------------- |
| `--dump[=prefix]`  | `-d[=prefix]` | Append to `<prefix><title>.csv` a line with the `ns/elem` of each benchmark function. The directory must exist. Without a prefix, the files are in the working directory. `./my_bench --dump=out/` |
| `--epochs=N`       |          | Measure `N` epochs in each repetition of each function, overriding the count given to the benchmark. If `N` is even, it is raised to `N + 1`. `./my_bench --epochs=21` |
| `--warmup=N`       |          | Run `N` warmup passes over the buffers before the first epoch of each function, overriding the count given to the benchmark. `./my_bench --warmup=10` |
| `--repetitions=N`  |          | Measure each function `N` times, overriding the count given to the benchmark. If `N` is even, it is raised to `N + 1`. `./my_bench --repetitions=9` |
