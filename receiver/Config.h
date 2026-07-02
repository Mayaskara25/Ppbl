#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

/*******************************************************
 *
 *      Optical Fibre Morse Communication
 *
 *      Receiver Configuration
 *
 *******************************************************/


/*******************************************************
 *                  PROJECT
 *******************************************************/

#define PROJECT_NAME    "Optical Fibre Morse Communication"

#define VERSION         "1.0"

#define AUTHOR          "Evan"


/*******************************************************
 *                  HARDWARE
 *******************************************************/

// Photodiode Analog Input

const uint8_t PHOTO_PIN = A0;


// Serial Baud Rate

const unsigned long BAUD_RATE = 115200;


/*******************************************************
 *              ADC CONFIGURATION
 *******************************************************/

// Number of samples used for averaging

const uint16_t ADC_SAMPLES = 100;


// Light Detection Threshold
//
// Adjust experimentally.

const uint16_t ADC_THRESHOLD = 500;


// ADC Reference Voltage

const float ADC_REFERENCE = 5.0;


// Arduino UNO ADC Resolution

const uint16_t ADC_RESOLUTION = 1023;


/*******************************************************
 *          MORSE TIMING
 *
 *  Must exactly match transmitter.
 *******************************************************/

const uint16_t DOT_TIME = 100;

const uint16_t DASH_TIME = 300;

const uint16_t SYMBOL_GAP = 100;

const uint16_t LETTER_GAP = 300;

const uint16_t WORD_GAP = 700;


/*******************************************************
 *      DECODING TOLERANCE
 *******************************************************/

// Pulse classification tolerance

const uint16_t DOT_TOLERANCE = 50;

const uint16_t DASH_TOLERANCE = 100;


/*******************************************************
 *      GAP CLASSIFICATION
 *
 *  The transmitter applies SYMBOL_GAP, LETTER_GAP and
 *  WORD_GAP as sequential delays, so the OFF-duration the
 *  receiver actually measures is their running sum, not
 *  the raw constants above.
 *
 *  - between symbols of one letter : ~SYMBOL_GAP        (~100ms)
 *  - between letters of one word   : SYMBOL_GAP+LETTER_GAP        (~400ms)
 *  - between words / protocol tokens: SYMBOL_GAP+LETTER_GAP+WORD_GAP (~1100ms)
 *******************************************************/

const uint16_t GAP_LETTER_MS = SYMBOL_GAP + LETTER_GAP;

const uint16_t GAP_WORD_MS = SYMBOL_GAP + LETTER_GAP + WORD_GAP;

// Below this OFF-duration, the same letter is still being sent.

const uint16_t SYMBOL_GAP_LIMIT = 150;

// At/above this OFF-duration, treat the gap as a word/token boundary
// rather than just a letter boundary. Midpoint of GAP_LETTER_MS and
// GAP_WORD_MS.

const uint16_t LETTER_GAP_LIMIT = 750;


/*******************************************************
 *      STALLED-TRIAL RECOVERY
 *******************************************************/

// If a trial is in progress and no light transition happens
// for this long, abandon the trial and return to IDLE instead
// of hanging forever waiting for a lost END frame.

const unsigned long RECEIVE_TIMEOUT_MS = 10000;


/*******************************************************
 *          PROTOCOL STRINGS
 *******************************************************/

const bool ENABLE_PROTOCOL = true;

const char PREAMBLE[] = "VVVVV";

const char START_FRAME[] = "START";

const char END_FRAME[] = "END";

const char EXPECTED_PAYLOAD[] =
"OPTICAL FIBRE";


/*******************************************************
 *          EXPERIMENT SETTINGS
 *******************************************************/

// Number of trials
//
// 0 = Infinite

const uint16_t TOTAL_TRIALS = 0;


// Delay after one completed trial

const uint16_t RESET_DELAY = 5000;


/*******************************************************
 *          CSV OUTPUT
 *******************************************************/

const bool ENABLE_CSV = true;


/*******************************************************
 *      RECEIVER SETTINGS
 *******************************************************/

// Maximum Morse symbols in one character

const uint8_t MAX_SYMBOL_LENGTH = 8;


// Maximum received message length

const uint8_t MAX_MESSAGE_LENGTH = 40;


// Maximum experiment name length

const uint8_t MAX_EXPERIMENT_NAME = 40;

#endif
