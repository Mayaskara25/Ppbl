#!/usr/bin/env python3
"""
Sanity-checks a data1.csv / data2.csv produced by serial_logger.py:
header shape, per-row field count, numeric ranges, and corrupted rows.

Duplicate trial numbers are common and expected across independently
appended experiment sessions (the receiver resets trialNumber to 1
every boot -- see PYTHON_SCRIPTS_PLAN.txt's "Multi-run workflow").
Only a duplicate between ADJACENT rows -- which would mean the same
session emitted the same trial twice -- is treated as suspicious, and
even that is a warning, not a failure. Only structurally corrupted
rows (wrong field count, unparsable numeric field) cause a non-zero
exit.
"""

import argparse
import csv
import sys

from schema import CSV_COLUMNS, COLUMN_KINDS, VALID_FIBRE_LENGTHS, VALID_LOOPS_RANGE


def check_value(column, raw_value):
    """Returns an error string, or None if the value is fine."""
    kind = COLUMN_KINDS[column]

    try:
        if kind == "int":
            value = int(raw_value)
        elif kind == "float":
            value = float(raw_value)
        elif kind == "bool01":
            value = int(raw_value)
            if value not in (0, 1):
                return f"{column}={raw_value!r} is not 0 or 1"
            return None
    except ValueError:
        return f"{column}={raw_value!r} is not a valid {kind}"

    if column == "loops":
        low, high = VALID_LOOPS_RANGE
        if not (low <= value <= high):
            return f"loops={value} outside expected range {low}-{high}"

    if column == "fibreLength":
        if not any(abs(value - known) <= 0.05 for known in VALID_FIBRE_LENGTHS):
            return f"fibreLength={value} is not one of {VALID_FIBRE_LENGTHS}"

    return None


def validate(path):
    errors = []
    warnings = []

    with open(path, newline="") as f:
        reader = csv.reader(f)

        try:
            header = next(reader)
        except StopIteration:
            return ["file is empty (no header row)"], []

        if header != CSV_COLUMNS:
            errors.append(f"header mismatch: expected {CSV_COLUMNS}, got {header}")

        previous_key = None
        row_number = 1  # header was row 1

        for fields in reader:
            row_number += 1

            if len(fields) != len(CSV_COLUMNS):
                errors.append(f"row {row_number}: expected {len(CSV_COLUMNS)} fields, got {len(fields)}")
                continue

            row = dict(zip(CSV_COLUMNS, fields))
            row_ok = True

            for column, raw_value in row.items():
                problem = check_value(column, raw_value)
                if problem:
                    errors.append(f"row {row_number}: {problem}")
                    row_ok = False

            if not row_ok:
                continue

            key = (row["loops"], row["trialNumber"])
            if key == previous_key:
                warnings.append(
                    f"row {row_number}: (loops={row['loops']}, trialNumber={row['trialNumber']}) "
                    f"repeats the previous row -- normal if this is a re-run, worth a second look if not"
                )
            previous_key = key

    return errors, warnings


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv_path")
    args = parser.parse_args()

    errors, warnings = validate(args.csv_path)

    for warning in warnings:
        print(f"[validate_csv] WARNING: {warning}")

    for error in errors:
        print(f"[validate_csv] ERROR: {error}", file=sys.stderr)

    if errors:
        print(f"[validate_csv] {len(errors)} error(s), {len(warnings)} warning(s) -- FAILED", file=sys.stderr)
        sys.exit(1)

    print(f"[validate_csv] OK -- {len(warnings)} warning(s)")


if __name__ == "__main__":
    main()
