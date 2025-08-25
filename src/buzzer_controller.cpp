#include "buzzer_controller.h"

BuzzerController::BuzzerController() {
  buzzerPin = BUZZER_PIN;
  isPlaying = false;
  currentPattern = PATTERN_NONE;
  lastBeepTime = 0;
  currentBeepIndex = 0;
  totalBeeps = 0;
}

bool BuzzerController::begin() {
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
  
  DEBUG_PRINT("Buzzer initialized on pin ");
  DEBUG_PRINTLN(buzzerPin);
  
  return true;
}

void BuzzerController::update() {
  // Simplified update - patterns handle their own timing
}

void BuzzerController::buySignal() {
  DEBUG_PRINTLN("Playing BUY signal - 2 high beeps");
  
  // BUY: 2 high-pitched beeps
  tone(buzzerPin, BUZZER_FREQUENCY_HIGH);
  delay(BUZZER_SHORT_BEEP);
  noTone(buzzerPin);
  delay(200);
  
  tone(buzzerPin, BUZZER_FREQUENCY_HIGH);
  delay(BUZZER_SHORT_BEEP);
  noTone(buzzerPin);
}

void BuzzerController::sellSignal() {
  DEBUG_PRINTLN("Playing SELL signal - 3 low beeps");
  
  // SELL: 3 low-pitched beeps
  tone(buzzerPin, BUZZER_FREQUENCY_LOW);
  delay(BUZZER_SHORT_BEEP);
  noTone(buzzerPin);
  delay(200);
  
  tone(buzzerPin, BUZZER_FREQUENCY_LOW);
  delay(BUZZER_SHORT_BEEP);
  noTone(buzzerPin);
  delay(200);
  
  tone(buzzerPin, BUZZER_FREQUENCY_LOW);
  delay(BUZZER_SHORT_BEEP);
  noTone(buzzerPin);
}

void BuzzerController::errorBeep() {
  DEBUG_PRINTLN("Playing ERROR beep - 1 long low beep");
  
  tone(buzzerPin, BUZZER_FREQUENCY_LOW);
  delay(BUZZER_LONG_BEEP);
  noTone(buzzerPin);
}

void BuzzerController::successBeep() {
  DEBUG_PRINTLN("Playing SUCCESS beep - 2 ascending beeps");
  
  tone(buzzerPin, BUZZER_FREQUENCY_MID);
  delay(BUZZER_SHORT_BEEP);
  noTone(buzzerPin);
  delay(100);
  
  tone(buzzerPin, BUZZER_FREQUENCY_HIGH);
  delay(BUZZER_SHORT_BEEP);
  noTone(buzzerPin);
}

void BuzzerController::stopPattern() {
  noTone(buzzerPin);
  isPlaying = false;
  currentPattern = PATTERN_NONE;
  currentBeepIndex = 0;
  DEBUG_PRINTLN("Buzzer pattern stopped");
}

bool BuzzerController::isPatternPlaying() {
  return isPlaying;
}

void BuzzerController::playPattern(BuzzerPattern pattern) {
  if (isPlaying) {
    stopPattern();
  }
  
  currentPattern = pattern;
  currentBeepIndex = 0;
  
  switch (pattern) {
    case PATTERN_BUY:
      setupBuyPattern();
      break;
    case PATTERN_SELL:
      setupSellPattern();
      break;
    case PATTERN_ERROR:
      setupErrorPattern();
      break;
    case PATTERN_SUCCESS:
      setupSuccessPattern();
      break;
    default:
      return;
  }
  
  isPlaying = true;
  playTone(currentSequence[0].frequency, currentSequence[0].duration);
  lastBeepTime = millis();
}

void BuzzerController::setupBuyPattern() {
  // BUY: 2 high-pitched beeps
  totalBeeps = 2;
  
  currentSequence[0] = {BUZZER_FREQUENCY_HIGH, BUZZER_SHORT_BEEP, 200};
  currentSequence[1] = {BUZZER_FREQUENCY_HIGH, BUZZER_SHORT_BEEP, 0};
}

void BuzzerController::setupSellPattern() {
  // SELL: 3 low-pitched beeps
  totalBeeps = 3;
  
  currentSequence[0] = {BUZZER_FREQUENCY_LOW, BUZZER_SHORT_BEEP, 200};
  currentSequence[1] = {BUZZER_FREQUENCY_LOW, BUZZER_SHORT_BEEP, 200};
  currentSequence[2] = {BUZZER_FREQUENCY_LOW, BUZZER_SHORT_BEEP, 0};
}

void BuzzerController::setupErrorPattern() {
  // ERROR: 1 long low beep
  totalBeeps = 1;
  
  currentSequence[0] = {BUZZER_FREQUENCY_LOW, BUZZER_LONG_BEEP, 0};
}

void BuzzerController::setupSuccessPattern() {
  // SUCCESS: 2 medium beeps, ascending frequency
  totalBeeps = 2;
  
  currentSequence[0] = {BUZZER_FREQUENCY_MID, BUZZER_SHORT_BEEP, 100};
  currentSequence[1] = {BUZZER_FREQUENCY_HIGH, BUZZER_SHORT_BEEP, 0};
}

void BuzzerController::playTone(int frequency, int duration) {
  tone(buzzerPin, frequency);
  DEBUG_PRINT("Playing tone: ");
  DEBUG_PRINT(frequency);
  DEBUG_PRINT(" Hz for ");
  DEBUG_PRINT(duration);
  DEBUG_PRINTLN(" ms");
}