// 02 - Push Button with INPUT_PULLUP and Debounce
// Srasta Solutions - ESP32 Beginner's Guide (MIT License)
//
// Target: ESP32 DevKit (ESP-WROOM-32), arduino-esp32 core 3.x
// Wiring:
//   - Push button: one side -> GPIO 19, opposite side -> GND
//   - Onboard LED: GPIO 2 (toggles on every press)
// Note: Do NOT use GPIO 34, 35, 36, or 39 with INPUT_PULLUP (no internal pull-ups).

const int BUTTON_PIN = 19;
const int LED_PIN = 2;

const unsigned long DEBOUNCE_MS = 50;

bool ledState = false;
int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastChangeTime = 0;
unsigned long pressCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("Press the button wired to GPIO 19 and GND.");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastChangeTime = millis();
  }

  if (millis() - lastChangeTime > DEBOUNCE_MS) {
    if (reading != stableState) {
      stableState = reading;

      // Active-LOW: pressed when connected to GND
      if (stableState == LOW) {
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState ? HIGH : LOW);
        pressCount++;

        Serial.print("Button pressed (#");
        Serial.print(pressCount);
        Serial.print(") -> LED ");
        Serial.println(ledState ? "ON" : "OFF");
      }
    }
  }

  lastReading = reading;
}
