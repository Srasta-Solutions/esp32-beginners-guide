# Common mistakes to avoid

Most "broken" ESP32 boards and erratic sensor readings come from a small set of hardware, pinout, and upload traps. Review these before powering your circuit.

![Top ESP32 beginner mistakes: wrong vs right](../assets/common-mistakes-wrong-vs-right.png)

## Hardware and power mistakes

### 1. Feeding `5V` into a `3.3V` GPIO pin
- **Wrong**: Wiring a `5V` sensor output (like an `HC-SR04` Echo pin or `5V` UART `TX`) straight into an ESP32 GPIO.
- **Right**: Use `3.3V`-native sensors when possible, or drop `5V` outputs down to `3.3V` with a voltage divider (`1 kOhm` + `2 kOhm`) or a logic level shifter.

### 2. Powering motors, relays, or large LED strips from the `3V3` pin
- **Wrong**: Connecting a servo, DC motor, relay coil, or high-power NeoPixel strip to the ESP32 `3V3` or `VIN` pin over USB. The board resets mid-run (`Brownout detector was triggered`) or overheats the regulator.
- **Right**: Power high-current loads from an external `5V` supply and connect the external supply's `GND` to the ESP32 `GND`.

### 3. Connecting `5V` to the `3V3` pin
- **Wrong**: Wiring a `5V` power adapter or battery pack into `3V3`. That bypasses the regulator and destroys the ESP32 immediately.
- **Right**: Connect regulated `5V` only to `VIN`/`5V` (or use the USB port).

### 4. Forgetting common ground (`GND`)
- **Wrong**: Powering an external sensor or servo from a battery/supply without tying its negative terminal (`GND`) to the ESP32 `GND`. Signals have no shared voltage reference and behave randomly.
- **Right**: Always connect all `GND` rails together.

## Pin selection mistakes

### 5. Leaving button inputs floating
- **Wrong**: Wiring a button to `GPIO 19` with `pinMode(19, INPUT)` and no pull-up or pull-down resistor. `digitalRead()` flickers randomly whenever your hand comes near the wire.
- **Right**: Wire the button between `GPIO 19` and `GND`, and use `pinMode(19, INPUT_PULLUP)`.

### 6. Using `INPUT_PULLUP` or `OUTPUT` on `GPIO 34, 35, 36, 39`
- **Wrong**: Wiring an LED or an internal-pull-up button to `GPIO 34–39`. Those four pins are hardware input-only and have no internal pull-up/pull-down resistors.
- **Right**: Use `GPIO 34–39` only for analog sensors (`ADC1`) or digital inputs that have an external `10 kOhm` pull-up/pull-down resistor.

### 7. Using `ADC2` pins alongside Wi-Fi
- **Wrong**: Reading an analog sensor on `GPIO 4, 12, 13, 14, 15, 25, 26, 27` after calling `WiFi.begin()`. `analogRead()` fails or clashes with the Wi-Fi radio.
- **Right**: Put analog sensors on **`ADC1` (`GPIO 32, 33, 34, 35, 36, 39`)** whenever Wi-Fi is enabled.

### 8. Pulling strapping pins (`GPIO 0, 2, 5, 12, 15`) at boot
- **Wrong**: Wiring an active-HIGH sensor or external pull-up to `GPIO 12` (causes flash voltage mismatch and boot loops) or `GPIO 2` (blocks serial uploads).
- **Right**: Use safe GPIOs (`16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33`) first, and check strapping requirements before attaching anything to `0, 2, 5, 12, 15`.

### 9. Using internal SPI flash pins (`GPIO 6–11`)
- **Wrong**: Trying to blink an LED or read a button on `CLK, D0, D1, D2, D3, CMD` (`GPIO 6–11` on 38-pin DevKit boards). The chip immediately crashes and reboots.
- **Right**: Leave `GPIO 6–11` completely unconnected.

## Code and upload mistakes

### 10. Using a charge-only USB cable
- **Wrong**: Plugging in a micro-USB or USB-C cable from a power bank or phone charger and wondering why no `COM` or `/dev/tty*` port appears.
- **Right**: Use a known data cable and verify the `CP2102` or `CH340` USB-to-UART driver is installed.

### 11. Copying `arduino-esp32` 2.x PWM code into core 3.x
- **Wrong**: Pasting older tutorials that call `ledcSetup()` and `ledcAttachPin()` into Arduino IDE with `esp32` core 3.x installed (`'ledcSetup' was not declared in this scope`).
- **Right**: Use the 3.x API: `ledcAttach(pin, freq, resolutionBits)` and `ledcWrite(pin, duty)`.

### 12. Blocking the loop with `delay()` while reading buttons or serving Wi-Fi
- **Wrong**: Putting `delay(1000)` inside `loop()` and wondering why button clicks are missed or web pages time out.
- **Right**: Use `millis()` timers for non-blocking delays (see [02_button_pullup_debounce.ino](../examples/02_button_pullup_debounce/02_button_pullup_debounce.ino)).

Next: [Frequently asked questions (FAQ)](07-faq.md)
