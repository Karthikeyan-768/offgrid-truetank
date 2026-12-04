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

## Run it locally
1. Install Python, then run: `pip install -r requirements.txt`
2. Run: `python app.py`
3. Open http://127.0.0.1:5000
4. Click **Try demo mode**, or enter your device's IP address.

## Notes
- The hosted version is https, so browsers block it from reading a plain http
  ESP32. Use the local version or the page served by the ESP32 itself for live
  device readings.

## Team
OffGrid
