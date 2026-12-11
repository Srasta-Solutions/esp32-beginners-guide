# Digital I/O, ADC, and PWM

This chapter covers reading buttons reliably, reading analog sensors with the ESP32's 12-bit ADC, and dimming LEDs under `arduino-esp32` 3.x.

## 1. Reading a button with `INPUT_PULLUP`

Never leave a digital input pin unconnected ("floating"). An unconnected pin picks up electrical noise and flips randomly between `HIGH` and `LOW`.

Instead of wiring an external resistor, use the ESP32's built-in pull-up resistor on standard GPIOs (`GPIO 19` in the example below):

1. Connect one side of the push button to `GPIO 19`.
2. Connect the opposite side to `GND`.
3. Set `pinMode(19, INPUT_PULLUP);` in `setup()`.

With `INPUT_PULLUP`:
- Button **not pressed**: `digitalRead(19)` returns `HIGH`.
- Button **pressed**: `digitalRead(19)` returns `LOW`.

Remember that `GPIO 34, 35, 36, 39` lack internal pull-up resistors, so avoid them for `INPUT_PULLUP` buttons unless you add a `10 kOhm` resistor to `3V3`.

Try the complete debounced button sketch in [02_button_pullup_debounce.ino](../examples/02_button_pullup_debounce/02_button_pullup_debounce.ino).

## 2. Reading analog voltages (`ADC1`)

Unlike an Arduino Uno (10-bit `0–1023`, `0–5V`), the ESP32 ADC defaults to **12-bit resolution (`0–4095`)** across `0–3.3V`.

```cpp
int raw = analogRead(34); // 0 to 4095 on GPIO 34 (ADC1)
```

Key rules for beginners:
- Always choose **`ADC1`** pins (`32, 33, 34, 35, 36, 39`) so your sensor keeps working if you add Wi-Fi later.
- Never feed more than `3.3V` into an ADC pin (connect a potentiometer's outer pins to `3V3` and `GND`, and the middle wiper pin to `GPIO 34`).

## 3. PWM LED dimming (`arduino-esp32` 3.x API)

The ESP32 uses the `LEDC` peripheral for PWM (analog-style dimming). **In `arduino-esp32` 3.0+, the old `ledcSetup()` and `ledcAttachPin()` functions were removed.** Use `ledcAttach()` and `ledcWrite()` with the GPIO pin number directly:

```cpp
const int LED_PIN = 18;

void setup() {
  ledcAttach(LED_PIN, 5000, 8); // pin 18, 5000 Hz, 8-bit (0-255)
}

void loop() {
  ledcWrite(LED_PIN, 128); // 50% duty cycle on pin 18
}
```

You can also use `analogWrite(pin, value)` for basic `8`-bit PWM, or `tone(pin, freq, duration)` and `noTone(pin)` for passive buzzers (both built into core 3.x).

Try [03_adc_and_pwm_fade.ino](../examples/03_adc_and_pwm_fade/03_adc_and_pwm_fade.ino) to dim an external LED (with a `220 Ohm`–`330 Ohm` series resistor) using a potentiometer.

Next: [I2C and SPI peripherals](04-i2c-spi-peripherals.md)
