# NextRide System Architecture

## Implementation basis

This document describes the ESP32 prototype currently present in the legacy source repository:
[Smart Vehicle Accident Detection and Alert System](https://github.com/vivek-deshmukh-engg/Smart-Vehicle-Accident-Detection-and-Alert-System-Using-IoT-and-Machine-Learning).

The implementation is a sensor-monitoring prototype with threshold-based event indication. It is not a trained ML crash classifier or a certified automotive black box.

## Functional architecture

```mermaid
flowchart LR
  A[MPU6050<br/>Acceleration] --> E[ESP32 firmware]
  B[Microphone<br/>Peak amplitude] --> E
  C[DHT22<br/>Temperature / humidity] --> E
  D[GPS receiver<br/>UART] --> E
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

1. Initialize serial logging, I²C, MPU6050, DHT22 and GPS UART.
2. Connect to configured Wi-Fi; if connection fails, the current firmware creates an access point.
3. Start the WebSocket server on port 81.
4. Estimate a gravity baseline from 50 MPU6050 samples while stationary.
5. Every 500 ms, read the MPU6050, update cached DHT22 values when due, parse GPS bytes, sample microphone amplitude and read the seatbelt input.
6. Apply the configured impact and sound thresholds.
7. Broadcast a JSON telemetry message to connected dashboard clients.

## Telemetry fields

| JSON field | Meaning |
|---|---|
| speed | GPS speed in km/h; zero when no valid speed is available |
| totalAcc | Firmware sends gravity-subtracted acceleration delta, in m/s² |
| temp | Cached temperature; zero if no valid DHT reading is available |
| humid | Cached humidity; zero if no valid DHT reading is available |
| sound | Microphone peak amplitude in ADC counts |
| lat / lng | GPS coordinates; zero values are used when location is invalid |
| seatbelt | Boolean switch state |
| crash | none, impact, sound or full |
| dhtOk | Whether a valid DHT reading has been received |

**Important integration note:** The current JSON payload does not include an explicit GPS-validity field. A consumer must not interpret coordinates 0,0 as a valid fix.

## Current limitations

- Threshold logic only; no ML inference pipeline is present in the inspected firmware.
- The current implementation broadcasts live telemetry; it is not a persistent, tamper-resistant event recorder.
- Sensor thresholds and event classification need controlled validation.
- Wi-Fi/WebSocket transport is intended for a prototype, not a production secure telematics system.
