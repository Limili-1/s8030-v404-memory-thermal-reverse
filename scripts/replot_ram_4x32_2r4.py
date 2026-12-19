import csv
import json
from pathlib import Path

import matplotlib.pyplot as plt


workdir = Path(r"G:\7R13UbuntuSSH")
tag = "ram_4x32_2r4_3min_20261126"
speed_path = workdir / f"{tag}_speed_1s.csv"
jc42_path = workdir / f"{tag}.csv"
metadata_path = workdir / f"{tag}_metadata.json"
plot_path = workdir / f"{tag}_speed_drop.png"

with speed_path.open(newline="", encoding="utf-8") as handle:
    speed = list(csv.DictReader(handle))
with jc42_path.open(newline="", encoding="utf-8") as handle:
    jc42 = list(csv.DictReader(handle))
metadata = json.loads(metadata_path.read_text(encoding="utf-8"))

figure, axes = plt.subplots(2, 1, figsize=(15, 9), sharex=True)
axes[0].plot(
    [float(row["elapsed_s"]) for row in speed],
    [float(row["total_gbs"]) for row in speed],
    marker="o",
    label="RAM total GB/s",
)
drop_state = metadata["drop_state"]
if drop_state["detected"]:
    axes[0].axvline(
        drop_state["detected_elapsed"],
        color="red",
        linestyle=":",
        label="Detected drop",
    )
axes[0].set_ylabel("GB/s")
axes[0].grid(True, alpha=0.25)
axes[0].legend()

temp_metrics = sorted(
    column
    for column in jc42[0]
    if column.endswith(".temp1_input")
)
for metric in temp_metrics:
    points = [
        (float(row["elapsed_s"]), float(row[metric]) / 1000.0)
        for row in jc42
        if row[metric]
    ]
    axes[1].plot(
        [point[0] for point in points],
        [point[1] for point in points],
        label=metric,
    )

axes[1].set_xlabel("Seconds from RAM load start")
axes[1].set_ylabel("JC42 temperature (C)")
axes[1].grid(True, alpha=0.25)
axes[1].legend()
figure.suptitle("RAM speed and JC42 DIMM temperature, 100 ms sampling")
figure.tight_layout()
figure.savefig(plot_path, dpi=160)
plt.close(figure)
print(plot_path)
