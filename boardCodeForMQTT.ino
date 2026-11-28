#include <WiFi.h>          // ESP32 (use <ESP8266WiFi.h> for ESP8266)
#include <PubSubClient.h>  // Install via Library Manager

// WiFi
const char* ssid     = "AndroidAP8B50";
const char* password = "ddtf6671";

// MQTT Broker (matches your .env)
const char* mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;
const char* mqtt_topic  = "estoque/bancada_01/telemetria";

// Button pin
const int BUTTON_PIN = 6;  // GPIO4 — adjust to your wiring

WiFiClient espClient;
PubSubClient client(espClient);

bool lastButtonState = HIGH;

void setup_wifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void reconnect() {
  while (!client.connected()) {
    // Use a unique client ID
    String clientId = "arduino_bancada_01_" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      // Connected
    } else {
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  bool buttonState = digitalRead(BUTTON_PIN);

  // Button pressed (LOW when pressed with INPUT_PULLUP)
  if (buttonState == LOW && lastButtonState == HIGH) {
    // Simulate a weight reading — replace with real sensor value
    float weight = 100.0;  // or read from a load cell
    
    String payload = "{\"peso\":" + String(weight, 1) + ",\"stable\":true}";
    client.publish(mqtt_topic, payload.c_str());
    
    Serial.println("Published: " + payload);
    delay(200);  // debounce
  }

  lastButtonState = buttonState;
}