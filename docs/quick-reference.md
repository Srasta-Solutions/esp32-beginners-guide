# ESP32 quick reference

One-page checklist before you wire or flash a project.

## Safe pin cheat sheet (`ESP-WROOM-32`)

| Purpose | Recommended pins | Avoid |
| --- | --- | --- |
| Digital I/O & PWM | `4, 13, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33` | `6–11` (internal flash), `1, 3` (`Serial`) |
| Analog input (`ADC1`, Wi-Fi safe) | `32, 33, 34, 35, 36 (VP), 39 (VN)` | `ADC2` pins (`0, 2, 4, 12–15, 25–27`) when Wi-Fi is on |
| Input-only (external pull-up needed) | `34, 35, 36, 39` | Using them as `OUTPUT` or `INPUT_PULLUP` |
| I2C default | `21` (`SDA`), `22` (`SCL`) | `5V` pull-ups without level shifting |
| SPI default (`VSPI`) | `23` (`MOSI`), `19` (`MISO`), `18` (`SCK`), `5` (`CS`) | `6–11` |
| Strapping / boot pins (use carefully) | `0, 2, 5, 12, 15` | External pull-up on `12` or `2` |

## Pre-power checklist

1. Is every signal going into an ESP32 GPIO **`3.3V` or lower**?
2. Are motors, relays, and large LED strips powered from an external supply rather than `3V3`?
3. Are all grounds (`GND`) connected together?
4. Are `GPIO 6–11` (`CLK, D0–D3, CMD`) completely disconnected?
5. Is `GPIO 12` free of pull-ups that could hold it `HIGH` at boot?

## `arduino-esp32` 3.x API reminder

- **Serial**: `Serial.begin(115200);`
- **Button**: `pinMode(19, INPUT_PULLUP);` (pressed = `LOW`)
- **PWM**: `ledcAttach(pin, 5000, 8);` then `ledcWrite(pin, duty);` (`ledcSetup` was removed in 3.0)
- **Buzzer**: `tone(pin, freq, duration);` and `noTone(pin);`
