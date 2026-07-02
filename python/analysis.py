#!/usr/bin/env python3
"""
Builds the two lab-notebook tables from a data1.csv/data2.csv:

  - a per-trial table (every individual reading, sorted by loops then
    trial number) -- what you'd copy into a lab notebook by hand.
  - a per-loop-count table (one row per loop count, the means/peaks
    you'd actually plot on paper), including a computed optical
    attenuation column relative to the loops=0 baseline.

Both are written as plain text (fixed-width, copyable by hand) and as
CSV (consumed by plots.py), per fibre-length condition.

averageADC/averageVoltage are duty-cycle-deflated (averaged over the
whole trial including LED-off samples) -- both tables lead with the
max columns, which are the physically meaningful peak signal.
"""

import argparse
import math
import os

import pandas as pd

from schema import CSV_COLUMNS

PER_TRIAL_COLUMNS = [
    "trialNumber", "fibreLength", "loops", "receptionTime",
    "maximumADC", "averageADC", "maximumVoltage", "averageVoltage",
    "charactersReceived", "errors", "errorPercentage",
    "protocolDetected", "frameValid",
]

DUTY_CYCLE_NOTE = (
    "# NOTE: averageADC/averageVoltage are duty-cycle-deflated (averaged over the\n"
    "# whole trial including LED-off samples). Treat maximumADC/maximumVoltage as\n"
    "# the physically meaningful peak signal.\n"
)


def load_condition(csv_path):
    df = pd.read_csv(csv_path)
    missing = set(CSV_COLUMNS) - set(df.columns)
    if missing:
        raise ValueError(f"{csv_path} is missing columns: {sorted(missing)}")
    return df


def build_per_trial_table(df):
    table = df[PER_TRIAL_COLUMNS].sort_values(["loops", "trialNumber"]).reset_index(drop=True)
    return table


def build_per_loop_table(df):
    grouped = df.groupby("loops")

    table = pd.DataFrame({
        "trials": grouped.size(),
        "maximumADC": grouped["maximumADC"].max(),
        "averageADC": grouped["averageADC"].mean().round(1),
        "maximumVoltage": grouped["maximumVoltage"].max().round(3),
        "averageVoltage": grouped["averageVoltage"].mean().round(3),
        "averageReceptionTime": grouped["receptionTime"].mean().round(1),
        "errorPercentage": grouped["errorPercentage"].mean().round(2),
        "framesValid": grouped["frameValid"].sum(),
        "framesTotal": grouped["frameValid"].count(),
    }).reset_index()

    if 0 in table["loops"].values:
        baseline_voltage = table.loc[table["loops"] == 0, "maximumVoltage"].iloc[0]
    else:
        baseline_voltage = None
        print("[analysis] WARNING: no loops=0 baseline row found -- attenuation columns will be blank")

    if baseline_voltage and baseline_voltage > 0:
        table["attenuationRatio"] = (table["maximumVoltage"] / baseline_voltage).round(4)
        # 10*log10 (power convention): photodiode voltage is proportional to
        # received optical POWER, not to an electrical field amplitude, so
        # 20*log10 (the voltage-ratio convention) would be a physics error here.
        table["attenuation_dB"] = table["attenuationRatio"].apply(
            lambda ratio: round(10 * math.log10(ratio), 2) if ratio > 0 else float("-inf")
        )
    else:
        table["attenuationRatio"] = float("nan")
        table["attenuation_dB"] = float("nan")

    table = table.sort_values("loops").reset_index(drop=True)
    return table


def write_table(table, out_dir, base_name, note=None):
    os.makedirs(out_dir, exist_ok=True)

    csv_path = os.path.join(out_dir, f"{base_name}.csv")
    table.to_csv(csv_path, index=False)

    txt_path = os.path.join(out_dir, f"{base_name}.txt")
    with open(txt_path, "w") as f:
        if note:
            f.write(note)
        f.write(table.to_string(index=False))
        f.write("\n")

    return csv_path, txt_path


def process_condition(csv_path, label, out_dir):
    print(f"\n=== {label} ({csv_path}) ===")
    df = load_condition(csv_path)

    per_trial = build_per_trial_table(df)
    per_loop = build_per_loop_table(df)

    print("\n-- Per-trial readings --")
    print(per_trial.to_string(index=False))
    print("\n-- Per-loop-count summary (for manual graphing) --")
    print(per_loop.to_string(index=False))

    write_table(per_trial, out_dir, f"per_trial_{label}", note=DUTY_CYCLE_NOTE)
    write_table(per_loop, out_dir, f"per_loop_{label}", note=DUTY_CYCLE_NOTE)

    return per_trial, per_loop


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    default_data_dir = os.path.join(os.path.dirname(__file__), "data")
    default_out_dir = os.path.join(os.path.dirname(__file__), "output", "tables")
    parser.add_argument("--data-dir", default=default_data_dir)
    parser.add_argument("--output-dir", default=default_out_dir)
    args = parser.parse_args()

    conditions = [
        (os.path.join(args.data_dir, "data1.csv"), "1m"),
        (os.path.join(args.data_dir, "data2.csv"), "3m"),
    ]

    for csv_path, label in conditions:
        if not os.path.exists(csv_path):
            print(f"[analysis] skipping {label}: {csv_path} not found")
            continue
        process_condition(csv_path, label, args.output_dir)


if __name__ == "__main__":
    main()
