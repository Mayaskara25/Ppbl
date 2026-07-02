#!/usr/bin/env python3
"""
Writes a short, readable experiment summary (report.txt) from
analysis.py's per-loop-count tables: trial counts, loop range,
average/peak signal, average error, best/worst trial, attenuation at
the maximum loop count tested, and pointers to the table/plot files.
"""

import argparse
import os

import pandas as pd

CONDITIONS = [
    ("1m", "1 m fibre"),
    ("3m", "3 m fibre"),
]


def load(tables_dir, base_name, label):
    path = os.path.join(tables_dir, f"{base_name}_{label}.csv")
    if not os.path.exists(path):
        return None
    return pd.read_csv(path)


def summarize_condition(label, display_name, per_trial, per_loop, lines):
    lines.append(f"\n--- {display_name} ---")

    if per_trial is None or per_loop is None:
        lines.append("  No data found (run serial_logger.py / analysis.py first).")
        return

    lines.append(f"  Trials logged      : {len(per_trial)}")
    lines.append(f"  Loop counts tested : {sorted(per_loop['loops'].unique().tolist())}")
    lines.append(f"  Peak ADC observed  : {per_trial['maximumADC'].max()}")
    lines.append(f"  Peak voltage       : {per_trial['maximumVoltage'].max():.2f} V")
    lines.append(f"  Mean error %       : {per_trial['errorPercentage'].mean():.2f} %")

    best_trial = per_trial.loc[per_trial["errorPercentage"].idxmin()]
    worst_trial = per_trial.loc[per_trial["errorPercentage"].idxmax()]
    lines.append(
        f"  Best trial         : trial {int(best_trial['trialNumber'])} "
        f"at loops={int(best_trial['loops'])} (error {best_trial['errorPercentage']:.2f}%)"
    )
    lines.append(
        f"  Worst trial        : trial {int(worst_trial['trialNumber'])} "
        f"at loops={int(worst_trial['loops'])} (error {worst_trial['errorPercentage']:.2f}%)"
    )

    if "attenuation_dB" in per_loop.columns and not per_loop["attenuation_dB"].isna().all():
        max_loops_row = per_loop.loc[per_loop["loops"].idxmax()]
        lines.append(
            f"  Attenuation at max loops tested (loops={int(max_loops_row['loops'])}) "
            f"vs loops=0 baseline: {max_loops_row['attenuation_dB']:.2f} dB"
        )
    else:
        lines.append("  Attenuation: not available (no loops=0 baseline logged yet).")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    default_tables_dir = os.path.join(os.path.dirname(__file__), "output", "tables")
    default_plots_dir = os.path.join(os.path.dirname(__file__), "output", "plots")
    default_report_path = os.path.join(os.path.dirname(__file__), "output", "report.txt")
    parser.add_argument("--tables-dir", default=default_tables_dir)
    parser.add_argument("--plots-dir", default=default_plots_dir)
    parser.add_argument("--output", default=default_report_path)
    args = parser.parse_args()

    lines = ["OPTICAL FIBRE MORSE EXPERIMENT -- SUMMARY REPORT", "=" * 48]

    for label, display_name in CONDITIONS:
        per_trial = load(args.tables_dir, "per_trial", label)
        per_loop = load(args.tables_dir, "per_loop", label)
        summarize_condition(label, display_name, per_trial, per_loop, lines)

    lines.append("\n--- Files ---")
    lines.append(f"  Tables: {args.tables_dir}")
    lines.append(f"  Plots : {args.plots_dir}")

    text = "\n".join(lines) + "\n"

    os.makedirs(os.path.dirname(args.output), exist_ok=True)
    with open(args.output, "w") as f:
        f.write(text)

    print(text)
    print(f"[report_generator] wrote {args.output}")


if __name__ == "__main__":
    main()
