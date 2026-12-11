# Setup and USB drivers

This guide configures Arduino IDE on Windows, macOS, or Linux for an ESP32 DevKit (`ESP-WROOM-32`) using `arduino-esp32` core 3.x.

## 1. Install Arduino IDE and the ESP32 board package

1. Download and install Arduino IDE 2.x from [arduino.cc](https://www.arduino.cc/en/software).
2. Open Arduino IDE and go to `File` > `Preferences` (`Arduino IDE` > `Settings` on macOS).
3. In `Additional boards manager URLs`, add:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
   If another URL is already there, click the edit icon next to the field and put this URL on a new line.
4. Open `Tools` > `Board` > `Boards Manager`, search for `esp32`, and install **esp32 by Espressif Systems** (version **3.x**).
5. Select `Tools` > `Board` > `esp32` > `ESP32 Dev Module`.

## 2. Check your USB cable and install the UART driver

Plug your ESP32 into your computer with a **data-capable** USB cable. Many phone-charging or power-bank cables only carry 5V power and have no data wires, so the board will light up without creating a serial port.

Look at the small square or rectangular chip located near the USB connector on the ESP32 board:

- **CP2102** (square Silicon Labs chip): Windows and macOS sometimes need the Silicon Labs CP210x Universal Windows Driver / VCP driver.
- **CH340** (rectangular WCH chip): Windows and macOS usually require the WCH CH341SER driver before a port appears.
- **Linux**: Both `cp210x` and `ch34x` kernel drivers are built into modern kernels, though your user account must belong to the `dialout` group (`sudo usermod -aG dialout $USER`, then log out and back in). On Ubuntu, remove `brltty` if it steals the `CH340` port.

After installing the driver and plugging in a data cable, select your new port under `Tools` > `Port` (for example `COM3` on Windows, `/dev/cu.usbserial-...` on macOS, or `/dev/ttyUSB0` on Linux).

## 3. Upload your first sketch

Open [01_blink_and_serial.ino](../examples/01_blink_and_serial/01_blink_and_serial.ino) in Arduino IDE and click **Upload**.

If the IDE stalls at `Connecting......` and then fails, follow the upload flowchart below:

![Fixing ESP32 upload and connection errors](../assets/upload-troubleshooting-flow.png)

Once the upload finishes:
1. Open `Tools` > `Serial Monitor`.
2. Set the baud rate dropdown in the bottom-right corner to **115200** (matching `Serial.begin(115200)` in the sketch).
3. Confirm the onboard LED on `GPIO 2` blinks once per second and the Serial Monitor prints `Tick` messages.

Next: [Pinout and power safety](02-pinout-and-power.md)
