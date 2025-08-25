#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include "config.h"

enum WiFiStatus {
  WIFI_DISCONNECTED,
  WIFI_CONNECTING,
  WIFI_CONNECTED,
  WIFI_ERROR
};

class WiFiManager {
private:
  WiFiStatus currentStatus;
  unsigned long lastConnectionAttempt;
  unsigned long reconnectDelay;
  int connectionAttempts;

public:
  WiFiManager();
  
  bool begin();
  WiFiStatus getStatus();
  bool isConnected();
  String getLocalIP();
  void handleConnection();
  bool connect();
  void disconnect();
  int getSignalStrength();
  String getSSID();
  
private:
  void updateStatus();
};

#endif // WIFI_MANAGER_H