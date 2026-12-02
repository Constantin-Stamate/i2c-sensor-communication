# I2C Sensor Communication
 
<table align="center">
  <tr>
    <td align="center">
      <img alt="Wokwi Simulation" src="assets/images/i2c-sensor-communication-demo.png" width="500" />
    </td>
  </tr>
</table>

## Overview
 
I2C Sensor Communication is an embedded application for two ESP32 boards that exchange distance
measurements over the I2C bus using the FreeRTOS real-time operating system. The **slave** reads an
HC-SR04 ultrasonic sensor and exposes the latest measurement as a fixed-size, checksummed packet.
The **master** polls the slave periodically, validates every packet, prints the result on Serial
and turns on an alert LED when an object is closer than a configurable threshold.
 
## Features
 
- **Master / Slave I2C Communication**: The master requests a 6-byte packet from the slave at
  address `0x12` every 300 ms, at a bus speed of 100 kHz.
- **Custom Packet Protocol**: Every packet carries a header, a payload length, the distance, the
  sensor status and an XOR checksum. A corrupted or malformed packet is rejected and the exact
  cause is reported.
- **Ultrasonic Distance Sensing**: HC-SR04 measurement with a 30 ms echo timeout and a valid range
  of 2–400 cm. Timeout and out-of-range conditions are reported as sensor statuses instead of
  fake distances.
- **FreeRTOS Multitasking**: On the slave, a sensor task and a buffer task are connected through a
  single-element queue (`xQueueOverwrite`), so the buffer always holds the freshest measurement.
  On the master, a periodic task is timed with `vTaskDelayUntil()`.
- **Thread-Safe Shared Buffer**: The encoded packet is protected with a critical section, so the
  I2C request handler never reads a half-written packet.
- **Proximity Alert**: The master LED turns on when the measured distance is 15 cm or less, and
  turns off on any error or invalid measurement.
- **Error Diagnostics**: No response, incomplete packet, invalid HEAD, LENGTH, CHECKSUM or PAYLOAD
  are all distinguished and printed on the Serial Monitor.

## Technologies
 
- **Platform**: ESP32 (ESP32 DevKit V1)
- **Language**: C++ (Arduino Framework)
- **RTOS**: FreeRTOS
- **Libraries**: Wire
- **Build System**: PlatformIO
- **Simulation**: Wokwi
- **Development Tools**: Visual Studio Code + PlatformIO IDE
- **Version Control**: Git, GitHub

## Project Structure
 
```
src/
├── common/
│   ├── protocol/
│   │   ├── protocol.cpp
│   │   └── protocol.h
│   └── serial_comm/
│       ├── serial_comm.cpp
│       └── serial_comm.h
├── master/
│   ├── alert/
│   │   ├── alert.cpp
│   │   └── alert.h
│   ├── i2c_master/
│   │   ├── i2c_master.cpp
│   │   └── i2c_master.h
│   └── main.cpp
└── slave/
    ├── buffer/
    │   ├── buffer.cpp
    │   └── buffer.h
    ├── i2c_slave/
    │   ├── i2c_slave.cpp
    │   └── i2c_slave.h
    ├── sensor/
    │   ├── sensor.cpp
    │   └── sensor.h
    ├── tasks/
    │   ├── task_buffer.cpp
    │   ├── task_buffer.h
    │   ├── task_sensor.cpp
    │   └── task_sensor.h
    └── main.cpp
include/
└── config.h
diagram.json
wokwi.toml
platformio.ini
```
 
The `common/` folder is compiled into both firmwares, so the master and the slave always share the
same protocol definition. `platformio.ini` defines two environments, `esp32_master` and
`esp32_slave`, each of them building only its own sources.
 
## Architecture
 
```
┌──────────────────────── SLAVE ────────────────────────┐          ┌──────────── MASTER ────────────┐
│                                                       │          │                                │
│  HC-SR04 ──► Sensor task ──► Queue ──► Buffer task    │          │  Master task                   │
│              (prio 1, 100 ms)  (1)     (prio 2)       │          │  (prio 1, 300 ms)              │
│                                          │            │          │     │                          │
│                                          ▼            │   I2C    │     ▼                          │
│                                   Shared buffer ──────┼─────────►│  Decode + validate ──► Alert   │
│                                   (6-byte packet)     │  0x12    │     │                  LED     │
└───────────────────────────────────────────────────────┘          │     ▼                          │
                                                                   │  Serial Monitor                │
                                                                   └────────────────────────────────┘
```
 
### Slave
 
| Task | Priority | Period | Role |
|---|---|---|---|
| `Sensor` | 1 | 100 ms | Triggers the HC-SR04, converts the echo time to centimeters and overwrites the queue |
| `Buffer` | 2 | on data | Waits for a measurement, encodes it as a packet and stores it in the shared buffer |
 
The I2C request callback does not touch the sensor: it only copies the latest ready packet from the
shared buffer, so the answer to the master is immediate and the bus is never blocked by a
measurement. Until the first measurement is available, the packet reports `SENSOR_NOT_READY`.
 
### Master
 
| Task | Priority | Period | Role |
|---|---|---|---|
| `Master` | 1 | 300 ms | Requests a packet, validates it, drives the alert LED and prints the result |
 
## Packet Protocol
 
Each response from the slave is exactly 6 bytes:
 
| Byte | Field | Value | Description |
|---|---|---|---|
| 0 | `HEAD` | `0xAA` | Start-of-packet marker |
| 1 | `LENGTH` | `3` | Number of payload bytes |
| 2 | `DIST_H` | 0–255 | Distance, high byte (cm) |
| 3 | `DIST_L` | 0–255 | Distance, low byte (cm) |
| 4 | `STATUS` | 0–3 | Sensor status |
| 5 | `CHECKSUM` | XOR | XOR of bytes 0–4 |
 
### Sensor Status
 
| Value | Status | Distance field |
|---|---|---|
| 0 | `SENSOR_OK` | 2–400 cm |
| 1 | `SENSOR_TIMEOUT` | 0 |
| 2 | `SENSOR_OUT_OF_RANGE` | 0 |
| 3 | `SENSOR_NOT_READY` | 0 |
 
### Validation
 
The master accepts a packet only if all of the following are true, otherwise it reports the
matching error:
 
| Check | Error |
|---|---|
| The slave answered at all | `Slave no response or timeout` |
| Exactly 6 bytes were received | `Incomplete packet` |
| `HEAD` equals `0xAA` | `Invalid HEAD` |
| `LENGTH` equals 3 | `Invalid LENGTH` |
| XOR of bytes 0–4 equals the checksum | `Invalid CHECKSUM` |
| `STATUS` is valid and consistent with the distance (2–400 cm for `OK`, 0 otherwise) | `Invalid PAYLOAD` |
 
## Alert Logic
 
| Condition | Alert LED |
|---|---|
| Valid packet, `SENSOR_OK`, distance ≤ 15 cm | ON |
| Valid packet, `SENSOR_OK`, distance > 15 cm | OFF |
| Valid packet, sensor status other than `OK` | OFF |
| Any I2C or protocol error | OFF |
 
## Configuration
 
All parameters are defined in `include/config.h`:
 
| Parameter | Default | Description |
|---|---|---|
| `SLAVE_ADDRESS` | `0x12` | I2C address of the slave |
| `I2C_CLOCK_HZ` | `100000` | I2C bus speed |
| `I2C_TIMEOUT_MS` | `50` | I2C transaction timeout on the master |
| `SENSOR_PERIOD_MS` | `100` | Measurement period on the slave |
| `MASTER_PERIOD_MS` | `300` | Request period on the master |
| `SENSOR_TIMEOUT_US` | `30000` | Maximum echo wait time |
| `ALERT_DISTANCE_CM` | `15` | Alert threshold |
| `SERIAL_BAUD_RATE` | `9600` | Serial Monitor speed |
 
## Pin Mapping
 
### Master (ESP32)
 
| Component | Pin | Action |
|---|---|---|
| I2C SDA | 21 | Data line to the slave |
| I2C SCL | 22 | Clock line to the slave |
| Alert LED | 23 | Lit when an object is close (through a 220 Ω resistor) |
 
### Slave (ESP32)
 
| Component | Pin | Action |
|---|---|---|
| I2C SDA | 21 | Data line to the master |
| I2C SCL | 22 | Clock line to the master |
| HC-SR04 TRIG | 5 | Trigger pulse (10 µs) |
| HC-SR04 ECHO | 18 | Echo pulse, through a voltage divider |
 
### Bus and Wiring Notes
 
- SDA and SCL are shared between the two boards, together with a **common GND**.
- SDA and SCL each have a **4.7 kΩ pull-up resistor** to 3.3 V.
- The HC-SR04 is powered at 5 V (`VIN`), so its ECHO output is lowered to a safe level for the
  ESP32 with a **1 kΩ / 2 kΩ voltage divider**.
 
## Resources
 
- [FreeRTOS Documentation](https://www.freertos.org/)
- [Arduino-ESP32 Wire (I2C) Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/i2c.html)
- [HC-SR04 Datasheet](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf)
- [Wokwi Documentation](https://docs.wokwi.com/)
- [PlatformIO Documentation](https://docs.platformio.org/)

## Installation
 
To build and run the application, follow these steps:
 
1. **Clone this repository:**
```bash
git clone https://github.com/Constantin-Stamate/i2c-sensor-communication
```
 
2. **Navigate to the project directory:**
```bash
cd i2c-sensor-communication
```
 
3. **Open the project in VS Code with the PlatformIO extension installed**

4. **Build both firmwares:**
```bash
pio run
```
 
5. **Run the Wokwi simulation.** `wokwi.toml` loads the master firmware by default. To run the slave
instead, comment the master block and uncomment the slave one:

```toml
[wokwi]
version = 1
firmware = ".pio/build/esp32_slave/firmware.bin"
elf = ".pio/build/esp32_slave/firmware.elf"
```
Restart the simulation after every build, so it loads the new firmware.
 
6. **Or upload to real boards** (adjust `upload_port` and `monitor_port` in `platformio.ini` to
match your system):

```bash
pio run -e esp32_master --target upload
pio run -e esp32_slave --target upload
```
 
7. **Monitor each board:**

```bash
pio device monitor -e esp32_master
pio device monitor -e esp32_slave
```
 
8. **Observe the result:** move an object in front of the sensor. The master prints the measured
distance after every request, and the alert LED turns on when the object is 15 cm away or closer.
 
## Contributors
 
**I2C Sensor Communication** was developed as part of the Internet of Things laboratory works.
 
- GitHub: [Constantin-Stamate](https://github.com/Constantin-Stamate)
- Email: constantinstamate.r@gmail.com