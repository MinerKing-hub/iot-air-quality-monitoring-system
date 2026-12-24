#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <ThingSpeak.h>

// -------- Wi-Fi & ThingSpeak Credentials --------
const char* ssid = "Wokwi-GUEST";
const char* password = "";

unsigned long channelID = 3628384;
const char* writeAPIKey = "QFO2HFYILLWJSC91";

// -------- Hardware Pin Definitions --------
#define MQ135_PIN   34
#define DHT_PIN     4
#define DHT_TYPE    DHT22
#define BUZZER_PIN  25
#define LED_PIN     26

// -------- Thresholds --------
const int GAS_THRESHOLD_WARNING = 1500;  // Raw ADC (0-4095) -> Moderate/Poor
const int GAS_THRESHOLD_DANGER  = 2200;  // Raw ADC -> Alert triggered

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);      // Use 0x3F if 0x27 stays blank
WiFiClient client;

unsigned long lastCloudUpdate = 0;
const unsigned long CLOUD_INTERVAL = 20000; // ThingSpeak free tier: >= 15s

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.begin(ssid, password);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? "\nWiFi Connected" : "\nWiFi Failed");
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Air Quality Mon.");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);

  connectWiFi();
  ThingSpeak.begin(client);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // Read Sensors
  int gasRaw = analogRead(MQ135_PIN);
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT read failed!");
    delay(2000);
    return;
  }

  // Determine Air Quality Status & Trigger Alerts
  int aqiStatus = 0; // 0 = Good, 1 = Moderate, 2 = Poor
  String statusLabel = "GOOD";

  if (gasRaw >= GAS_THRESHOLD_DANGER) {
    aqiStatus = 2;
    statusLabel = "POOR!";
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  } else if (gasRaw >= GAS_THRESHOLD_WARNING) {
    aqiStatus = 1;
    statusLabel = "MOD.";
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    aqiStatus = 0;
    statusLabel = "GOOD";
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Print to Serial Monitor
  Serial.printf("Gas: %d | Temp: %.1f C | Hum: %.1f %% | Status: %s\n",
                gasRaw, temp, hum, statusLabel.c_str());

  // Update 16x2 I2C LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.printf("T:%.1fC H:%.0f%%", temp, hum);
  lcd.setCursor(0, 1);
  lcd.printf("G:%d %s", gasRaw, statusLabel.c_str());

  // Send Data to ThingSpeak every 20 seconds
  if (millis() - lastCloudUpdate >= CLOUD_INTERVAL) {
    lastCloudUpdate = millis();
    ThingSpeak.setField(1, gasRaw);
    ThingSpeak.setField(2, temp);
    ThingSpeak.setField(3, hum);
    ThingSpeak.setField(4, aqiStatus);

    int httpCode = ThingSpeak.writeFields(channelID, writeAPIKey);
    if (httpCode == 200) {
      Serial.println("ThingSpeak update successful.");
    } else {
      Serial.printf("ThingSpeak error: %d\n", httpCode);
    }
  }

  delay(2000);
}