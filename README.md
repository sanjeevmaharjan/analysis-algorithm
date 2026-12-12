# Analysis and Design Algorithms

This repository contains C++ implementations and tests for classic algorithms,
including a collection of dynamic programming problems.

## Repository layout

- [`src/`](src/) contains algorithm implementations.
- [`tests/`](tests/) contains the test suites.
- [`Makefile`](Makefile) builds the tests and provides test-running targets.
- [`LeetcodeDpProblems.md`](LeetcodeDpProblems.md) catalogs the DP problems and
  links each problem to its implementation.

### Dynamic programming categories

Implementations and matching tests are grouped by topic:

[[Leetcode DP Problems](./LeetcodeDpProblems.md)]

## Build and test

Build all test binaries:

```bash
make
```

Run all tests:

```bash
make test
```

Run all dynamic programming tests, or just one category:

```bash
make test-dp
make test-dp CATEGORY=2_kadane
```

Remove build artifacts:

```bash
make clean
```

