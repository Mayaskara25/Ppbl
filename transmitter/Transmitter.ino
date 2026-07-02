#include "Config.h"
#include "MorseTable.h"

/*******************************************************
 *  Transmitter.ino
 *  Optical Fibre Morse Communication Transmitter
 *******************************************************/

unsigned long trialNumber = 1;

unsigned long txStart = 0;
unsigned long txEnd = 0;
unsigned long txTime = 0;

uint16_t payloadCharacters = 0;
uint16_t payloadSymbols = 0;

void ledOn(uint16_t t){
  digitalWrite(LED_PIN,HIGH);
  delay(t);
  digitalWrite(LED_PIN,LOW);
}

void sendDot(){ ledOn(DOT_TIME); delay(SYMBOL_GAP); }
void sendDash(){ ledOn(DASH_TIME); delay(SYMBOL_GAP); }

void sendCharacter(char c){
  if(c==' '){ delay(WORD_GAP); return; }
  const char *code=getMorseCode(c);
  if(code==nullptr) return;
  while(*code){
    if(*code=='.') sendDot();
    else sendDash();
    code++;
  }
  delay(LETTER_GAP);
}

void sendMessage(const char text[]){
  uint16_t i=0;
  while(text[i]!='\0'){
    sendCharacter(text[i]);
    i++;
  }
}

void sendProtocol(){
  if(ENABLE_PROTOCOL){
    sendMessage(PREAMBLE);
    delay(WORD_GAP);
    sendMessage(START_FRAME);
    delay(WORD_GAP);
  }

  txStart=millis();
  sendMessage(PAYLOAD);
  txEnd=millis();
  txTime=txEnd-txStart;

  if(ENABLE_PROTOCOL){
    delay(WORD_GAP);
    sendMessage(END_FRAME);
  }
}

void printReport(){
  if(!PRINT_REPORT) return;

  Serial.println();
  Serial.println(F("======================================"));
  Serial.println(F("TRANSMITTER REPORT"));
  Serial.println(F("======================================"));

  Serial.print(F("Trial                : "));
  Serial.println(trialNumber);

  Serial.print(F("Payload              : "));
  Serial.println(PAYLOAD);

  Serial.print(F("Characters           : "));
  Serial.println(payloadCharacters);

  Serial.print(F("Morse Symbols        : "));
  Serial.println(payloadSymbols);

  Serial.print(F("Transmission Time ms : "));
  Serial.println(txTime);

  Serial.print(F("Characters/sec       : "));
  Serial.println((payloadCharacters*1000.0)/txTime,2);

  Serial.print(F("Symbols/sec          : "));
  Serial.println((payloadSymbols*1000.0)/txTime,2);

  Serial.print(F("Protocol             : "));
  Serial.println(ENABLE_PROTOCOL ? F("VVVVV START ... END") : F("Disabled"));
  Serial.println();
}

void setup(){
  pinMode(LED_PIN,OUTPUT);
  digitalWrite(LED_PIN,LOW);
  Serial.begin(BAUD_RATE);

  payloadCharacters=countCharacters(PAYLOAD);
  payloadSymbols=countSymbols(PAYLOAD);

  Serial.println(PROJECT_NAME);
  Serial.println(F("Transmitter Ready"));
}

void loop(){
  if(TOTAL_TRIALS!=0 && trialNumber>TOTAL_TRIALS){
    while(true) delay(1000);
  }

  sendProtocol();
  printReport();

  trialNumber++;
  delay(TRIAL_DELAY);
}
