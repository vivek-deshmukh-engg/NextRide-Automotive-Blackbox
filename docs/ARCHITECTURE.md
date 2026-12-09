# NextRide System Architecture

## Implementation basis

This document describes the source currently present in this repository. The firmware is an ESP32 sensor-monitoring prototype with threshold-based event indication. It is not a trained ML crash classifier or a certified automotive black box.

## Functional architecture

```mermaid
flowchart LR
  A[MPU6050<br/>Acceleration] --> E[ESP32 firmware]
  B[MAX4466<br/>Peak amplitude] --> E
  C[DHT22<br/>Temperature / humidity] --> E
  D[NEO-7M GPS<br/>UART2] --> E
  F[Seatbelt switch] --> E
  E --> G[Threshold event rules]
  G --> H[JSON telemetry]
  H --> I[Wi-Fi WebSocket<br/>TCP port 81]
  I --> J[Browser dashboard]
  J --> K[Live sensor cards]
  J --> L[Alert overlay]
  J --> M[GPS map link]
  J --> N[CSV event export]
```

## Firmware processing sequence

1. Initialize serial logging, I²C, MPU6050, DHT22 and GPS UART2.
2. Configure the MPU6050 accelerometer range to ±4g and gyro range to ±500 degrees/second.
3. Connect to configured Wi-Fi; if connection fails, create the configured fallback access point.
4. Start the WebSocket server on port 81.
5. Attempt a stationary gravity-magnitude calibration using 50 MPU6050 reads. At least 40 valid samples are required; otherwise impact detection remains disabled.
6. Every 500 ms, read the MPU6050, update DHT22 cached values when due, parse GPS bytes, sample microphone peak amplitude and read the seatbelt input.
7. Apply the impact and sound threshold rules.
8. Broadcast a JSON telemetry message to connected dashboard clients.

## Current event rules

- `impact`: a valid MPU6050 sample is available, startup calibration succeeded, and acceleration magnitude minus the calibrated baseline exceeds `IMPACT_THRESHOLD`.
- `sound`: microphone peak amplitude exceeds `SOUND_THRESHOLD` and the sound debounce interval has elapsed.
- `full`: both event conditions are true in the same processing cycle.
- `none`: neither condition is true.

These are heuristic indicators, not validated crash classification.

## Telemetry fields

| JSON field | Meaning |
|---|---|
| speed | GPS speed in km/h; zero when no valid speed is available |
| totalAcc | Gravity-subtracted acceleration-magnitude delta, in m/s² |
| temp | Last valid cached DHT22 temperature; zero if no valid reading has been received |
| humid | Last valid cached humidity; zero if no valid reading has been received |
| sound | Microphone peak amplitude in ADC counts |
| lat / lng | Coordinates; zero values are sent when location is invalid |
| gpsValid | True only when GPS location is valid and its age is less than 5 seconds |
| seatbelt | Boolean switch state; true means buckled in the current wiring assumption |
| crash | none, impact, sound or full |
| dhtOk | Whether a valid DHT22 reading has been received |

Consumers must check `gpsValid`; do not interpret 0,0 as a valid location.

## Dashboard behavior

The browser dashboard connects to `ws://<ESP32-IP>:81`. It displays telemetry, event alerts, GPS location when `gpsValid` is true, and allows the current in-memory event log to be exported as CSV. If no ESP32 address is configured, the page can show simulated demo values. Demo values are synthetic and must not be treated as sensor measurements or validation evidence.

## Current limitations

- Threshold logic only; no ML inference pipeline is present.
- The current firmware broadcasts live telemetry; it does not persist a tamper-resistant event record.
- Gravity-magnitude subtraction is a simple motion indicator and is not a validated crash-pulse algorithm.
- Sound threshold depends on microphone gain, mounting, background noise and ADC behavior.
- Sensor thresholds and event classification need controlled validation.
- Wi-Fi/WebSocket transport is for a prototype, not a production secure telematics system.
