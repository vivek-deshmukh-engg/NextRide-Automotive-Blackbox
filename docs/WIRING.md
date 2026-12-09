# NextRide Hardware Wiring — ESP32-WROOM-32

## Confirmed modules

- ESP32-WROOM-32 development board
- NEO-7M GPS receiver module
- MAX4466 microphone amplifier module
- MPU6050 accelerometer / gyroscope module
- DHT22 temperature and humidity sensor
- Seatbelt dry-contact switch

This pin map matches the current firmware configuration. Confirm the exact breakout-board labels, voltage requirements and connector orientation before wiring. Different NEO-7M and MPU6050 breakout boards may have different onboard regulators and level shifting.

## Signal wiring

| Module | Module pin | ESP32-WROOM-32 | Notes |
|---|---|---|---|
| MPU6050 | SDA | GPIO21 | I²C data |
| MPU6050 | SCL | GPIO22 | I²C clock |
| MPU6050 | VCC | 3V3, only if breakout supports it | Check board specification |
| MPU6050 | GND | GND | Common ground |
| NEO-7M | TX | GPIO16 (UART2 RX) | Cross UART TX to RX; verify logic level |
| NEO-7M | RX | GPIO17 (UART2 TX) | Cross UART RX to TX; check whether module RX is 3.3V-safe |
| NEO-7M | VCC | Module-rated supply | Do not assume every breakout accepts 3.3V or 5V |
| NEO-7M | GND | GND | Common ground |
| MAX4466 | OUT | GPIO34 (ADC1) | Analog output; keep within ESP32 ADC input range |
| MAX4466 | VCC | 3V3 recommended for this interface | Confirm breakout supply specification |
| MAX4466 | GND | GND | Common ground |
| DHT22 | DATA | GPIO4 | Add 4.7k–10k pull-up to 3V3 for a bare sensor; many modules already include one |
| DHT22 | VCC | 3V3 | Confirm module specification |
| DHT22 | GND | GND | Common ground |
| Seatbelt switch | One contact | GPIO35 | Input signal |
| Seatbelt switch | Other contact | GND | Closed = LOW = buckled in current logic |
| Seatbelt input | Pull-up resistor | GPIO35 to 3V3, 10kΩ | Required: GPIO35 has no internal pull-up |

## Seatbelt input circuit

GPIO35 is input-only and has no internal pull-up on ESP32-WROOM-32. The firmware therefore uses `pinMode(GPIO35, INPUT)`. Wire the input as:

```text
3.3V
  |
 10kΩ
  |
  +---------- GPIO35
  |
 Seatbelt switch (dry contact)
  |
 GND
```

- Switch open: GPIO35 is pulled HIGH → interpreted as UNBUCKLED.
- Switch closed: GPIO35 is connected to GND → interpreted as BUCKLED.

This logic is only valid if the physical switch has the assumed contact behavior. Confirm it with a multimeter before relying on the dashboard state.

## Shared I²C bus

The MPU6050 uses the ESP32 I²C bus at GPIO21 (SDA) and GPIO22 (SCL). The firmware expects I²C address 0x68. Some boards allow the address to be changed through the AD0 pin; keep the address consistent with the firmware.

## UART cross-connection

- NEO-7M TX → ESP32 GPIO16 (RX2)
- NEO-7M RX → ESP32 GPIO17 (TX2)
- Common GND between GPS and ESP32

The firmware initializes UART2 at 9600 baud. Confirm the configured baud rate of the specific GPS module.

## Power and electrical cautions

- Use a stable regulated 3.3V rail for ESP32-compatible sensor signals.
- Check each breakout board's accepted input voltage; do not infer it from the sensor IC alone.
- Never apply 5V logic to ESP32 GPIO pins.
- Ensure MAX4466 OUT never exceeds the ESP32 ADC input range.
- Do not power the complete sensor stack from the ESP32 3V3 pin unless the board regulator's current capacity and total load have been checked.
- Do not connect vehicle battery voltage directly to the ESP32 or sensor boards.
- A vehicle installation needs a correctly rated fused DC-DC converter, reverse-polarity protection, transient/load-dump protection, grounding and enclosure design.
- Test on a current-limited bench supply before vehicle integration.

## Diagram

See [hardware/connection-diagram.svg](../hardware/connection-diagram.svg).

This is a signal/power-domain connection diagram, not a complete production schematic. Exact GPS breakout power pin, DHT22 pull-up presence, decoupling, connectors, regulator, fuse and transient protection must be finalized from the physical modules and power design.
