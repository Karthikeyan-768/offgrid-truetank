## Use it with the device (no internet needed)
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
