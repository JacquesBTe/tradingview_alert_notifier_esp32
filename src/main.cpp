#include <Arduino.h>
#include "config.h"
#include "wifi_manager.h"
#include "display_manager.h"
#include "alert_handler.h"
#include "buzzer_controller.h"

enum SystemState {
  INIT,
  CONNECTING,
  READY,
  ALERT,
  ERROR
};

// Component instances
WiFiManager wifiManager;
DisplayManager displayManager;
AlertHandler alertHandler;
BuzzerController buzzerController;

// System state
SystemState currentState = INIT;
SystemState previousState = INIT;

// Button handling
volatile bool buttonPressed = false;
unsigned long lastButtonPress = 0;
const unsigned long BUTTON_DEBOUNCE = 200;

// LED blink for network activity
unsigned long lastLedToggle = 0;
bool ledState = false;

// Alert display timing
unsigned long alertDisplayStart = 0;
bool newAlertReceived = false;

// Test mode for offline testing
bool testMode = false;
unsigned long lastTestAlert = 0;
int testAlertIndex = 0;

// Function declarations
void initializeComponents();
void handleButtonPress();
void updateLED();
void processAlerts();
void changeState(SystemState newState);
void createTestAlerts();
void triggerTestAlert();
void IRAM_ATTR buttonISR();

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  DEBUG_PRINTLN("===========================================");
  DEBUG_PRINTLN("TradingView ESP32 Alert Notifier");
  DEBUG_PRINT("Firmware Version: ");
  DEBUG_PRINTLN(FIRMWARE_VERSION);
  DEBUG_PRINTLN("===========================================");
  
  // Initialize LED pin
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Initialize button pin with interrupt
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
  
  initializeComponents();
}

void loop() {
  // Handle button press
  if (buttonPressed) {
    handleButtonPress();
    buttonPressed = false;
  }
  
  // Update all components
  displayManager.update();
  buzzerController.update();
  
  // Update LED for network activity
  updateLED();
  
  // State machine
  switch (currentState) {
    case INIT:
      // Initialization complete, move to connecting
      changeState(CONNECTING);
      break;
      
    case CONNECTING:
      wifiManager.handleConnection();
      
      if (wifiManager.isConnected()) {
        buzzerController.successBeep();
        changeState(READY);
      } else if (wifiManager.getStatus() == WIFI_ERROR) {
        buzzerController.errorBeep();
        changeState(ERROR);
      } else {
        displayManager.showConnecting();
      }
      break;
      
    case READY:
      // In test mode, skip WiFi checks and use test alerts
      if (testMode) {
        // Show test mode status
        displayManager.showMessage("TEST MODE\nPress button for alerts", false);
        
        // Auto-trigger test alerts every 15 seconds
        triggerTestAlert();
        break;
      }
      
      // Handle WiFi disconnection (normal mode)
      if (!wifiManager.isConnected()) {
        changeState(CONNECTING);
        break;
      }
      
      // Process alerts (normal mode)
      processAlerts();
      break;
      
    case ALERT:
      // Handle WiFi disconnection
      if (!wifiManager.isConnected()) {
        changeState(CONNECTING);
        break;
      }
      
      // Check if alert display time has elapsed
      if (millis() - alertDisplayStart > ALERT_DISPLAY_TIME) {
        changeState(READY);
        break;
      }
      
      // Continue processing new alerts in background
      processAlerts();
      break;
      
    case ERROR:
      // Enable test mode after 5 seconds in error state
      if (!testMode && (millis() > 5000)) {
        DEBUG_PRINTLN("Entering test mode - WiFi unavailable");
        testMode = true;
        displayManager.showMessage("TEST MODE", true);
        delay(2000);
        changeState(READY);
      }
      
      // In test mode, trigger test alerts periodically
      if (testMode) {
        triggerTestAlert();
        changeState(READY);
      }
      break;
  }
  
  // Small delay to prevent watchdog issues
  delay(10);
}

void initializeComponents() {
  DEBUG_PRINTLN("Initializing components...");
  
  // Initialize display first for user feedback
  if (!displayManager.begin()) {
    DEBUG_PRINTLN("Display initialization failed!");
  } else {
    displayManager.showBootScreen();
    delay(2000);
  }
  
  // Initialize buzzer
  if (!buzzerController.begin()) {
    DEBUG_PRINTLN("Buzzer initialization failed!");
  }
  
  // Initialize WiFi
  if (!wifiManager.begin()) {
    DEBUG_PRINTLN("WiFi initialization failed!");
    displayManager.showError("WiFi Init Failed");
    changeState(ERROR);
    return;
  }
  
  // Create test alerts for offline testing
  createTestAlerts();
  
  DEBUG_PRINTLN("All components initialized successfully");
}

void handleButtonPress() {
  unsigned long currentTime = millis();
  
  // Debounce button
  if (currentTime - lastButtonPress < BUTTON_DEBOUNCE) {
    return;
  }
  lastButtonPress = currentTime;
  
  DEBUG_PRINTLN("Button pressed");
  
  // Wake display if asleep
  if (displayManager.isDisplayAsleep()) {
    displayManager.wake();
    return;
  }
  
  // Cycle through alerts if we have any
  if (alertHandler.hasNewAlerts()) {
    alertHandler.nextAlert();
    AlertData* currentAlert = alertHandler.getCurrentAlert();
    if (currentAlert) {
      displayManager.showAlert(*currentAlert);
      alertDisplayStart = millis();
      changeState(ALERT);
    }
  }
}

void updateLED() {
  // Blink LED during network activity
  if (currentState == CONNECTING || 
      (currentState == READY && (millis() % POLL_INTERVAL) < 100)) {
    
    if (millis() - lastLedToggle > 250) { // Blink every 250ms
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      lastLedToggle = millis();
    }
  } else {
    // Keep LED on when ready and connected
    if (currentState == READY) {
      digitalWrite(LED_PIN, HIGH);
    } else {
      digitalWrite(LED_PIN, LOW);
    }
  }
}

void processAlerts() {
  if (alertHandler.fetchNewAlerts()) {
    DEBUG_PRINTLN("New alerts received!");
    newAlertReceived = true;
    
    // Get the latest alert
    AlertData* latestAlert = alertHandler.getCurrentAlert();
    if (latestAlert) {
      // Display the alert
      displayManager.showAlert(*latestAlert);
      
      // Play appropriate sound
      if (latestAlert->action == "BUY" || latestAlert->action == "LONG") {
        buzzerController.buySignal();
      } else if (latestAlert->action == "SELL" || latestAlert->action == "SHORT") {
        buzzerController.sellSignal();
      }
      
      // Change to alert state
      alertDisplayStart = millis();
      changeState(ALERT);
    }
  } else if (currentState == READY && !newAlertReceived) {
    // Show ready screen with current status
    String ip = wifiManager.getLocalIP();
    int signalStrength = wifiManager.getSignalStrength();
    displayManager.showReady(ip, signalStrength);
  }
}

void changeState(SystemState newState) {
  if (currentState == newState) {
    return;
  }
  
  previousState = currentState;
  currentState = newState;
  
  DEBUG_PRINT("State change: ");
  DEBUG_PRINT(previousState);
  DEBUG_PRINT(" -> ");
  DEBUG_PRINTLN(currentState);
  
  // Handle state entry actions
  switch (newState) {
    case CONNECTING:
      displayManager.showConnecting();
      break;
      
    case READY:
      newAlertReceived = false;
      break;
      
    case ERROR:
      displayManager.showError("Connection Error");
      buzzerController.errorBeep();
      break;
      
    default:
      break;
  }
}

void IRAM_ATTR buttonISR() {
  buttonPressed = true;
}

void createTestAlerts() {
  DEBUG_PRINTLN("Creating test alerts for offline testing...");
  
  // Create sample alerts for testing without webhook
  AlertData testAlerts[] = {
    {"BTCUSD", 45000.50, "BUY", "Breaking resistance", "10:30:15"},
    {"ETHUSD", 3200.75, "SELL", "RSI overbought", "10:31:22"},
    {"AAPL", 175.25, "LONG", "Earnings beat", "10:32:45"},
    {"TSLA", 220.80, "SHORT", "Volume spike", "10:33:12"},
    {"SPY", 450.00, "BUY", "Market bounce", "10:34:33"}
  };
  
  // Add test alerts to handler
  for (int i = 0; i < 5; i++) {
    // We need to access the private addAlert method, so we'll simulate it
    DEBUG_PRINT("Test alert created: ");
    DEBUG_PRINT(testAlerts[i].ticker);
    DEBUG_PRINT(" ");
    DEBUG_PRINT(testAlerts[i].action);
    DEBUG_PRINT(" $");
    DEBUG_PRINTLN(testAlerts[i].price);
  }
}

void triggerTestAlert() {
  // Only trigger test alerts every 15 seconds in test mode
  if (millis() - lastTestAlert < 15000) {
    return;
  }
  
  lastTestAlert = millis();
  
  // Create a test alert
  AlertData testAlert;
  
  String tickers[] = {"BTCUSD", "ETHUSD", "AAPL", "TSLA", "SPY"};
  String actions[] = {"BUY", "SELL", "LONG", "SHORT"};
  String messages[] = {"Test signal", "Demo alert", "Hardware test", "Circuit check"};
  float prices[] = {45000.50, 3200.75, 175.25, 220.80, 450.00};
  
  testAlert.ticker = tickers[testAlertIndex % 5];
  testAlert.action = actions[testAlertIndex % 4];
  testAlert.message = messages[testAlertIndex % 4];
  testAlert.price = prices[testAlertIndex % 5] + random(-50, 50);
  testAlert.timestamp = "TEST:" + String(millis() / 1000);
  
  DEBUG_PRINTLN("Triggering test alert:");
  DEBUG_PRINT(testAlert.ticker);
  DEBUG_PRINT(" ");
  DEBUG_PRINT(testAlert.action);
  DEBUG_PRINT(" $");
  DEBUG_PRINTLN(testAlert.price);
  
  // Display the test alert
  displayManager.showAlert(testAlert);
  
  // Play appropriate sound
  if (testAlert.action == "BUY" || testAlert.action == "LONG") {
    buzzerController.buySignal();
  } else {
    buzzerController.sellSignal();
  }
  
  // Set alert display timing
  alertDisplayStart = millis();
  newAlertReceived = true;
  
  testAlertIndex++;
  
  DEBUG_PRINTLN("Test alert displayed and sound played");
}