import argparse
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd


def fit_constant(x, y):
    return (x * y).sum() / (x * x).sum()


def make_plots(df, output_dir):
    n = df["n"].to_numpy(dtype=float)
    t = df["time_ms"].to_numpy(dtype=float)

    models = {
        "O(n)": n,
        "O(n log n)": n * np.log2(n),
        "O(n^2)": n ** 2,
    }

    fits = {name: fit_constant(x, t) for name, x in models.items()}

    # Linear scale plot
    plt.figure(figsize=(8, 5))
    plt.plot(n, t, "o", label="Measured")
    for name, x in models.items():
        plt.plot(n, fits[name] * x, label=f"Fit {name}")
    plt.xlabel("n")
    plt.ylabel("time (ms)")
    plt.title("Bucket Sort Timing (Linear Scale)")
    plt.legend()
    plt.tight_layout()
    plt.savefig(output_dir / "timing_linear.png", dpi=200)
    plt.close()

    # Log-log plot
    plt.figure(figsize=(8, 5))
    plt.loglog(n, t, "o", label="Measured")
    for name, x in models.items():
        plt.loglog(n, fits[name] * x, label=f"Fit {name}")
    plt.xlabel("n")
    plt.ylabel("time (ms)")
    plt.title("Bucket Sort Timing (Log-Log Scale)")
    plt.legend()
    plt.tight_layout()
    plt.savefig(output_dir / "timing_loglog.png", dpi=200)
    plt.close()

    return fits


def main():
    parser = argparse.ArgumentParser(description="Visualize bucket sort timing data.")
    parser.add_argument(
        "--input",
        default="benchmark_results.csv",
        help="Path to CSV file with benchmark results.",
    )
    parser.add_argument(
        "--output-dir",
        default=".",
        help="Directory to save plots.",
    )
    args = parser.parse_args()

    input_path = Path(args.input)
    output_dir = Path(args.output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    df = pd.read_csv(input_path)
    fits = make_plots(df, output_dir)

    print("Fit constants (time_ms ~= c * f(n)):")
    for name, c in fits.items():
        print(f"  {name}: c = {c:.6e}")


if __name__ == "__main__":
    main()
