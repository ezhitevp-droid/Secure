
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"
#include <time.h>

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Secure WiFi client
WiFiClientSecure secureClient;
PubSubClient mqtt(secureClient);

const char* sensorTopic = "vp/secure/sensor";

unsigned long lastPublish = 0;

// Add the trusted root CA certificate
// Obtain the correct CA certificate from
// your HiveMQ Cloud TLS certificate chain.
const char* root_ca = R"EOF(
-----BEGIN CERTIFICATE-----
PASTE_YOUR_TRUSTED_ROOT_CA_CERTIFICATE_HERE
-----END CERTIFICATE-----
)EOF";

void connectWiFi() {

  Serial.println("Connecting to WiFi...");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());
}

void synchronizeTime() {

  Serial.println("Synchronizing clock...");

  configTime(0, 0, "pool.ntp.org");

  time_t now = time(nullptr);

  while (now < 1700000000) {
    delay(500);
    now = time(nullptr);
  }

  Serial.println("Clock synchronized!");
}

void connectMQTT() {

  while (!mqtt.connected()) {

    Serial.println("Connecting securely to MQTT...");

    String clientId = "ESP32-Secure-";
    clientId += String(
      (uint32_t)(ESP.getEfuseMac() & 0xFFFFFF), HEX
    );

    if (mqtt.connect(
      clientId.c_str(),
      MQTT_USER,
      MQTT_PASSWORD
    )) {

      Serial.println("Secure MQTT connected!");

    } else {

      Serial.print("Connection failed: ");
      Serial.println(mqtt.state());

      delay(3000);
    }
  }
}

void setup() {

  Serial.begin(115200);

  dht.begin();

  connectWiFi();

  synchronizeTime();

  // Verify broker certificate
  secureClient.setCACert(root_ca);

  mqtt.setServer(MQTT_HOST, MQTT_PORT);

  Serial.println("TLS security enabled");
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
    synchronizeTime();
  }

  if (!mqtt.connected()) {
    connectMQTT();
  }

  mqtt.loop();

  if (millis() - lastPublish >= 5000) {

    lastPublish = millis();

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (!isnan(temperature) && !isnan(humidity)) {

      String data = "{";
      data += "\"temperature\":" + String(temperature, 1);
      data += ",\"humidity\":" + String(humidity, 1);
      data += "}";

      if (mqtt.publish(sensorTopic, data.c_str())) {

        Serial.println("Encrypted MQTT data published:");
        Serial.println(data);

      } else {

        Serial.println("MQTT publish failed");
      }
    }
  }
}
