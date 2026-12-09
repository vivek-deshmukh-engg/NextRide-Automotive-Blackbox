# NextRide — Automotive Black Box for Accident Evidence and Rapid Response

An ESP32-based vehicle-monitoring prototype that collects motion, sound, environmental, seatbelt and GPS data, applies threshold-based event rules, and streams telemetry to a browser dashboard.

> **Implementation status:** The repository now includes the migrated ESP32 firmware, browser dashboard, wiring notes, a connection diagram and a test plan. The implementation uses threshold/rule-based event indication. It does **not** currently include a trained ML model or a verified ML inference pipeline. This is a prototype, not an automotive-certified product.

## 1. Problem statement

After a road incident, useful evidence may be difficult to collect quickly. A compact monitoring unit can record selected vehicle and sensor telemetry and make it visible to a nearby operator through a local dashboard. This prototype explores that concept using an ESP32 and low-cost sensors.

## 2. Verified prototype capabilities

The existing firmware in the linked source repository implements:

- MPU6050 accelerometer/gyroscope acquisition over I²C.
- Startup gravity-baseline calibration using 50 accelerometer samples.
- Impact indication when acceleration magnitude above the calibrated baseline crosses a configured threshold.
- Microphone peak-amplitude sampling and threshold-based sound indication with debounce.
- DHT22 temperature and humidity readings with cached valid values.
- GPS parsing through TinyGPS++ and reporting of speed and coordinates.
- Seatbelt switch-state input.
- JSON telemetry broadcast from the ESP32 over a WebSocket server on port 81.
- Browser dashboard for live readings, alert status, GPS map link and CSV event-log export.
- Dashboard demo mode that simulates readings when no ESP32 connection is configured.

## 3. System architecture

```text
MPU6050 ─┐
DHT22 ───┤
Microphone ─┤
GPS ─────┤──> ESP32 ── Wi-Fi / WebSocket :81 ──> Browser dashboard
Seatbelt ─┘                                         ├─ Live telemetry
                                                    ├─ Event indication
                                                    ├─ GPS map link
                                                    └─ CSV export
```

## 4. Confirmed hardware\n\n- ESP32-WROOM-32 development board\n- NEO-7M GPS receiver\n- MAX4466 analog microphone amplifier\n- MPU6050 accelerometer / gyroscope\n- DHT22 temperature and humidity sensor\n- Seatbelt dry-contact switch\n\nSee [docs/WIRING.md](docs/WIRING.md) and [hardware/connection-diagram.svg](hardware/connection-diagram.svg) for the current firmware pin map. The seatbelt input requires an external 10kΩ pull-up to 3.3V because GPIO35 has no internal pull-up.\n\n## 5. Hardware and firmware interfaces

| Module / signal | Existing firmware interface |
|---|---|
| ESP32 | Main controller |
| MPU6050 SDA / SCL | GPIO 21 / GPIO 22; I²C address 0x68 |
| DHT22 data | GPIO 4 |
| Microphone analog output | GPIO 34 |
| Seatbelt switch | GPIO 35 |
| GPS UART RX / TX | GPIO 16 / GPIO 17 using Serial2 |
| WebSocket | TCP port 81 |

Check the exact ESP32 variant and wiring before assembly. GPIO35 is input-only and does not provide an internal pull-up on common ESP32 variants; the existing firmware configures INPUT_PULLUP, so the physical input circuit must be reviewed and corrected/tested for the selected board.

## 6. Detection logic currently implemented

The firmware derives acceleration magnitude from the MPU6050, subtracts a startup gravity baseline, and clamps negative delta values to zero. It labels events as:

- `impact`: acceleration delta exceeds the configured impact threshold.
- `sound`: microphone peak amplitude exceeds the configured sound threshold and the debounce interval has elapsed.
- `full`: both conditions are true during the same processing cycle.
- `none`: neither condition is true.

These are simple threshold rules. They are not a validated crash classifier and have not been demonstrated to distinguish real crashes from potholes, hard braking, rough roads or loud environmental sounds.

## 7. Software

- Arduino IDE and ESP32 board package
- TinyGPSPlus
- Adafruit DHT sensor library
- ArduinoJson
- WebSockets library by Markus Sattler
- ESP32 Wi-Fi and Wire libraries
- HTML, CSS and JavaScript dashboard

Refer to the source repository for the current implementation and its library configuration.

## 8. Build and run the firmware

The repository now includes a PlatformIO build configuration and a dedicated bring-up guide.

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

Run these commands from the repository root after installing PlatformIO and selecting the correct serial port. See [Firmware Build Guide](docs/FIRMWARE_BUILD.md) for dependencies, Wi-Fi setup, startup checks and limitations.

The current firmware remains a prototype heuristic implementation. It does not contain a trained AI model and has not been reported as compiled or physically validated in this repository.

## 9.  Setup and demonstration

1. Open `firmware/AccidentGuard.ino` in Arduino IDE.\n2. Open `dashboard/Dashboard.html` in a browser.\n3. Install the required libraries.
2. Install the required Arduino libraries.
3. Verify the pin map against the actual board and circuit.
4. Replace all Wi-Fi credentials with local values; never commit passwords or access tokens.
5. Upload the firmware and open Serial Monitor at 115200 baud.
6. Obtain the ESP32 IP address from the serial output.
7. Open `Dashboard.html` in a browser and enter the ESP32 IP address.
8. Connect to `ws://<ESP32-IP>:81` and verify live readings.

Do not use demo-mode dashboard values as evidence of hardware testing.

## 9. Known limitations

- No trained machine-learning model or ML inference pipeline is present in the checked-in firmware.
- Impact and sound thresholds need controlled calibration and false-positive/false-negative evaluation.
- GPS zero values can mean an invalid fix; consumers must check fix validity rather than assume 0,0 is a location.
- Sensor placement, microphone gain, road vibration and electrical noise affect readings.
- The current implementation does not establish a tamper-resistant, persistent forensic event recorder.
- Network communication is a local prototype and is not designed as a secure production telematics channel.
- The prototype is not certified automotive safety equipment and must not replace airbags, emergency systems, professional diagnostics or driver judgement.

## 10. Documentation and hardware files\n\n- [Architecture](docs/ARCHITECTURE.md)\n- [Wiring and pin map](docs/WIRING.md)\n- [Connection diagram (SVG)](hardware/connection-diagram.svg)\n- [Bill of materials](docs/BILL_OF_MATERIALS.md)\n- [Power and protection requirements](docs/POWER_AND_PROTECTION.md)\n- [Bench verification test plan](docs/TEST_PLAN.md)\n\n## 11. Planned engineering work

- Add event timestamps and explicit GPS-fix validity to every recorded event.
- Store event records persistently with integrity checks.
- Add a deliberate event state machine, event cooldown and manual review/acknowledgement.
- Validate sensor mounting, filtering and thresholds using labelled road-test data.
- If ML is required, build a separate reproducible dataset/training/evaluation pipeline and deploy a measured model; publish metrics only after testing.
- Secure Wi-Fi configuration and add authenticated communication.
- Test power-loss recovery, reconnection and data integrity.

## 12. Repository relationship

The source implementation is currently here: [Smart Vehicle Accident Detection and Alert System](https://github.com/vivek-deshmukh-engg/Smart-Vehicle-Accident-Detection-and-Alert-System-Using-IoT-and-Machine-Learning).

This repository is the NextRide documentation/home for the project. Firmware migration or consolidation should happen only after the code is reviewed and the hardware build is reproducible.

## Author

**Vivek Deshmukh** · Electronics and Telecommunication Engineering
