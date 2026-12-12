# Analysis(/Design) Algorithm

This repository contains small algorithm implementations and tests for analysis and design of algorithms.

## Project structure

- `src/` contains the algorithm implementation
- `tests/` contains the test suites, including standalone DP tests under `tests/dp/`
- `Makefile` builds and runs the tests

## Build

```bash
make
```

## Run all tests

```bash
make test
```

## Run dynamic programming tests

Run all DP tests:

```bash
make test-dp
```

Run tests for one DP category, such as `2_kadane`:

```bash
make test-dp CATEGORY=2_kadane
```

## Clean build artifacts

```bash
make clean
```

