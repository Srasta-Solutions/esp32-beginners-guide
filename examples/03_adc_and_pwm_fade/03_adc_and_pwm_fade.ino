// 03 - ADC1 Analog Read and PWM LED Dimming (arduino-esp32 3.x)
// Srasta Solutions - ESP32 Beginner's Guide (MIT License)
//
// Requires arduino-esp32 core 3.x (uses ledcAttach/ledcWrite instead of removed 2.x ledcSetup).
// Wiring:
//   - Potentiometer outer pins -> 3V3 and GND (NEVER 5V!)
//   - Potentiometer middle wiper -> GPIO 34 (ADC1_CH6, safe with Wi-Fi)
//   - External LED anode (+) -> 220-330 Ohm resistor -> GPIO 18
//   - External LED cathode (-) -> GND

const int POT_PIN = 34;
const int LED_PIN = 18;

const int PWM_FREQ_HZ = 5000;
const int PWM_RESOLUTION_BITS = 8; // 0 to 255

unsigned long lastLogMs = 0;

void setup() {
  Serial.begin(115200);
  ledcAttach(LED_PIN, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);

  Serial.println("Turn the potentiometer to fade the LED on GPIO 18.");
}

void loop() {
  int rawAdc = analogRead(POT_PIN);               // 12-bit: 0 to 4095
  int duty = map(rawAdc, 0, 4095, 0, 255);        // 8-bit:  0 to 255

  ledcWrite(LED_PIN, duty);

  if (millis() - lastLogMs >= 200) {
    lastLogMs = millis();
    Serial.print("ADC (0-4095): ");
    Serial.print(rawAdc);
    Serial.print(" | PWM duty (0-255): ");
    Serial.println(duty);
  }
}
