#include "Config.h"
#include "MorseTable.h"
#include "Common.h"
#include "Experiment.h"
#include "TrialData.h"
#include "ReceiverContext.h"
#include "Report.h"

/*******************************************************
 *  Receiver.ino
 *  Optical Fibre Morse Communication Receiver
 *
 *  Program flow and FSM execution. See Config.h for the
 *  gap-timing model this decoder relies on.
 *******************************************************/

ReceiverContext ctx;

/*******************************************************
 *
 *      INTERNAL DECODE STATE (not part of one trial's
 *      result, just bookkeeping for the payload decoder)
 *
 *******************************************************/

static uint8_t payloadSpacesSeen = 0;

// Tracks whether the letter-tier / word-tier action has already been
// taken for the OFF-period currently in progress. Both are reset on
// every falling edge (a new OFF-period starts) and are also forced
// true whenever a token match consumes the rest of the current
// silence (see checkWordToken) so that a single physical gap never
// produces two boundary actions across a state transition.
static bool letterGapHandled = false;
static bool wordGapHandled = false;


/*******************************************************
 *
 *      INTERNAL HELPERS
 *
 *******************************************************/

static uint8_t countExpectedPayloadSpaces();
static char classifyPulse(unsigned long width);
static void clearCurrentWord(ReceiverContext &ctx);
static void appendToCurrentWord(ReceiverContext &ctx, char c);
static void clearMessageBuffer(ReceiverContext &ctx);
static void abortTrial(ReceiverContext &ctx);
static void finalizeLetter(ReceiverContext &ctx);
static void checkWordToken(ReceiverContext &ctx);
static void handleGapBoundary(ReceiverContext &ctx, bool isWordGap);
static void serviceLightSignal(ReceiverContext &ctx);
static bool checkStalled(ReceiverContext &ctx);

static uint8_t countExpectedPayloadSpaces()
{
    uint8_t count = 0;

    for (const char *p = EXPECTED_PAYLOAD; *p != '\0'; p++)
    {
        if (*p == ' ')
        {
            count++;
        }
    }

    return count;
}

static char classifyPulse(unsigned long width)
{
    if (width <= (unsigned long)DOT_TIME + DOT_TOLERANCE)
    {
        return '.';
    }

    if (width + DASH_TOLERANCE >= (unsigned long)DASH_TIME)
    {
        return '-';
    }

    unsigned long dotDiff = (width > DOT_TIME) ? (width - DOT_TIME) : (DOT_TIME - width);
    unsigned long dashDiff = (width > DASH_TIME) ? (width - DASH_TIME) : (DASH_TIME - width);

    return (dotDiff <= dashDiff) ? '.' : '-';
}

static void clearCurrentWord(ReceiverContext &ctx)
{
    memset(ctx.currentWord, 0, sizeof(ctx.currentWord));
    ctx.wordIndex = 0;
}

static void appendToCurrentWord(ReceiverContext &ctx, char c)
{
    if (ctx.wordIndex >= sizeof(ctx.currentWord) - 1)
    {
        abortTrial(ctx);
        return;
    }

    ctx.currentWord[ctx.wordIndex++] = c;
    ctx.currentWord[ctx.wordIndex] = '\0';
}

static void clearMessageBuffer(ReceiverContext &ctx)
{
    memset(ctx.receivedMessage, 0, sizeof(ctx.receivedMessage));
    ctx.messageIndex = 0;
}

static void abortTrial(ReceiverContext &ctx)
{
    ctx.trial.frameValid = false;
    ctx.messageComplete = false;
    ctx.state = VERIFY_MESSAGE;
}

static void finalizeLetter(ReceiverContext &ctx)
{
    if (ctx.symbolIndex == 0)
    {
        return;
    }

    char c = decodeCurrentSymbol(ctx);

    if (ctx.state == RECEIVE_PAYLOAD)
    {
        appendCharacter(ctx, c);
    }
    else
    {
        appendToCurrentWord(ctx, c);
    }

    clearCurrentSymbol(ctx);
}

static void checkWordToken(ReceiverContext &ctx)
{
    switch (ctx.state)
    {
        case WAIT_FOR_PREAMBLE:
            if (detectPreamble(ctx))
            {
                ctx.preambleDetected = true;
                clearCurrentWord(ctx);
                ctx.state = SYNC;

                // The silence that just triggered this match is a
                // word-gap (preamble -> START); do not let its later
                // word-tier crossing re-fire in the new state.
                letterGapHandled = true;
                wordGapHandled = true;
            }
            break;

        case WAIT_FOR_START:
            if (detectStartFrame(ctx))
            {
                ctx.startFrameDetected = true;
                clearCurrentWord(ctx);
                clearMessageBuffer(ctx);
                payloadSpacesSeen = 0;
                ctx.messageStart = millis();
                ctx.state = RECEIVE_PAYLOAD;

                // Same silence is a word-gap (START -> payload); without
                // this, its word-tier crossing would fire again inside
                // RECEIVE_PAYLOAD and insert a spurious leading space.
                letterGapHandled = true;
                wordGapHandled = true;
            }
            break;

        case WAIT_FOR_END:
            if (detectEndFrame(ctx))
            {
                ctx.endFrameDetected = true;
                ctx.protocolValid =
                    ctx.preambleDetected && ctx.startFrameDetected && ctx.endFrameDetected;
                ctx.messageComplete = true;
                clearCurrentWord(ctx);
                ctx.state = VERIFY_MESSAGE;

                letterGapHandled = true;
                wordGapHandled = true;
            }
            break;

        default:
            break;
    }
}

static void handleGapBoundary(ReceiverContext &ctx, bool isWordGap)
{
    finalizeLetter(ctx);

    if (ctx.state == RECEIVE_PAYLOAD)
    {
        if (!isWordGap)
        {
            return;
        }

        if (payloadSpacesSeen < countExpectedPayloadSpaces())
        {
            appendCharacter(ctx, ' ');
            payloadSpacesSeen++;
            return;
        }

        ctx.messageEnd = millis();
        ctx.trial.receptionTime = ctx.messageEnd - ctx.messageStart;
        clearCurrentWord(ctx);

        if (ENABLE_PROTOCOL)
        {
            ctx.state = WAIT_FOR_END;
        }
        else
        {
            ctx.messageComplete = true;
            ctx.state = VERIFY_MESSAGE;
        }

        return;
    }

    checkWordToken(ctx);
}

static void serviceLightSignal(ReceiverContext &ctx)
{
    sampleADC(ctx);
    ctx.currentLightState = detectLight(ctx);

    unsigned long now = millis();

    bool risingEdge = ctx.currentLightState && !ctx.previousLightState;
    bool fallingEdge = !ctx.currentLightState && ctx.previousLightState;

    if (fallingEdge)
    {
        ctx.pulseEnd = now;
        ctx.pulseWidth = ctx.pulseEnd - ctx.pulseStart;
        appendSymbol(ctx, classifyPulse(ctx.pulseWidth));

        // A new OFF-period starts; nothing has been finalized for it yet.
        letterGapHandled = false;
        wordGapHandled = false;
    }

    if (risingEdge)
    {
        ctx.pulseStart = now;
    }

    // Evaluate elapsed silence every tick rather than only on the next
    // rising edge — otherwise the trailing letter of the last token in
    // a trial (e.g. the "D" of END) would never be finalized, since no
    // further pulse ever arrives to trigger it.
    if (!ctx.currentLightState && ctx.pulseEnd != 0)
    {
        unsigned long gap = now - ctx.pulseEnd;

        if (!letterGapHandled && gap >= SYMBOL_GAP_LIMIT)
        {
            letterGapHandled = true;
            handleGapBoundary(ctx, false);
        }

        if (!wordGapHandled && gap >= LETTER_GAP_LIMIT)
        {
            wordGapHandled = true;
            handleGapBoundary(ctx, true);
        }
    }

    ctx.previousLightState = ctx.currentLightState;
}

static bool checkStalled(ReceiverContext &ctx)
{
    unsigned long lastActivity = (ctx.pulseEnd > ctx.pulseStart) ? ctx.pulseEnd : ctx.pulseStart;

    if (millis() - lastActivity > RECEIVE_TIMEOUT_MS)
    {
        abortTrial(ctx);
        return true;
    }

    return false;
}


/*******************************************************
 *
 *      ADC
 *
 *******************************************************/

void sampleADC(ReceiverContext &ctx)
{
    unsigned long sum = 0;

    for (uint16_t i = 0; i < ADC_SAMPLES; i++)
    {
        sum += analogRead(PHOTO_PIN);
    }

    ctx.currentADC = sum / ADC_SAMPLES;

    ctx.adcSum += ctx.currentADC;
    ctx.adcSamples++;

    if (ctx.currentADC > ctx.maximumADC)
    {
        ctx.maximumADC = ctx.currentADC;
    }
}

bool detectLight(ReceiverContext &ctx)
{
    return ctx.currentADC >= ADC_THRESHOLD;
}


/*******************************************************
 *
 *      MORSE DECODER
 *
 *******************************************************/

void appendSymbol(ReceiverContext &ctx, char symbol)
{
    if (ctx.symbolIndex >= MAX_SYMBOL_LENGTH - 1)
    {
        abortTrial(ctx);
        return;
    }

    ctx.currentSymbol[ctx.symbolIndex++] = symbol;
    ctx.currentSymbol[ctx.symbolIndex] = '\0';
}

void clearCurrentSymbol(ReceiverContext &ctx)
{
    memset(ctx.currentSymbol, 0, sizeof(ctx.currentSymbol));
    ctx.symbolIndex = 0;
}

char decodeCurrentSymbol(ReceiverContext &ctx)
{
    return decodeMorseCode(ctx.currentSymbol);
}

void appendCharacter(ReceiverContext &ctx, char c)
{
    if (ctx.messageIndex >= MAX_MESSAGE_LENGTH - 1)
    {
        abortTrial(ctx);
        return;
    }

    ctx.receivedMessage[ctx.messageIndex++] = c;
    ctx.receivedMessage[ctx.messageIndex] = '\0';
}


/*******************************************************
 *
 *      PROTOCOL
 *
 *******************************************************/

bool detectPreamble(ReceiverContext &ctx)
{
    return strcmp(ctx.currentWord, PREAMBLE) == 0;
}

bool detectStartFrame(ReceiverContext &ctx)
{
    return strcmp(ctx.currentWord, START_FRAME) == 0;
}

bool detectEndFrame(ReceiverContext &ctx)
{
    return strcmp(ctx.currentWord, END_FRAME) == 0;
}


/*******************************************************
 *
 *      INITIALIZATION
 *
 *******************************************************/

void resetReceiver(ReceiverContext &ctx)
{
    ctx.currentADC = 0;
    ctx.maximumADC = 0;
    ctx.adcSum = 0;
    ctx.adcSamples = 0;

    ctx.currentLightState = false;
    ctx.previousLightState = false;

    ctx.pulseStart = 0;
    ctx.pulseEnd = 0;
    ctx.pulseWidth = 0;
    ctx.messageStart = 0;
    ctx.messageEnd = 0;

    clearCurrentSymbol(ctx);
    clearCurrentWord(ctx);
    clearMessageBuffer(ctx);

    ctx.preambleDetected = false;
    ctx.startFrameDetected = false;
    ctx.endFrameDetected = false;
    ctx.protocolValid = false;

    ctx.messageComplete = false;
    ctx.statisticsReady = false;

    payloadSpacesSeen = 0;
    letterGapHandled = false;
    wordGapHandled = false;
}

void resetTrial(ReceiverContext &ctx)
{
    resetReceiver(ctx);
    resetTrialData(ctx.trial);
}

void initializeReceiver(ReceiverContext &ctx)
{
    ctx.state = IDLE;
    resetTrial(ctx);
}


/*******************************************************
 *
 *      STATE FUNCTIONS
 *
 *******************************************************/

void stateIdle(ReceiverContext &ctx)
{
    sampleADC(ctx);
    ctx.currentLightState = detectLight(ctx);

    bool risingEdge = ctx.currentLightState && !ctx.previousLightState;

    if (risingEdge)
    {
        uint16_t startingADC = ctx.currentADC;

        resetTrial(ctx);

        ctx.trial.trialNumber = ctx.experiment.completedTrials + 1;
        ctx.currentADC = startingADC;
        ctx.maximumADC = startingADC;
        ctx.adcSum = startingADC;
        ctx.adcSamples = 1;

        ctx.messageStart = millis();
        ctx.pulseStart = millis();
        ctx.pulseEnd = 0;

        ctx.state = ENABLE_PROTOCOL ? WAIT_FOR_PREAMBLE : RECEIVE_PAYLOAD;
    }

    ctx.previousLightState = ctx.currentLightState;
}

void stateWaitForPreamble(ReceiverContext &ctx)
{
    serviceLightSignal(ctx);
}

void stateSync(ReceiverContext &ctx)
{
    ctx.state = WAIT_FOR_START;
}

void stateWaitForStart(ReceiverContext &ctx)
{
    serviceLightSignal(ctx);
}

void stateReceivePayload(ReceiverContext &ctx)
{
    serviceLightSignal(ctx);
}

void stateWaitForEnd(ReceiverContext &ctx)
{
    serviceLightSignal(ctx);
}

void stateVerifyMessage(ReceiverContext &ctx)
{
    strncpy(ctx.trial.receivedMessage, ctx.receivedMessage, MAX_MESSAGE_LENGTH - 1);
    ctx.trial.receivedMessage[MAX_MESSAGE_LENGTH - 1] = '\0';

    ctx.trial.charactersReceived = countCharacters(ctx.trial.receivedMessage);
    ctx.trial.errors = compareMessages(ctx.trial.receivedMessage, ctx.experiment.expectedMessage);
    ctx.trial.errorPercentage =
        calculateErrorPercentage(ctx.trial.errors, ctx.experiment.expectedCharacters);

    ctx.trial.protocolDetected =
        ctx.preambleDetected && ctx.startFrameDetected && ctx.endFrameDetected;

    ctx.trial.frameValid =
        ctx.messageComplete && (ctx.trial.errors == 0) &&
        (!ENABLE_PROTOCOL || ctx.trial.protocolDetected);

    ctx.state = CALCULATE_STATISTICS;
}

void stateCalculateStatistics(ReceiverContext &ctx)
{
    ctx.trial.averageADC = (ctx.adcSamples > 0) ? (uint16_t)(ctx.adcSum / ctx.adcSamples) : 0;
    ctx.trial.maximumADC = ctx.maximumADC;

    ctx.trial.averageVoltage = adcToVoltage(ctx.trial.averageADC);
    ctx.trial.maximumVoltage = adcToVoltage(ctx.trial.maximumADC);

    if (ctx.trial.receptionTime == 0)
    {
        ctx.trial.receptionTime = millis() - ctx.messageStart;
    }

    ctx.statisticsReady = true;

    ctx.state = PRINT_REPORT;
}

void statePrintReport(ReceiverContext &ctx)
{
    printTrialReport(ctx);
    ctx.state = PRINT_CSV;
}

void statePrintCSV(ReceiverContext &ctx)
{
    if (ENABLE_CSV)
    {
        printCSV(ctx);
    }

    nextTrial(ctx.experiment);

    delay(RESET_DELAY);

    ctx.state = IDLE;
}


/*******************************************************
 *
 *      MAIN FSM
 *
 *******************************************************/

void updateReceiver(ReceiverContext &ctx)
{
    if (ctx.state != IDLE)
    {
        checkStalled(ctx);
    }

    switch (ctx.state)
    {
        case IDLE:                  stateIdle(ctx); break;
        case WAIT_FOR_PREAMBLE:     stateWaitForPreamble(ctx); break;
        case SYNC:                  stateSync(ctx); break;
        case WAIT_FOR_START:        stateWaitForStart(ctx); break;
        case RECEIVE_PAYLOAD:       stateReceivePayload(ctx); break;
        case WAIT_FOR_END:          stateWaitForEnd(ctx); break;
        case VERIFY_MESSAGE:        stateVerifyMessage(ctx); break;
        case CALCULATE_STATISTICS:  stateCalculateStatistics(ctx); break;
        case PRINT_REPORT:          statePrintReport(ctx); break;
        case PRINT_CSV:             statePrintCSV(ctx); break;
    }
}


/*******************************************************
 *
 *      ARDUINO ENTRY POINTS
 *
 *******************************************************/

void setup()
{
    pinMode(PHOTO_PIN, INPUT);
    Serial.begin(BAUD_RATE);

    Serial.println();
    Serial.println(F("========================================"));
    Serial.println(PROJECT_NAME);
    Serial.print(F("Version: "));
    Serial.println(VERSION);
    Serial.print(F("Author : "));
    Serial.println(AUTHOR);
    Serial.println(F("Receiver Ready"));
    Serial.println(F("========================================"));

    initializeExperiment(ctx.experiment);
    configureExperiment(ctx.experiment);
    printExperiment(ctx.experiment);

    initializeReceiver(ctx);
}

void loop()
{
    updateReceiver(ctx);
}
