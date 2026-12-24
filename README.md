# P1: Arduino Weather Station

[العربية](README.ar.md)

A weather station for the Arduino UNO R3 that shows the time, date, temperature and humidity on an LCD1602 display.

```
13:45:09  20/12
T:24.0°C H:45%
```

## Files

| Path | Description |
|---|---|
| `weather_station/` | Sketch for the real hardware (DHT11 and DS1307 RTC) |
| `weather_station_tinkercad/` | Version for the Tinkercad simulator |
| `docs/` | Wiring diagram (PNG and SVG) |

## Parts

- Arduino UNO R3
- LCD1602 display (parallel, not I2C)
- DHT11 temperature and humidity sensor
- DS1307 RTC module
- 10kΩ potentiometer and a 220Ω resistor
- Breadboard and jumper wires

## Wiring

![Wiring diagram](docs/wiring-diagram.png)

| Part | Pin | Arduino |
|---|---|---|
| LCD | RS | 7 |
| LCD | E | 8 |
| LCD | D4, D5, D6, D7 | 9, 10, 11, 12 |
| LCD | VSS, RW, K | GND |
| LCD | VDD | 5V |
| LCD | A | 5V through the 220Ω resistor |
| LCD | V0 | Potentiometer middle pin (outer pins to 5V and GND) |
| DHT11 | S | 2 |
| DHT11 | + / - | 5V / GND |
| RTC | SDA | A4 |
| RTC | SCL | A5 |
| RTC | VCC / GND | 5V / GND |

## Getting started

1. In the Arduino IDE Library Manager, install **DHT sensor library** and **RTClib** (both by Adafruit), and choose Install All when asked about dependencies.
2. Open `weather_station/weather_station.ino`.
3. Select the Arduino Uno board and its port, then click Upload.

If the display lights up but shows no text, turn the potentiometer until the text is clear.

## Tinkercad version

[Open the simulation in Tinkercad](https://www.tinkercad.com/things/5Go0Mf7WP7K-weather-station?sharecode=aZ_NQB-c5_qQXURTjLmCJbnJBaAP-VzeIXVAZe6fa2Q)

Tinkercad has no DHT11 or DS1307, so this version uses:

- A TMP36 on A0 for temperature
- A potentiometer on A1 to simulate humidity
- A clock based on `millis()` instead of the RTC
