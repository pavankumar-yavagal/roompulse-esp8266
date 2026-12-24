#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <PubSubClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "secrets.h"

const char* mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;

#define ONE_WIRE_BUS D2

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
ESP8266WebServer server(80);
WiFiClient espClient;
PubSubClient mqtt(espClient);

float lastTemp = 0;
unsigned long lastPublish = 0;
const unsigned long PUBLISH_EVERY = 5000;

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='5'>";
  html += "<title>RoomPulse</title>";
  html += "<style>body{font-family:sans-serif;text-align:center;";
  html += "background:#111;color:#eee;padding-top:60px}";
  html += "h1{font-size:18px;font-weight:400;color:#888}";
  html += ".t{font-size:72px;margin:10px}</style></head><body>";
  html += "<h1>RoomPulse</h1>";
  html += "<div class='t'>" + String(lastTemp, 1) + " &deg;C</div>";
  html += "<p style='color:#555'>MQTT: ";
  html += (mqtt.connected() ? "connected" : "offline");
  html += "</p></body></html>";
  server.send(200, "text/html", html);
}

void reconnectMqtt() {
  if (mqtt.connected()) return;
  Serial.print("MQTT connecting... ");
  if (mqtt.connect(client_id)) {
    Serial.println("ok");
  } else {
    Serial.print("failed, rc=");
    Serial.println(mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  sensors.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println();
  Serial.print("Local page: http://");
  Serial.println(WiFi.localIP());

  mqtt.setServer(mqtt_server, mqtt_port);
  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
  reconnectMqtt();
  mqtt.loop();

  if (millis() - lastPublish > PUBLISH_EVERY) {
    lastPublish = millis();
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);
    if (t > -100 && t < 80) {
      lastTemp = t;
      char payload[10];
      dtostrf(t, 4, 1, payload);
      mqtt.publish(topic_temp, payload);
      Serial.print("published: ");
      Serial.println(payload);
    }
  }
}