# ICARUS-OBC: I²C Temperature Sensor Simulation (Renode + Arduino Nano 33 BLE)

Simulated firmware and hardware environment for testing the ICARUS CubeSat OBC’s I²C temperature sensor subsystem, using Renode and the SI7021 digital sensor.

## Project Overview

This project demonstrates I2C communication between an Arduino Nano 33 BLE (nRF52840) and a SI7021 temperature sensor in a fully simulated environment using Renode. Perfect for firmware development and testing without physical hardware.

**Key Features:**
-  Real I2C communication simulation
-  Dynamic temperature/humidity changes during runtime
-  UART debug output for monitoring
-  Reproducible testing environment
-  No physical hardware required

##  Hardware Specifications

**Microcontroller:** Arduino Nano 33 BLE
- **Chip:** nRF52840 (ARM Cortex-M4)
- **Clock:** 64 MHz
- **RAM:** 256 KB
- **Flash:** 1 MB

**Sensor:** SI7021 Temperature & Humidity Sensor
- **Interface:** I2C (TWI0 @ 100kHz)
- **Address:** 0x40
- **Temperature Range:** -40°C to +125°C
- **Command Used:** 0xE3 (Hold Master Mode)

## Project Structure

temp_sensor/
├── temp_sensor.ino           # Arduino firmware (I²C read logic)
├── nano33ble_i2c.repl        # Renode platform description
├── run_temp_sensor.resc      # Renode startup script
├── build/                    # Compiled outputs(not included)
│   └── temp_sensor.ino.elf   # Binary used by Renode
└── README.md                 # Project documentation



## 🛠️ Prerequisites

### Software Requirements

Arduino CLI
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh

Renode
wget https://builds.renode.io/renode-latest.linux-portable.tar.gz
tar xf renode-latest.linux-portable.tar.gz


### Arduino Board Support

arduino-cli core install arduino:mbed_nano


## 🚀 Quick Start

### 1. Compile the Firmware

cd ~/temp_sensor
arduino-cli compile --fqbn arduino:mbed_nano:nano33ble temp_sensor.ino --output-dir build


**Expected output:**
Sketch uses 93440 bytes (9% of available space)


### 2. Run Simulation

renode run_temp_sensor.resc


In the Renode monitor, type: start


### 3. View Output

The UART analyzer window shows:
=================================
ICARUS-OBC: I2C Temp Sensor Init
Board: Arduino Nano 33 BLE
Sensor: SI7021 @ 0x40
I2C initialized at 100kHz

Temperature: 25.00 C
Temperature: 25.00 C


## 🧪 Testing

### Change Temperature Dynamically

In Renode monitor:
twi0.si7021 Temperature 35
twi0.si7021 Temperature 15


Next reading reflects the new value immediately!

### Pause and Resume

pause # Stop simulation
start # Resume simulation


## 🔧 Troubleshooting

### "ERROR: Sensor not responding!"

**Solution:** Verify platform file uses `twi0` (not `twi1`):
si7021: Sensors.SI70xx @ twi0 0x40
model: Model.SI7021

### No UART Output

**Solution:** UART analyzer should auto-open as "nano33ble:sysbus.uart0"
- If missing: `showAnalyzer sysbus.uart0` in Renode

### Compilation Error "Wire not declared"

**Solution:** Add `#include <Wire.h>` at top of temp_sensor.ino

## 📚 Technical Details

### I2C Communication Flow

| Step | Function                                | Purpose                         |
| ---- | --------------------------------------- | ------------------------------- |
| 1    | `Wire.begin()`                          | Initialize I²C (TWI0)           |
| 2    | `Wire.beginTransmission(0x40)`          | Start I²C communication         |
| 3    | `Wire.write(0xE3)`                      | Request temperature measurement |
| 4    | `Wire.endTransmission()`                | Send and stop condition         |
| 5    | `delay(100)`                            | Wait for conversion             |
| 6    | `Wire.requestFrom(0x40, 2)`             | Read 2 bytes                    |
| 7    | `temp = (175.72 * raw / 65536) - 46.85` | Convert raw data                |


### Why TWI0 not TWI1?

Arduino Wire library on Nano 33 BLE maps to TWI0 (external pins A4/A5), not TWI1 (internal sensors).
