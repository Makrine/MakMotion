# MakMotion - A Smarter Bike Computer straight from Mackiland

MakMotion is built on top of the [Zephyr Project](https://www.zephyrproject.org/) RTOS.

## Roadmap

- [x] Implement wheel speed measurement using A3144 Hall effect sensor
- [x] Add BME280 environmental sensor support
- [ ] Integrate GPS module
- [ ] Add SD card logging
- [ ] Add maps
- [ ] Develop display interface and UI

## Build

MakMotion uses the Zephyr build system (`west`).

Install and initialize the Zephyr environment first.

```bash
west build -p always -b xiao_ble
udisksctl mount -b /dev/disk/by-label/XIAO-BOOT
west flash -r uf2
picocom -b 115200 /dev/ttyACM0
```
