# NextRide firmware build and upload guide

## Target hardware

This configuration targets the ESP32-WROOM-32 development board and the currently documented sensor set:

- MPU6050 accelerometer/gyroscope
- NEO-7M GPS receiver
- MAX4466 microphone amplifier
- DHT22 temperature/humidity sensor
- Seatbelt dry-contact switch

The documented pin assignments are in [WIRING.md](./WIRING.md). Confirm your exact breakout-board voltage requirements before connecting power.

## Build with PlatformIO

1. Install Visual Studio Code and the PlatformIO IDE extension.
2. Clone this repository.
3. Open the repository root (the folder containing `platformio.ini`) in VS Code.
4. Allow PlatformIO to install the ESP32 platform and libraries.
5. Connect an ESP32-WROOM-32 board over USB.
6. Select the correct serial port in PlatformIO.
7. Run **PlatformIO: Build**.
8. If the build succeeds, run **PlatformIO: Upload**.
9. Open **PlatformIO: Monitor** at 115200 baud.

The build environment uses the `esp32dev` board definition. If your module or board differs, select the matching PlatformIO board identifier rather than assuming all ESP32 boards have identical pin availability.

## Wi-Fi configuration

Edit the example values near the top of `firmware/AccidentGuard.ino` locally:

- `WIFI_SSID`
- `WIFI_PASSWORD`
- `AP_SSID`
- `AP_PASSWORD`

Do not commit personal Wi-Fi credentials. The fallback access-point password must meet the ESP32 SoftAP minimum length requirement.

## Startup checks

- Keep the board stationary while the MPU6050 gravity baseline is calibrated.
- If MPU6050 communication or calibration fails, the firmware reports the failure and disables impact classification rather than treating invalid I2C bytes as a real impact.
- GPS location is marked valid only when TinyGPS++ has a valid recent fix. Indoor GPS may not acquire a fix.
- The DHT22 is sampled at its supported interval; a failed reading leaves the last valid value in place and reports the validity flag.
- The seatbelt input on GPIO35 requires the external pull-up described in [WIRING.md](./WIRING.md).

## Dashboard connection

1. Open [dashboard/Dashboard.html](../dashboard/Dashboard.html) in a modern browser on a device connected to the same Wi-Fi network as the ESP32.
2. Enter the ESP32 IP address shown in the Serial Monitor.
3. Connect to the WebSocket endpoint on port 81.

The dashboard's local demo simulation is for interface demonstration only. It is not sensor data and must not be used as evidence of crash-detection performance.

## Current engineering limitations

- This is a prototype, not an automotive-qualified crash recorder.
- The impact and sound thresholds are initial heuristic values, not validated crash classifiers.
- No trained machine-learning inference model is present in this firmware.
- The MPU6050 magnitude-minus-gravity method is a simple indicator and is not a substitute for calibrated crash-pulse analysis.
- The MAX4466 amplitude threshold depends on microphone gain, mounting, cabin noise and ADC configuration.
- GPS reception, timing, power integrity, event persistence and vehicle electrical protection require further validation.
- Build and physical hardware test status must be recorded only after running the build and tests on the actual setup.

Never connect the prototype directly to vehicle wiring or safety-critical systems without appropriate automotive power protection and engineering review.
