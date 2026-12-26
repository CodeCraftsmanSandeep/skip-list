#!/usr/bin/env python3
"""Compare skip-list and std::set correctness and execution time."""

import argparse
import csv
import statistics
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
OUTPUT = ROOT / "benchmarks" / "output"
DOCS = ROOT / "docs"


def compile_drivers() -> None:
    BUILD.mkdir(exist_ok=True)
    common = [
        "g++",
        "-std=c++17",
        "-O2",
        "-Wall",
        "-Wextra",
        f"-I{ROOT / 'include'}",
        f"-I{ROOT / 'benchmarks'}",
    ]
    subprocess.run(
        common + [str(ROOT / "src" / "skip_list.cpp"), str(ROOT / "benchmarks" / "skip_list_driver.cpp"), "-o", str(BUILD / "skip_list_driver")],
        check=True,
    )
    subprocess.run(
        common + [str(ROOT / "benchmarks" / "std_set_driver.cpp"), "-o", str(BUILD / "std_set_driver")],
        check=True,
    )


def run_driver(binary: Path, workload: str) -> tuple[str, float]:
    result = subprocess.run(
        [str(binary), "--time"],
        input=workload,
        text=True,
        capture_output=True,
        check=True,
    )
    return result.stdout, float(result.stderr.strip())


def closeness(t1: float, t2: float) -> float:
    slower = max(t1, t2)
    if slower == 0:
        return 100.0
    return (1.0 - abs(t1 - t2) / slower) * 100.0


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tests", type=int, default=1000, help="number of workloads")
    parser.add_argument("--seed", type=int, default=1, help="base RNG seed")
    args = parser.parse_args()

    compile_drivers()
    OUTPUT.mkdir(parents=True, exist_ok=True)
    DOCS.mkdir(exist_ok=True)

    rows = []
    scores = []
    mismatches = 0

    for ops in range(1, args.tests + 1):
        workload = subprocess.run(
            [sys.executable, str(ROOT / "benchmarks" / "generate_workload.py"), "--ops", str(ops), "--seed", str(args.seed + ops)],
            check=True,
            capture_output=True,
            text=True,
        ).stdout

        skip_out, skip_us = run_driver(BUILD / "skip_list_driver", workload)
        set_out, set_us = run_driver(BUILD / "std_set_driver", workload)
        if skip_out != set_out:
            mismatches += 1

        score = closeness(skip_us, set_us)
        scores.append(score)
        rows.append(
            {
                "operations": ops,
                "skip_list_us": f"{skip_us:.0f}",
                "std_set_us": f"{set_us:.0f}",
                "closeness": f"{score:.2f}",
            }
        )

        if ops % 100 == 0 or ops == args.tests:
            print(f"completed {ops}/{args.tests} workloads", flush=True)

    csv_path = OUTPUT / "timings.csv"
    with csv_path.open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=["operations", "skip_list_us", "std_set_us", "closeness"])
        writer.writeheader()
        writer.writerows(rows)

    svg_path = DOCS / "benchmark.svg"
    subprocess.run(
        [sys.executable, str(ROOT / "benchmarks" / "plot_times.py"), str(csv_path), str(svg_path)],
        check=True,
    )

    average = statistics.mean(scores)
    median = statistics.median(scores)
    summary = (
        f"tests: {args.tests}\n"
        f"output mismatches: {mismatches}\n"
        f"average execution-time closeness: {average:.2f}%\n"
        f"median execution-time closeness: {median:.2f}%\n"
    )
    (OUTPUT / "summary.txt").write_text(summary)
    print(summary, end="")

    if mismatches:
        sys.exit(1)


if __name__ == "__main__":
    main()
