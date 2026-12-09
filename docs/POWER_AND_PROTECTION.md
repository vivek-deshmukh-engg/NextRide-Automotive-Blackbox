# NextRide Power Design and Electrical Protection Notes

## Current status

A complete power schematic has not yet been produced because the exact development-board revision, GPS breakout, microphone breakout, power source and enclosure are not specified. This note defines the design questions that must be resolved before vehicle-powered testing.

## Bench prototype power

For initial bench validation:

1. Power the ESP32-WROOM-32 development board through its documented USB input or regulated supply input.
2. Power sensor breakouts only from rails supported by their own specifications.
3. Connect signal grounds to a common ground reference.
4. Verify that every signal entering an ESP32 pin remains within the board's permitted voltage range.
5. Measure the 3.3V rail while Wi-Fi is transmitting and all sensors are connected.

Do not assume the board's 3V3 regulator can supply the combined peak current of the ESP32 radio and all external modules. Check the specific development board regulator rating and measure rail stability.

## Vehicle supply is a separate engineering task

A vehicle electrical system is not a clean 5V or 3.3V source. Before connecting to a vehicle, the design needs:

- Correctly rated input fuse located near the supply take-off.
- Reverse-polarity protection.
- Automotive transient and load-dump protection appropriate to the vehicle electrical environment.
- A DC-DC converter with suitable input range, output regulation and transient response.
- Adequate thermal design and current margin.
- Grounding, connector retention, strain relief and enclosure protection.
- A controlled shutdown or data-integrity strategy if vehicle power is interrupted.

Do not connect the vehicle battery directly to ESP32 VIN, 3V3, GPIO or sensor pins. Do not use an unprotected generic buck converter as proof of automotive suitability.

## Electrical checks before power-on

- Verify polarity and continuity with a multimeter.
- Check for shorts between supply and ground.
- Confirm the output voltage of every regulator before connecting modules.
- Verify the MAX4466 output range at GPIO34.
- Confirm the NEO-7M breakout's supply and UART logic-level requirements.
- Confirm MPU6050 and DHT22 breakout voltage requirements.
- Confirm the external GPIO35 pull-up resistor is connected to 3.3V.
- Check that all modules share a signal ground where required.

## Evidence to add

When the hardware is assembled, add:

- Board and module part numbers / photographs.
- Measured rail voltages under idle and Wi-Fi transmit load.
- Total current draw and measurement method.
- Fuse and protection component part numbers.
- Power schematic and PCB revision.
- Thermal observations after a defined operating period.

No power budget or automotive qualification is claimed in this repository yet.
