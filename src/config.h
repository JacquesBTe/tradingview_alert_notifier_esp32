#ifndef CONFIG_H
#define CONFIG_H

// Debug Mode
#ifndef DEBUG_MODE
    #define DEBUG_MODE 1
#endif

#if DEBUG_MODE
    #define DEBUG_PRINT(x) Serial.print(x)
    #define DEBUG_PRINTLN(x) Serial.println(x)
    #define DEBUG_PRINTF(x, ...) Serial.printf(x, __VA_ARGS__)
#else
    #define DEBUG_PRINT(x)
    #define DEBUG_PRINTLN(x)
    #define DEBUG_PRINTF(x, ...)
#endif

// WiFi Configuration
#ifndef WIFI_SSID
    #define WIFI_SSID "YOUR_WIFI_SSID"
#endif

#ifndef WIFI_PASSWORD
    #define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#endif

#define WIFI_CONNECT_TIMEOUT 30000  // 30 seconds
#define WIFI_RETRY_DELAY 500

// Make.com Configuration
#ifndef MAKE_WEBHOOK_URL
    #define MAKE_WEBHOOK_URL "https://hook.eu1.make.com/your-webhook-id"
#endif

#ifndef MAKE_FETCH_URL
    #define MAKE_FETCH_URL "https://hook.eu1.make.com/your-fetch-webhook-id"
#endif

// Hardware Pins
#ifndef BUZZER_PIN
    #define BUZZER_PIN 25
#endif

#ifndef BUTTON_PIN
    #define BUTTON_PIN 34
#endif

#ifndef LED_PIN
    #define LED_PIN 2
#endif

// I2C Pins for OLED
#define I2C_SDA 21
#define I2C_SCL 22

// Display Configuration
#ifndef SCREEN_WIDTH
    #define SCREEN_WIDTH 128
#endif

#ifndef SCREEN_HEIGHT
    #define SCREEN_HEIGHT 64
#endif

#ifndef OLED_ADDRESS
    #define OLED_ADDRESS 0x3C
#endif

// Timing Configuration
#ifndef POLL_INTERVAL
    #define POLL_INTERVAL 5000  // 5 seconds
#endif

#ifndef DISPLAY_TIMEOUT
    #define DISPLAY_TIMEOUT 30000  // 30 seconds
#endif

#define BUZZER_SHORT_BEEP 100
#define BUZZER_LONG_BEEP 500
#define BUZZER_FREQUENCY_LOW 800
#define BUZZER_FREQUENCY_MID 1000
#define BUZZER_FREQUENCY_HIGH 1500

// Alert Configuration
#define MAX_STORED_ALERTS 20
#define MAX_MESSAGE_LENGTH 50
#define ALERT_DISPLAY_TIME 10000  // 10 seconds

// Network Configuration
#define HTTP_TIMEOUT 10000  // 10 seconds
#define MAX_HTTP_RETRIES 3

// NTP Configuration
#define NTP_SERVER "pool.ntp.org"
#define NTP_OFFSET 0  // UTC
#define NTP_UPDATE_INTERVAL 60000  // 1 minute

// Version Info
#define FIRMWARE_VERSION "1.0.0"
#define DEVICE_NAME "TradingView Alert Monitor"

#endif // CONFIG_H