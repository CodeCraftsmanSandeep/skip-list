# Skip List Library

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Release](https://img.shields.io/github/v/release/CodeCraftsmanSandeep/skip-list)](https://github.com/CodeCraftsmanSandeep/skip-list/releases)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C.svg)](https://isocpp.org/)

A C++ **circular skip list**: an ordered set with expected `O(log n)` insert, search, and remove.

It stores unique `long long` keys, the same role as `std::set`. Level 0 is a sorted circular list of every key. Higher levels are random express lanes, so search can skip large stretches of keys without tree rotations.

## What makes this skip list different

A textbook skip list ends every level at a NIL tail. This library keeps **every level circular**: the largest key on a level points back to the smallest key on that same level. There is no sentinel at the end, and the same left/right walk works at both ends of the list.

![Circular skip list with wrap-around links on every level](docs/circular-skip-list.png)

The figure uses the same keys as the demo. Orange arrows are the wrap links. On level 2 the only key, `11`, wraps to itself. On level 0, `12` wraps back to `3`, the minimum key.

## Results at a glance

Measured on 10,000 random workloads against `std::set`. Each workload `k` runs `k` insert, search, and remove operations, for **50,005,000** operations in total.

| Metric | Result |
|:-------|:-------|
| Search mismatches vs `std::set` | **0** |
| Average execution-time closeness | **95.41%** |
| Median execution-time closeness | **95.83%** |
| 10th to 90th percentile closeness | **94.21% to 97.15%** |
| Median skip-list time / median `std::set` time | **1.04** |
| Correctness checks in `make test` | **passed** |

Closeness of two runtimes `t1` and `t2` is `min(t1, t2) / max(t1, t2) * 100`. `100%` means the two times were identical. On this run the skip list stayed close to `std::set`; `std::set` was usually a little faster.

![Skip list vs std::set execution time](docs/benchmark.png)

The plot follows the same upward trend for both structures. Occasional spikes are timing noise from the machine, not search errors.

## Quick start

Requires a C++17 compiler and Python 3.

```bash
make demo     # insert, search, remove, and print
make test     # correctness checks against std::set
make bench    # 1,000-workload timing comparison
make clean
```

Reproduce the published 10,000-workload numbers with:

```bash
python3 benchmarks/run_benchmark.py --tests 10000
```

## API

```cpp
#include "skip_list.hpp"

SkipList list;          // promotion probability 0.5
list.insert(10);        // true if the key was added
list.search(10);        // true if the key is present
list.remove(10);
list.min();             // smallest key; list must be non-empty
list.print();           // print every level from bottom to top
```

```bash
g++ -std=c++17 -Iinclude your_file.cpp src/skip_list.cpp
```

| Method | Meaning |
|:-------|:--------|
| `insert(key)` | Add a key if it is absent. Returns whether it was added. |
| `search(key)` | Return whether the key is present. |
| `remove(key)` | Delete the key if it is present. |
| `min()` | Smallest key. The list must be non-empty. |
| `empty()` | Whether the list has no keys. |
| `print()` | Print every level from bottom to top. |

## How the structure works

The diagram at the top shows the circular layout. Search starts at the highest level and moves right while the next key is still too small, then drops down. Because each level wraps around, that walk does not stop at a NIL tail. A newly inserted key is promoted one more level with probability `0.5`.

| Operation | Expected time |
|:----------|:--------------|
| `insert`  | `O(log n)`    |
| `search`  | `O(log n)`    |
| `remove`  | `O(log n)`    |

The demo uses seed `11`, so the printed levels stay the same from run to run:

```text
Skip list levels from bottom to top:
Level 0 : 3 10 11 12
Level 1 : 10 11 12
Level 2 : 11

search 2: 0
search 10: 1
search 28: 0
```

## Benchmark details

Keys come from `1 ... 1000`. The skip list and `std::set` receive the same operations. Search answers are compared for correctness, and only the operation loop is timed, in microseconds.

| | Skip list | `std::set` |
|:--|--:|--:|
| Median workload time | 6,206 µs | 5,944 µs |
| Mean workload time | 6,226 µs | 5,977 µs |
| Workloads where this structure was faster | 202 | 9,785 |

`make bench` writes `benchmarks/output/timings.csv`, `benchmarks/output/summary.txt`, and the plot in `docs/`. These numbers depend on the machine and the compiler.

Both drivers read:

```text
3
+ 10
? 10
- 10
```

`+` inserts, `-` removes, and `?` searches. Each search prints `1` or `0`.

## Repository layout

```text
skip-list/
├── include/skip_list.hpp          Public API
├── src/skip_list.cpp              Library implementation
├── examples/demo.cpp              Insert, search, remove, and print
├── tests/correctness.cpp          Checks against std::set
├── benchmarks/                    Workload generators, drivers, and plots
├── docs/circular-skip-list.png    Circular layout and wrap links
├── docs/benchmark.png             Latest benchmark plot
├── LICENSE
└── Makefile
```

## License

This project is released under the [MIT License](LICENSE).
