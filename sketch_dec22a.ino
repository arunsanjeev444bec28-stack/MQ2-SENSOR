#include <WiFi.h>
#include <PubSubClient.h>

// ---------- WIFI CONFIG ----------
const char* ssid = "HoTsPoT";
const char* password = "P.@run44";

// ---------- MQTT CONFIG ----------
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* topic = "esp32/mq2/data";

// ---------- MQ-2 CONFIG ----------
#define MQ2_PIN 34   // Analog pin

WiFiClient espClient;
PubSubClient client(espClient);

// ---------- WIFI CONNECT ----------
void setup_wifi() {
delay(1000);
WiFi.begin(ssid, password);

Serial.print("Connecting to WiFi");
while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.print(".");
}
Serial.println("\nWiFi connected");
}

// ---------- MQTT RECONNECT ----------
void reconnect() {
while (!client.connected()) {
Serial.print("Connecting to MQTT...");
if (client.connect("ESP32_MQ2_Client")) {
Serial.println("connected");
} else {
Serial.print("failed, rc=");
Serial.print(client.state());
delay(2000);
}
}
}

void setup() {
Serial.begin(115200);

pinMode(MQ2_PIN, INPUT);

setup_wifi();
client.setServer(mqtt_server, mqtt_port);
}

void loop() {
if (!client.connected()) {
reconnect();
}
client.loop();

int gasValue = analogRead(MQ2_PIN);

// ---------- CREATE JSON ----------
String payload = "{";
payload += "\"gas_value\":";
payload += gasValue;
payload += "}";

Serial.println(payload);

// ---------- PUBLISH ----------
client.publish(topic, payload.c_str());

delay(5000); // Publish every 5 seconds
}