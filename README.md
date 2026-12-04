# True Tank · Team OffGrid

True Tank is a prototype fuel-quality screening project developed by Team OffGrid during the 24 hour hackathon "Clash of Commits". It uses an ESP32-based system with an NE555 oscillator circuit and a DS18B20 temperature sensor to explore how changes in a probe's electrical properties affect oscillator frequency.

The ESP32 hosts its own dashboard over Wi-Fi, so it works completely offline. No internet, hosting or server is needed.

> This is an educational prototype, not a certified fuel-quality test. Its classifications have not been validated for real-world fuel safety or purity.

## Dashboard preview

[View the dashboard screenshot](https://github.com/Karthikeyan-768/offgrid-truetank/blob/main/screenshots/dashboard.png)

## Features

- Live frequency display
- Temperature display (DS18B20)
- Experimental status classification
- Local Wi-Fi dashboard hosted by the ESP32
- Works on phone browsers
- Runs with the help of ESP-32's IP

## Project status

| Component | Status |
|---|---|
| ESP32 firmware | In development and testing |
| ESP32 local dashboard | Available |
| NE555 probe circuit | Prototype |
| DS18B20 temperature sensor | Planned / integration testing |
| Real-world calibration | Not completed |

The reference values and classification thresholds are experimental placeholders. They must not be treated as proof that a fuel sample is safe or suitable for use.

## How to use

1. Open `firmware/TrueTank/TrueTank.ino` in the Arduino IDE.
2. Select the board **ESP32 Dev Module** (or your actual board) and upload the sketch.
3. Power the ESP32.
4. On your phone or laptop, connect to the Wi-Fi network **YOUR_ESP32_WIFI_NAME**.
5. Open **http://192.168.4.1** in a browser. Use `http://`, not `https://`.
6. Connect the ESP-32's Wifi using its respective password.
7. The dashboard shows the live readings.

If your phone says "no internet" on this network, choose to stay connected, and turn off mobile data if the page does not load.

## Arduino IDE requirements

- Board package: ESP32 by Espressif
- Libraries:
  - LiquidCrystal_I2C
  - OneWire
  - DallasTemperature

The Wi-Fi and web-server libraries come with the ESP32 board package.

## Safety

Only test the prototype under appropriate teacher supervision, using an approved non-hazardous demonstration setup. Do not handle fuel or unknown liquids as part of unsupervised testing.

## Repository structure

```
offgrid-truetank/
├── firmware/
│   └── TrueTank/
│       └── TrueTank.ino
├── screenshots/
│   └── dashboard.png
└── README.md
```

## Team

Team OffGrid

Project: True Tank
