# NextRide — ESP32 Automotive Black Box Prototype

NextRide is an ESP32-WROOM-32 vehicle-monitoring prototype. It reads motion, sound, environmental, seatbelt and GPS signals, applies simple threshold-based event rules, and streams telemetry to a browser dashboard over a local WebSocket connection.

> **Honest implementation status:** The repository contains Arduino firmware, a browser dashboard, a PlatformIO configuration, a wiring guide, a connection diagram and engineering documentation. The event logic is heuristic and threshold-based. There is no trained machine-learning model in the current firmware. The code has not yet been confirmed as compiled on the target board or physically validated as a complete circuit.

## 1. Current implementation

- MPU6050 accelerometer acquisition over I²C, with a startup gravity-magnitude baseline.
- MPU6050 I²C read-length checks; impact indication is disabled if startup calibration fails or a sensor read is invalid.
- MAX4466 microphone peak-amplitude sampling and threshold/debounce-based sound indication.
- DHT22 temperature and humidity sampling with cached readings.
- NEO-7M-compatible GPS serial parsing through TinyGPS++.
- GPS validity flag based on a valid, recent TinyGPS++ location fix.
- Seatbelt dry-contact input on GPIO35 with an external pull-up.
- JSON telemetry broadcast over WebSocket TCP port 81.
- Browser dashboard with live telemetry, event indication, GPS map link and CSV export.
- Dashboard demo simulation when no ESP32 IP is configured. Demo values are synthetic and are not hardware test results.

## 2. Hardware

| Component | Interface | ESP32-WROOM-32 pin |
|---|---|---:|
| MPU6050 SDA | I²C SDA | GPIO 21 |
| MPU6050 SCL | I²C SCL | GPIO 22 |
| NEO-7M TX | ESP32 UART2 RX | GPIO 16 |
| NEO-7M RX | ESP32 UART2 TX | GPIO 17 |
| MAX4466 OUT | ADC1 input | GPIO 34 |
| DHT22 DATA | Digital input | GPIO 4 |
| Seatbelt switch | Digital input | GPIO 35 |

- MPU6050 I²C address configured as `0x68`.
- GPS baud rate configured as 9600.
- Seatbelt circuit: external 10kΩ pull-up from GPIO35 to 3.3V; dry-contact switch connects GPIO35 to GND. LOW is interpreted as buckled.
- A bare DHT22 requires an appropriate pull-up on its data line; many breakout modules already include one.
- Verify the exact GPS, microphone and sensor breakout-board supply/logic requirements before connecting them.

See [Wiring Guide](docs/WIRING.md), [Connection Diagram](hardware/connection-diagram.svg) and [Power and Protection Notes](docs/POWER_AND_PROTECTION.md).

## 3. Detection logic

The firmware calculates the acceleration-vector magnitude from the MPU6050 and subtracts a stationary startup baseline. It clamps negative differences to zero. It then evaluates:

| Event label | Current rule |
|---|---|
| `impact` | Valid MPU sample and acceleration delta above `IMPACT_THRESHOLD` |
| `sound` | Microphone peak amplitude above `SOUND_THRESHOLD`, subject to debounce |
| `full` | Sound and impact conditions occur in the same processing cycle |
| `none` | No event rule is active |

The default thresholds are initial prototype values, not calibrated automotive limits. This simple magnitude-minus-baseline method is not a validated crash-pulse detector. A loud sound, pothole, hard braking, sensor movement or rough road may cause false indications; a real crash may also be missed.

## 4. Repository structure

```text
NextRide-Automotive-Blackbox/
├── firmware/
│   └── AccidentGuard.ino
├── dashboard/
│   └── Dashboard.html
├── hardware/
│   └── connection-diagram.svg
├── docs/
│   ├── ARCHITECTURE.md
│   ├── BILL_OF_MATERIALS.md
│   ├── FIRMWARE_BUILD.md
│   ├── POWER_AND_PROTECTION.md
│   ├── TEST_PLAN.md
│   └── WIRING.md
├── platformio.ini
└── README.md
```

## 5. Build with PlatformIO

Install Visual Studio Code and the PlatformIO IDE extension, clone this repository, and open the repository root.

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

The supplied configuration targets the generic `esp32dev` board definition. Select the correct serial port and confirm that this definition matches your development board before uploading. Detailed setup and startup checks are in [Firmware Build Guide](docs/FIRMWARE_BUILD.md).

Required libraries are declared in `platformio.ini`:

- TinyGPSPlus
- Adafruit DHT sensor library
- ArduinoJson
- WebSockets by Links2004

## 6. Wi-Fi and dashboard

Set the example values `WIFI_SSID`, `WIFI_PASSWORD`, `AP_SSID` and `AP_PASSWORD` locally in the firmware before uploading. Do not commit real credentials.

1. Upload the firmware and open Serial Monitor at 115200 baud.
2. Note the ESP32 IP address printed after Wi-Fi connection, or connect to the configured fallback access point.
3. Open [dashboard/Dashboard.html](dashboard/Dashboard.html) in a modern browser on the same local network.
4. Enter the ESP32 IP address in the dashboard connection panel.
5. Connect to the WebSocket endpoint on port 81.

The dashboard's demo simulator is intended only to demonstrate the interface. It must not be presented as a real sensor run or a crash-detection test.

## 7. Engineering limitations and safety

- No trained AI/ML model or ML inference pipeline is included.
- No compile success, calibration result, bench test, road test or vehicle test is claimed until evidence is recorded.
- Thresholds require controlled calibration and false-positive/false-negative evaluation.
- GPS may be unavailable indoors or before a valid satellite fix.
- Current telemetry is broadcast live; it is not a tamper-resistant or persistent forensic record.
- Local WebSocket communication is not authenticated or encrypted for production use.
- The prototype is not automotive-qualified or safety-certified.
- Do not connect it directly to vehicle electrical systems without appropriately engineered automotive power protection.
- Never interfere with airbags, seatbelt pretensioners, braking, steering or other safety-critical vehicle systems.

## 8. Project documentation

- [System Architecture](docs/ARCHITECTURE.md)
- [Wiring and Pin Map](docs/WIRING.md)
- [Connection Diagram](hardware/connection-diagram.svg)
- [Bill of Materials](docs/BILL_OF_MATERIALS.md)
- [Power and Protection](docs/POWER_AND_PROTECTION.md)
- [Firmware Build Guide](docs/FIRMWARE_BUILD.md)
- [Bench Test Plan](docs/TEST_PLAN.md)

## 9. Next development steps

1. Compile with the documented PlatformIO environment and record the exact board/platform/library versions.
2. Verify each sensor independently on a bench.
3. Calibrate microphone and motion thresholds using recorded normal and abnormal test samples.
4. Replace the single-cycle event rule with a documented event state machine and cooldown.
5. Add timestamped, persistent event storage and power-loss recovery.
6. Add authenticated communication before considering remote deployment.
7. If machine learning is a project requirement, build a separate labelled dataset, train/evaluate a model, report held-out metrics, and only then consider embedded deployment.

## Author

**Vivek Deshmukh** · Electronics and Telecommunication Engineering
