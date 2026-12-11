// 01 - Blink and Serial Monitor
// Srasta Solutions - ESP32 Beginner's Guide (MIT License)
//
// Target: ESP32 DevKit (ESP-WROOM-32), arduino-esp32 core 3.x
// Hardware: Onboard LED on GPIO 2 (no external wiring needed).
// Serial Monitor baud rate: 115200

const int LED_PIN = 2;
unsigned long tickCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  delay(300);
  Serial.println("ESP32 ready. Starting blink loop...");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  Serial.print("LED ON  | Tick: ");
  Serial.println(++tickCount);
  delay(500);

  digitalWrite(LED_PIN, LOW);
  Serial.print("LED OFF | Tick: ");
  Serial.println(tickCount);
  delay(500);
}
