#define BLYNK_TEMPLATE_ID "TMPL62ztwz1Xr"
#define BLYNK_TEMPLATE_NAME "EcoAir"
#define BLYNK_AUTH_TOKEN "e4YK8XeA-6tZfeqWXfu1P7OZC_NSMw-a"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// WiFi
char ssid[] = "test";
char pass[] = "bismillah123";

// UART
#define RXD2 16
#define TXD2 17

String inputString = "";
float temperature = 0;
float humidity = 0;
int soilPercent = 0;
int fanStatus = 0;
int pumpStatus = 0;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("ESP32 Receiver Ready");
}

void loop() {
  Blynk.run();
  readFromUNO();
}

void readFromUNO() {
  while (Serial2.available()) {
    char c = Serial2.read();
    if (c == '\n') {
      parseData(inputString);
      inputString = "";
    } else {
      inputString += c;
    }
  }
}

void parseData(String data) {
  // Format: T:28.3,H:65.2,S:45,F:1,P:0
  int tIndex = data.indexOf("T:");
  int hIndex = data.indexOf(",H:");
  int sIndex = data.indexOf(",S:");
  int fIndex = data.indexOf(",F:");
  int pIndex = data.indexOf(",P:");

  if (tIndex >= 0 && hIndex > 0 && sIndex > 0 && fIndex > 0 && pIndex > 0) {
    temperature = data.substring(tIndex + 2, hIndex).toFloat();
    humidity = data.substring(hIndex + 3, sIndex).toFloat();
    soilPercent = data.substring(sIndex + 3, fIndex).toInt();
    fanStatus = data.substring(fIndex + 3, pIndex).toInt();
    pumpStatus = data.substring(pIndex + 3).toInt();

    Serial.print("Dari UNO -> ");
    Serial.print("Temp: "); Serial.print(temperature);
    Serial.print(" | Hum: "); Serial.print(humidity);
    Serial.print(" | Soil: "); Serial.print(soilPercent);
    Serial.print(" | Fan: "); Serial.print(fanStatus);
    Serial.print(" | Pump: "); Serial.println(pumpStatus);

    // --- Kirim ke Blynk ---
    Blynk.virtualWrite(V0, temperature);
    Blynk.virtualWrite(V1, humidity);
    Blynk.virtualWrite(V2, soilPercent);
    Blynk.virtualWrite(V3, fanStatus);
    Blynk.virtualWrite(V4, pumpStatus);
  }
}
