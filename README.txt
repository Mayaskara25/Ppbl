================================================================
 OPTICAL FIBRE MORSE COMMUNICATION PROJECT
 README
================================================================

--------------------------------
1. PROJECT OVERVIEW
--------------------------------
This is a two-Arduino optical-fibre communication experiment.

A transmitter Arduino encodes a fixed text message into Morse
code and sends it as light pulses from an LED into an optical
fibre. A receiver Arduino picks up the light with a photodiode,
decodes the Morse pulses back into text, checks it against the
expected message, and logs measurement data (ADC / voltage /
errors) for each trial. The experiment is run once with a 1 m
fibre and once with a 3 m fibre (optionally coiled into loops)
so the two conditions can be compared afterwards.

--------------------------------
2. HARDWARE REQUIRED
--------------------------------
  - 2x Arduino Uno (one "transmitter", one "receiver")
  - 1x LED
  - 1x current-limiting resistor (for the LED)
  - 1x photodiode
  - Optical fibre: a 1 metre length and a 3 metre length
  - Breadboard and jumper wires
  - USB cables to program/power both boards

--------------------------------
3. WIRING
--------------------------------
Transmitter board:
  - LED anode -> resistor -> Arduino digital pin 8 (LED_PIN)
  - LED cathode -> GND
  - Couple the LED into one end of the optical fibre

Receiver board:
  - Photodiode signal output -> Arduino analog pin A0 (PHOTO_PIN)
  - Aim the other end of the optical fibre at the photodiode

--------------------------------
4. SOFTWARE SETUP
--------------------------------
  1. Install the Arduino IDE (or arduino-cli).
  2. Open transmitter/Transmitter.ino as its own sketch. Keep
     config.h and MorseTable.h in the same folder as the .ino
     file (the Arduino IDE requires this).
  3. Open receiver/Receiver.ino as a separate sketch. Keep all
     of the following files in the same folder as the .ino file:
       Config.h, Common.h, MorseTable.h, Experiment.h,
       TrialData.h, ReceiverContext.h, Report.h
  4. Connect the transmitter Arduino, select the correct board
     and port, and upload Transmitter.ino.
  5. Connect the receiver Arduino, select the correct board and
     port, and upload Receiver.ino.

--------------------------------
5. RUNNING AN EXPERIMENT
--------------------------------
  1. Open the Serial Monitor on the RECEIVER at 115200 baud.
  2. On boot, the receiver will ask for:
       - Fibre length: enter 1 or 3 (metres only)
       - Number of loops: enter an integer from 0 to 10
     These stay fixed for the whole run.
  3. Reset/power on the transmitter (its own Serial Monitor at
     115200 baud is optional, just for its own diagnostics).
     It repeatedly sends the framed message:
         VVVVV START OPTICAL FIBRE END
     with a 5 second pause between transmissions.
  4. For each transmission received, the receiver prints:
       a) A human-readable trial report (trial number, received
          message, ADC/voltage stats, errors, error percentage,
          protocol/frame validity, reception time).
       b) One line starting with "CSV," containing the same
          data in a fixed, machine-readable column order:

          CSV,trialNumber,fibreLength,loops,receptionTime,
          averageADC,maximumADC,averageVoltage,maximumVoltage,
          charactersReceived,errors,errorPercentage,
          protocolDetected,frameValid

  5. To build a dataset for analysis, either:
       a) run python/serial_logger.py (see section 6 below) to
          capture "CSV," lines straight into data1.csv/data2.csv
          automatically as you run trials, or
       b) copy the "CSV," lines out of the Serial Monitor by hand
          into a CSV file with the column header above as its
          first row.
     Remember: "vs loops" data needs one receiver run per loop
     count (0, 1, 2, ... 10), each appended to the same file —
     the loop count is fixed for a whole run, not per-trial.

--------------------------------
6. PYTHON ANALYSIS
--------------------------------
Once you have data1.csv / data2.csv, the python/ folder turns them
into lab-notebook tables and graphs. See out.txt (project root) for
a preview of exactly what the generated tables look like.

--- 6.1 Install Python ---
You need Python 3.9+ on the machine you'll run these scripts on
(does not have to be the same machine running the Arduino IDE).
Check with:
    python3 --version
If that fails, install Python 3 from https://www.python.org/ (or
your OS package manager, e.g. "sudo apt install python3" on Debian/
Ubuntu) first.

--- 6.2 Create a virtual environment and install dependencies ---
All required packages (pyserial, pandas, matplotlib) are listed in
python/requirements.txt. Don't install them into your system Python
directly -- use a virtual environment.

  Option A -- uv (recommended, what this project was built/tested with):
      1. Install uv if you don't have it:
             curl -LsSf https://astral.sh/uv/install.sh | sh
         (see https://docs.astral.sh/uv/ for Windows/other install methods)
      2. From the project root:
             cd python
             uv venv
             uv pip install -r requirements.txt

  Option B -- plain venv + pip (if you don't want to install uv):
             cd python
             python3 -m venv .venv
             source .venv/bin/activate      (Windows: .venv\Scripts\activate)
             pip install -r requirements.txt
         On Debian/Ubuntu, "python3 -m venv" can fail with
         "ensurepip is not available" if the venv module isn't
         installed -- fix with:
             sudo apt install python3-venv
         then retry the "python3 -m venv .venv" command above.

Either way this creates python/.venv/ containing an isolated Python
with the three packages installed. It's git-ignored on purpose --
recreate it any time with the commands above, don't commit it.

--- 6.3 Running the scripts ---
You can either activate the venv once per terminal session
("source .venv/bin/activate", then just run "python script.py"), or
call the venv's Python directly without activating, e.g.
".venv/bin/python script.py" (".venv\Scripts\python.exe script.py"
on Windows). Examples below use the "activated" form for brevity;
all commands are run from inside the python/ directory unless noted.

  1. serial_logger.py -- capture trials as you run them
         python serial_logger.py --port /dev/ttyACM0
     (Windows: something like --port COM3. Find your port in the
     Arduino IDE's Tools > Port menu, or "ls /dev/tty*" on Linux/Mac
     before and after plugging in the receiver to spot the new one.)

     This live-echoes everything the receiver prints to your
     terminal (so it doubles as a Serial Monitor) and appends every
     "CSV," line into data/data1.csv or data/data2.csv, chosen
     automatically from that row's own fibreLength value -- you
     don't need to tell it which file to use.

     Run this once per loop-count setting (per section 5, step 2 --
     the receiver only asks for the loop count at boot): reset the
     receiver, answer its fibre-length/loops prompts, let a few
     trials log, then Ctrl+C, change the loop count, and repeat. It
     always appends, never overwrites, so data collects across runs.

     If you'd rather not use this script, you can instead copy
     "CSV," lines out of the Serial Monitor by hand into data1.csv /
     data2.csv yourself -- just put the 13-column header from
     section 5 as the first line of each file.

  2. validate_csv.py -- sanity-check what you've collected
         python validate_csv.py data/data1.csv
         python validate_csv.py data/data2.csv
     Checks column counts and value ranges. Warns (doesn't fail) on
     repeated trial numbers from separate sessions -- that's normal,
     since the receiver resets trialNumber to 1 every boot.

  3. analysis.py -- build the tables
         python analysis.py
     Reads data/data1.csv and data/data2.csv (skips whichever one
     doesn't exist yet) and writes, under output/tables/:
       - per_trial_1m.txt / .csv, per_trial_3m.txt / .csv
             Every individual reading, sorted by loop count then
             trial number -- the "write this down" table.
       - per_loop_1m.txt / .csv, per_loop_3m.txt / .csv
             One row per loop count -- the averages/peaks you'd
             actually plot by hand -- plus a computed optical
             attenuation column (dB, relative to the loops=0
             baseline of that same fibre length).
     The .txt files are plain aligned text, easy to copy by hand;
     the .csv files feed plots.py. NOTE: averageADC/averageVoltage
     are averaged over the whole trial including LED-off time, so
     they read low -- maximumADC/maximumVoltage is the physically
     meaningful peak signal; lead with those when graphing by hand.

  4. plots.py -- build the graphs
         python plots.py
     Reads analysis.py's per-loop tables and writes 7 PNGs under
     output/plots/, each overlaying 1 m vs 3 m as two lines: max ADC,
     avg ADC, max voltage, avg voltage, error %, reception time, and
     attenuation (dB) -- all vs loop count.

  5. report_generator.py -- build the written summary
         python report_generator.py
     Writes output/report.txt: trials, peak signal, mean error %,
     best/worst trial, and attenuation at the highest loop count
     tested, per fibre length.

  Re-run any of steps 2-5 any time you log more data with
  serial_logger.py -- they always regenerate from the current
  contents of data/data1.csv and data/data2.csv.

--------------------------------
7. CALIBRATION NOTE
--------------------------------
ADC_THRESHOLD in receiver/Config.h (default 500) decides what
analog reading counts as "light on". This is not guaranteed to
be correct for your specific photodiode/lighting setup out of
the box. Before running real trials:
  - Watch the Serial output / a quick test sketch to see the ADC
    value at A0 with the LED off, and again with it on.
  - Pick a threshold roughly halfway between the two, and update
    ADC_THRESHOLD in receiver/Config.h if needed, then re-upload.

--------------------------------
8. TROUBLESHOOTING
--------------------------------
  - The transmitter and receiver must agree on timing and the
    protocol strings. DOT_TIME, DASH_TIME, SYMBOL_GAP,
    LETTER_GAP, WORD_GAP, PREAMBLE, START_FRAME, END_FRAME and
    the payload text must be identical in transmitter/config.h
    and receiver/Config.h. Don't edit one without the other.
  - If a trial never completes (e.g. the fibre is disconnected
    mid-transmission), the receiver gives up after about 10
    seconds of silence (RECEIVE_TIMEOUT_MS), reports the trial
    as invalid, and goes back to waiting for the next one rather
    than hanging indefinitely.
  - If nothing decodes at all, re-check the calibration note
    above first — a wrong ADC_THRESHOLD is the most common cause.

--------------------------------
9. FILE LAYOUT
--------------------------------
transmitter/
  Transmitter.ino   - setup()/loop(), sends the framed message
  config.h          - pins, timing, protocol strings, payload
  MorseTable.h       - Morse lookup table + encode helpers

receiver/
  Receiver.ino       - setup()/loop(), receiver state machine
  Config.h           - pins, timing, thresholds, protocol strings
  Common.h           - generic helpers (counts, ADC->voltage, etc.)
  MorseTable.h       - Morse lookup table + decode helper
  Experiment.h       - per-run settings (fibre length, loops, ...)
  TrialData.h        - per-trial results
  ReceiverContext.h  - runtime state / FSM declarations
  Report.h           - human-readable report + CSV line printing
  plan.md            - detailed implementation spec for this side

python/
  requirements.txt      - pyserial, pandas, matplotlib
  schema.py              - shared CSV column list/types
  serial_logger.py       - captures "CSV," lines into data*.csv
  validate_csv.py        - sanity-checks a data*.csv file
  analysis.py             - builds the per-trial/per-loop tables
  plots.py                - builds the 7 comparison PNGs
  report_generator.py    - writes the summary report.txt
  data/                   - data1.csv (1m) / data2.csv (3m)
  output/tables/          - generated tables (.txt and .csv)
  output/plots/           - generated PNGs
  output/report.txt       - generated summary

context.md                - overall project context and rationale
PYTHON_SCRIPTS_PLAN.txt   - detailed spec for the python/ scripts
out.txt                    - preview of what analysis.py's tables look like
