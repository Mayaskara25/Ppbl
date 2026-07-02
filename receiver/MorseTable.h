#ifndef MORSE_TABLE_H
#define MORSE_TABLE_H

#include <Arduino.h>
#include <string.h>

#include "Config.h"

/*******************************************************
 *
 *              MORSE LOOKUP TABLE
 *
 *  Morse mapping and encode/decode helpers only.
 *
 *******************************************************/

struct MorseEntry
{
    char letter;
    const char *code;
};

/*******************************************************
 *              MORSE TABLE
 *******************************************************/

const MorseEntry morseTable[] =
{
    {'A', ".-"},
    {'B', "-..."},
    {'C', "-.-."},
    {'D', "-.."},
    {'E', "."},
    {'F', "..-."},
    {'G', "--."},
    {'H', "...."},
    {'I', ".."},
    {'J', ".---"},
    {'K', "-.-"},
    {'L', ".-.."},
    {'M', "--"},
    {'N', "-."},
    {'O', "---"},
    {'P', ".--."},
    {'Q', "--.-"},
    {'R', ".-."},
    {'S', "..."},
    {'T', "-"},
    {'U', "..-"},
    {'V', "...-"},
    {'W', ".--"},
    {'X', "-..-"},
    {'Y', "-.--"},
    {'Z', "--.."},

    {'0', "-----"},
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."}
};

const uint8_t TABLE_SIZE =
sizeof(morseTable) / sizeof(morseTable[0]);

/*******************************************************
 *          GET MORSE CODE
 *
 *  Letter -> Morse code lookup.
 *******************************************************/

inline const char* getMorseCode(char letter)
{
    letter = toupper(letter);

    for (uint8_t i = 0; i < TABLE_SIZE; i++)
    {
        if (morseTable[i].letter == letter)
        {
            return morseTable[i].code;
        }
    }

    return nullptr;
}

/*******************************************************
 *          DECODE MORSE CODE
 *
 *  Morse code -> letter lookup (reverse of getMorseCode).
 *  Returns '?' for an unrecognized symbol so the receiver
 *  never crashes on a garbled pulse train.
 *******************************************************/

inline char decodeMorseCode(const char symbol[])
{
    for (uint8_t i = 0; i < TABLE_SIZE; i++)
    {
        if (strcmp(morseTable[i].code, symbol) == 0)
        {
            return morseTable[i].letter;
        }
    }

    return '?';
}

#endif
