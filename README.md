# ESP32 Beginner's Guide

![Board](https://img.shields.io/badge/Board-ESP32--WROOM--32-2563EB)
![Core](https://img.shields.io/badge/arduino--esp32-3.x-15803D)
![License](https://img.shields.io/badge/License-MIT-475569)

A step-by-step guide to getting started with the ESP32 (`ESP-WROOM-32` DevKit boards) using the Arduino IDE and `arduino-esp32` core 3.x. Covers drivers, safe pin selection, digital and analog I/O, I2C peripherals, Wi-Fi basics, common mistakes to avoid, and frequently asked questions.

![ESP32 DevKit pinout and safe pin guide](assets/esp32-pinout-safe-guide.png)

## Learning path

Read the chapters in order if this is your first ESP32 project, or jump straight to the troubleshooting and reference pages.

1. [Setup and USB drivers](docs/01-setup-and-drivers.md) — Install Arduino IDE, `esp32` core 3.x, and `CP2102` / `CH340` drivers, then run your first blink sketch.
2. [Pinout and power safety](docs/02-pinout-and-power.md) — Understand `3.3V` logic limits, `VIN` vs `3V3`, strapping pins, input-only pins, and `ADC1` vs `ADC2`.
3. [Digital I/O, ADC, and PWM](docs/03-digital-analog-pwm.md) — Read buttons cleanly with `INPUT_PULLUP`, measure analog inputs, and dim LEDs with the 3.x `ledcAttach()` API.
4. [I2C and SPI peripherals](docs/04-i2c-spi-peripherals.md) — Wire displays and sensors on `GPIO 21` / `GPIO 22` and find missing I2C addresses.
5. [Wi-Fi and local web server](docs/05-wifi-web-basics.md) — Connect to Wi-Fi, avoid `ADC2` conflicts, and toggle an LED from your browser.
6. [Common mistakes to avoid](docs/06-common-mistakes.md) — Hardware, pinout, upload, and `arduino-esp32` 2.x-vs-3.x pitfalls with exact fixes.
7. [Frequently asked questions (FAQ)](docs/07-faq.md) — Answers for driver errors, `Failed to connect`, brownout resets, compile errors, and power questions.
8. [Printable quick reference](docs/quick-reference.md) — One-page pin cheat sheet and pre-power checklist.

## Example sketches

Every module includes a ready-to-open Arduino sketch folder under `examples/`:

| Sketch | Topic | Key pins |
| --- | --- | --- |
| [01_blink_and_serial](examples/01_blink_and_serial/01_blink_and_serial.ino) | Onboard LED blink and Serial Monitor | `GPIO 2` |
| [02_button_pullup_debounce](examples/02_button_pullup_debounce/02_button_pullup_debounce.ino) | Button with `INPUT_PULLUP` and debounce | `GPIO 19`, `GPIO 2` |
| [03_adc_and_pwm_fade](examples/03_adc_and_pwm_fade/03_adc_and_pwm_fade.ino) | Potentiometer `ADC1` read and 3.x PWM LED fade | `GPIO 34`, `GPIO 18` |
| [04_i2c_scanner_and_oled](examples/04_i2c_scanner_and_oled/04_i2c_scanner_and_oled.ino) | I2C bus scanner and SSD1306 OLED output | `GPIO 21` (`SDA`), `GPIO 22` (`SCL`) |
| [05_wifi_web_led](examples/05_wifi_web_led/05_wifi_web_led.ino) | Wi-Fi station mode and browser LED toggle | `GPIO 2` |

## ESP32 variants note

This guide targets the classic **ESP32 (`ESP-WROOM-32`)** 30-pin and 38-pin DevKit boards using Arduino IDE. Newer variants such as **ESP32-S3** and **ESP32-C3** have different pin numbers, native USB (`CDC on Boot`), and RISC-V or dual-core architectures—always check your exact board's pinout diagram before wiring. For alternative toolchains, you can also program the ESP32 with PlatformIO, Espressif's ESP-IDF, or MicroPython once you understand the hardware basics here.

## Next project

Once you finish these fundamentals, build a complete hardware mini-game with OLED graphics, debounced button input, and buzzer sound effects in [Srasta-Solutions/Dino-Run-Game](https://github.com/Srasta-Solutions/Dino-Run-Game).

## License

Released under the [MIT License](LICENSE) by Srasta Solutions. See [CONTRIBUTING.md](CONTRIBUTING.md) if you would like to add improvements or fixes.
