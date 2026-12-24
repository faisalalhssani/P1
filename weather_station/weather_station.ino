/*
  محطة طقس - Elegoo UNO R3
  DHT11 (حرارة ورطوبة) + RTC DS1307 (الوقت والتاريخ) + LCD1602

  المكتبات (من Library Manager):
    - DHT sensor library  (Adafruit)  + Adafruit Unified Sensor
    - RTClib              (Adafruit)
    - LiquidCrystal       (موجودة مع Arduino IDE)

  التوصيلات:
    LCD: RS=7  E=8  D4=9  D5=10  D6=11  D7=12  (RW على GND، V0 على وسط البوتنشيوميتر)
    DHT11: S (الإشارة) = 2
    RTC:   SDA = A4   SCL = A5
*/

#include <LiquidCrystal.h>
#include <DHT.h>
#include <RTClib.h>

#define DHTPIN 2
#define DHTTYPE DHT11

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
DHT dht(DHTPIN, DHTTYPE);
RTC_DS1307 rtc;

// رمز الدرجة °
byte degreeChar[8] = {
  0b00110, 0b01001, 0b01001, 0b00110,
  0b00000, 0b00000, 0b00000, 0b00000
};

unsigned long lastDhtRead = 0;
float temperature = NAN;
float humidity = NAN;

void print2(int v) {          // يطبع الرقم بخانتين: 5 -> 05
  if (v < 10) lcd.print('0');
  lcd.print(v);
}

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.createChar(0, degreeChar);
  dht.begin();

  lcd.print("Weather Station");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  if (!rtc.begin()) {
    lcd.clear();
    lcd.print("RTC not found!");
    Serial.println("RTC not found - check SDA/SCL wiring");
    while (true) {}
  }

  // أول مرة (أو إذا طلعت البطارية) يضبط الساعة على وقت رفع الكود
  if (!rtc.isrunning()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  delay(1500);
  lcd.clear();
}

void loop() {
  // DHT11 بطيء: نقرأه كل ثانيتين
  if (millis() - lastDhtRead >= 2000 || lastDhtRead == 0) {
    lastDhtRead = millis();
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (!isnan(h) && !isnan(t)) {
      humidity = h;
      temperature = t;
      Serial.print("T="); Serial.print(t);
      Serial.print("C  H="); Serial.print(h); Serial.println("%");
    } else {
      Serial.println("DHT11 read failed");
    }
  }

  DateTime now = rtc.now();

  // السطر الأول: 13:45:09  20/12
  lcd.setCursor(0, 0);
  print2(now.hour());   lcd.print(':');
  print2(now.minute()); lcd.print(':');
  print2(now.second());
  lcd.print("  ");
  print2(now.day());    lcd.print('/');
  print2(now.month());

  // السطر الثاني: T:24.0°C H:45%
  lcd.setCursor(0, 1);
  if (isnan(temperature)) {
    lcd.print("Sensor error... ");
  } else {
    lcd.print("T:");
    lcd.print(temperature, 1);
    lcd.write(byte(0));
    lcd.print("C H:");
    lcd.print((int)humidity);
    lcd.print("%  ");
  }

  delay(250);
}
