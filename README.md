\# RoomPulse



Live room temperature from a DS18B20 sensor on an ESP8266 (NodeMCU),

served two ways a local web page hosted on the board itself, and an

MQTT feed published to a broker for remote monitoring.



Built as the first step toward an industrial IoT monitoring stack — the

same publishsubscribe pattern used on a factory floor, scaled down to

one sensor.



\## Screenshots



Local web page served by the board



!\[RoomPulse web page](imagesRoomPulse-webpage.png)



Live MQTT feed, subscribed from a browser



!\[HiveMQ subscriber](imagesHiveMQ.png)



\## Hardware



&#x20;Part  Notes 

\------

&#x20;NodeMCU ESP8266  2.4 GHz Wi-Fi only 

&#x20;DS18B20  TO-92 package, 1-Wire 

&#x20;4.7 kΩ resistor  Pull-up, data line to 3V3 



\### Wiring



DS18B20, flat side facing you, legs down



&#x20;Leg  To 

\------

&#x20;Left  GND 

&#x20;Middle  D2 (GPIO 4) 

&#x20;Right  3V3 



Plus a 4.7 kΩ resistor between the middle leg and 3V3.



\## Setup



1\. Install libraries `OneWire`, `DallasTemperature`, `PubSubClient`

2\. Copy `RoomPulsesecrets.example.h` to `RoomPulsesecrets.h` and fill in your values

3\. Upload, open Serial Monitor at 115200, note the printed IP

4\. Open that IP in a browser on the same network



\## MQTT



Publishes to the topic set in `secrets.h` every 5 seconds, QoS 0.

Subscribe with any MQTT client to view remotely.



\## Notes



\- The DS18B20 reports 85 °C on power-up before its first real conversion.

&#x20; Readings outside -100…80 °C are filtered out before publishing.

\- The loop is non-blocking (`millis()`), so the web server and MQTT client

&#x20; stay responsive between readings.

\- `secrets.h` is gitignored — Wi-Fi credentials never enter the repo.



\## Roadmap



\- \[ ] Self-hosted Mosquitto broker instead of a public one

\- \[ ] Node-RED or Grafana dashboard

\- \[ ] Multiple sensors on one 1-Wire bus

\- \[ ] OPC UA bridge

