# NextRide Hardware Wiring and Pin Map

## Scope

This pin map is transcribed from the existing `AccidentGuard.ino` firmware. Confirm the actual module breakout boards, ESP32 variant, voltage levels and wiring before powering the circuit. This is a firmware interface map, not a certified automotive schematic.

## Pin assignment

| Module | Module signal | ESP32 pin / interface | Notes |
|---|---|---|---|
| MPU6050 | SDA | GPIO 21 | I²C data |
| MPU6050 | SCL | GPIO 22 | I²C clock |
| MPU6050 | VCC / GND | Board-dependent | Check breakout voltage requirements |
| DHT22 | DATA | GPIO 4 | Use appropriate pull-up if required by the sensor module |
| Microphone module | Analog output | GPIO 34 | ADC input; confirm output range is ESP32-safe |
| Seatbelt switch | Digital input | GPIO 35 | Firmware configures INPUT_PULLUP; see critical note below |
| GPS module | TX to ESP32 RX | GPIO 16 (Serial2 RX) | UART, 9600 baud |
| GPS module | RX from ESP32 TX | GPIO 17 (Serial2 TX) | UART; check logic-level compatibility |
| Web dashboard | Wi-Fi | Wireless | WebSocket server on TCP port 81 |

## Logical connection diagram

```mermaid
flowchart TB
  subgraph Sensors
    IMU[MPU6050]
    DHT[DHT22]
    MIC[Microphone module]
    GPS[GPS receiver]
    SW[Seatbelt switch]
  end
  subgraph ESP32
    I2C[I²C: GPIO21 SDA<br/>GPIO22 SCL]
    D4[GPIO4]
    A34[GPIO34 ADC]
    U2[UART2: GPIO16 RX<br/>GPIO17 TX]
    D35[GPIO35 input]
  end
  IMU --- I2C
  DHT --- D4
  MIC --- A34
  GPS --- U2
  SW --- D35
  ESP32 -. Wi-Fi / WebSocket :81 .-> WEB[Browser dashboard]
```

## Critical seatbelt-input issue

The firmware sets GPIO35 to `INPUT_PULLUP`, but GPIO35 is input-only and does not provide an internal pull-up on common ESP32-WROOM variants. Do not assume the input will be held at a stable logic level. Design and verify an appropriate external pull-up / switch circuit for the exact board, and update the firmware configuration if needed.

## Electrical safety checklist

- Do not connect a sensor output above the ESP32 GPIO/ADC input limits.
- Verify whether each breakout accepts 3.3 V or requires another supply.
- Confirm common ground between modules where required.
- Check GPS UART logic levels before connecting TX/RX.
- Do not connect vehicle battery or automotive wiring directly to ESP32 pins.
- Use a properly designed, fused and regulated automotive power stage for any vehicle-powered test.
- Do not perform live vehicle tests until the installation is mechanically secure and reviewed.

## Schematic status

This document provides a firmware-derived connection map only. A full electrical schematic with regulator, protection, connectors, grounding, power budget and exact module part numbers still needs to be produced from the actual hardware build.
