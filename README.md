# Ultrasonic Distance Measurement

![GitHub License](https://img.shields.io/github/license/kreier/ultrasonic)
![GitHub Release](https://img.shields.io/github/v/release/kreier/ultrasonic)

Initially started in January 2016 with an Arduino and a 1602 display in Hofkoh/Germany. In 2019 it was upgraded to a 2004 display and placed on display in front of room 407B at AISVN (American International School Vietnam) in Nha Be / Saigon. In 2026 it was handed over to students at the Marie Curie school in Saigon. The original 2019 code is located at [407B/ultrasonic](https://github.com/kreier/407B/blob/master/ultrasonic/ultrasonic_lcd2004_en.ino), and the mirrored school fork lives at [marie-curie-stem/ultrasonic](https://github.com/marie-curie-stem/ultrasonic).

## Sketches

| Path | Description |
| --- | --- |
| [`ultrasonic_lcd2004_en/ultrasonic_lcd2004_en.ino`](ultrasonic_lcd2004_en/ultrasonic_lcd2004_en.ino) | Latest edition: HC-SR04 + LCD 2004 (I2C) + IR proximity sensor + uptime timer + Serial Plotter output (`115200` baud). |
| [`ultrasonic_lcd2004/ultrasonic_lcd2004.ino`](ultrasonic_lcd2004/ultrasonic_lcd2004.ino) | Clean HC-SR04 + LCD 2004 (I2C) distance reader using `hd44780_I2Cexp` (`57600` baud). |
| [`arduino/ultrasonic_lcd2004.ino`](arduino/ultrasonic_lcd2004.ino) | Same sketch kept at the original path for compatibility. |
| [`arduino/Ultraschall_Entfernung_LCD.ino`](arduino/Ultraschall_Entfernung_LCD.ino) | Older German-labeled variant using `LiquidCrystal_I2C` (hardcoded I2C address `0x27`). |
| [`arduino/Ultraschall_Entfernung_serial.ino`](arduino/Ultraschall_Entfernung_serial.ino) | Serial-only ultrasonic measurement (`9600` baud). |
| [`arduino/BMP180_LCD2004.ino`](arduino/BMP180_LCD2004.ino) | Legacy 2017 BMP180 pressure/temperature reader (kept for reference). |
| [`arduino/touchscreendemo.pde`](arduino/touchscreendemo.pde), [`arduino/touchscreendemoshield.ino`](arduino/touchscreendemoshield.ino) | Legacy 2015 touchscreen reference demos. |

## Hardware Wiring (Arduino Uno)

| Component | Pin on Module | Arduino Pin |
| --- | --- | --- |
| HC-SR04 | `TRIG` | `D11` |
| HC-SR04 | `ECHO` | `D10` |
| HC-SR04 | `VCC` / `GND` | `5V` / `GND` |
| LCD 2004 (I2C) | `SDA` / `SCL` | `A4` / `A5` (or `SDA` / `SCL`) |
| LCD 2004 (I2C) | `VCC` / `GND` | `5V` / `GND` |
| IR Proximity Sensor *(optional)* | `OUT` | `D8` |

## Required Libraries

Install these via the Arduino IDE **Library Manager** (*Sketch → Include Library → Manage Libraries...*):

- **NewPing** — for `ultrasonic_lcd2004*.ino` and `Ultraschall_Entfernung_*.ino`
- **hd44780** (by Bill Perry) — for `ultrasonic_lcd2004*.ino` and `BMP180_LCD2004.ino` (auto-detects I2C address)
- **LiquidCrystal I2C** — only for `arduino/Ultraschall_Entfernung_LCD.ino`
- **SparkFun BMP180** (`SFE_BMP180`) — only for `arduino/BMP180_LCD2004.ino`
- **Adafruit TouchScreen** — only for `arduino/touchscreendemo*`

## Latest edition — 5 October 2026

Includes an uptime timer, an IR proximity sensor, and serial distance output compatible with the Arduino IDE Serial Plotter.

![October setup](ultrasonic_lcd2004_en/2026-10-05a.jpg)

![Data stream](ultrasonic_lcd2004_en/2026-10-05b.jpg)

## New school — September 2026

Handed over to the Marie Curie STEM department.

![New version](arduino/2026-09-30.jpg)

## History

### 2016 Germany

Initially started in January 2016 with a 1602 display in Hofkoh/Germany.

### 2019 Upgrade to 2004 display in Nha Be / Saigon / Vietnam

Upgraded to a larger 2004 display and placed on display in front of 407B @AISVN:

- Larger 2004 display with 20x4 characters (80) instead of 1602 16x2 (32)
- Updated with an infrared distance sensor

![success](arduino/2019-10-18.jpg)

### 2026 Handed over to Marie Curie school

Now other high school students can play with it.
