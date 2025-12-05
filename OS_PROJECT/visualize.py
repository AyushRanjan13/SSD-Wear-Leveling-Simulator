import subprocess
import shutil
import os
import sys
import matplotlib.pyplot as plt
import numpy as np
import time

ALGORITHMS = {
    1: "Naive",
    2: "Greedy",
    3: "Dynamic",
    4: "Static"
}

def run_simulator(algo, blocks=50, trace_len=1000):
    # Run the compiled C simulator
    # choose executable path depending on platform
    if os.name == 'nt':
        exe = ".\\ssd_simulator.exe"
    else:
        exe = "./ssd_simulator"

    # Note: the simulator prints UTF-8 block characters; decode using utf-8
    process = subprocess.run([
        exe
    ], input=f"{blocks}\n{trace_len}\n{algo}\n", text=True, capture_output=True, encoding='utf-8')
    print(process.stdout)

    # Read the output counts
    with open("output.txt", "r") as f:
        counts = [int(line.strip()) for line in f.readlines()]
    return np.array(counts)

def plot_all(results):
    # Create a grid of subplots so each algorithm has its own plot (no overlay)
    names = list(results.keys())
    n = len(names)
    cols = 2
    rows = (n + cols - 1) // cols
    fig, axes = plt.subplots(rows, cols, figsize=(12, 4 * rows), squeeze=False)

    for idx, name in enumerate(names):
        r = idx // cols
        c = idx % cols
        ax = axes[r][c]
        counts = results[name]
        ax.plot(counts, marker='o')
        ax.set_title(f"{name} - SSD Wear Distribution (std={np.std(counts):.2f})")
        ax.set_xlabel("Block Number")
        ax.set_ylabel("Write Count")
        ax.grid(True)

    # Hide any unused subplots
    for idx in range(n, rows * cols):
        r = idx // cols
        c = idx % cols
        axes[r][c].axis('off')

    out_file = "results_grid.png"
    plt.tight_layout()
    plt.savefig(out_file)
    plt.close(fig)
    print(f"Saved grid plot to {out_file}")

def plot_individual(results, out_dir="plots"):
    """Save one plot per algorithm into `out_dir` (created if needed)."""
    os.makedirs(out_dir, exist_ok=True)
    for name, counts in results.items():
        plt.figure(figsize=(8, 4))
        plt.plot(counts, marker='o')
        plt.title(f"{name} - SSD Wear Distribution")
        plt.xlabel("Block Number")
        plt.ylabel("Write Count")
        plt.grid(True)
        fname = os.path.join(out_dir, f"plot_{name.replace(' ', '_')}.png")
        plt.tight_layout()
        plt.savefig(fname)
        plt.close()
        print(f"Saved plot for {name} -> {fname}")

def main():
    # Try building the project in a cross-platform way:
    def compile_project():
        # If make is available, use it. Otherwise fall back to gcc if available.
        if shutil.which("make"):
            cmd = ["make"]
        elif shutil.which("gcc"):
            exe_name = "ssd_simulator.exe" if os.name == 'nt' else "ssd_simulator"
            cmd = ["gcc", "main.c", "simulator.c", "-o", exe_name, "-lm"]
        else:
            print("Error: neither 'make' nor 'gcc' found in PATH.\n"
                  "Install GCC (e.g. MinGW/MSYS2) or Make, or run the build manually.")
            sys.exit(1)

        print("Building project: ", " ".join(cmd))
        proc = subprocess.run(cmd, capture_output=True, text=True)
        if proc.returncode != 0:
            print("Build failed:\n", proc.stderr)
            sys.exit(proc.returncode)
        else:
            print("Build succeeded.")

    compile_project()
    results = {}
    times = {}

    for algo_id, algo_name in ALGORITHMS.items():
        print(f"\n=== Running {algo_name} Algorithm ===")
        start = time.perf_counter()
        results[algo_name] = run_simulator(algo_id)
        end = time.perf_counter()
        elapsed = end - start
        times[algo_name] = elapsed
        print(f"⏱ Execution Time for {algo_name}: {elapsed:.4f} seconds")

    # Create plots
    plot_all(results)
    plot_individual(results)

    # Compare by standard deviation (lower = better wear leveling)
    best_algo = min(results, key=lambda k: np.std(results[k]))
    print(f"\n✅ Most efficient (best wear leveling): {best_algo}")

    print("\n=== Execution Times (seconds) ===")
    for name, t in times.items():
        print(f"{name}: {t:.4f}")

if __name__ == "__main__":
    main()