#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define SOIL_PIN A0
#define DHTPIN 4
#define DHTTYPE DHT11
#define RELAY_FAN_PIN 12
#define RELAY_WATER_PIN 13

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

const int dryValue = 750;
const int wetValue = 300;

int fanStatus = 0;
int pumpStatus = 0;

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(RELAY_FAN_PIN, OUTPUT);
  pinMode(RELAY_WATER_PIN, OUTPUT);

  digitalWrite(RELAY_FAN_PIN, HIGH);
  digitalWrite(RELAY_WATER_PIN, HIGH);

  lcd.setCursor(0, 0);
  lcd.print("Soil & DHT11 Ready");
  delay(2000);
  lcd.clear();

  Serial.println("=== Arduino UNO Sensor Node ===");
}

void loop() {
  int soilValue = analogRead(SOIL_PIN);
  soilValue = constrain(soilValue, wetValue, dryValue);
  int soilPercent = map(soilValue, dryValue, wetValue, 0, 100);

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("ERR_DHT");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Error DHT11!");
    delay(2000);
    return;
  }

  // --- Logika Pompa ---
  if (soilPercent > 70) {
    digitalWrite(RELAY_WATER_PIN, HIGH);
    pumpStatus = 0; // OFF
  } else {
    digitalWrite(RELAY_WATER_PIN, LOW);
    pumpStatus = 1; // ON
  }

  // --- Logika Fan ---
  if (temperature > 32 || humidity > 85) {
    digitalWrite(RELAY_FAN_PIN, LOW);
    fanStatus = 1; // ON
  } else {
    digitalWrite(RELAY_FAN_PIN, HIGH);
    fanStatus = 0; // OFF
  }

  // --- Kirim Data ke ESP32 ---
  // Format: T:28.3,H:65.2,S:45,F:1,P:0
  Serial.print("T:");
  Serial.print(temperature, 1);
  Serial.print(",H:");
  Serial.print(humidity, 1);
  Serial.print(",S:");
  Serial.print(soilPercent);
  Serial.print(",F:");
  Serial.print(fanStatus);
  Serial.print(",P:");
  Serial.println(pumpStatus);

  // --- LCD Display ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Soil:");
  lcd.print(soilPercent);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temperature, 0);
  lcd.print(" H:");
  lcd.print(humidity, 0);

  delay(3000);
}
