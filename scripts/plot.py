"""Draws speed.csv: python3 scripts/plot.py build/speed.csv"""

import csv
import sys

import matplotlib.pyplot as plt

with open(sys.argv[1]) as file:
    rows = list(csv.DictReader(file))

plt.figure(figsize=(9, 5))
for name, color in [("P", "#ff7f0e"), ("PI", "#2ca02c"), ("PID", "#1f77b4")]:
    mine = [row for row in rows if row["controller"] == name]
    plt.plot([float(r["time"]) for r in mine], [float(r["speed"]) for r in mine],
             color=color, label=name)
plt.axhline(25, color="black", linestyle="--", linewidth=1, label="target")
plt.axvspan(30, 60, color="#dddddd", alpha=0.5, label="hill")
plt.ylim(15, 28)
plt.xlabel("time in s")
plt.ylabel("speed in m/s")
plt.title("Cruise control with P, PI and PID")
plt.legend(loc="lower right")
plt.tight_layout()
plt.savefig("docs/result.png", dpi=110)
print("Saved docs/result.png")
