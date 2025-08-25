#include "alert_handler.h"

AlertHandler::AlertHandler() {
  alertCount = 0;
  currentAlertIndex = -1;
  lastProcessedId = "";
  lastFetchTime = 0;
}

bool AlertHandler::fetchNewAlerts() {
  if (millis() - lastFetchTime < POLL_INTERVAL) {
    return false; // Not time to fetch yet
  }
  
  lastFetchTime = millis();
  
  // Prepare JSON payload
  StaticJsonDocument<200> requestDoc;
  requestDoc["last_id"] = lastProcessedId;
  requestDoc["status"] = "new";
  
  String payload;
  serializeJson(requestDoc, payload);
  
  DEBUG_PRINT("Fetching alerts with payload: ");
  DEBUG_PRINTLN(payload);
  
  String response;
  if (!sendHttpRequest(MAKE_FETCH_URL, payload, response)) {
    DEBUG_PRINTLN("Failed to fetch alerts from Make.com");
    return false;
  }
  
  return parseAlertsResponse(response);
}

bool AlertHandler::sendHttpRequest(const String& url, const String& payload, String& response) {
  HTTPClient http;
  
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(HTTP_TIMEOUT);
  
  DEBUG_PRINT("Sending HTTP POST to: ");
  DEBUG_PRINTLN(url);
  
  int httpResponseCode = http.POST(payload);
  
  if (httpResponseCode > 0) {
    response = http.getString();
    DEBUG_PRINT("HTTP Response code: ");
    DEBUG_PRINTLN(httpResponseCode);
    DEBUG_PRINT("Response: ");
    DEBUG_PRINTLN(response);
    
    http.end();
    return httpResponseCode == 200;
  } else {
    DEBUG_PRINT("HTTP Error: ");
    DEBUG_PRINTLN(http.errorToString(httpResponseCode));
    http.end();
    return false;
  }
}

bool AlertHandler::parseAlertsResponse(const String& response) {
  DynamicJsonDocument doc(2048);
  
  DeserializationError error = deserializeJson(doc, response);
  
  if (error) {
    DEBUG_PRINT("JSON parsing error: ");
    DEBUG_PRINTLN(error.c_str());
    return false;
  }
  
  JsonArray alerts = doc["alerts"];
  int count = doc["count"] | 0;
  
  DEBUG_PRINT("Received ");
  DEBUG_PRINT(count);
  DEBUG_PRINTLN(" alerts");
  
  if (count == 0) {
    return false; // No new alerts
  }
  
  bool newAlertsAdded = false;
  
  for (JsonObject alert : alerts) {
    AlertData newAlert;
    newAlert.ticker = alert["ticker"] | "UNKNOWN";
    newAlert.price = alert["price"] | 0.0;
    newAlert.action = alert["action"] | "NONE";
    newAlert.message = alert["message"] | "";
    newAlert.timestamp = formatTimestamp(alert["timestamp"] | "");
    
    String alertId = alert["id"] | "";
    
    // Update last processed ID
    lastProcessedId = alertId;
    
    addAlert(newAlert);
    newAlertsAdded = true;
    
    DEBUG_PRINT("Added alert: ");
    DEBUG_PRINT(newAlert.ticker);
    DEBUG_PRINT(" ");
    DEBUG_PRINT(newAlert.action);
    DEBUG_PRINT(" $");
    DEBUG_PRINTLN(newAlert.price);
  }
  
  return newAlertsAdded;
}

void AlertHandler::addAlert(const AlertData& alert) {
  // If we're at capacity, shift all alerts down to make room
  if (alertCount >= MAX_STORED_ALERTS) {
    for (int i = 0; i < MAX_STORED_ALERTS - 1; i++) {
      alertHistory[i] = alertHistory[i + 1];
    }
    alertHistory[MAX_STORED_ALERTS - 1] = alert;
  } else {
    alertHistory[alertCount] = alert;
    alertCount++;
  }
  
  // Point to the newest alert
  currentAlertIndex = (alertCount >= MAX_STORED_ALERTS) ? MAX_STORED_ALERTS - 1 : alertCount - 1;
}

String AlertHandler::formatTimestamp(const String& timestamp) {
  if (timestamp.length() < 19) {
    return "Unknown time";
  }
  
  // Extract time portion from ISO format (2024-01-15T10:30:00Z)
  String timePart = timestamp.substring(11, 19);
  return timePart;
}

bool AlertHandler::hasNewAlerts() {
  return alertCount > 0;
}

AlertData* AlertHandler::getCurrentAlert() {
  if (alertCount == 0 || currentAlertIndex < 0) {
    return nullptr;
  }
  return &alertHistory[currentAlertIndex];
}

AlertData* AlertHandler::getAlertByIndex(int index) {
  if (index < 0 || index >= alertCount) {
    return nullptr;
  }
  return &alertHistory[index];
}

int AlertHandler::getAlertCount() {
  return alertCount;
}

void AlertHandler::nextAlert() {
  if (alertCount == 0) return;
  
  currentAlertIndex++;
  if (currentAlertIndex >= alertCount) {
    currentAlertIndex = 0; // Wrap around to first alert
  }
}

void AlertHandler::previousAlert() {
  if (alertCount == 0) return;
  
  currentAlertIndex--;
  if (currentAlertIndex < 0) {
    currentAlertIndex = alertCount - 1; // Wrap around to last alert
  }
}

void AlertHandler::clearAlerts() {
  alertCount = 0;
  currentAlertIndex = -1;
  lastProcessedId = "";
  DEBUG_PRINTLN("Alert history cleared");
}