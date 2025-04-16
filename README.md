# ESP32-C6 Waveshare LCD 1.47" Test

This is a minimal Arduino sketch for testing the **Waveshare ESP32-C6-LCD-1.47** board. It verifies basic functionality of:

- ✅ RGB LED (NeoPixel)
- ✅ LCD screen (ST7789 via SPI using LovyanGFX)
- ✅ Wi-Fi connection

---

## 🧪 What It Does

- Boots and shows a blue screen with some white test text
- Connects to Wi-Fi and prints the IP address on-screen
- Turns on the onboard RGB LED to **green** at full brightness

---

## ⚠️ PlatformIO Note

**This board is currently unsupported or unstable in PlatformIO**, specifically:

- Arduino support for ESP32-C6 is still under active development.
- PlatformIO does not yet provide full board support or toolchain compatibility out-of-the-box for `esp32-c6-devkitm-1` with `framework-arduinoespressif32`.
- Several issues were encountered during linking and flashing due to mismatched board/platform targets and missing `pins_arduino.h`.

✅ **The Arduino IDE (2.x)** with the [Espressif ESP32 Board Manager](https://github.com/espressif/arduino-esp32) is currently the most reliable way to compile and flash to this board.

---

## 🔧 Requirements

Install the following libraries via the Arduino Library Manager:

- **LovyanGFX** (Display driver abstraction)
- **Adafruit NeoPixel** (For the onboard RGB LED)

You’ll also need to install the ESP32 Arduino board definitions:

1. Go to `File > Preferences`  
2. Add this to **Additional Board URLs**:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_dev_index.json
   ```
3. Open the **Boards Manager** and install the latest `esp32` platform.
4. Select the board: `ESP32C6 Dev Module`

---

## ✍️ Configuration

Update the following lines in `setup()`:

```cpp
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";
```

---

## 🖼️ Board Pinout (Relevant)

| Function      | Pin |
|---------------|-----|
| LCD SCLK      | 7   |
| LCD MOSI      | 6   |
| LCD DC        | 15  |
| LCD RST       | 21  |
| LCD CS        | 14  |
| LCD Backlight | 22  |
| RGB LED       | 8   |

---

## 📸 Output Preview

On successful boot:
- A blue screen appears with white text
- The RGB LED turns green
- Your local IP address is printed on the display

---

## 📚 License

MIT – free for personal and commercial use.
