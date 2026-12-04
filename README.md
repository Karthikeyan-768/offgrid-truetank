

# True Tank · Team OffGrid

**Live website:** [https://karthiiii.pythonanywhere.com/](https://karthiiii.pythonanywhere.com/)

True Tank is a prototype fuel-quality screening project developed by Team OffGrid. It uses an ESP32-based system with an NE555 oscillator circuit and a DS18B20 temperature sensor to explore how changes in a probe's electrical properties affect oscillator frequency.

The dashboard displays frequency, temperature, and an experimental status estimate. **This is an educational prototype, not a certified fuel-quality test. Its classifications have not been validated for real-world fuel safety or purity.**

## Dashboard preview

[View the dashboard screenshot](https://github.com/Karthikeyan-768/offgrid-truetank/blob/main/screenshots/dashboard.png)

[Open the image directly](https://github.com/Karthikeyan-768/offgrid-truetank/raw/main/screenshots/dashboard.png)

## Features

- Live frequency gauge and dashboard display
- Temperature display
- Experimental status classification
- Frequency chart and recent readings
- CSV export for dashboard readings
- Browser-based demo mode with simulated readings
- ESP32 local Wi-Fi dashboard
- Phone and laptop browser support

## Project status

| Component | Status |
|---|---|
| Flask website | Deployed on PythonAnywhere |
| Dashboard and demo mode | Available |
| ESP32 firmware | In development and testing |
| NE555 probe circuit | Prototype |
| DS18B20 temperature sensor | Planned/integration testing |
| Real-world calibration | Not completed |

The reference values and classification thresholds are experimental placeholders. They must not be treated as proof that a fuel sample is safe or suitable for use.

## Hosted website

Visit:

**[https://karthiiii.pythonanywhere.com/](https://karthiiii.pythonanywhere.com/)**

Use the website's demo mode to explore the dashboard with simulated readings. The hosted website currently demonstrates the web application; it does not directly connect to the ESP32's local Wi-Fi dashboard.

## ESP32 local dashboard

The ESP32 firmware is located at:

`firmware/TrueTank/TrueTank.ino`

The intended local dashboard address is:

`http://192.168.4.1`

The ESP32 creates its own Wi-Fi access point, allowing a nearby phone or laptop to open the device dashboard without using the hosted website.

Only test the prototype under appropriate teacher supervision, using an approved non-hazardous demonstration setup. Do not handle fuel or unknown liquids as part of unsupervised testing.

## Arduino IDE requirements

**Board:** ESP32 Dev Module (if this matches your actual board)

**Libraries:**
- LiquidCrystal_I2C
- OneWire
- DallasTemperature

The ESP32 Arduino board package also provides the Wi-Fi and web-server libraries used by the sketch.

## Python requirements

Install the Python dependencies with:

```bash
pip install -r requirements.txt
```

The current Python dependency list includes Flask.

## Repository structure

```text
offgrid-truetank/
├── firmware/
│   └── TrueTank/
│       └── TrueTank.ino
├── static/
│   ├── app.js
│   └── style.css
├── templates/
│   └── index.html
├── app.py
├── requirements.txt
├── README.md
└── ...
```

## Team

**Team OffGrid**

Project: **True Tank**

