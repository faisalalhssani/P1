// Weather Station - Tinkercad version
// TMP36 on A0 = temperature (instead of DHT11)
// Pot on A1 = simulated humidity 0-100%
// Clock = software clock from millis() (no DS1307 in Tinkercad)
// LCD: RS=7 E=8 D4=9 D5=10 D6=11 D7=12
#include <LiquidCrystal.h>
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
byte degreeChar[8] = {6, 9, 9, 6, 0, 0, 0, 0};
const char compileTime[] = __TIME__;
long startSeconds = 0;
unsigned long lastRead = 0;
float temperature = 0;
int humidity = 0;

void print2(int v) {
  if (v < 10) lcd.print('0');
  lcd.print(v);
}

void readSensors() {
  float voltage = analogRead(A0) * 5.0 / 1023.0;
  temperature = (voltage - 0.5) * 100.0;
  humidity = map(analogRead(A1), 0, 1023, 0, 100);
  Serial.print("T="); Serial.print(temperature, 1);
  Serial.print("C H="); Serial.print(humidity); Serial.println("%");
}

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.createChar(0, degreeChar);
  int hh = (compileTime[0] - '0') * 10 + (compileTime[1] - '0');
  int mm = (compileTime[3] - '0') * 10 + (compileTime[4] - '0');
  int ss = (compileTime[6] - '0') * 10 + (compileTime[7] - '0');
  startSeconds = (long)hh * 3600 + mm * 60 + ss;
  lcd.print("Weather Station");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1500);
  lcd.clear();
}

void loop() {
  if (millis() - lastRead >= 2000 || lastRead == 0) {
    lastRead = millis();
    readSensors();
  }
  long t = (startSeconds + millis() / 1000) % 86400L;
  lcd.setCursor(0, 0);
  print2(t / 3600); lcd.print(':');
  print2((t / 60) % 60); lcd.print(':');
  print2(t % 60);
  lcd.print("        ");
  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.write(byte(0));
  lcd.print("C H:");
  lcd.print(humidity);
  lcd.print("%   ");
  delay(250);
}
