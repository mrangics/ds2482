# DS2482 1-Wire Master for ESPHome

Custom ESPHome external component for the **Maxim DS2482-100** (I2C to 1-Wire bridge), focused on
parasitically powered DS18B20 temperature sensors.

## Features

- **Broadcast conversion**: one `Skip ROM (0xCC)` + `Convert T (0x44)` converts every DS18B20 on the bus at once.
- **Strong pull-up (SPU)**: the DS2482 `SPU` bit is set right before `Convert T`, so `PCTLZ` stays low (external
  p-channel MOSFET on, e.g. Q2 on the EasyKit P4 board) for the whole 750 ms conversion. This keeps
  parasite-powered sensors from browning out and reading the 85 C power-on value.
- **Non-blocking**: the 750 ms wait uses an ESPHome timeout; the main loop is not blocked.
- **Robust reads**: 9-byte scratch pad read, CRC8 check, 85 C power-on-reset value filtered out, range check.
- **Bus scan button**: press it to enumerate ROM codes and log ready-to-paste YAML sensor entries.
- No manual SPU control needed; the hub turns it on/off for every conversion.

## Installation

```yaml
external_components:
  - source: github://mrangics/ds2482
    components: [ds2482]
```

(or copy `components/ds2482/` into your ESPHome config directory).

## Configuration

```yaml
ds2482:
  id: ds248x_1
  i2c_id: bus_a
  address: 0x18          # DS2482-100 default
  update_interval: 15s   # converts all sensors once per interval (default 60s)

sensor:
  - platform: ds2482
    ds2482_id: ds248x_1
    name: "1-Wire Temperature 1"
    address: 0xdb0625424b5c7028
  - platform: ds2482
    ds2482_id: ds248x_1
    name: "1-Wire Temperature 2"
    address: 0x9b0625431eecd828

button:
  - platform: ds2482
    ds2482_id: ds248x_1
    name: "Scan 1-Wire Bus"
```

### Finding sensor addresses

Flash a config with just the `ds2482:` hub and the scan `button:`, open the logs, press the button. The log lists
every device found, for example:

```text
[I][ds2482]: Found device: 0xDB0625424B5C7028
[I][ds2482]:   - platform: ds2482
[I][ds2482]:     address: 0xDB0625424B5C7028
[I][ds2482]:     name: "Sensor 7028"
```

Adding or removing a sensor only needs its YAML entry plus an OTA update; runtime creation of Home Assistant
entities is not possible in ESPHome.

## Hardware notes

- 1-Wire terminal: pin 1 = DQ, pin 2 = GND. The board has a 4.7k pull-up on DQ; the strong pull-up is driven by the
  DS2482 `PCTLZ` pin through a p-channel MOSFET.
- Parasite-powered sensors (VDD tied to GND) work with the strong pull-up. 3-wire powered sensors work as well.
- The DS2482 strong pull-up is shared by the whole bus. The broadcast conversion avoids overlapping conversions, and
  no other 1-Wire device should be polled on the same bus during the 750 ms conversion.

## Changelog

- 2026-12-29: restructured as a standard external component (`components/ds2482/`), broadcast conversion with SPU
  strong pull-up, non-blocking read phase, CRC8 + 85 C filtering, scan button, removed the manual SPU output platform.
- 2025-12-19: initial version (hub + sensor + button + output platform).

## See also

- ESPHome upstream PR for the same feature in the built-in `ds248x` / `dallas_temp` components:
  https://github.com/esphome/esphome/pull/24954
