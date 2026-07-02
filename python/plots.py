#!/usr/bin/env python3
"""
Reads analysis.py's per-loop-count summary tables for both fibre
conditions and generates one PNG per metric, with 1 m and 3 m
overlaid as two labeled lines -- that overlay doubles as the "1m vs
3m comparison", so there's one file per metric, not two.

Light/white background: these are meant to be pasted into a printed
lab report, unlike the on-screen dark-mode flowchart.html.
"""

import argparse
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

METRICS = [
    ("maximumADC", "Maximum ADC vs Loops", "Maximum ADC (0-1023)", "max_adc_vs_loops.png"),
    ("averageADC", "Average ADC vs Loops", "Average ADC (0-1023)", "avg_adc_vs_loops.png"),
    ("maximumVoltage", "Maximum Voltage vs Loops", "Maximum Voltage (V)", "max_voltage_vs_loops.png"),
    ("averageVoltage", "Average Voltage vs Loops", "Average Voltage (V)", "avg_voltage_vs_loops.png"),
    ("errorPercentage", "Error % vs Loops", "Error Percentage (%)", "error_pct_vs_loops.png"),
    ("averageReceptionTime", "Reception Time vs Loops", "Average Reception Time (ms)", "reception_time_vs_loops.png"),
    ("attenuation_dB", "Attenuation vs Loops", "Attenuation (dB, relative to loops=0)", "attenuation_db_vs_loops.png"),
]

CONDITIONS = [
    ("1m", "1 m fibre"),
    ("3m", "3 m fibre"),
]


def load_condition_table(tables_dir, label):
    path = os.path.join(tables_dir, f"per_loop_{label}.csv")
    if not os.path.exists(path):
        return None
    return pd.read_csv(path)


def make_plot(column, title, ylabel, filename, tables, out_dir):
    fig, ax = plt.subplots(figsize=(7, 5))

    any_data = False
    for label, display_name in CONDITIONS:
        table = tables.get(label)
        if table is None or column not in table.columns:
            continue
        if table[column].isna().all():
            continue
        any_data = True
        ax.plot(table["loops"], table[column], marker="o", label=display_name)

    if not any_data:
        plt.close(fig)
        return None

    ax.set_title(title)
    ax.set_xlabel("Number of Loops")
    ax.set_ylabel(ylabel)
    ax.legend()
    ax.grid(True, linewidth=0.5, alpha=0.5)
    fig.tight_layout()

    out_path = os.path.join(out_dir, filename)
    fig.savefig(out_path, dpi=150)
    plt.close(fig)
    return out_path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    default_tables_dir = os.path.join(os.path.dirname(__file__), "output", "tables")
    default_out_dir = os.path.join(os.path.dirname(__file__), "output", "plots")
    parser.add_argument("--tables-dir", default=default_tables_dir)
    parser.add_argument("--output-dir", default=default_out_dir)
    args = parser.parse_args()

    os.makedirs(args.output_dir, exist_ok=True)

    tables = {label: load_condition_table(args.tables_dir, label) for label, _ in CONDITIONS}

    if all(table is None for table in tables.values()):
        print("[plots] no per-loop tables found -- run analysis.py first")
        return

    for column, title, ylabel, filename in METRICS:
        out_path = make_plot(column, title, ylabel, filename, tables, args.output_dir)
        if out_path:
            print(f"[plots] wrote {out_path}")
        else:
            print(f"[plots] skipped {filename}: no data for '{column}'")


if __name__ == "__main__":
    main()
