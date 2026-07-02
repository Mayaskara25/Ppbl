#ifndef TRIAL_DATA_H
#define TRIAL_DATA_H

#include <Arduino.h>
#include <string.h>
#include "Config.h"

/*******************************************************
 *
 *              TRIAL DATA
 *
 *  Stores the results of ONE transmission.
 *
 *******************************************************/

struct TrialData
{
    /***************************************************
     *          Trial Information
     ***************************************************/
    uint16_t trialNumber;

    unsigned long receptionTime;


    /***************************************************
     *          ADC Statistics
     ***************************************************/
    uint16_t averageADC;

    uint16_t maximumADC;

    float averageVoltage;

    float maximumVoltage;


    /***************************************************
     *          Message Statistics
     ***************************************************/
    char receivedMessage[MAX_MESSAGE_LENGTH];

    uint16_t charactersReceived;


    /***************************************************
     *          Error Statistics
     ***************************************************/
    uint16_t errors;

    float errorPercentage;


    /***************************************************
     *          Protocol Status
     ***************************************************/
    bool protocolDetected;

    bool frameValid;
};


/*******************************************************
 *
 *          INITIALIZE TRIAL
 *
 *******************************************************/

inline void initializeTrial(TrialData &trial)
{
    trial.trialNumber = 0;

    trial.receptionTime = 0;

    trial.averageADC = 0;
    trial.maximumADC = 0;

    trial.averageVoltage = 0.0f;
    trial.maximumVoltage = 0.0f;

    memset(trial.receivedMessage, 0,
           sizeof(trial.receivedMessage));

    trial.charactersReceived = 0;

    trial.errors = 0;

    trial.errorPercentage = 0.0f;

    trial.protocolDetected = false;

    trial.frameValid = false;
}


/*******************************************************
 *
 *          RESET TRIAL
 *
 *******************************************************/

inline void resetTrialData(TrialData &trial)
{
    trial.receptionTime = 0;

    trial.averageADC = 0;
    trial.maximumADC = 0;

    trial.averageVoltage = 0.0f;
    trial.maximumVoltage = 0.0f;

    memset(trial.receivedMessage, 0,
           sizeof(trial.receivedMessage));

    trial.charactersReceived = 0;

    trial.errors = 0;

    trial.errorPercentage = 0.0f;

    trial.protocolDetected = false;

    trial.frameValid = false;
}

#endif
