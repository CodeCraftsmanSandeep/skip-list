# Skip List Library

A C++ implementation of a **circular skip list**: an ordered set with expected `O(log n)` insert, search, and remove.

The library stores unique `long long` keys, matching the role of `std::set`. Higher levels are random express lanes over a sorted circular list, so search can skip large stretches of keys without tree rotations.

![Skip list vs std::set execution time](docs/benchmark.png)

## Features

- Circular doubly linked levels, so every level wraps from the largest key back to the smallest
- Randomized level assignment with a reusable Mersenne Twister generator
- Header plus source layout: `#include "skip_list.hpp"`
- Correctness tests against `std::set`
- Benchmark that compares search output and execution time with `std::set`

## Repository layout

```text
skip-list/
├── include/skip_list.hpp          Public API
├── src/skip_list.cpp              Library implementation
├── examples/demo.cpp              Insert, search, remove, and print
├── tests/correctness.cpp          Checks against std::set
├── benchmarks/
│   ├── skip_list_driver.cpp       Workload runner for the skip list
│   ├── std_set_driver.cpp         Workload runner for std::set
│   ├── generate_workload.py       Random insert / search / remove input
│   ├── run_benchmark.py           Correctness and timing comparison
│   └── plot_times.py              SVG plot of the timing results
├── docs/benchmark.png             Latest benchmark plot
├── LICENSE
└── Makefile
```

## Build and run

Requires a C++17 compiler and Python 3.

```bash
make demo     # run the sample program
make test     # run correctness checks
make bench    # compare 1,000 workloads with std::set
make clean
```

`make bench` writes `benchmarks/output/timings.csv`, `benchmarks/output/summary.txt`, `docs/benchmark.svg`, and `docs/benchmark.png` when matplotlib is installed.

To use a different number of workloads:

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

Compile against the library with:

```bash
g++ -std=c++17 -Iinclude your_file.cpp src/skip_list.cpp
```

## How the structure works

Level 0 is a circular sorted list of every key. When a key is inserted, it is promoted to higher levels with probability `p` at each step. Search starts at the highest level and moves right while the next key is still too small, then drops down. Because each level is circular, the same walk works at the ends of the list.

| Operation | Expected time |
|:----------|:--------------|
| `insert`  | `O(log n)`    |
| `search`  | `O(log n)`    |
| `remove`  | `O(log n)`    |

## Sample demo output

The demo uses seed `11`, so the printed levels stay the same from run to run. A different seed changes the tower heights, not the sorted order on level 0.

```text
Skip list levels from bottom to top:
Level 0 : 3 10 11 12
Level 1 : 10 11 12
Level 2 : 11

search 2: 0
search 10: 1
search 28: 0
```

## Benchmark

Each workload has `k` random operations for `k = 1 ... 10000`. Keys come from `1 ... 1000`. The skip list and `std::set` receive the same operations. Search answers are compared for correctness, and the operation loop is timed in microseconds.

Closeness of two runtimes `t1` and `t2` is:

```text
closeness = min(t1, t2) / max(t1, t2) * 100
```

`100%` means the two times were identical.

On a 10,000-workload run:

| Metric | Result |
|:-------|:-------|
| Search mismatches | 0 |
| Average execution-time closeness | 95.41% |
| Median execution-time closeness | 95.83% |

These numbers depend on the machine and the compiler. Reproduce them with `python3 benchmarks/run_benchmark.py --tests 10000`.

## Workload format

Both drivers read:

```text
3
+ 10
? 10
- 10
```

`+` inserts, `-` removes, and `?` searches. Each search prints `1` or `0`.

## License

This project is released under the [MIT License](LICENSE).
