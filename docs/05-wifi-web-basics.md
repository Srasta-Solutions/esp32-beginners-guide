# Wi-Fi and local web server

The ESP32 includes a built-in `2.4 GHz` Wi-Fi radio. Unlike older Arduino boards that need external shields, you can connect to your home router or host a web page directly with the built-in `WiFi` and `WebServer` libraries.

## 1. Wi-Fi rules beginners miss

- **2.4 GHz networks only**: The classic `ESP-WROOM-32` does not support `5 GHz` Wi-Fi. If your router combines `2.4 GHz` and `5 GHz` under one name, or runs a `5 GHz`-only SSID, the ESP32 will not connect.
- **No `ADC2` analog reads during Wi-Fi**: Calling `analogRead()` on `ADC2` pins (`GPIO 0, 2, 4, 12, 13, 14, 15, 25, 26, 27`) conflicts with the Wi-Fi driver. Move analog sensors to **`ADC1` (`GPIO 32–36, 39`)**.
- **Higher power draw**: Wi-Fi transmits in short current spikes (often `200–350 mA` peak). Weak USB cables, unpowered hubs, or weak `3.3V` regulators can trigger `Brownout detector was triggered` resets as soon as `WiFi.begin()` runs.
- **Keep credentials private**: Never commit your real Wi-Fi SSID and password to GitHub. Keep placeholders in committed code or place credentials in an ignored `secrets.h` file.

## 2. Running a browser-controlled LED

Open [05_wifi_web_led.ino](../examples/05_wifi_web_led/05_wifi_web_led.ino):

1. Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your `2.4 GHz` Wi-Fi credentials.
2. Upload the sketch and open Serial Monitor at `115200` baud.
3. Wait for the ESP32 to print its local IP address (for example `192.168.1.45`).
4. Open that IP address in a browser on your phone or computer (connected to the same Wi-Fi network) and click **ON** or **OFF** to toggle the onboard LED on `GPIO 2`.

Next: [Common mistakes to avoid](06-common-mistakes.md)
