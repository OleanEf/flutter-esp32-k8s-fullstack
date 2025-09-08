#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Olean";
const char* password = "777777778";
const char* mqtt_server = "192.168.88.205";
const int mqtt_port = 1883;
const char* device_id = "esp32-03";

WiFiClient espClient;
PubSubClient client(espClient);

const int LED_PIN = 15; 

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  Serial.println(msg);

  if (msg == "ON") {
    digitalWrite(LED_PIN, HIGH);
    publishStatus("ON");
  } else if (msg == "OFF") {
    digitalWrite(LED_PIN, LOW);
    publishStatus("OFF");
  }
}

void publishStatus(const char* s) {
  String topic = String("esp32/") + device_id + "/status";
  client.publish(topic.c_str(), s);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect(device_id)) {
      Serial.println("connected");
      String sub = String("esp32/") + device_id + "/cmd";
      client.subscribe(sub.c_str());
      publishStatus("BOOT");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
