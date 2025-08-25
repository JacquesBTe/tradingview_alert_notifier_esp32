#include "display_manager.h"

DisplayManager::DisplayManager() {
  display = nullptr;
  isInitialized = false;
  isAsleep = false;
  lastActivity = 0;
}

DisplayManager::~DisplayManager() {
  if (display) {
    delete display;
  }
}

bool DisplayManager::begin() {
  Wire.begin(I2C_SDA, I2C_SCL);
  
  display = new Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
  
  if (!display->begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    DEBUG_PRINTLN("SSD1306 allocation failed");
    isInitialized = false;
    return false;
  }
  
  display->clearDisplay();
  display->setTextColor(SSD1306_WHITE);
  display->setTextSize(1);
  display->display();
  
  isInitialized = true;
  resetActivity();
  
  DEBUG_PRINTLN("Display initialized successfully");
  return true;
}

void DisplayManager::showBootScreen() {
  if (!isInitialized) return;
  
  wake();
  display->clearDisplay();
  
  // Title
  display->setTextSize(1);
  centerText("TradingView Alert", 10);
  centerText("Notifier", 22);
  
  // Version
  display->setTextSize(1);
  centerText("v" + String(FIRMWARE_VERSION), 40);
  
  // Loading indicator
  centerText("Initializing...", 52);
  
  display->display();
  resetActivity();
}

void DisplayManager::showMessage(const String& message, bool center) {
  if (!isInitialized) return;
  
  wake();
  display->clearDisplay();
  display->setTextSize(1);
  
  if (center) {
    centerText(message, 28);
  } else {
    display->setCursor(0, 0);
    display->println(message);
  }
  
  display->display();
  resetActivity();
}

void DisplayManager::showError(const String& error) {
  if (!isInitialized) return;
  
  wake();
  display->clearDisplay();
  
  // Error header with inverted colors
  display->fillRect(0, 0, SCREEN_WIDTH, 12, SSD1306_WHITE);
  display->setTextColor(SSD1306_BLACK);
  display->setTextSize(1);
  centerText("ERROR", 2);
  
  // Error message
  display->setTextColor(SSD1306_WHITE);
  display->setCursor(5, 20);
  
  String truncatedError = error;
  truncateText(truncatedError, SCREEN_WIDTH - 10);
  display->println(truncatedError);
  
  display->display();
  resetActivity();
}

void DisplayManager::showAlert(const AlertData& alert) {
  if (!isInitialized) return;
  
  wake();
  display->clearDisplay();
  
  // Ticker (large text)
  display->setTextSize(2);
  centerText(alert.ticker, 2);
  
  // Price
  display->setTextSize(1);
  String priceStr = "$" + String(alert.price, 2);
  centerText(priceStr, 20);
  
  // Action with background highlighting for BUY
  int16_t actionY = 32;
  if (alert.action == "BUY" || alert.action == "LONG") {
    // Highlight BUY/LONG with inverted colors
    int16_t textWidth = getTextWidth(alert.action);
    int16_t x = (SCREEN_WIDTH - textWidth) / 2;
    display->fillRect(x - 2, actionY - 1, textWidth + 4, 10, SSD1306_WHITE);
    display->setTextColor(SSD1306_BLACK);
    centerText(alert.action, actionY);
    display->setTextColor(SSD1306_WHITE);
  } else {
    centerText(alert.action, actionY);
  }
  
  // Message (truncated if needed)
  String message = alert.message;
  truncateText(message, SCREEN_WIDTH - 4);
  display->setCursor(2, 44);
  display->println(message);
  
  // Timestamp (bottom)
  String timeStr = alert.timestamp.substring(11, 19); // Extract HH:MM:SS
  centerText(timeStr, 54);
  
  display->display();
  resetActivity();
}

void DisplayManager::showReady(const String& ip, int signalStrength) {
  if (!isInitialized) return;
  
  wake();
  display->clearDisplay();
  
  // Status header
  display->setTextSize(1);
  centerText("READY", 5);
  
  // IP Address
  display->setCursor(2, 20);
  display->print("IP: ");
  display->println(ip);
  
  // WiFi Signal
  display->setCursor(2, 30);
  display->print("Signal: ");
  display->print(signalStrength);
  display->println(" dBm");
  
  // Waiting message
  centerText("Waiting for alerts...", 45);
  
  // Signal strength bars
  int bars = map(constrain(signalStrength, -90, -30), -90, -30, 1, 4);
  for (int i = 0; i < 4; i++) {
    int barHeight = 3 + (i * 2);
    int x = SCREEN_WIDTH - 20 + (i * 3);
    if (i < bars) {
      display->fillRect(x, 56 - barHeight, 2, barHeight, SSD1306_WHITE);
    } else {
      display->drawRect(x, 56 - barHeight, 2, barHeight, SSD1306_WHITE);
    }
  }
  
  display->display();
  resetActivity();
}

void DisplayManager::showConnecting() {
  if (!isInitialized) return;
  
  wake();
  display->clearDisplay();
  
  display->setTextSize(1);
  centerText("Connecting to WiFi...", 28);
  
  // Simple loading animation dots
  static int dots = 0;
  dots = (dots + 1) % 4;
  
  String loading = "";
  for (int i = 0; i < dots; i++) {
    loading += ".";
  }
  centerText(loading, 40);
  
  display->display();
  resetActivity();
}

void DisplayManager::showWiFiStatus(const String& status) {
  if (!isInitialized) return;
  
  wake();
  display->clearDisplay();
  
  display->setTextSize(1);
  centerText("WiFi Status:", 20);
  centerText(status, 35);
  
  display->display();
  resetActivity();
}

void DisplayManager::sleep() {
  if (!isInitialized || isAsleep) return;
  
  display->ssd1306_command(SSD1306_DISPLAYOFF);
  isAsleep = true;
  DEBUG_PRINTLN("Display sleep");
}

void DisplayManager::wake() {
  if (!isInitialized || !isAsleep) return;
  
  display->ssd1306_command(SSD1306_DISPLAYON);
  isAsleep = false;
  resetActivity();
  DEBUG_PRINTLN("Display wake");
}

void DisplayManager::update() {
  if (!isInitialized) return;
  
  // Auto-sleep after timeout
  if (!isAsleep && (millis() - lastActivity) > DISPLAY_TIMEOUT) {
    sleep();
  }
}

bool DisplayManager::isDisplayAsleep() {
  return isAsleep;
}

void DisplayManager::resetActivity() {
  lastActivity = millis();
}

void DisplayManager::centerText(const String& text, int16_t y) {
  if (!display) return;
  
  int16_t x1, y1;
  uint16_t w, h;
  display->getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  
  int16_t x = (SCREEN_WIDTH - w) / 2;
  display->setCursor(x, y);
  display->println(text);
}

void DisplayManager::drawBorder() {
  if (!display) return;
  display->drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
}

int16_t DisplayManager::getTextWidth(const String& text) {
  if (!display) return 0;
  
  int16_t x1, y1;
  uint16_t w, h;
  display->getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  return w;
}

void DisplayManager::truncateText(String& text, int maxWidth) {
  if (!display) return;
  
  while (getTextWidth(text) > maxWidth && text.length() > 0) {
    text = text.substring(0, text.length() - 1);
  }
  
  if (text.length() < text.length()) {
    text += "...";
  }
}