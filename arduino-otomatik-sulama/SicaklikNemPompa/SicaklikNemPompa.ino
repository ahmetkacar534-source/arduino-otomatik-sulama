#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "RTClib.h"
#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT11
#define RELAY_PIN 8

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;
DHT dht(DHTPIN, DHTTYPE);

int waterHours[] = {9, 14, 19};
const int wateringDuration = 20; // saniye

void setup() {
  Serial.begin(9600);  // Seri Monitör başlatılıyor
  Wire.begin();

  lcd.init();
  lcd.backlight();
  rtc.begin();
  dht.begin();

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  Serial.println("Sistem Basladi");

  lcd.setCursor(0, 0);
  lcd.print("Sistem Basladi");
  delay(2000);
  lcd.clear();
}

void loop() {
  DateTime now = rtc.now();
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Hatalı okuma kontrolü
  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT11 okunamadi!");
    lcd.setCursor(0, 0);
    lcd.print("DHT HATA!");
  } else {
    // LCD Yazı
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temp);
    lcd.print("C ");
    lcd.print("N:");
    lcd.print(hum);
    lcd.print("%");

    lcd.setCursor(0, 1);
    lcd.print("Saat: ");
    if (now.hour() < 10) lcd.print("0");
    lcd.print(now.hour());
    lcd.print(":");
    if (now.minute() < 10) lcd.print("0");
    lcd.print(now.minute());

    // Seri Monitöre veri yaz
    Serial.print("Saat: ");
    Serial.print(now.hour());
    Serial.print(":");
    Serial.print(now.minute());
    Serial.print(":");
    Serial.print(now.second());
    Serial.print(" | Sicaklik: ");
    Serial.print(temp);
    Serial.print(" C | Nem: ");
    Serial.print(hum);
    Serial.println(" %");
  }

  // Sulama Zamanı Kontrol
  for (int i = 0; i < 3; i++) {
    if (now.hour() == waterHours[i] && now.minute() == 0 && now.second() == 0) {
      Serial.println("Sulama basladi...");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sulama Yapiliyor");
      digitalWrite(RELAY_PIN, HIGH);
      delay(wateringDuration * 1000);
      digitalWrite(RELAY_PIN, LOW);
      lcd.clear();
      Serial.println("Sulama tamamlandi.");
    }
  }

  delay(1000); // 1 saniye bekle
}
