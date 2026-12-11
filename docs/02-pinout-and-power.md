# Pinout and power safety

Before wiring any sensor or display, learn which pins are safe, which pins affect booting, and why `5V` logic damages an ESP32.

![Powering ESP32 and 3.3V logic safety](../assets/power-and-3v3-safety.png)

## 1. 3.3V logic vs 5V power

- **Every ESP32 GPIO pin operates at `3.3V`**. None of the GPIOs are `5V` tolerant. Feeding a `5V` output signal directly into an ESP32 pin can permanently damage that pin or the whole chip.
- **USB / `VIN` (`5V` pin)** feeds the board's onboard voltage regulator, which steps `5V` down to `3.3V` for the ESP32 module.
- **`3V3` pin** outputs regulated `3.3V` (around `500 mA` total shared with the ESP32 itself). Use it only for small `3.3V` sensors or OLED displays—never for motors, relays, or long LED strips, and never connect `5V` directly to `3V3`.
- **Using `5V` sensors**: If a module outputs a `5V` digital signal (such as an `HC-SR04` echo pin), step the signal down to `3.3V` with a voltage divider (`1 kOhm` + `2 kOhm`) or use a bidirectional logic level shifter for `I2C`/`SPI`.

## 2. ESP32 pin categories

![ESP32 DevKit pinout and safe pin guide](../assets/esp32-pinout-safe-guide.png)

### Safest general-purpose pins

Use these first for LEDs, buttons, buzzers, and general digital I/O:
- `GPIO 4`, `GPIO 13`, `GPIO 16`, `GPIO 17`, `GPIO 18`, `GPIO 19`, `GPIO 21`, `GPIO 22`, `GPIO 23`, `GPIO 25`, `GPIO 26`, `GPIO 27`, `GPIO 32`, `GPIO 33`.
- Note: on ESP32-WROVER boards with PSRAM, `GPIO 16` and `GPIO 17` are reserved for PSRAM. On standard `ESP-WROOM-32` DevKits (without PSRAM), they are free.

### Input-only pins (`GPIO 34, 35, 36, 39`)

- On many boards `GPIO 36` is labeled `VP` and `GPIO 39` is labeled `VN`.
- They **cannot output signals** (`pinMode(..., OUTPUT)` and `digitalWrite()` do nothing).
- They **do not have internal pull-up or pull-down resistors** (`INPUT_PULLUP` has no effect). Wire an external `10 kOhm` resistor if you connect a button to these pins.
- They are great for analog sensors (`ADC1`) because they work even when Wi-Fi is active.

### Strapping / boot pins (`GPIO 0, 2, 5, 12, 15`)

The ESP32 reads these pins during power-on or reset to decide boot mode and flash voltage:
- `GPIO 12`: Must not be pulled `HIGH` at boot on `3.3V`-flash boards, or the chip fails to boot (`flash read err` / boot loop).
- `GPIO 2`: Usually wired to the onboard blue LED; an external pull-up here can block uploads.
- `GPIO 0`: Pulling `LOW` at reset puts the chip into firmware download mode (connected to the `BOOT` button).
- `GPIO 5`, `GPIO 14`, `GPIO 15`: Output brief PWM or debug signals during boot.

Save strapping pins for last, or test that your circuit still boots and uploads with them connected.

### Pins to avoid (`GPIO 1, 3` and `GPIO 6–11`)

- `GPIO 1` (`TX0`) and `GPIO 3` (`RX0`): Used by USB serial and flashing. Leave them unconnected if you use `Serial`.
- `GPIO 6–11` (`CLK, D0, D1, D2, D3, CMD` on 38-pin boards): Connected internally to the SPI flash memory chip. Using them in your code crashes the ESP32 immediately.

### Analog input pins (`ADC1` vs `ADC2`)

- **Use `ADC1` (`GPIO 32, 33, 34, 35, 36, 39`)** whenever possible.
- **`ADC2` (`GPIO 0, 2, 4, 12, 13, 14, 15, 25, 26, 27`) shares hardware with the Wi-Fi radio** and cannot be used for `analogRead()` while Wi-Fi is active.

Next: [Digital I/O, ADC, and PWM](03-digital-analog-pwm.md)
