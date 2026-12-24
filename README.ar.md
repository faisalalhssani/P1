# P1: محطة طقس بالأردوينو

[English](README.md)

محطة طقس على Arduino UNO R3 تعرض الوقت والتاريخ والحرارة والرطوبة على شاشة LCD1602.

```
13:45:09  20/12
T:24.0°C H:45%
```

## الملفات

| المسار | الوصف |
|---|---|
| `weather_station/` | الكود للقطع الحقيقية (DHT11 و RTC DS1307) |
| `weather_station_tinkercad/` | نسخة للمحاكاة في Tinkercad |
| `docs/` | رسمة التوصيلات (PNG و SVG) |

## القطع

- Arduino UNO R3
- شاشة LCD1602 (توصيل متوازي، بدون I2C)
- حساس DHT11
- موديول RTC DS1307
- مقاومة متغيرة 10kΩ ومقاومة 220Ω
- بريدبورد وأسلاك

## التوصيلات

![رسمة التوصيلات](docs/wiring-diagram.ar.png)

| القطعة | الرجل | الأردوينو |
|---|---|---|
| LCD | RS | 7 |
| LCD | E | 8 |
| LCD | D4, D5, D6, D7 | 9, 10, 11, 12 |
| LCD | VSS, RW, K | GND |
| LCD | VDD | 5V |
| LCD | A | 5V عن طريق مقاومة 220Ω |
| LCD | V0 | الرجل الوسطى للمقاومة المتغيرة (طرفاها على 5V و GND) |
| DHT11 | S | 2 |
| DHT11 | + / - | 5V / GND |
| RTC | SDA | A4 |
| RTC | SCL | A5 |
| RTC | VCC / GND | 5V / GND |

## التشغيل

1. ثبّت من Library Manager في Arduino IDE مكتبتي **DHT sensor library** و **RTClib** (من Adafruit)، واختر Install All.
2. افتح `weather_station/weather_station.ino`.
3. اختر اللوحة Arduino Uno والمنفذ، ثم اضغط Upload.

إذا نورت الشاشة بدون كلام، لف المقاومة المتغيرة حتى يوضح النص.

## نسخة Tinkercad

[افتح المحاكاة في Tinkercad](https://www.tinkercad.com/things/5Go0Mf7WP7K-weather-station?sharecode=aZ_NQB-c5_qQXURTjLmCJbnJBaAP-VzeIXVAZe6fa2Q)

Tinkercad ما فيه DHT11 ولا DS1307، لذلك تستخدم هذه النسخة:

- TMP36 على A0 للحرارة
- مقاومة متغيرة على A1 تحاكي الرطوبة
- ساعة محسوبة من `millis()` بدل RTC
