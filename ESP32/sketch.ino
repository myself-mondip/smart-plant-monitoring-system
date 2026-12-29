
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_topic = "mondip/smartplant/soilmoisture";

// Potentiometer
const int potPin = 34;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastPublish = 0;

void setup_wifi() {
  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

void reconnect() {
  while (!client.connected()) {
    String clientId = "SmartPlant-ESP32";

    if (client.connect(clientId.c_str())) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.println("MQTT connection failed");
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(potPin, INPUT);

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
}

void loop() {

  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  if (millis() - lastPublish >= 3000) {

    lastPublish = millis();

    int rawValue = analogRead(potPin);

    int moisture = map(rawValue, 0, 4095, 0, 100);

    moisture = constrain(moisture, 0, 100);

    Serial.print("Raw Value: ");
    Serial.println(rawValue);

    Serial.print("Soil Moisture: ");
    Serial.print(moisture);
    Serial.println("%");

    char payload[10];

    snprintf(payload, sizeof(payload), "%d", moisture);

    client.publish(mqtt_topic, payload);

    Serial.println("Moisture sent to Node-RED!");
  }
}
