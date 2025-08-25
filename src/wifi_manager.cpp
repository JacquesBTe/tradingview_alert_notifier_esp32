#include "wifi_manager.h"

WiFiManager::WiFiManager() {
  currentStatus = WIFI_DISCONNECTED;
  lastConnectionAttempt = 0;
  reconnectDelay = 30000; // 30 seconds
  connectionAttempts = 0;
}

bool WiFiManager::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false); // We'll handle reconnection manually
  return connect();
}

bool WiFiManager::connect() {
  if (currentStatus == WIFI_CONNECTING) {
    return false;
  }
  
  DEBUG_PRINTLN("Attempting to connect to WiFi...");
  DEBUG_PRINT("SSID: ");
  DEBUG_PRINTLN(WIFI_SSID);
  
  currentStatus = WIFI_CONNECTING;
  connectionAttempts++;
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastConnectionAttempt = millis();
  
  // Wait for connection with timeout
  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startTime) < WIFI_CONNECT_TIMEOUT) {
    delay(WIFI_RETRY_DELAY);
    DEBUG_PRINT(".");
  }
  
  updateStatus();
  
  if (currentStatus == WIFI_CONNECTED) {
    DEBUG_PRINTLN();
    DEBUG_PRINTLN("WiFi connected successfully!");
    DEBUG_PRINT("IP address: ");
    DEBUG_PRINTLN(WiFi.localIP());
    DEBUG_PRINT("Signal strength: ");
    DEBUG_PRINT(WiFi.RSSI());
    DEBUG_PRINTLN(" dBm");
    connectionAttempts = 0;
    return true;
  } else {
    DEBUG_PRINTLN();
    DEBUG_PRINTLN("Failed to connect to WiFi");
    currentStatus = WIFI_ERROR;
    return false;
  }
}

void WiFiManager::handleConnection() {
  updateStatus();
  
  // If disconnected and enough time has passed, try to reconnect
  if (currentStatus != WIFI_CONNECTED && currentStatus != WIFI_CONNECTING) {
    if (millis() - lastConnectionAttempt > reconnectDelay) {
      DEBUG_PRINTLN("Attempting WiFi reconnection...");
      connect();
    }
  }
  
  // Check if we're stuck in connecting state
  if (currentStatus == WIFI_CONNECTING && (millis() - lastConnectionAttempt) > WIFI_CONNECT_TIMEOUT) {
    DEBUG_PRINTLN("Connection timeout, setting to error state");
    currentStatus = WIFI_ERROR;
  }
}

void WiFiManager::updateStatus() {
  wl_status_t wifiStatus = WiFi.status();
  
  switch (wifiStatus) {
    case WL_CONNECTED:
      if (currentStatus != WIFI_CONNECTED) {
        DEBUG_PRINTLN("WiFi connection established");
      }
      currentStatus = WIFI_CONNECTED;
      break;
    
    case WL_CONNECT_FAILED:
    case WL_CONNECTION_LOST:
    case WL_NO_SSID_AVAIL:
      if (currentStatus == WIFI_CONNECTED) {
        DEBUG_PRINTLN("WiFi connection lost");
      }
      currentStatus = WIFI_DISCONNECTED;
      break;
    
    case WL_IDLE_STATUS:
    case WL_DISCONNECTED:
      if (currentStatus != WIFI_CONNECTING && currentStatus != WIFI_DISCONNECTED) {
        currentStatus = WIFI_DISCONNECTED;
      }
      break;
    
    default:
      // Keep current status for unknown states
      break;
  }
}

WiFiStatus WiFiManager::getStatus() {
  updateStatus();
  return currentStatus;
}

bool WiFiManager::isConnected() {
  return getStatus() == WIFI_CONNECTED;
}

String WiFiManager::getLocalIP() {
  if (isConnected()) {
    return WiFi.localIP().toString();
  }
  return "0.0.0.0";
}

void WiFiManager::disconnect() {
  WiFi.disconnect();
  currentStatus = WIFI_DISCONNECTED;
  DEBUG_PRINTLN("WiFi disconnected");
}

int WiFiManager::getSignalStrength() {
  if (isConnected()) {
    return WiFi.RSSI();
  }
  return -100; // Very weak signal indicator when not connected
}

String WiFiManager::getSSID() {
  if (isConnected()) {
    return WiFi.SSID();
  }
  return "Not connected";
}