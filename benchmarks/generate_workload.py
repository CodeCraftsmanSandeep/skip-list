#!/usr/bin/env python3
"""Generate a random insert / search / remove workload."""

import argparse
import random
import sys


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ops", type=int, required=True, help="number of operations")
    parser.add_argument("--low", type=int, default=1, help="smallest key")
    parser.add_argument("--high", type=int, default=1000, help="largest key")
    parser.add_argument("--seed", type=int, default=None, help="optional RNG seed")
    args = parser.parse_args()

    rng = random.Random(args.seed)
    keys = list(range(args.low, args.high + 1))

    print(args.ops)
    for _ in range(args.ops):
        op = rng.choice(["+", "?", "-"])
        print(op, rng.choice(keys))


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        sys.exit(0)
