# MakMotion - A Smarter Bike Computer straight from Mackiland

## Phases

1. Prototype on the ESP32 using C while waiting for the Seeed Studio XIAO nRF52840.
2. Develop and test the core software architecture (drivers, sensors, navigation, UI).
3. Port the firmware to the XIAO nRF52840.
4. Design the custom PCB once the hardware and pin assignments are finalized.
5. Assemble the PCB and test.
6. Spend three hours wondering why nothing works
7. Discover I swapped SDA and SCL
8. Continue development by adding features, optimizing power consumption, and fixing bugs.

## Roadmap

- [x] Implement wheel speed measurement using A3144 Hall effect sensor
- [x] Add BME280 environmental sensor support
- [ ] Integrate GPS module
- [ ] Add SD card logging
- [ ] Add maps
- [ ] Develop display interface and UI
- [ ] Port firmware to nRF52840

## Build

This is for ESP32. Later I'll use Seeed Studio Xiao nrf52840

Run the following commands from the project root:

```bash
gen_idf
idf.py set-target esp32
idf.py build flash monitor
```
