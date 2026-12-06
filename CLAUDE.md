# ORBIT

Decentralized smart wristband network: location tracking, group coordination and SOS alerts without internet.

Target hardware: ESP32-S3 with an SX1262 LoRa radio.

## Skills

- Firmware work: use `esp32-firmware-engineer` if installed, otherwise `esp32`.
- Schematic and PCB work: use `kicad` and `emc`.
- Simulation, LVGL UI tests, crash and memory debugging: use the `wokwi` plugin skills.

The safety rules in the `esp32` skill (GPIO12 trap, input-only GPIO34-39) describe the original ESP32. For ESP32-S3 pins, check `references/esp32-s3/specs.md` in that skill and the datasheet.
