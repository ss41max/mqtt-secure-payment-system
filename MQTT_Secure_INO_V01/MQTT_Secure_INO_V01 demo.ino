#include "HX711.h"
#include <PubSubClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <time.h>

const int ledPin = 2;   // GPIO pin for LED
const int motorPin = 4; // GPIO pin for Motor

/* ====== Load Cell Configuration ====== */
const int LOADCELL_DOUT_PIN = 16;
const int LOADCELL_SCK_PIN = 17;
HX711 scale;
float calibration_factor = 2280.0; // Default - adjust during calibration

/* ====== WiFi Credentials ====== */
// TODO: Replace with your WiFi credentials
const char *ssid = "YOUR_WIFI_SSID";
const char *password = "YOUR_WIFI_PASSWORD";

/* ====== HiveMQ Cloud Details ====== */
// TODO: Replace with your MQTT broker details
const char *mqtt_server = "your-broker.hivemq.cloud"; // Replace with your HiveMQ broker URL
const int mqtt_port = 8883; // MQTT over TLS
const char *mqtt_user = "YOUR_MQTT_USERNAME";
const char *mqtt_pass = "YOUR_MQTT_PASSWORD";

/* ====== Objects ====== */
WiFiClientSecure espClient;
PubSubClient client(espClient);

/* ====== NTP Time Setup ====== */
void setupTime() {
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  Serial.print("Waiting for NTP time");
  time_t now = time(nullptr);
  while (now < 8 * 3600 * 2) { // wait until time is valid
    delay(500);
    Serial.print(".");
    now = time(nullptr);
  }
  Serial.println("\\nTime synchronized");
}

/* ====== WiFi Connection ====== */
void setup_wifi() {
  delay(10);
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

/* ====== Load Cell Functions ====== */
void calibrateScale() {
  Serial.println("Calibrating scale...");
  scale.set_scale(calibration_factor);
  scale.tare(); // Reset to zero
  Serial.println(
      "Place a known weight and send new calibration factor if needed");
}

void dispenseByWeight(int targetGrams) {
  Serial.print("Target: ");
  Serial.print(targetGrams);
  Serial.println("g");

  // Tare (zero) the scale
  scale.tare();
  delay(500);

  // Start motor
  digitalWrite(motorPin, HIGH);
  Serial.println("Motor ON - Dispensing...");

  // Wait until target weight is reached
  float currentWeight = 0;
  while (currentWeight < targetGrams) {
    currentWeight = scale.get_units(3); // Average of 3 readings
    Serial.print("Current: ");
    Serial.print(currentWeight, 1);
    Serial.println("g");
    delay(200);
  }

  // Stop motor
  digitalWrite(motorPin, LOW);
  Serial.println("Motor OFF");

  // Get final weight
  delay(500);
  float finalWeight = scale.get_units(5);
  Serial.print("Dispensed: ");
  Serial.print(finalWeight, 1);
  Serial.println("g");

  // Send confirmation via MQTT
  if (client.connected()) {
    String confirmMsg = String(finalWeight, 1) + "g";
    client.publish("esp32/dispense/confirm", confirmMsg.c_str());
    Serial.println("Confirmation sent via MQTT");
  }
}

/* ====== MQTT Reconnect ====== */
void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT... ");

    if (client.connect("ESP32Client", mqtt_user, mqtt_pass)) {
      Serial.println("connected");
      client.subscribe("esp32/control");
      Serial.println("Subscribed to esp32/control");
    } else {
      Serial.print("failed, rc=");
      Serial.println(client.state());
      delay(5000);
    }
  }
}

/* ====== MQTT Callback ====== */
void callback(char *topic, byte *payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Message received on topic [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);

  // Handle ON/OFF
  if (message == "ON") {
    digitalWrite(ledPin, HIGH);
    Serial.println("Pin turned ON");
  } else if (message == "OFF") {
    digitalWrite(ledPin, LOW);
    Serial.println("Pin turned OFF");
  }

  // Handle Motor Control
  if (message == "MOTOR_ON") {
    digitalWrite(motorPin, HIGH);
    Serial.println("Motor turned ON");
  } else if (message == "MOTOR_OFF") {
    digitalWrite(motorPin, LOW);
    Serial.println("Motor turned OFF");
  }

  // Handle Weight-Based Dispensing
  if (message.startsWith("DISPENSE:")) {
    int targetGrams = message.substring(9).toInt();
    Serial.print("Dispensing ");
    Serial.print(targetGrams);
    Serial.println(" grams...");
    dispenseByWeight(targetGrams);
  }

  // Calibration Command
  if (message == "CALIBRATE") {
    calibrateScale();
    Serial.println("Scale calibrated and tared");
  }

  // Read current weight
  if (message == "READ_WEIGHT") {
    float weight = scale.get_units(5);
    Serial.print("Current weight: ");
    Serial.print(weight, 1);
    Serial.println("g");

    String weightMsg = String(weight, 1) + "g";
    client.publish("esp32/weight", weightMsg.c_str());
  }
}

/* ====== Setup ====== */
void setup() {
  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);
  pinMode(motorPin, OUTPUT);

  setup_wifi();
  setupTime();

  espClient.setInsecure(); // for TLS testing
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback); // set MQTT callback
  client.setBufferSize(1024);

  // Initialize Load Cell
  Serial.println("Initializing scale...");
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  calibrateScale();
  Serial.println("Scale ready!");
}

/* ====== Main Loop ====== */
void loop() {
  static unsigned long lastPrint = 0;
  static unsigned long lastHeartbeat = 0;

  // Print Status & Load Cell Reading every 5s
  if (millis() - lastPrint > 5000) {
    Serial.println("ESP32 running, waiting for messages...");

    // Display load cell reading for testing
    float weight = scale.get_units(3);
    Serial.print("Load Cell Reading: ");
    Serial.print(weight, 1);
    Serial.println("g");

    // Publish weight to MQTT for dashboard
    if (client.connected()) {
      String weightMsg = String(weight, 1);
      client.publish("esp32/weight", weightMsg.c_str());
    }

    lastPrint = millis();
  }

  // HEARTBEAT: Send "PING" every 5 seconds for dashboard status
  if (millis() - lastHeartbeat > 5000) {
    if (client.connected()) {
      client.publish("esp32/status", "PING");
      Serial.println("Heartbeat sent: PING");
    }
    lastHeartbeat = millis();
  }

  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}