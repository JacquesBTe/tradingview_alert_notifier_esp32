#ifndef BUZZER_CONTROLLER_H
#define BUZZER_CONTROLLER_H

#include <Arduino.h>
#include "config.h"

enum BuzzerPattern {
  PATTERN_NONE,
  PATTERN_BUY,
  PATTERN_SELL,
  PATTERN_ERROR,
  PATTERN_SUCCESS
};

struct BeepSequence {
  int frequency;
  int duration;
  int pause;
};

class BuzzerController {
private:
  int buzzerPin;
  bool isPlaying;
  BuzzerPattern currentPattern;
  unsigned long lastBeepTime;
  int currentBeepIndex;
  int totalBeeps;
  BeepSequence currentSequence[5]; // Max 5 beeps in a pattern
  
public:
  BuzzerController();
  
  bool begin();
  void update();
  
  void buySignal();
  void sellSignal();
  void errorBeep();
  void successBeep();
  void stopPattern();
  
  bool isPatternPlaying();
  
private:
  void playPattern(BuzzerPattern pattern);
  void setupBuyPattern();
  void setupSellPattern();
  void setupErrorPattern();
  void setupSuccessPattern();
  void playTone(int frequency, int duration);
};

#endif // BUZZER_CONTROLLER_H