#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include "config.h"

struct AlertData {
  String ticker;
  float price;
  String action;
  String message;
  String timestamp;
};

class DisplayManager {
private:
  Adafruit_SSD1306* display;
  bool isInitialized;
  bool isAsleep;
  unsigned long lastActivity;
  
public:
  DisplayManager();
  ~DisplayManager();
  
  bool begin();
  void showBootScreen();
  void showMessage(const String& message, bool center = true);
  void showError(const String& error);
  void showAlert(const AlertData& alert);
  void showReady(const String& ip, int signalStrength);
  void showConnecting();
  void showWiFiStatus(const String& status);
  
  void sleep();
  void wake();
  void update();
  bool isDisplayAsleep();
  
private:
  void centerText(const String& text, int16_t y);
  void drawBorder();
  void resetActivity();
  int16_t getTextWidth(const String& text);
  void truncateText(String& text, int maxWidth);
};

#endif // DISPLAY_MANAGER_H