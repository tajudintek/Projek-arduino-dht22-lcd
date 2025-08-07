#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Inisialisasi LCD: alamat I2C 0x27, ukuran 16 kolom x 2 baris
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Inisialisasi DHT
#define DHTPIN 2         // Pin data DHT22 terhubung ke pin D2
#define DHTTYPE DHT22    // Tipe sensor

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);  // Inisialisasi komunikasi serial ke komputer

  lcd.begin();
  lcd.backlight();

  dht.begin();

  lcd.setCursor(0, 0);
  lcd.print("Membaca sensor...");
  delay(2000);
}

void loop() {
 int suhu = dht.readTemperature();     // Celsius
  int kelembaban = dht.readHumidity();  // %
  
  // Cek apakah pembacaan gagal
  if (isnan(suhu) || isnan(kelembaban)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor error!");
    delay(2000);
    return;
  }
Serial.print("Suhu: ");
Serial.print(suhu);
Serial.print(" °C, ");

Serial.print("Kelembaban: ");
Serial.print(kelembaban);
Serial.println(" %");

  // Tampilkan di LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Suhu: ");
  lcd.print(suhu) ;  // 1 angka di belakang koma
  lcd.print((char)223); // Simbol derajat
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("lembaban: ");
  lcd.print(kelembaban);
  lcd.print("%");

  delay(2000); // update setiap 2 detik
}
