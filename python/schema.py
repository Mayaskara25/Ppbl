"""
Shared CSV schema for the receiver's "CSV," serial lines.

Single source of truth for the column list/order/types so
serial_logger.py, validate_csv.py and analysis.py can't drift
out of sync with each other. Must stay in the same order as
receiver/Report.h's printCSV().
"""

CSV_PREFIX = "CSV,"

CSV_COLUMNS = [
    "trialNumber",
    "fibreLength",
    "loops",
    "receptionTime",
    "averageADC",
    "maximumADC",
    "averageVoltage",
    "maximumVoltage",
    "charactersReceived",
    "errors",
    "errorPercentage",
    "protocolDetected",
    "frameValid",
]

# int / float / bool01 -- used by validate_csv.py to sanity-check field types.
COLUMN_KINDS = {
    "trialNumber": "int",
    "fibreLength": "float",
    "loops": "int",
    "receptionTime": "int",
    "averageADC": "int",
    "maximumADC": "int",
    "averageVoltage": "float",
    "maximumVoltage": "float",
    "charactersReceived": "int",
    "errors": "int",
    "errorPercentage": "float",
    "protocolDetected": "bool01",
    "frameValid": "bool01",
}

VALID_FIBRE_LENGTHS = (1.0, 3.0)
VALID_LOOPS_RANGE = (0, 10)

FIBRE_LENGTH_TO_FILENAME = {
    1.0: "data1.csv",
    3.0: "data2.csv",
}


def route_filename_for_fibre_length(fibre_length, tolerance=0.05):
    """Map a parsed fibreLength value to its data file name, or None if
    it doesn't match either known condition within tolerance."""
    for known_length, filename in FIBRE_LENGTH_TO_FILENAME.items():
        if abs(fibre_length - known_length) <= tolerance:
            return filename
    return None
