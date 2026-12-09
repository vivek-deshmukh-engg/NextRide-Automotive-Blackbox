# NextRide Bill of Materials (BOM)

## Components evidenced by the existing firmware

| Item | Function | Quantity | Selection status |
|---|---|---:|---|
| ESP32 development board | Main controller, Wi-Fi and WebSocket server | 1 | Exact board revision not recorded |
| MPU6050 module | Acceleration / gyroscope sensing | 1 | Breakout variant not recorded |
| DHT22 module | Temperature and humidity | 1 | Module variant not recorded |
| Analog microphone module | Sound amplitude input | 1 | Firmware comments mention MAX4466; verify actual module |
| GPS receiver | Speed and coordinate data over UART | 1 | Exact GPS module not recorded |
| Seatbelt switch / input circuit | Seatbelt state input | 1 | Switch and external bias circuit not documented |

## Additional items to specify before building

- Regulated power supply appropriate for the selected ESP32 board.
- Breadboard or PCB and suitable connectors.
- Jumper wires and mounting hardware.
- External pull-up / input-conditioning circuit for GPIO35 as required by the final design.
- Automotive input protection and a fused DC-DC supply if powered from a vehicle electrical system.

## BOM limitations

This is not a purchase-ready BOM. Exact manufacturer part numbers, quantities for passive components, connector types, enclosure, wire gauge, power requirements and prices have not been verified. Do not order parts solely from this preliminary list.
