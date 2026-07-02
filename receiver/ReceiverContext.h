#ifndef RECEIVER_CONTEXT_H
#define RECEIVER_CONTEXT_H

#include <Arduino.h>

#include "Config.h"
#include "Experiment.h"
#include "TrialData.h"

/*******************************************************
 *
 *          RECEIVER STATE MACHINE
 *
 *******************************************************/

enum ReceiverState
{
    IDLE,

    WAIT_FOR_PREAMBLE,

    SYNC,

    WAIT_FOR_START,

    RECEIVE_PAYLOAD,

    WAIT_FOR_END,

    VERIFY_MESSAGE,

    CALCULATE_STATISTICS,

    PRINT_REPORT,

    PRINT_CSV
};


/*******************************************************
 *
 *          RECEIVER CONTEXT
 *
 *******************************************************/

struct ReceiverContext
{
    /***************************************************
     *          STATE MACHINE
     ***************************************************/
    ReceiverState state;

    /***************************************************
     *          EXPERIMENT
     ***************************************************/
    Experiment experiment;

    /***************************************************
     *          CURRENT TRIAL
     ***************************************************/
    TrialData trial;

    /***************************************************
     *          ADC
     ***************************************************/
    uint16_t currentADC;

    uint16_t maximumADC;

    unsigned long adcSum;

    uint16_t adcSamples;

    bool currentLightState;

    bool previousLightState;

    /***************************************************
     *          TIMING
     ***************************************************/
    unsigned long pulseStart;

    unsigned long pulseEnd;

    unsigned long pulseWidth;

    unsigned long messageStart;

    unsigned long messageEnd;

    /***************************************************
     *          MORSE BUFFER
     ***************************************************/
    char currentSymbol[MAX_SYMBOL_LENGTH];

    uint8_t symbolIndex;

    /***************************************************
     *          WORD BUFFER
     ***************************************************/
    char currentWord[16];

    uint8_t wordIndex;

    /***************************************************
     *          MESSAGE BUFFER
     ***************************************************/
    char receivedMessage[MAX_MESSAGE_LENGTH];

    uint8_t messageIndex;

    /***************************************************
     *          PROTOCOL FLAGS
     ***************************************************/
    bool preambleDetected;

    bool startFrameDetected;

    bool endFrameDetected;

    bool protocolValid;

    /***************************************************
     *          RECEIVER STATUS
     ***************************************************/
    bool messageComplete;

    bool statisticsReady;
};


/*******************************************************
 *
 *      INITIALIZATION
 *
 *******************************************************/

void initializeReceiver(ReceiverContext &ctx);

void resetReceiver(ReceiverContext &ctx);

void resetTrial(ReceiverContext &ctx);


/*******************************************************
 *
 *      ADC
 *
 *******************************************************/

void sampleADC(ReceiverContext &ctx);

bool detectLight(ReceiverContext &ctx);


/*******************************************************
 *
 *      MORSE DECODER
 *
 *******************************************************/

void appendSymbol(ReceiverContext &ctx, char symbol);

void clearCurrentSymbol(ReceiverContext &ctx);

char decodeCurrentSymbol(ReceiverContext &ctx);

void appendCharacter(ReceiverContext &ctx, char c);


/*******************************************************
 *
 *      PROTOCOL
 *
 *******************************************************/

bool detectPreamble(ReceiverContext &ctx);

bool detectStartFrame(ReceiverContext &ctx);

bool detectEndFrame(ReceiverContext &ctx);


/*******************************************************
 *
 *      STATE FUNCTIONS
 *
 *******************************************************/

void stateIdle(ReceiverContext &ctx);

void stateWaitForPreamble(ReceiverContext &ctx);

void stateSync(ReceiverContext &ctx);

void stateWaitForStart(ReceiverContext &ctx);

void stateReceivePayload(ReceiverContext &ctx);

void stateWaitForEnd(ReceiverContext &ctx);

void stateVerifyMessage(ReceiverContext &ctx);

void stateCalculateStatistics(ReceiverContext &ctx);

void statePrintReport(ReceiverContext &ctx);

void statePrintCSV(ReceiverContext &ctx);


/*******************************************************
 *
 *      MAIN FSM
 *
 *******************************************************/

void updateReceiver(ReceiverContext &ctx);

#endif
