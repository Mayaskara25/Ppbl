#ifndef CONFIG_H
#define CONFIG_H

/*******************************************************
 *
 *  Optical Fibre Morse Communication System
 *  ----------------------------------------
 *  Configuration File
 *
 *  All user-editable parameters are kept here.
 *
 *******************************************************/


/*******************************************************
 *                  HARDWARE
 *******************************************************/

// LED output pin
const uint8_t LED_PIN = 8;

// Serial baud rate
const unsigned long BAUD_RATE = 115200;


/*******************************************************
 *              MORSE TIMING (milliseconds)
 *******************************************************/

// Morse timing unit
const uint16_t DOT_TIME = 100;

// Dash = 3 × Dot
const uint16_t DASH_TIME = 300;

// Gap between symbols of the same character
const uint16_t SYMBOL_GAP = 100;

// Gap between two letters
const uint16_t LETTER_GAP = 300;

// Gap between two words
const uint16_t WORD_GAP = 700;

// Delay before starting the next trial
const uint16_t TRIAL_DELAY = 5000;


/*******************************************************
 *          COMMUNICATION PROTOCOL
 *******************************************************/

// Enable protocol framing
const bool ENABLE_PROTOCOL = true;

// Synchronization preamble
const char PREAMBLE[] = "VVVVV";

// Indicates start of payload
const char START_FRAME[] = "START";

// Actual message to be transmitted
const char PAYLOAD[] = "OPTICAL FIBRE";

// Indicates end of payload
const char END_FRAME[] = "END";


/*******************************************************
 *          EXPERIMENT SETTINGS
 *******************************************************/

// Number of trials
// (0 = infinite)
const uint16_t TOTAL_TRIALS = 0;

// Print transmitter report after every transmission
const bool PRINT_REPORT = true;


/*******************************************************
 *          CSV LOGGING
 *******************************************************/

// Future-proofing.
// Receiver will use this more extensively.
const bool ENABLE_CSV_OUTPUT = true;


/*******************************************************
 *      EXPERIMENT INFORMATION
 *******************************************************/

const char PROJECT_NAME[] =
"Optical Fibre Morse Communication";

const char AUTHOR_NAME[] =
"Evan";

const char VERSION[] =
"1.0";


#endif
