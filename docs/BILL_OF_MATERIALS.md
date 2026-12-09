# NextRide Bill of Materials (BOM)

## Hardware identified for the current prototype

| Item | Function | Quantity | Identification status |
|---|---|---:|---|
| ESP32-WROOM-32 development board | Main controller, Wi-Fi and WebSocket server | 1 | Board family confirmed; exact development-board revision not recorded |
| MPU6050 breakout | 3-axis accelerometer and gyroscope | 1 | Module family confirmed; breakout manufacturer/revision not recorded |
| NEO-7M GPS module | Position, speed and course over UART | 1 | Module family confirmed; breakout supply details must be checked |
| MAX4466 microphone amplifier module | Analog sound-amplitude input | 1 | Module family confirmed; gain setting not recorded |
| DHT22 sensor/module | Temperature and humidity | 1 | Sensor family confirmed; module vs bare-sensor variant to be checked |
| Seatbelt dry-contact switch | Seatbelt state input | 1 | Switch contact behavior must be verified |
| 10kΩ resistor | External pull-up for GPIO35 seatbelt input | 1 | Required by current circuit description |
| 4.7kΩ–10kΩ resistor | DHT22 data pull-up if bare sensor has no onboard resistor | 1 | Conditional; inspect module first |

## Build and wiring materials still to specify

- USB cable and regulated bench power supply suitable for the ESP32 development board.
- Breadboard or PCB, jumper wires, connectors and strain relief.
- Decoupling capacitors and local supply filtering selected from measured power behavior.
- Enclosure and mounting hardware.
- If vehicle-powered: a fused, automotive-rated DC-DC power stage with reverse-polarity and transient/load-dump protection.

## BOM limitations

This is a prototype BOM, not a purchase-ready manufacturing BOM. Exact manufacturer part numbers, development-board revision, connector types, wire gauge, enclosure, regulator, fuse, transient-protection components and prices have not been verified. Do not order parts solely from this preliminary list.

See [WIRING.md](WIRING.md) and [POWER_AND_PROTECTION.md](POWER_AND_PROTECTION.md) before assembling the circuit.
