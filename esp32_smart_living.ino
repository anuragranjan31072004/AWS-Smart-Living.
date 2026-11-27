// AWS Smart Living ESP32 starter. Replace sensor conversion, pins and thresholds
// with values for your actual hardware. Install PubSubClient and ArduinoJson.
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#define TEMP_PIN 34
#define AIR_PIN 35
#define RELAY_PIN 26

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* AWS_IOT_ENDPOINT = "YOUR_ENDPOINT-ats.iot.YOUR_REGION.amazonaws.com";
const char* DEVICE_ID = "esp32-livingroom-01";

static const char AWS_ROOT_CA[] PROGMEM = "REPLACE_WITH_ROOT_CA_PEM";
static const char DEVICE_CERT[] PROGMEM = "REPLACE_WITH_DEVICE_CERT_PEM";
static const char DEVICE_KEY[] PROGMEM = "REPLACE_WITH_PRIVATE_KEY_PEM";

const int AIR_THRESHOLD = 700;       // ASSUMPTION: calibrate for your sensor
const int HOME_RSSI_THRESHOLD = -75; // ASSUMPTION: rough Wi-Fi RSSI heuristic
WiFiClientSecure tls;
PubSubClient mqtt(tls);
String telemetryTopic, commandTopic;
unsigned long lastPublish = 0;
bool relayOn = false;

float readTemperatureC() {
  // Placeholder only: replace with correct sensor driver and calibration.
  float voltage = analogRead(TEMP_PIN) * (3.3f / 4095.0f);
  return voltage * 100.0f;
}
int readAirQualityRaw() { return analogRead(AIR_PIN); }

void setRelay(bool on) {
  relayOn = on;
  digitalWrite(RELAY_PIN, on ? HIGH : LOW); // verify relay active level
}
void onMessage(char* topic, byte* payload, unsigned int len) {
  if (String(topic) != commandTopic) return;
  String msg;
  for (unsigned int i = 0; i < len; ++i) msg += (char)payload[i];
  StaticJsonDocument<128> doc;
  if (deserializeJson(doc, msg)) return;
  const char* relay = doc["relay"] | "";
  if (!strcmp(relay, "ON")) setRelay(true);
  if (!strcmp(relay, "OFF")) setRelay(false);
}
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}
void connectMqtt() {
  while (!mqtt.connected()) {
    if (mqtt.connect(DEVICE_ID)) mqtt.subscribe(commandTopic.c_str());
    else delay(2000);
  }
}
void publishTelemetry() {
  int air = readAirQualityRaw();
  StaticJsonDocument<384> d;
  d["device_id"] = DEVICE_ID;
  d["temperature_c"] = readTemperatureC();
  d["air_quality_raw"] = air;
  d["smoke_alert"] = air >= AIR_THRESHOLD;
  d["presence"] = WiFi.RSSI() >= HOME_RSSI_THRESHOLD ? "HOME" : "AWAY";
  d["rssi_dbm"] = WiFi.RSSI();
  d["relay_on"] = relayOn;
  d["uptime_ms"] = millis();
  char payload[384];
  size_t n = serializeJson(d, payload, sizeof(payload));
  mqtt.publish(telemetryTopic.c_str(), payload, n);
}
void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);
  telemetryTopic = String("smartliving/") + DEVICE_ID + "/telemetry";
  commandTopic = String("smartliving/") + DEVICE_ID + "/command";
  connectWiFi();
  tls.setCACert(AWS_ROOT_CA);
  tls.setCertificate(DEVICE_CERT);
  tls.setPrivateKey(DEVICE_KEY);
  mqtt.setServer(AWS_IOT_ENDPOINT, 8883);
  mqtt.setCallback(onMessage);
  connectMqtt();
}
void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();
  if (millis() - lastPublish >= 10000) {
    lastPublish = millis();
    publishTelemetry();
  }
}
