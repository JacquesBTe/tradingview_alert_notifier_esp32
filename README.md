# 📈 TradingView ESP32 Alert Notifier

A real-time alert notification system that bridges TradingView alerts to a physical ESP32 device with OLED display and buzzer notifications.


[![Platform](https://img.shields.io/badge/Platform-ESP32-blue)](https://www.espressif.com/en/products/socs/esp32)
[![Framework](https://img.shields.io/badge/Framework-Arduino-green)](https://www.arduino.cc/)
[![Build](https://img.shields.io/badge/Build-PlatformIO-orange)](https://platformio.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow)](LICENSE)

## 🎯 Features

- ✅ Real-time TradingView alert notifications
- ✅ 0.96" OLED display for visual alerts
- ✅ Piezoelectric buzzer for audio notifications
- ✅ WiFi connectivity
- ✅ Support for multiple alert types (BUY/SELL/LONG/SHORT)
- ✅ Alert history storage (last 20 alerts)
- ✅ Button interface for reviewing alerts
- ✅ Auto-display sleep mode
- ✅ Visual and audio differentiation for alert types
- ✅ Make.com webhook integration

## 📸 Demo

![Device Photo](docs/images/device_photo.jpg)

[View Demo Video](https://youtube.com/your-demo-video)

## 🛠️ Hardware Requirements

| Component | Quantity | Notes |
|-----------|----------|-------|
| ESP32 Development Board | 1 | DOIT DevKit V1, NodeMCU-32S, or similar |
| 0.96" OLED Display (I2C) | 1 | SSD1306 128x64 pixels |
| Piezoelectric Buzzer | 1 | Active or passive buzzer |
| Push Button | 1 | Optional, for reviewing alerts |
| Jumper Wires | Several | For connections |
| Breadboard | 1 | For prototyping |

## 📐 Wiring Diagram

### OLED Display (I2C)
| OLED Pin | ESP32 Pin |
|----------|-----------|
| VCC | 3.3V |
| GND | GND |
| SCL | GPIO22 |
| SDA | GPIO21 |

### Buzzer
| Buzzer Pin | ESP32 Pin |
|------------|-----------|
| Positive | GPIO25 |
| Negative | GND |

### Button (Optional)
| Button Pin | ESP32 Pin |
|------------|-----------|
| One side | GPIO34 |
| Other side | GND |



## 🚀 Quick Start

### Prerequisites

1. [PlatformIO](https://platformio.org/install) installed (VS Code recommended)
2. [Make.com](https://www.make.com) account (free tier works)
3. TradingView account with webhook capability (Pro+ required)

### Installation

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/tradingview-esp32-alerts.git
   cd tradingview-esp32-alerts

2. **Configure credentials** 
    cp .env.example .env

3. **Configure Make.com**
    - get webhook from make.com

4.  **Upload to ESP32**
    - build and test


## Serial Monitor Test Commands
## When connected via serial monitor (115200 baud):

# Type test - Trigger a test alert
# Type status - Show system status
# Type clear - Clear alert history
# Type restart - Restart ESP32

### JSOn format:

{
  "ticker": "{{ticker}}",
  "price": {{close}},
  "action": "{{strategy.order.action}}",
  "time": "{{timenow}}",
  "exchange": "{{exchange}}",
  "message": "{{strategy.order.comment}}"
}