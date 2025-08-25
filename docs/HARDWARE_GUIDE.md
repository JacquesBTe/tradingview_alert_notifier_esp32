# Hardware Connection Guide

## 📌 Pin Connection Schematic

### ESP32 Pin Mappings

ESP32 DEVKIT V1 (30 PIN)
┌─────────────────────────┐
│ EN         [ ][ ] GPIO23 │
│ GPIO36     [ ][ ] GPIO22 │ ← SCL (OLED)
│ GPIO39     [ ][ ] GPIO1  │
│ GPIO34     [ ][ ] GPIO3  │ ← Button (Optional)
│ GPIO35     [ ][ ] GPIO21 │ ← SDA (OLED)
│ GPIO32     [ ][ ] GND    │ ← GND (Common)
│ GPIO33     [ ][ ] GPIO19 │
│ GPIO25     [ ][ ] GPIO18 │ ← Buzzer Signal
│ GPIO26     [ ][ ] GPIO5  │
│ GPIO27     [ ][ ] GPIO17 │
│ GPIO14     [ ][ ] GPIO16 │
│ GPIO12     [ ][ ] GPIO4  │
│ GND        [ ][ ] GPIO0  │
│ GPIO13     [ ][ ] GPIO2  │ ← Built-in LED
│ GPIO9      [ ][ ] GPIO15 │
│ GPIO10     [ ][ ] GPIO8  │
│ GPIO11     [ ][ ] GPIO7  │
│ VIN        [ ][ ] GPIO6  │
│ 3.3V       [ ][ ] 3.3V   │ ← VCC (OLED)
│ GND        [ ][ ] GND    │ ← GND (Buzzer)
└─────────────────────────┘

## 🔌 Component Connections

### 1. OLED Display (0.96" I2C SSD1306)

OLED SSD1306          ESP32
┌──────────┐         ┌──────────┐
│ VCC      │────────►│ 3.3V     │
│ GND      │────────►│ GND      │
│ SCL      │────────►│ GPIO22   │
│ SDA      │────────►│ GPIO21   │
└──────────┘         └──────────┘
**Pin Details:**
- **VCC**: Power supply (3.3V) - DO NOT use 5V unless your OLED supports it
- **GND**: Ground (any GND pin on ESP32)
- **SCL**: I2C Clock Line - GPIO22 (default ESP32 I2C SCL)
- **SDA**: I2C Data Line - GPIO21 (default ESP32 I2C SDA)

### 2. Piezoelectric Buzzer
Buzzer                ESP32
┌──────────┐         ┌──────────┐
│ Positive │────────►│ GPIO25   │
│ Negative │────────►│ GND      │
└──────────┘         └──────────┘

**Pin Details:**
- **Positive (+)**: Signal pin - GPIO25 (PWM capable)
- **Negative (-)**: Ground (any GND pin on ESP32)

**Note:** If using an active buzzer, connect directly. For passive buzzer, you may need a transistor for louder sound.

### 3. Push Button (Optional)

Button                ESP32
┌──────────┐         ┌──────────┐
│ Pin 1    │────────►│ GPIO34   │
│ Pin 2    │────────►│ GND      │
└──────────┘         └──────────┘

**Pin Details:**
- **GPIO34**: Input only pin (has internal pull-up)
- **GND**: Ground connection
- No external pull-up resistor needed (using internal)

### 4. Status LED (Built-in)


## 📊 Pin Assignment Table

| GPIO | Function | Component | Direction | Notes |
|------|----------|-----------|-----------|-------|
| GPIO2 | Status LED | Built-in LED | OUTPUT | Blinks during network activity |
| GPIO21 | I2C SDA | OLED Display | I/O | Default I2C data line |
| GPIO22 | I2C SCL | OLED Display | I/O | Default I2C clock line |
| GPIO25 | PWM Signal | Buzzer | OUTPUT | PWM for tone generation |
| GPIO34 | Button Input | Push Button | INPUT | Input only pin, internal pull-up |
| 3.3V | Power | OLED VCC | POWER | 3.3V power supply |
| GND | Ground | All components | GROUND | Common ground |

## 🔧 Alternative Pin Configurations

If default pins are unavailable, you can use these alternatives:

### Alternative I2C Pins
```cpp
// In config.h, change:
#define I2C_SDA 33  // Alternative SDA
#define I2C_SCL 32  // Alternative SCL

// In setup():
Wire.begin(I2C_SDA, I2C_SCL);


Alternative Buzzer Pins (PWM Capable)

GPIO18, GPIO19, GPIO23
GPIO26, GPIO27
GPIO32, GPIO33

Alternative Button Pins (Input Capable)

GPIO35, GPIO36, GPIO39 (input only)
GPIO13, GPIO14, GPIO15 (input/output)

🎯 ESP32 Board Variants
ESP32 DOIT DevKit V1 (30 pins)
Default configuration as shown above
ESP32 NodeMCU-32S (38 pins)
Same GPIO assignments, different physical layout
Additional pins: GPIO6-11 (usually connected to flash)
ESP32-WROOM-32 Module
Raw module pinout:
- I2C: GPIO21 (SDA), GPIO22 (SCL)
- Buzzer: Any PWM capable pin
- Button: Any GPIO with input capability
⚡ Power Considerations
Current Requirements
ComponentCurrent DrawVoltageESP3280-240mA3.3VOLED Display20-30mA3.3VBuzzer30mA3.3VTotal~130-300mA3.3V
Power Supply Options

USB Power: 5V from computer/adapter (regulated to 3.3V on board)
VIN Pin: 5-12V external power supply
3.3V Pin: Direct 3.3V supply (must be regulated)

 Hardware Setup Tips
1. Breadboard Layout
        [ESP32 DevKit]
            ║
    ╔═══════╬═══════╗
    ║       ║       ║
    ║   [OLED]      ║
    ║               ║
    ║   [BUZZER]    ║
    ║               ║
    ║   [BUTTON]    ║
    ╚═══════════════╝
2. Wire Length Recommendations

I2C lines (SDA/SCL): Keep under 30cm for stability
Buzzer wire: Can be longer (up to 50cm)
Use twisted pair for I2C if longer distances needed

3. Pull-up Resistors

I2C lines: Usually included on OLED module (4.7kΩ)
Button: Using internal pull-up (no external needed)

4. Decoupling Capacitors (Optional but recommended)

Add 100nF ceramic capacitor between VCC and GND near OLED
Helps reduce noise and improve stability

🔍 Troubleshooting Connections
OLED Not Detected
cpp// I2C Scanner Code - Upload this to test
#include <Wire.h>

void setup() {
    Serial.begin(115200);
    Wire.begin(21, 22);  // SDA, SCL
    
    Serial.println("\nI2C Scanner");
    byte error, address;
    int nDevices = 0;
    
    for(address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        error = Wire.endTransmission();
        
        if (error == 0) {
            Serial.print("I2C device found at 0x");
            Serial.println(address, HEX);
            nDevices++;
        }
    }
    
    if (nDevices == 0)
        Serial.println("No I2C devices found");
}

void loop() {}
Expected output: I2C device found at 0x3C (or 0x3D)
Buzzer Not Working

Check polarity (+ to GPIO25, - to GND)
Test with simple tone:

cppvoid setup() {
    pinMode(25, OUTPUT);
    tone(25, 1000, 1000);  // 1kHz for 1 second
}
Button Not Responding

Verify GPIO34 connection
Check button with multimeter for continuity
Test with simple code:

cppvoid setup() {
    pinMode(34, INPUT_PULLUP);
    Serial.begin(115200);
}

void loop() {
    Serial.println(digitalRead(34));
    delay(100);
}
📝 Component Purchase Links
Recommended Components
ComponentSpecificationsExample LinksESP32 DevKitDOIT DevKit V1 or similarAmazon / AliExpressOLED Display0.96" I2C SSD1306 128x64Amazon / AdafruitBuzzer5V Active Piezo BuzzerAmazonButton6mm Tactile Push ButtonAmazonJumper WiresMale-to-Male and Male-to-FemaleAmazonBreadboard830 pointsAmazon
Optional Upgrades

Larger Display: 1.3" OLED SH1106 (change driver in code)
Louder Buzzer: Add small amplifier module
Multiple Buttons: Add more control options
Case/Enclosure: 3D printed or purchased project box

🎨 Custom PCB Design
For a permanent installation, consider creating a custom PCB:
Schematic Connections
ESP32 Module
├── Power Circuit
│   ├── 5V Input (USB/VIN)
│   ├── 3.3V Regulator
│   └── Decoupling Capacitors
├── I2C Bus
│   ├── SDA (GPIO21) ──[4.7kΩ]── 3.3V
│   ├── SCL (GPIO22) ──[4.7kΩ]── 3.3V
│   └── OLED Connector
├── Buzzer Circuit
│   ├── GPIO25 ──[100Ω]── Buzzer+
│   └── GND ────────────── Buzzer-
└── Input Circuit
    ├── GPIO34 ──[Button]── GND
    └── Internal Pull-up Active
📚 Additional Resources

ESP32 Pinout Reference
I2C Communication Guide
SSD1306 OLED Tutorial
ESP32 PWM Guide


Note: Always double-check connections before powering on. Incorrect wiring may damage components.

This comprehensive pin schematic guide includes:
- Visual ASCII representation of ESP32 pinout
- Detailed connection tables for each component
- GPIO assignments with explanations
- Alternative pin configurations
- Power requirements and considerations
- Troubleshooting code snippets
- Component purchase recommendations
- PCB design suggestions

The guide is formatted for easy reading on GitHub and provides all the technical details someone would need to wire up the project correctly!RetryClaude can make mistakes. Please double-check responses.