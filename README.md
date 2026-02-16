# AP_INA226

INA226 voltage/current/power monitor driver for ESP-IDF new I2C master API.

## Features

- Configurable shunt resistance, current LSB, zero offset and bus voltage scaling
- Bus voltage, current, power and shunt voltage readings
- Bulk read (voltage + current + power in one call)
- Device identity verification (manufacturer + die ID)
- Hardware reset

## Installation

### PlatformIO

Add to `platformio.ini`:

```ini
lib_deps =
    https://github.com/valachbastl/AP_INA226.git
```

Or with specific version:

```ini
lib_deps =
    https://github.com/valachbastl/AP_INA226.git#v1.0.0
```

## Usage

### Basic Setup

```cpp
#include "AP_INA226.h"

// i2c_bus from i2c_new_master_bus()
AP_INA226 ina(i2c_bus, 0x40);

// Configure: shunt 0.1 Ohm, LSB 0.1 mA, zero offset 36 mA, bus scaling 10900
ina.configure(0.1, 0.1, 36, 10900);
```

### Reading Values

```cpp
float voltage, current, power;

// Read all at once
esp_err_t ret = ina.readAll(voltage, current, power);
if (ret == ESP_OK) {
    printf("V: %.2f V  I: %.1f mA  P: %.3f W\n", voltage, current, power);
}

// Or individually
ina.getBusVoltage(voltage);   // [V]
ina.getCurrent(current);      // [mA]
ina.getPower(power);           // [W]
```

### Device Verification

```cpp
if (ina.verify() == ESP_OK) {
    printf("INA226 detected\n");
}
```

### Configuration Parameters

| Parameter | Description | Example |
|-----------|-------------|---------|
| `shuntOhm` | Shunt resistor value [Ohm] | 0.1 |
| `currentLsbMa` | Current measurement resolution [mA] | 0.1 |
| `zeroOffsetMa` | Zero current offset correction [mA] | 36 |
| `busVScaling` | Bus voltage scaling (10000 = 1:1) | 10900 |

Bus voltage scaling corrects for voltage divider or measurement error. Value of 10900 means +9% correction (e.g. sensor reads 11V but actual is 12V).

## API Reference

| Method | Description |
|--------|-------------|
| `AP_INA226(bus, address)` | Constructor (address 0x40 default) |
| `configure(shunt, lsb, offset, scaling)` | Set calibration parameters |
| `getBusVoltage(voltage)` | Read bus voltage [V] |
| `getCurrent(current)` | Read current [mA] |
| `getPower(power)` | Read power [W] |
| `getShuntVoltage(voltage)` | Read shunt voltage [mV] |
| `readAll(voltage, current, power)` | Read V, I, P at once |
| `reset()` | Hardware reset |
| `verify()` | Verify device identity (TI INA226) |

## Author

Petr Adámek
