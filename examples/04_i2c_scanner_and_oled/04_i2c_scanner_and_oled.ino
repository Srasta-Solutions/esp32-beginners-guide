// 04 - I2C Bus Scanner and SSD1306 OLED Test
// Srasta Solutions - ESP32 Beginner's Guide (MIT License)
//
// Wiring:
//   - OLED VCC -> 3V3
//   - OLED GND -> GND
//   - OLED SDA -> GPIO 21
//   - OLED SCL -> GPIO 22
//
// Note: The I2C scanner works with built-in Wire.h alone.
// Install "Adafruit GFX Library" and "Adafruit SSD1306" in Library Manager
// to also display a test message on an SSD1306 OLED.

#include <Wire.h>

#if __has_include(<Adafruit_GFX.h>) && __has_include(<Adafruit_SSD1306.h>)
  #define HAS_SSD1306 1
  #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>
  Adafruit_SSD1306 display(128, 64, &Wire, -1);
#else
  #define HAS_SSD1306 0
#endif

const int OLED_SDA = 21;
const int OLED_SCL = 22;

uint8_t detectedAddress = 0;

void scanI2C() {
  Serial.println("Scanning I2C bus on SDA=21, SCL=22...");
  int foundCount = 0;
  detectedAddress = 0;

  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    uint8_t err = Wire.endTransmission();

    if (err == 0) {
      Serial.print("Found I2C device at 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
      if (address == 0x3C || address == 0x3D) {
        detectedAddress = address;
      }
      foundCount++;
    }
  }

  if (foundCount == 0) {
    Serial.println("No I2C devices found. Check VCC=3V3, GND, SDA=21, SCL=22.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);

  Wire.begin(OLED_SDA, OLED_SCL);
  scanI2C();

#if HAS_SSD1306
  uint8_t oledAddr = (detectedAddress != 0) ? detectedAddress : 0x3C;
  if (display.begin(SSD1306_SWITCHCAPVCC, oledAddr)) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 8);
    display.println("ESP32 I2C OK");
    display.print("OLED addr: 0x");
    display.println(oledAddr, HEX);
    display.display();
    Serial.println("OLED test frame rendered.");
  } else {
    Serial.println("SSD1306 initialization failed.");
  }
#else
  Serial.println("Install Adafruit GFX & Adafruit SSD1306 to enable the OLED test.");
#endif
}

void loop() {
  delay(5000);
  scanI2C();
}
