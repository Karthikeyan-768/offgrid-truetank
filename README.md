# True Tank · Team OffGrid

**Live demo: https://YOURPYTHONANYWHEREUSERNAME.pythonanywhere.com**
(open it and tap **Try demo mode**, no device needed)

A live dashboard for a low-cost fuel quality screening device. A probe dipped
in fuel changes an NE555 oscillator's frequency, because petrol, ethanol and
water have different permittivity. The dashboard shows that frequency and the
temperature, a verdict (normal petrol, ethanol blend or water detected) and a
live chart. It is a screening aid, not a certified test.

![Dashboard](screenshots/dashboard.png)

## Features
- Live gauge, tank animation, verdict card and frequency chart
- Connect to the device by IP address, with no internet needed
- Demo mode with simulated data, clearly labelled as simulated
- Recent readings table with CSV download
- Works on phones and laptops

## Status
- Website: working
- Hardware prototype (ESP32, NE555 probe, DS18B20, LCD): in progress
- The reference frequencies in `static/app.js` are placeholders until
  calibrated with real air, petrol, E20 and water readings

## Team
OffGrid## Use it with the device (no internet needed)
1. Power the ESP32.
2. On a phone or laptop, join the Wi-Fi **TrueTank_v2**.
3. Open **http://192.168.4.1** in the browser (type the `http://`).
4. Keep the probe dry in air, press **Set Air Baseline**, then dip samples.

If the phone says "No internet, stay connected?", tap **Stay connected**
and turn off mobile data.

## Hosted demo
https://TrueTank.pythonanywhere.com, then switch on **Demo Simulation Mode**.
The hosted page uses simulated data only.

## Firmware
Arduino sketch in `firmware/TrueTank/`. Libraries: LiquidCrystal_I2C,
OneWire, DallasTemperature. Board: ESP32 Dev Module.
