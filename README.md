# True Tank · Team OffGrid

An offline fuel-quality screening prototype built on an ESP32. A probe dipped in
fuel changes the frequency of an NE555 oscillator, and the ESP32 turns that change
into a plain verdict (air, pure petrol, E20 blend or water) on an LCD and on a
phone dashboard that the device serves by itself. No internet, app, cloud account
or server is needed.

> **Educational prototype.** True Tank is a screening aid, not a certified
> fuel-quality test. Its reference values have not been calibrated against
> laboratory-tested samples, and its verdicts must not be treated as proof that a
> fuel is safe or suitable for use.

![Dashboard preview with simulated data](screenshots/dashboard.png)

## Who it is for and the problem
Ethanol blends and water in petrol are hard to notice by eye, and laboratory tests
are not available at most pumps. True Tank is designed for a driver or a fuel-station
attendant in a place with weak or no internet who wants a quick, low-cost warning
before fuel goes into a tank.

The design follows from that user:
- It runs **fully offline**: the ESP32 creates its own Wi-Fi network.
- It gives a **one-word verdict in large text**, with a colour and a matching icon.
- It raises a **clear alarm** when water is suspected.
- It adapts its advice to the result: for an ethanol blend it tells the user to check
  that the vehicle supports E20, and for water it tells them not to use the fuel.

## How True Tank meets the challenge
The brief did not provide a list of verticals, so we defined our own persona: a
driver or fuel-station attendant in an area with weak or no internet who needs a
quick warning before fuel goes into a tank.

| Challenge expectation | How True Tank addresses it |
|---|---|
| Smart, dynamic assistant | The dashboard updates twice a second and turns raw sensor numbers into a verdict and a plain instruction, rather than only showing data. |
| Logical decisions from context | The verdict depends on the drop from the air baseline measured in the user's own conditions. The advice changes with the result: no liquid on the probe, clean petrol, ethanol blend (check that the vehicle supports E20), or water (do not use the fuel). |
| Practical, real-world usability | It works offline from the device's own Wi-Fi, runs in any phone browser, shows a one-word verdict in large text, and keeps the LCD as a fallback when no phone is available. |
| Clean, maintainable code | The classification thresholds live in a single function (`classifyByDrop`), and the settings that control timing and filtering are named in one place at the top of the sketch.

## What it does
- Measures the NE555 output frequency and the fuel temperature (DS18B20).
- Compares the frequency with an air baseline and classifies the sample.
- Shows the result on a 16x2 LCD and on a live phone dashboard.
- Dashboard: status card with a tank animation, frequency, temperature, an estimated
  ethanol / contamination index, a chart of the last 40 readings, a calibration card,
  and a list of recently dipped samples.
- Includes a **Demo Simulation Mode** so the interface can be tried without a sensor.

## How it works
```
NE555 probe ──pulses──► ESP32 ──Wi-Fi "TrueTank_v2"──► phone or laptop browser
DS18B20 probe ────────►   │                              http://192.168.4.1
                          └──► 16x2 I2C LCD (status, drop, temperature)
```
1. Petrol, ethanol and water have different permittivity, so the probe's capacitance
   changes with the liquid around it. The NE555 turns that capacitance into a frequency.
2. The ESP32 counts the pulses on GPIO 4 with an interrupt over 20 ms gates. It takes
   five gate readings and keeps the **median**, which rejects spikes.
3. At power-on, with the probe dry in air, it averages ten medians to set the
   **air baseline**.
4. The live value is smoothed (20% new reading, 80% previous) with a 25 Hz dead-band so
   the display does not jitter.
5. **Drop = air baseline − smoothed frequency.** The drop decides the status.
6. The ESP32 serves the dashboard page from its flash memory. The page asks for
   `/data` twice a second and receives a small JSON message:
   `{"freq":3825,"base":7600,"drop":3775,"temp":27.6,"status":"Pure Petrol"}`

## Decision logic
The thresholds below are applied to the drop, assuming an air baseline near 7,600 Hz.
They are defined in one place, the `classifyByDrop` function in the sketch.

| Drop from air baseline | Status | Advice shown on the dashboard |
|---|---|---|
| below 1,600 Hz | Air / Dry | Probe is in open air or the tank is dry |
| 1,600 to 4,399 Hz | Pure Petrol | Reading matches clean petrol |
| 4,400 to 5,899 Hz | E20 Blend | Ethanol blend: check that the vehicle supports E20 |
| 5,900 Hz or more | Water Detected | Do not use this fuel (red alarm banner) |

The **ethanol / contamination index** is an estimate for visual guidance. It maps a
percentage drop of 45% to 0% and a drop of 90% to 100%, clamped to that range, and it
is shown as "Clean fuel", "Low ethanol content", "Ethanol blend range" or
"Water / heavy contamination".

## Reference values used by the demo model
These are the values the Demo Simulation Mode cycles through, and the thresholds above
were chosen to separate them. They are **reference values for the demo, not
measurements** from a calibrated test rig.

| Sample | Reference frequency | Drop from a 7,600 Hz baseline |
|---|---|---|
| Air / dry | about 7,600 Hz | about 0 Hz |
| Pure petrol | about 3,825 Hz | about 3,775 Hz |
| E20 blend | about 2,600 Hz | about 5,000 Hz |
| Water | about 700 Hz | about 6,900 Hz |

Before real use, the thresholds must be replaced with values measured from known
samples on the actual probe.

## Hardware
| Part | Connection |
|---|---|
| ESP32 dev board | USB power |
| NE555 oscillator with probe | Output to GPIO 4 |
| DS18B20 temperature probe | Data on GPIO 27 |
| 16x2 LCD with I2C backpack (address 0x27) | SDA on GPIO 21, SCL on GPIO 22 |

## Getting started
**Requirements:** Arduino IDE with the *ESP32 by Espressif* board package, and the
libraries *LiquidCrystal_I2C*, *OneWire* and *DallasTemperature*. The Wi-Fi and
web-server libraries come with the board package.

1. Open `firmware/TrueTank/TrueTank.ino`.
2. Choose the board **ESP32 Dev Module** and your port, then click **Upload**.
3. **Power the device on with the probe clean and dry in air.** The LCD shows
   "Zeroing Air..." while the baseline is set.
4. On a phone or laptop, join the Wi-Fi network **TrueTank_v2**. The password is set
   at the top of the sketch, so change it before real use.
5. Open **http://192.168.4.1** in the browser. Type `http://`, not `https://`.
6. If the phone says the network has no internet, choose to stay connected, and turn
   off mobile data if the page does not load.

**Try it without a sensor:** switch on **Demo Simulation Mode** in the page header.
The dashboard then cycles through air, petrol, E20 and water every few seconds using
simulated data, and the status pill reads "Demo simulation" so it is never mistaken
for a real reading.

## Testing
The dashboard can be checked in Demo Simulation Mode, and the full chain can be
checked on the device.

| What to check | How |
|---|---|
| Each verdict, colour, icon and advice text | Switch on Demo Simulation Mode and watch the four states appear |
| Water alarm | Wait for the Water Detected state: the red banner appears and the tank turns red |
| Connection handling | Switch the device off: the pill changes to "Disconnected / Reconnecting..." and the cards dim |
| Baseline and drop | Press **Set Air Baseline** with the probe dry in air and confirm the drop reads close to 0% |
| LCD and dashboard agree | Compare the LCD status line with the dashboard status |
| Raw device output | Open `http://192.168.4.1/data` and confirm the JSON fields |

Calibration against real samples is listed under limitations.

## Security
- The device exposes only two read-only routes, `/` and `/data`, and accepts no
  user input.
- It needs no internet, cloud account, API key or personal data.
- The Wi-Fi network is protected with a WPA2 password. The sketch ships with a default
  password that should be changed before real use.
- The dashboard inserts all device-supplied text with `textContent`, never as HTML, so
  a malformed reply cannot inject markup into the page.
- The page loads no external scripts, fonts or images, and stores only the air baseline
  number in the browser's local storage.

## Accessibility
- The verdict is always given as text and an icon as well as a colour.
- The status card is an `aria-live` region, the water alarm uses `role="alert"`, and
  the connection pill and notifications use `role="status"`.
- The chart has a text alternative, and decorative graphics are hidden from screen readers.
- Large status text, a single-column layout on phones, and standard buttons and a
  labelled switch that work with a keyboard.
- Animations respect the device's reduced-motion setting.
- The page declares its language and a mobile viewport, and it allows zooming.

## Efficiency
- The whole dashboard is stored in the ESP32's flash and served directly, so it needs
  no hosting, no internet and no extra requests.
- The page and the device exchange one small JSON message every 500 ms.
- Pulses are counted with a hardware interrupt, and a median filter removes spikes
  without storing long histories.
- The chart keeps only the last 40 readings, and the sample list keeps the last six, so
  the page's memory use stays small on a phone.

## Assumptions and limitations
- The probe must be **clean and dry in air at power-on**, because the device measures
  its air baseline once at boot. Restart the device to zero it again.
- The dashboard's **Set Air Baseline** button changes only the percentages shown in the
  browser. The LCD and the status text use the baseline measured at boot.
- The thresholds and the index are based on the demo model's reference values and have
  not been calibrated with laboratory-tested samples.
- Readings drift with temperature and probe cleanliness, and the thresholds are not
  temperature-compensated.
- If the temperature sensor is not detected, the dashboard shows a default value of
  26.4 °C instead of a measurement.
- The device supports a few phones at a time, because it hosts the Wi-Fi network itself.

## Safety
Test only under teacher supervision, with an approved non-hazardous demonstration
setup. Do not handle fuel or unknown liquids during unsupervised testing.

## Repository structure
```
offgrid-truetank/
├── firmware/
│   └── TrueTank/
│       └── TrueTank.ino      ESP32 firmware with the embedded dashboard page
├── screenshots/
│   └── dashboard.png
└── README.md
```

## Team
Team OffGrid, built for the 24-hour hackathon "Clash of Commits".
