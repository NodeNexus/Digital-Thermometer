# Digital thermometer

The temperature now, and the lowest and highest since you switched it on.

**[Try it in your browser](https://nodenexus.github.io/Digital-Thermometer/)**

[![Digital thermometer, shown in its browser demo](https://nodenexus.github.io/Digital-Thermometer/preview.png)](https://nodenexus.github.io/Digital-Thermometer/)

## What it does

- Shows the temperature to a tenth of a degree, about once a second.
- Remembers the lowest and highest reading since start.
- Says "No sensor" when the probe is unplugged, and carries on when it is back.
- Prints each reading over USB as well.

## Parts

- Arduino Uno
- DS18B20 temperature sensor
- 4.7 kΩ resistor
- 16×2 LCD with I²C adapter

## Wiring

| Part | Pin | Board | Note |
|---|---|---|---|
| DS18B20 | DATA | D2 | 4.7 kΩ resistor between DATA and 5 V |
| LCD | SDA | A4 |  |
| LCD | SCL | A5 |  |

Sensor and display to 5 V and GND.

## Build it

1. Open `DigitalThermometer.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
2. If the screen stays blank, change its address in the sketch from `0x27` to `0x3F`.

Libraries, from the Arduino Library Manager: OneWire 2.3.8, DallasTemperature 4.1.0, LiquidCrystal I2C 1.1.2.

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- The lowest and highest readings start again after a restart.

## Licence

[MIT](LICENSE)
