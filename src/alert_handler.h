#ifndef ALERT_HANDLER_H
#define ALERT_HANDLER_H

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "display_manager.h"

class AlertHandler {
private:
  AlertData alertHistory[MAX_STORED_ALERTS];
  int alertCount;
  int currentAlertIndex;
  String lastProcessedId;
  unsigned long lastFetchTime;
  
public:
  AlertHandler();
  
  bool fetchNewAlerts();
  bool hasNewAlerts();
  AlertData* getCurrentAlert();
  AlertData* getAlertByIndex(int index);
  int getAlertCount();
  
  void nextAlert();
  void previousAlert();
  void clearAlerts();
  
private:
  bool sendHttpRequest(const String& url, const String& payload, String& response);
  bool parseAlertsResponse(const String& response);
  void addAlert(const AlertData& alert);
  String formatTimestamp(const String& timestamp);
};

#endif // ALERT_HANDLER_H