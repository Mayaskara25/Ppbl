#ifndef COMMON_H
#define COMMON_H

#include <Arduino.h>
#include <string.h>

#include "Config.h"
#include "MorseTable.h"

/*******************************************************
 *
 *              COMMON UTILITIES
 *
 *  Generic helpers that are not specific to Morse lookup
 *  or reporting.
 *
 *******************************************************/

/*******************************************************
 *      COUNT MORSE SYMBOLS IN A STRING
 *
 * Example:
 *
 * HELLO
 *
 * returns
 *
 * 16
 *
 *******************************************************/

inline uint16_t countSymbols(const char text[])
{
    uint16_t count = 0;

    uint16_t i = 0;

    while (text[i] != '\0')
    {
        const char *code = getMorseCode(text[i]);

        if (code != nullptr)
        {
            while (*code)
            {
                count++;
                code++;
            }
        }

        i++;
    }

    return count;
}

/*******************************************************
 *      COUNT CHARACTERS (EXCLUDING SPACES)
 *******************************************************/

inline uint16_t countCharacters(const char text[])
{
    uint16_t count = 0;

    uint16_t i = 0;

    while (text[i] != '\0')
    {
        if (text[i] != ' ')
        {
            count++;
        }

        i++;
    }

    return count;
}

/*******************************************************
 *      ADC TO VOLTAGE
 *******************************************************/

inline float adcToVoltage(uint16_t adc)
{
    return adc * ADC_REFERENCE / ADC_RESOLUTION;
}

/*******************************************************
 *      COMPARE MESSAGES
 *
 *  Counts character mismatches between the received and
 *  expected strings, position by position. A missing or
 *  extra character (unequal lengths) counts as an error
 *  for each extra position. Case-sensitive.
 *******************************************************/

inline uint16_t compareMessages(const char received[], const char expected[])
{
    uint16_t errors = 0;

    uint16_t receivedLength = strlen(received);

    uint16_t expectedLength = strlen(expected);

    uint16_t maxLength =
        (receivedLength > expectedLength) ? receivedLength : expectedLength;

    for (uint16_t i = 0; i < maxLength; i++)
    {
        char receivedChar = (i < receivedLength) ? received[i] : '\0';

        char expectedChar = (i < expectedLength) ? expected[i] : '\0';

        if (receivedChar != expectedChar)
        {
            errors++;
        }
    }

    return errors;
}

/*******************************************************
 *      CALCULATE ERROR PERCENTAGE
 *******************************************************/

inline float calculateErrorPercentage(uint16_t errors, uint16_t expectedCharacters)
{
    if (expectedCharacters == 0)
    {
        return 0.0f;
    }

    return (errors / (float)expectedCharacters) * 100.0f;
}

#endif
