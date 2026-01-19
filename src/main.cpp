#include <Arduino.h>
#include <WiFi.h>
#include <ModbusIP_ESP8266.h>

// Pin Definitions
#define dI1_PIN 25
#define dI2_PIN 26
#define rY1_PIN 14
#define rY2_PIN 27
#define bUZZER_PIN 15
#define lED1_PIN 32
#define lED2_PIN 13

// WiFi Configuration
const char* ssid = "NextGen";
const char* password = "Engineering";

// ESP32 Fixed IP Configuration
IPAddress local_IP(192, 168, 99, 81);      // ESP32 IP (ต่างจาก Remote IO)
IPAddress gateway(192, 168, 99, 1);
IPAddress subnet(255, 255, 255, 0);

// Remote IO Configuration
IPAddress remoteIO_IP(192, 168, 99, 80);
const uint16_t REMOTE_IO_PORT = 502;

// Remote IO Output Addresses
const uint16_t OUTPUT_CH0_ADDR = 32768;
const uint16_t OUTPUT_CH1_ADDR = 32769;
const uint16_t OUTPUT_CH2_ADDR = 32770;
const uint16_t OUTPUT_CH3_ADDR = 32771;

// Variables
bool _Sw1 = 0;
bool _Sw2 = 0;
bool _prevSw1 = 0;
bool _prevSw2 = 0;

// Modbus TCP Client
ModbusIP mb;

unsigned long lastReconnect = 0;
const unsigned long RECONNECT_INTERVAL = 5000;

void setupWiFi() {
  Serial.println("Configuring WiFi with fixed IP...");

  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Failed to configure fixed IP!");
  }

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to WiFi!");
  }
}

void connectToRemoteIO() {
  if (!mb.isConnected(remoteIO_IP)) {
    Serial.print("Connecting to Remote IO at ");
    Serial.print(remoteIO_IP);
    Serial.println("...");

    if (mb.connect(remoteIO_IP, REMOTE_IO_PORT)) {
      Serial.println("Connected to Remote IO!");
    } else {
      Serial.println("Failed to connect to Remote IO!");
    }
  }
}

void writeCoil(uint16_t address, bool value) {
  if (mb.isConnected(remoteIO_IP)) {
    mb.writeCoil(remoteIO_IP, address, value);
    mb.task();
    delay(10);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== ESP32 Modbus TCP Client ===");

  // Setup GPIO
  pinMode(dI1_PIN, INPUT);
  pinMode(dI2_PIN, INPUT);
  pinMode(rY1_PIN, OUTPUT);
  pinMode(rY2_PIN, OUTPUT);

  // Setup WiFi with fixed IP
  setupWiFi();

  // Initialize Modbus client
  mb.client();

  // Initial connection to Remote IO
  connectToRemoteIO();
}

void loop() {
  // Check WiFi connection
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected! Reconnecting...");
    setupWiFi();
  }

  // Check Remote IO connection
  unsigned long now = millis();
  if (!mb.isConnected(remoteIO_IP) && (now - lastReconnect > RECONNECT_INTERVAL)) {
    connectToRemoteIO();
    lastReconnect = now;
  }

  // Read digital inputs
  _Sw1 = digitalRead(dI1_PIN);
  _Sw2 = digitalRead(dI2_PIN);

  // Control local relays
  digitalWrite(rY1_PIN, !_Sw1);
  digitalWrite(rY2_PIN, !_Sw2);

  // Write to Remote IO when switch state changes
  if (_Sw1 != _prevSw1) {
    Serial.print("Sw1 changed to: ");
    Serial.println(_Sw1);
    writeCoil(OUTPUT_CH0_ADDR, !_Sw1);
    _prevSw1 = _Sw1;
  }

  if (_Sw2 != _prevSw2) {
    Serial.print("Sw2 changed to: ");
    Serial.println(_Sw2);
    writeCoil(OUTPUT_CH1_ADDR, !_Sw2);
    _prevSw2 = _Sw2;
  }

  // Process Modbus tasks
  mb.task();

  delay(10);
}
