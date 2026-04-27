# Temperature Sensor Integration (Argon → nRF52840)

## Architecture
- Argon reads temperature sensor via ADC (A1)
- Argon sends data over UART (Serial1)
- nRF52840 receives via UART1 (P1.08)

## Wiring
- Argon TX → nRF P1.08
- Argon GND → nRF GND
- Both boards powered via USB

## Commands

### nRF52840 (Zephyr)
source ~/zephyrproject/.venv/bin/activate
cd nrf52840_temperature_app
west build -b nrf52840dk/nrf52840 . --pristine
west flash --runner jlink

### Serial monitor
picocom /dev/tty.usbmodemXXXXX -b 115200

### Argon (Particle)
particle usb dfu
particle flash --usb app.ino
