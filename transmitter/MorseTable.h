#ifndef MORSE_TABLE_H
#define MORSE_TABLE_H

/*******************************************************
 *
 *              MORSE LOOKUP TABLE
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
 *******************************************************/

const char* getMorseCode(char letter)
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

uint16_t countSymbols(const char text[])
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

uint16_t countCharacters(const char text[])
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

#endif
