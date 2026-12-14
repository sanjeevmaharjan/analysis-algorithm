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

“Done” means all solution files in that category are implemented; “Not done” means
at least one solution is still a TODO stub.

| Category | Status |
| --- | --- |
| [`1_linear_dp`](src/dp/1_linear_dp/) | Done |
| [`2_kadane`](src/dp/2_kadane/) | Done |
| [`3_reachability_and_jumps`](src/dp/3_reachability_and_jumps/) | Done |
| [`4_grid_dp`](src/dp/4_grid_dp/) | Not done |
| [`5_knapsack_01`](src/dp/5_knapsack_01/) | Not done |
| [`6_knapsack_unbounded`](src/dp/6_knapsack_unbounded/) | Not done |
| [`7_lis`](src/dp/7_lis/) | Not done |
| [`8_two_strings`](src/dp/8_two_strings/) | Not done |
| [`9_palindromes_intervals`](src/dp/9_palindromes_intervals/) | Not done |
| [`10_interval_dp`](src/dp/10_interval_dp/) | Not done |
| [`11_stocks`](src/dp/11_stocks/) | Not done |
| [`12_matrix_shapes`](src/dp/12_matrix_shapes/) | Not done |
| [`13_tree_dp`](src/dp/13_tree_dp/) | Not done |
| [`14_bitmask_digit_dp`](src/dp/14_bitmask_digit_dp/) | Not done |

## Build and test

Build all test binaries:

```bash
make
```

Run all tests:

```bash
make test
```

Run one test suite by name (with or without the `_test` suffix):

```bash
make test TEST=merge_sort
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

