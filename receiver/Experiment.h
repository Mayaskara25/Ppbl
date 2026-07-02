#ifndef EXPERIMENT_H
#define EXPERIMENT_H

#include <Arduino.h>

#include "Config.h"
#include "Common.h"

/*******************************************************
 *
 *          EXPERIMENT CONFIGURATION
 *
 *  Stores information that remains constant for
 *  an entire experimental run.
 *
 *******************************************************/

struct Experiment
{
    /***************************************************
     *          Metadata
     ***************************************************/
    uint16_t experimentID;

    char experimentName[MAX_EXPERIMENT_NAME];

    /***************************************************
     *          Optical Fibre
     ***************************************************/
    float fibreLength;

    uint8_t loops;

    /***************************************************
     *          Expected Transmission
     ***************************************************/
    const char *expectedMessage;

    uint16_t expectedCharacters;

    uint16_t expectedSymbols;

    /***************************************************
     *          Morse Timing
     ***************************************************/
    uint16_t dotTime;

    uint16_t dashTime;

    /***************************************************
     *          Trial Information
     ***************************************************/
    uint16_t totalTrials;

    uint16_t completedTrials;
};


/*******************************************************
 *
 *      INITIALIZE EXPERIMENT
 *
 *******************************************************/

inline void initializeExperiment(Experiment &exp)
{
    exp.experimentID = 1;

    strcpy(exp.experimentName,
           PROJECT_NAME);

    exp.fibreLength = 0.0;

    exp.loops = 0;

    exp.expectedMessage = EXPECTED_PAYLOAD;

    exp.expectedCharacters =
        countCharacters(EXPECTED_PAYLOAD);

    exp.expectedSymbols =
        countSymbols(EXPECTED_PAYLOAD);

    exp.dotTime = DOT_TIME;

    exp.dashTime = DASH_TIME;

    exp.totalTrials = TOTAL_TRIALS;

    exp.completedTrials = 0;
}


/*******************************************************
 *
 *      CONFIGURE EXPERIMENT
 *
 *******************************************************/

inline void configureExperiment(Experiment &exp)
{
    Serial.println();
    Serial.println(F("========================================"));
    Serial.println(F(" Experiment Configuration"));
    Serial.println(F("========================================"));

    /**************** Fibre Length ****************/

    while (true)
    {
        Serial.println();
        Serial.print(F("Enter Fibre Length (1 or 3 m): "));

        while (!Serial.available());

        float length = Serial.parseFloat();

        while (Serial.available())
            Serial.read();

        if (length == 1.0 || length == 3.0)
        {
            exp.fibreLength = length;
            break;
        }

        Serial.println(F("Invalid Input."));
    }

    /**************** Number of Loops ****************/

    while (true)
    {
        Serial.println();
        Serial.print(F("Enter Number of Loops (0-10): "));

        while (!Serial.available());

        int loops = Serial.parseInt();

        while (Serial.available())
            Serial.read();

        if (loops >= 0 && loops <= 10)
        {
            exp.loops = loops;
            break;
        }

        Serial.println(F("Invalid Input."));
    }

    Serial.println();
    Serial.println(F("Experiment Configuration Saved."));
}


/*******************************************************
 *
 *      PRINT CONFIGURATION
 *
 *******************************************************/

inline void printExperiment(const Experiment &exp)
{
    Serial.println();
    Serial.println(F("========================================"));
    Serial.println(F(" CURRENT EXPERIMENT"));
    Serial.println(F("========================================"));

    Serial.print(F("Experiment ID      : "));
    Serial.println(exp.experimentID);

    Serial.print(F("Experiment Name    : "));
    Serial.println(exp.experimentName);

    Serial.print(F("Fibre Length       : "));
    Serial.print(exp.fibreLength);
    Serial.println(F(" m"));

    Serial.print(F("Number of Loops    : "));
    Serial.println(exp.loops);

    Serial.print(F("Expected Message   : "));
    Serial.println(exp.expectedMessage);

    Serial.print(F("Expected Characters: "));
    Serial.println(exp.expectedCharacters);

    Serial.print(F("Expected Symbols   : "));
    Serial.println(exp.expectedSymbols);

    Serial.print(F("Dot Time           : "));
    Serial.print(exp.dotTime);
    Serial.println(F(" ms"));

    Serial.print(F("Dash Time          : "));
    Serial.print(exp.dashTime);
    Serial.println(F(" ms"));

    Serial.println(F("----------------------------------------"));
    Serial.println(F("Waiting for Transmission..."));
    Serial.println();
}


/*******************************************************
 *
 *      TRIAL COUNTER
 *
 *******************************************************/

inline void nextTrial(Experiment &exp)
{
    exp.completedTrials++;
}

#endif
