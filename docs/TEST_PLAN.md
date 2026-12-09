# NextRide Verification and Test Plan

## Purpose

Define repeatable bench tests for the current ESP32 sensor-monitoring prototype. No test results are claimed in this document.

## Test setup

- ESP32 development board matching the firmware target.
- MPU6050, DHT22, analog microphone module, GPS receiver and seatbelt switch circuit.
- USB power and serial monitor.
- Wi-Fi access point and a browser running `Dashboard.html`.
- Multimeter; optional oscilloscope or logic analyzer for electrical debugging.

## Test cases

| ID | Test | Procedure | Expected observation |
|---|---|---|---|
| T01 | Boot and initialization | Power the board and observe serial output | Firmware reports initialization and network status |
| T02 | MPU6050 baseline | Keep unit stationary during startup calibration | Baseline is printed; repeatability should be recorded |
| T03 | Motion response | Move the sensor gently on a safe bench setup | Acceleration values change consistently |
| T04 | Impact threshold logic | Use a controlled, repeatable mechanical stimulus on a protected bench fixture | Event label changes only if configured delta threshold is crossed |
| T05 | Microphone input | Compare quiet-room and controlled sound samples | ADC peak amplitude changes; threshold behavior is observed |
| T06 | DHT22 reading | Compare readings with a reference instrument over time | Valid readings update; invalid reads do not overwrite cached values |
| T07 | GPS reception | Test outdoors with clear sky view | Valid speed/location data appear after receiver obtains a fix |
| T08 | Seatbelt input | Operate the correctly biased switch circuit | Dashboard state follows the input without floating or unstable readings |
| T09 | WebSocket link | Connect dashboard to ESP32 IP and port 81 | Dashboard receives telemetry messages |
| T10 | Network loss | Disconnect Wi-Fi or close dashboard | Reconnection behavior and data gaps are documented |
| T11 | CSV export | Generate sample events and export CSV | File downloads and fields match displayed log entries |

## Results template

For every test, record:

- Test ID and date/time.
- Hardware revision and wiring revision.
- Firmware commit / version.
- Environmental conditions.
- Input stimulus and test duration.
- Expected and observed behavior.
- Pass / fail / blocked status.
- Evidence filename (photo, serial log, capture or video).
- Defect and corrective action.

## Metrics to collect

- Sensor read success rate.
- GPS fix availability and time-to-fix under documented conditions.
- WebSocket message rate, disconnects and reconnect time.
- Event detection precision and recall using a labelled, controlled dataset.
- False alerts per test hour.
- Power consumption at idle and during Wi-Fi transmission.

Do not report accuracy or reliability percentages without a defined dataset, test protocol and sample count.

## Safety boundary

Perform threshold and sensor tests on a controlled bench fixture. Do not stage crashes, perform dangerous road maneuvers, interfere with vehicle safety systems or treat this prototype as an emergency response device.
