# ST7735S ESP32-S3 Display Library

A lightweight ST7735S display library built from scratch for the ESP32-S3. Designed for cheap 1.8" 128×160 TFT displays without relying on Adafruit_GFX or other heavy dependencies.

## Features

* 🚀 Built for ESP32-S3
* 🖥️ ST7735S 128×160 TFT support
* 📦 No external graphics-library dependencies
* ⚡ Lightweight and fast
* 🧩 Simple API
* 🔧 Configurable SPI pins
* 🛠️ Tested on real hardware

## Hardware

You need:

* ESP32-S3
* 1.8" 128×160 ST7735S TFT
* Jumper wires

### Wiring

| TFT        | ESP32-S3 |
| ---------- | -------- |
| VCC        | 3V3      |
| GND        | GND      |
| SDA / MOSI | GPIO 11  |
| SCK        | GPIO 13  |
| CS         | GPIO 10  |
| DC / A0    | GPIO 9   |
| RST        | GPIO 8   |
| LED / BL   | 3V3      |

You can change the GPIOs in the library configuration if your board uses different pins.

## Installation

### Arduino IDE

1. Download the repository as a ZIP.
2. Open **Arduino IDE**.
3. Go to **Sketch → Include Library → Add .ZIP Library**.
4. Select the downloaded ZIP.
5. Restart Arduino IDE if needed.

### PlatformIO

Add the library to your `platformio.ini`:

```ini
lib_deps =
    https://github.com/yourusername/ST7735S.git
```

## Quick Start

```cpp
#include <ST7735S.h>

ST7735S display;

void setup() {
    display.begin();
    display.fillScreen(0x0000);
    display.setCursor(10, 10);
    display.print("Hello!");
}

void loop() {
}
```

## Why?

A lot of ST7735 libraries are designed around larger graphics frameworks or have dependencies that can be annoying on smaller projects. This library keeps things simple: talk to the display, draw what you need, and don't drag half the ecosystem into your project. 😭

## Compatibility

Currently focused on:

* **MCU:** ESP32-S3
* **Controller:** ST7735S
* **Resolution:** 128×160
* **Interface:** SPI

Other ESP32 variants may work, but ESP32-S3 is the main target.

## Status

🟢 Actively developed

If you find a bug, open an issue with your ESP32-S3 board, display, wiring, and a serial log if possible.
If it doesnt work move the files inside the ST7735S folder to your project folder
## License

MIT.
