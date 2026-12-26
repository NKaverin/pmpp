# /// script
# requires-python = ">=3.13"
# dependencies = [
#     "matplotlib>=3.11.2",
# ]
# ///


import csv

import matplotlib.pyplot as plt

# i5-11400H from Intel's spec: L1 and L2 per core, L3 shared by all six
CACHES_KIB = {"L1": 48, "L2": 1280, "L3": 12288}


def main() -> None:
    with open("bandwidth.csv", newline="") as f:
        rows = list(csv.DictReader(f))
    kib = [int(row["working_set_bytes"]) / 1024 for row in rows]
    gbps = [float(row["gbps"]) for row in rows]

    fig, ax = plt.subplots(figsize=(8, 4.5))
    ax.plot(kib, gbps, marker="o")
    for name, size in CACHES_KIB.items():
        ax.axvline(size, color="grey", linestyle="--")
        ax.text(size, max(gbps), name + " ", ha="right", va="top")
    ax.set_xscale("log", base=2)
    ax.set_xlabel("working set: three arrays together (kb)")
    ax.set_ylabel("gb/s, counting 12 bytes per element")
    ax.set_title("c = a + b on one core")
    fig.savefig("bandwidth.png", dpi=150, bbox_inches="tight")
    print("wrote bandwidth.png")


if __name__ == "__main__":
    main()