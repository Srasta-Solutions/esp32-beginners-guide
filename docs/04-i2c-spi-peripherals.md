# I2C and SPI peripherals

Most beginner sensors and displays connect over **I2C** (2 data wires) or **SPI** (3–4 data wires). The diagram below shows the standard starter breadboard layout used with an SSD1306 OLED and push button.

![Starter breadboard wiring for I2C OLED and push button](../assets/breadboard-wiring-basics.png)

## 1. I2C wiring (`SDA` and `SCL`)

Default I2C pins on standard ESP32 DevKit boards:
- `SDA`: **`GPIO 21`**
- `SCL`: **`GPIO 22`**

Unlike Arduino Uno (`A4` / `A5`), the ESP32 lets you reassign I2C pins in software with `Wire.begin(SDA_PIN, SCL_PIN)`, though sticking to `21` and `22` matches nearly every library default.

### Scanning for I2C addresses

If an OLED or sensor (`BMP280`, `MPU6050`, `AHT20`) stays blank or reports `not found`:
1. Confirm `VCC` is connected to `3V3` and `GND` is connected to `GND`.
2. Verify `SDA` and `SCL` are not swapped (`21` -> `SDA`, `22` -> `SCL`).
3. Run an I2C scanner sketch to confirm the device address (`0x3C` or `0x3D` for most SSD1306 displays; `0x76` or `0x77` for BME280/BMP280).

Sketch [04_i2c_scanner_and_oled.ino](../examples/04_i2c_scanner_and_oled/04_i2c_scanner_and_oled.ino) scans the I2C bus, prints every detected address to Serial Monitor (`115200` baud), and draws a test message if an SSD1306 OLED is found at `0x3C` or `0x3D`.

Note: to compile the OLED display section of that sketch, install `Adafruit GFX Library` and `Adafruit SSD1306` via `Tools` > `Manage Libraries` (the I2C scanner works with zero extra libraries).

## 2. SPI default pins (`VSPI`)

For faster devices such as SD card readers, TFT screens (`ILI9341`), or `RC522` RFID modules, use the default hardware `VSPI` pins:

| Signal | ESP32 GPIO |
| --- | --- |
| `MOSI` (Data Out) | `GPIO 23` |
| `MISO` (Data In) | `GPIO 19` |
| `SCK` / `SCLK` (Clock) | `GPIO 18` |
| `CS` / `SS` (Chip Select) | `GPIO 5` (or another safe output GPIO) |

Remember to use `3.3V` SPI modules or shift down `5V` `MISO` lines before they reach `GPIO 19`.

Next: [Wi-Fi and local web server](05-wifi-web-basics.md)
