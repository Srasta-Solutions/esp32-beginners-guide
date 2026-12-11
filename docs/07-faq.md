# Frequently asked questions (FAQ)

## Drivers and upload errors

### My ESP32 power LED lights up, but no COM / serial port appears. Why?
1. **Charge-only USB cable**: Many cables only have power wires. Try a different USB cable that you know transfers data with a phone or another device.
2. **Missing USB driver**: Check the small chip near the USB connector:
   - `CP2102` -> install the Silicon Labs CP210x VCP driver.
   - `CH340` -> install the WCH CH341SER driver.
3. **Linux `brltty` conflict**: On Ubuntu/Debian, `brltty` can claim `CH340` adapters. Check `dmesg | grep tty` and remove `brltty` if not needed, and verify your user is in the `dialout` group.

### Arduino IDE fails with `A fatal error occurred: Failed to connect to ESP32: Timed out waiting for packet header`
Follow [the upload troubleshooting flowchart](../assets/upload-troubleshooting-flow.png):
1. Hold the **`BOOT`** button when `Connecting......` appears in the console, and release it once upload percentage starts moving (or after ~2 seconds).
2. Unplug any wires attached to `GPIO 0`, `GPIO 2`, and `GPIO 12`.
3. Lower `Tools` > `Upload Speed` from `921600` to `115200`.

### Serial Monitor shows garbled symbols (``) instead of readable text
Your Serial Monitor baud rate does not match `Serial.begin(...)` in the sketch. Set the Serial Monitor dropdown to `115200` baud (note that the ESP32's hardware bootloader always prints a few boot bytes at `115200` baud—press `EN` to see clean output).

### Serial Monitor prints `Brownout detector was triggered` and keeps rebooting
The `3.3V` rail dipped below the brownout threshold—most often when Wi-Fi turns on or when a heavy load is powered from USB/`3V3`.
- Try a shorter USB cable and plug directly into a motherboard/laptop USB port instead of an unpowered hub.
- Disconnect motors, servos, or high-current LED strips from the ESP32 `3V3` pin and give them their own power supply with shared `GND`.

---

## Code and `arduino-esp32` 3.x errors

### Why do old online tutorials fail to compile with `'ledcSetup' was not declared in this scope` or `'ledcAttachPin' was not declared`?
Espressif released **`arduino-esp32` 3.0+** with breaking PWM API changes. Many older blog posts target 2.x. Replace:
```cpp
// Old 2.x code (fails on 3.x)
ledcSetup(0, 5000, 8);
ledcAttachPin(18, 0);
ledcWrite(0, 128);
```
with:
```cpp
// New 3.x code
ledcAttach(18, 5000, 8);
ledcWrite(18, 128);
```
Also note that `tone()` and `noTone()` are built in starting in 3.0, so third-party `ESP32Servo` / tone workarounds are no longer needed for basic buzzer tones.

### My sketch fails with `Sketch too big; see ...`
Wi-Fi + BLE + large graphics libraries can exceed the default `1.2 MB` app partition (`Default 4MB with spiffs`). In Arduino IDE, open `Tools` > `Partition Scheme` and switch to **`Huge APP (3MB No OTA/1MB SPIFFS)`** or **`Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)`**.

---

## Pins, sensors, and power

### Can I power an ESP32 from a battery or a `5V` phone charger?
- **5V USB phone charger**: Yes, plug into the USB port (or regulated `5V` into `VIN` + `GND`).
- **9V battery**: Not recommended. Linear regulators on cheap DevKits waste excess voltage as heat and `9V` alkaline batteries drain fast.
- **3.7V LiPo cell**: Do not wire `3.7V` directly to `3V3` (`4.2V` when full exceeds `3.6V` max for the ESP32). Use a board with a built-in LiPo charger/regulator or a proper `3.3V` buck/LDO regulator.

### Can I use `analogRead()` with Wi-Fi enabled?
Yes, as long as you use **`ADC1` pins (`GPIO 32, 33, 34, 35, 36, 39`)**. `ADC2` pins (`0, 2, 4, 12, 13, 14, 15, 25, 26, 27`) do not work reliably while Wi-Fi is active.

### My I2C OLED display stays black. What should I check?
1. Check `VCC` -> `3V3` and `GND` -> `GND`.
2. Check `SDA` -> `GPIO 21` and `SCL` -> `GPIO 22` (swapping them is the #1 cause).
3. Run [04_i2c_scanner_and_oled.ino](../examples/04_i2c_scanner_and_oled/04_i2c_scanner_and_oled.ino) and verify in Serial Monitor whether your screen reports `0x3C` or `0x3D`. Many libraries default to `0x3C`, while some modules ship configured as `0x3D`.

### Why does my ESP32 not connect to Wi-Fi?
1. Confirm the network is **`2.4 GHz`** (`ESP-WROOM-32` does not support `5 GHz`).
2. Double-check SSID and password capitalization.
3. If your router uses WPA3-only security, enable WPA2/WPA3 mixed mode.

---

## Hardware variants

### What is the difference between a 30-pin and 38-pin ESP32 DevKit?
Both usually carry the same `ESP-WROOM-32` module. The 38-pin DevKitC exposes `GPIO 0` and the 6 internal SPI flash pins (`GPIO 6–11`, labeled `CLK/D0/D1/D2/D3/CMD`), which you must leave unused anyway. The 30-pin DOIT DevKit omits those flash pins and moves `3V3`/`VIN` slightly—always match the silkscreen labels printed on your own board rather than counting hole positions blindly.
