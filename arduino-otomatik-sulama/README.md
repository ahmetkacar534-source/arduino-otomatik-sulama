# Arduino ile Otomatik Sulama ve Sıcaklık-Nem Takibi

Ortam sıcaklığını ve nemini ölçüp LCD ekranda ve seri monitörde gösteren, bir su pompasını RTC'den aldığı saat bilgisine göre röle üzerinden otomatik çalıştıran Arduino tabanlı sistem.

Mikrodenetleyicili Sistemler dersi kapsamında geliştirilmiştir.

![Sistem](images/sistem.jpg)

## Özellikler

- DHT11 ile sıcaklık (°C) ve bağıl nem (%) ölçümü
- DS3231 RTC ile gerçek zaman takibi
- 16x2 I2C LCD ekranda ve seri monitörde saniyede bir güncellenen veriler
- Belirlenen saatlerde (09:00, 14:00, 19:00) pompanın 20 saniye çalıştırılması
- Sensör okuma hatası durumunda uyarı

## Kullanılan Malzemeler

| Malzeme | Adet | Görevi |
|---|---|---|
| Arduino Uno | 1 | Ana kontrol birimi |
| DHT11 sıcaklık-nem sensörü | 1 | Sıcaklık ve nem ölçümü |
| DS3231 RTC modülü | 1 | Gerçek zaman bilgisi |
| 16x2 LCD (I2C) | 1 | Verilerin görüntülenmesi |
| Röle modülü | 1 | Pompanın anahtarlanması |
| Su pompası | 1 | Sulama |
| Breadboard ve kablolar | – | Bağlantılar |

## Pin Bağlantıları

| Bileşen | Uç | Arduino Uno |
|---|---|---|
| DHT11 | DATA | D2 |
| Röle | IN | D8 |
| LCD ve DS3231 | SDA | A4 |
| LCD ve DS3231 | SCL | A5 |

## Kurulum

1. Arduino IDE'de **Kütüphane Yöneticisi**'nden şu kütüphaneleri kurun:
   - `LiquidCrystal I2C`
   - `RTClib` (Adafruit)
   - `DHT sensor library` (Adafruit)
2. `SicaklikNemPompa/SicaklikNemPompa.ino` dosyasını açın.
3. Kartı **Arduino Uno** olarak seçip yükleyin.
4. Seri monitörü **9600 baud** hızında açın.

Sulama saatleri ve süresi koddaki `waterHours` ve `wateringDuration` değişkenlerinden değiştirilebilir.

## Görseller

| Devre | LCD Ekran |
|---|---|
| ![Devre](images/devre.jpg) | ![LCD](images/lcd.jpg) |

## Proje Raporu

Ayrıntılı rapor: [docs/Proje_Raporu.pdf](docs/Proje_Raporu.pdf)

## Geliştirme Fikirleri

- Toprak nem sensörü ile nem seviyesine göre sulama
- DHT22 ile daha geniş ölçüm aralığı
- `delay()` yerine `millis()` tabanlı zamanlama
- ESP8266/ESP32 ile uzaktan izleme
