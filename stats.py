import matplotlib.pyplot as plt
from pathlib import Path

path = Path("stats.txt")

values = []
counts = []

with path.open("r") as file:
    for line in file:
        value, count = map(int, line.split())

        values.append(value)
        counts.append(count)

plt.figure(figsize=(10, 6))

plt.bar(values, counts, edgecolor="black")

plt.xlabel("Dice result")
plt.ylabel("Number of rolls")
plt.title("Dice distribution")

plt.xticks(values)
plt.grid(axis="y", alpha=0.3)
plt.tight_layout()

plt.savefig(path.with_name("stats.png"), dpi=300)
plt.show()