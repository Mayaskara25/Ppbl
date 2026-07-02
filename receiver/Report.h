#ifndef REPORT_H
#define REPORT_H

#include <Arduino.h>

#include "Common.h"
#include "ReceiverContext.h"

/*******************************************************
 *
 *              REPORT OUTPUT
 *
 *  Formats and prints trial results. Does not decode
 *  signals, ask for input, or perform state transitions.
 *
 *******************************************************/

/*******************************************************
 *          PRINT TRIAL REPORT
 *******************************************************/

inline void printTrialReport(const ReceiverContext &ctx)
{
    const TrialData &trial = ctx.trial;
    const Experiment &exp = ctx.experiment;

    Serial.println();
    Serial.println(F("========================================"));
    Serial.println(F(" TRIAL REPORT"));
    Serial.println(F("========================================"));

    Serial.print(F("Experiment ID       : "));
    Serial.println(exp.experimentID);

    Serial.print(F("Trial Number        : "));
    Serial.println(trial.trialNumber);

    Serial.print(F("Fibre Length        : "));
    Serial.print(exp.fibreLength);
    Serial.println(F(" m"));

    Serial.print(F("Number of Loops     : "));
    Serial.println(exp.loops);

    Serial.print(F("Expected Payload    : "));
    Serial.println(exp.expectedMessage);

    Serial.print(F("Received Payload    : "));
    Serial.println(trial.receivedMessage);

    Serial.print(F("Average ADC         : "));
    Serial.println(trial.averageADC);

    Serial.print(F("Maximum ADC         : "));
    Serial.println(trial.maximumADC);

    Serial.print(F("Average Voltage     : "));
    Serial.print(trial.averageVoltage, 2);
    Serial.println(F(" V"));

    Serial.print(F("Maximum Voltage     : "));
    Serial.print(trial.maximumVoltage, 2);
    Serial.println(F(" V"));

    Serial.print(F("Characters Received : "));
    Serial.println(trial.charactersReceived);

    Serial.print(F("Errors              : "));
    Serial.println(trial.errors);

    Serial.print(F("Error Percentage    : "));
    Serial.print(trial.errorPercentage, 2);
    Serial.println(F(" %"));

    Serial.print(F("Protocol Detected   : "));
    Serial.println(trial.protocolDetected ? F("YES") : F("NO"));

    Serial.print(F("Frame Valid         : "));
    Serial.println(trial.frameValid ? F("YES") : F("NO"));

    Serial.print(F("Reception Time      : "));
    Serial.print(trial.receptionTime);
    Serial.println(F(" ms"));

    Serial.println(F("----------------------------------------"));
    Serial.println();
}

/*******************************************************
 *          PRINT CSV LINE
 *
 *  Column order (must stay stable):
 *  CSV,trialNumber,fibreLength,loops,receptionTime,
 *  averageADC,maximumADC,averageVoltage,maximumVoltage,
 *  charactersReceived,errors,errorPercentage,
 *  protocolDetected,frameValid
 *******************************************************/

inline void printCSV(const ReceiverContext &ctx)
{
    const TrialData &trial = ctx.trial;
    const Experiment &exp = ctx.experiment;

    Serial.print(F("CSV,"));
    Serial.print(trial.trialNumber);
    Serial.print(F(","));
    Serial.print(exp.fibreLength);
    Serial.print(F(","));
    Serial.print(exp.loops);
    Serial.print(F(","));
    Serial.print(trial.receptionTime);
    Serial.print(F(","));
    Serial.print(trial.averageADC);
    Serial.print(F(","));
    Serial.print(trial.maximumADC);
    Serial.print(F(","));
    Serial.print(trial.averageVoltage, 2);
    Serial.print(F(","));
    Serial.print(trial.maximumVoltage, 2);
    Serial.print(F(","));
    Serial.print(trial.charactersReceived);
    Serial.print(F(","));
    Serial.print(trial.errors);
    Serial.print(F(","));
    Serial.print(trial.errorPercentage, 2);
    Serial.print(F(","));
    Serial.print(trial.protocolDetected ? 1 : 0);
    Serial.print(F(","));
    Serial.println(trial.frameValid ? 1 : 0);
}

#endif
