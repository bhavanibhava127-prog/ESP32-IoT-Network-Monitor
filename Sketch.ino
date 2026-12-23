
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "bhavani/esp32/sensor";

WiFiClient espClient;
PubSubClient mqtt(espClient);

// Offline buffer
String buffer[20];
int head = 0;
int tail = 0;
int count = 0;

unsigned long lastRead = 0;
unsigned long lastWiFi = 0;
unsigned long lastMQTT = 0;
unsigned long testStart = 0;

bool testStarted = false;
bool offlineTest = false;
bool reconnectRequested = false;

void saveData(String data) {
  if (count < 20) {
    buffer[tail] = data;
    tail = (tail + 1) % 20;
    count++;

    Serial.println("Data stored offline");
    Serial.print("Buffer count: ");
    Serial.println(count);
  } else {
    Serial.println("Buffer full!");
  }
}

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  if (millis() - lastWiFi >= 5000) {
    lastWiFi = millis();
    Serial.println("Connecting WiFi...");
    WiFi.begin(ssid, password);
  }
}

void connectMQTT() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (mqtt.connected()) return;

  if (millis() - lastMQTT >= 2000) {
    lastMQTT = millis();

    Serial.println("Connecting MQTT...");

    String clientID = "ESP32-Bhavani-" + String(random(100000));

    if (mqtt.connect(clientID.c_str())) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.println("MQTT connection failed!");
    }
  }
}

void sendBuffer() {
  while (mqtt.connected() && count > 0) {
    if (mqtt.publish(topic, buffer[head].c_str())) {
      Serial.println("Offline data sent!");

      head = (head + 1) % 20;
      count--;
    } else {
      Serial.println("Sending failed!");
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);

  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  mqtt.setServer(mqtt_server, mqtt_port);
  mqtt.setBufferSize(256);

  Serial.println("TASK 03 STARTED");
  Serial.println("ESP32 DHT22 MQTT Monitoring");
}

void loop() {

  // Connect WiFi and MQTT
  if (!offlineTest) {
    connectWiFi();
    connectMQTT();

    mqtt.loop();
    sendBuffer();
  }

  // Start test after MQTT connects
  if (!testStarted && mqtt.connected()) {
    testStarted = true;
    testStart = millis();
    Serial.println("Initial MQTT connection successful!");
  }

  // Disconnect after 3 seconds
  if (testStarted && !offlineTest &&
      !reconnectRequested &&
      millis() - testStart >= 3000) {

    Serial.println("TEST: WiFi disconnected!");

    mqtt.disconnect();
    WiFi.disconnect();

    offlineTest = true;
    testStart = millis();
  }

  // Stay offline for 5 seconds, then reconnect
  if (offlineTest && millis() - testStart >= 5000) {
    Serial.println("TEST: WiFi reconnecting!");

    WiFi.begin(ssid, password);

    offlineTest = false;
    reconnectRequested = true;
    lastWiFi = millis();
  }

  // Read sensor every 2 seconds
  if (millis() - lastRead >= 2000) {
    lastRead = millis();

    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    if (isnan(temp) || isnan(hum)) {
      Serial.println("DHT22 Sensor Error!");
      return;
    }

    String data =
      "{\"temperature\":" + String(temp, 1) +
      ",\"humidity\":" + String(hum, 1) + "}";

    Serial.println("Sensor Reading:");
    Serial.println(data);

    if (offlineTest || !mqtt.connected()) {
      saveData(data);
    } else {
      if (mqtt.publish(topic, data.c_str())) {
        Serial.println("Data Published!");
      } else {
        saveData(data);
      }
    }
  }

  // Check connection after reconnect
  if (reconnectRequested && WiFi.status() == WL_CONNECTED) {
    connectMQTT();
    mqtt.loop();
    sendBuffer();

    if (mqtt.connected() && count == 0) {
      Serial.println("ALL OFFLINE DATA SENT!");
      reconnectRequested = false;
    }
  }
}
