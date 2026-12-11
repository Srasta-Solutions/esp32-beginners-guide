# Contributing to ESP32 Beginner's Guide

Contributions that fix technical inaccuracies, clarify beginner hurdles, or add tested starter examples are welcome.

## Guidelines

1. Target `arduino-esp32` core **3.x** on standard ESP32-WROOM-32 DevKit boards unless a note explicitly explains variant differences.
2. Verify any `.ino` changes compile cleanly in Arduino IDE before opening a pull request.
3. Never commit personal Wi-Fi SSIDs or passwords in example sketches. Keep placeholder values such as `YOUR_WIFI_SSID`.
4. Keep documentation direct and beginner-friendly. When adding a new common mistake or FAQ entry, state both what goes wrong and how to fix it.
5. Reference any new images from `assets/` using relative paths so they render directly on GitHub.
