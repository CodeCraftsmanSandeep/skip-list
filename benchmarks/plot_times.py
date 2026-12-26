#!/usr/bin/env python3
"""Write a simple SVG plot of skip-list and std::set runtimes."""

import argparse
import csv
from pathlib import Path


def polyline(values: list[float], width: int, height: int, pad: int, max_y: float) -> str:
    if not values:
        return ""
    points = []
    last = len(values) - 1
    for index, value in enumerate(values):
        x = pad + (width - 2 * pad) * (index / max(last, 1))
        y = height - pad - (height - 2 * pad) * (value / max_y)
        points.append(f"{x:.1f},{y:.1f}")
    return " ".join(points)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv_path", type=Path)
    parser.add_argument("svg_path", type=Path)
    args = parser.parse_args()

    skip_times = []
    set_times = []
    with args.csv_path.open() as handle:
        reader = csv.DictReader(handle)
        for row in reader:
            skip_times.append(float(row["skip_list_us"]))
            set_times.append(float(row["std_set_us"]))

    width, height, pad = 900, 420, 50
    max_y = max(skip_times + set_times + [1.0]) * 1.1

    svg = f"""<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">
  <rect width="100%" height="100%" fill="#ffffff"/>
  <text x="{width / 2}" y="28" text-anchor="middle" font-family="sans-serif" font-size="18">Skip list vs std::set execution time</text>
  <line x1="{pad}" y1="{height - pad}" x2="{width - pad}" y2="{height - pad}" stroke="#333"/>
  <line x1="{pad}" y1="{pad}" x2="{pad}" y2="{height - pad}" stroke="#333"/>
  <polyline fill="none" stroke="#1f77b4" stroke-width="1.5" points="{polyline(skip_times, width, height, pad, max_y)}"/>
  <polyline fill="none" stroke="#ff7f0e" stroke-width="1.5" points="{polyline(set_times, width, height, pad, max_y)}"/>
  <text x="{width / 2}" y="{height - 12}" text-anchor="middle" font-family="sans-serif" font-size="13">Number of operations</text>
  <text x="16" y="{height / 2}" text-anchor="middle" font-family="sans-serif" font-size="13" transform="rotate(-90 16 {height / 2})">Time (microseconds)</text>
  <rect x="{width - 210}" y="44" width="12" height="12" fill="#1f77b4"/>
  <text x="{width - 192}" y="55" font-family="sans-serif" font-size="12">Skip list</text>
  <rect x="{width - 210}" y="64" width="12" height="12" fill="#ff7f0e"/>
  <text x="{width - 192}" y="75" font-family="sans-serif" font-size="12">std::set</text>
</svg>
"""
    args.svg_path.write_text(svg)

    png_path = args.svg_path.with_suffix(".png")
    try:
        import matplotlib.pyplot as plt
    except ImportError:
        return

    ops = list(range(1, len(skip_times) + 1))
    plt.figure(figsize=(9, 4.2), dpi=140)
    plt.plot(ops, skip_times, label="Skip list", linewidth=1.2)
    plt.plot(ops, set_times, label="std::set", linewidth=1.2)
    plt.xlabel("Number of operations")
    plt.ylabel("Time (microseconds)")
    plt.title("Skip list vs std::set execution time")
    plt.legend()
    plt.tight_layout()
    plt.savefig(png_path)
    plt.close()


if __name__ == "__main__":
    main()
