#!/usr/bin/env python3
"""
Reads the receiver's serial output, echoes every line to the console
(so this doubles as a live monitor), and appends only the "CSV," lines
to data1.csv / data2.csv -- auto-routed by each row's own fibreLength
field rather than a manual flag, since the row is self-describing.
"""

import argparse
import csv
import os
import sys

from schema import CSV_COLUMNS, CSV_PREFIX, route_filename_for_fibre_length


def parse_args():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True, help="Serial port, e.g. /dev/ttyACM0 or COM3")
    parser.add_argument("--baud", type=int, default=115200, help="Must match receiver/Config.h BAUD_RATE")
    parser.add_argument("--data-dir", default=os.path.join(os.path.dirname(__file__), "data"))
    return parser.parse_args()


def ensure_header(path):
    is_new = not os.path.exists(path)
    if is_new:
        with open(path, "w", newline="") as f:
            csv.writer(f).writerow(CSV_COLUMNS)
    return is_new


def handle_csv_line(line, data_dir):
    fields = line[len(CSV_PREFIX):].split(",")

    if len(fields) != len(CSV_COLUMNS):
        print(f"[serial_logger] skipping malformed CSV line "
              f"(expected {len(CSV_COLUMNS)} fields, got {len(fields)}): {line}", file=sys.stderr)
        return

    try:
        fibre_length = float(fields[CSV_COLUMNS.index("fibreLength")])
    except ValueError:
        print(f"[serial_logger] skipping CSV line with unparsable fibreLength: {line}", file=sys.stderr)
        return

    filename = route_filename_for_fibre_length(fibre_length)
    if filename is None:
        print(f"[serial_logger] skipping CSV line with unrecognized fibreLength "
              f"{fibre_length}: {line}", file=sys.stderr)
        return

    path = os.path.join(data_dir, filename)
    ensure_header(path)

    with open(path, "a", newline="") as f:
        csv.writer(f).writerow(fields)

    print(f"[serial_logger] -> {filename}: {line}")


def run(port, baud, data_dir):
    import serial  # pyserial; imported lazily so --help works without it installed

    os.makedirs(data_dir, exist_ok=True)

    with serial.Serial(port, baud, timeout=1) as ser:
        print(f"[serial_logger] listening on {port} @ {baud} baud, writing into {data_dir}")
        while True:
            raw = ser.readline()
            if not raw:
                continue

            line = raw.decode("utf-8", errors="replace").strip()
            if not line:
                continue

            print(line)

            if line.startswith(CSV_PREFIX):
                handle_csv_line(line, data_dir)


def main():
    args = parse_args()
    try:
        run(args.port, args.baud, args.data_dir)
    except KeyboardInterrupt:
        print("\n[serial_logger] stopped.")


if __name__ == "__main__":
    main()
