#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// DS18B20 Configuration
#define ONE_WIRE_BUS D2

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature motorSensor(&oneWire);

// DHT11 Configuration
#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);

// Demonstration temperature threshold
const float MOTOR_TEMP_LIMIT = 60.0;

unsigned long previousMillis = 0;
const unsigned long interval = 3000;

void setup() {
  Serial.begin(115200);

  motorSensor.begin();
  dht.begin();

  Serial.println();
  Serial.println("Industrial Motor Temperature Monitoring");

  kiwisiot.begin();
}

void loop() {
  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Read motor surface temperature
    motorSensor.requestTemperatures();
    float motorTemp = motorSensor.getTempCByIndex(0);

    // Read ambient temperature and humidity
    float ambientTemp = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Validate sensor readings
    if (motorTemp == DEVICE_DISCONNECTED_C ||
        isnan(ambientTemp) ||
        isnan(humidity)) {

      Serial.println("Sensor reading error");
      return;
    }

    // Determine motor temperature status
    int motorStatus = 0;
    String statusText;

    if (motorTemp >= MOTOR_TEMP_LIMIT) {
      motorStatus = 1;
      statusText = "HIGH TEMPERATURE ALERT";
    } else {
      motorStatus = 0;
      statusText = "MOTOR TEMPERATURE NORMAL";
    }

    // Display readings in Serial Monitor
    Serial.println("-----------------------------");

    Serial.print("Motor Temperature: ");
    Serial.print(motorTemp);
    Serial.println(" C");

    Serial.print("Ambient Temperature: ");
    Serial.print(ambientTemp);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Motor Status: ");
    Serial.println(statusText);

    // Send readings to KiwisIoT
    kiwisiot.send("0", motorTemp);
    kiwisiot.send("1", ambientTemp);
    kiwisiot.send("2", humidity);
    kiwisiot.send("3", motorStatus);

    Serial.println("Data sent to KiwisIoT");
  }
}