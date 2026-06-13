#include <WiFi.h>
#include <HTTPClient.h>

// 🔹 Pin Definitions
#define IR_DIGITAL 25   // DO pin of sensor
#define IR_ANALOG  26   // AO pin of sensor
#define LED 2

// 🔹 WiFi Credentials
const char* ssid = "Ak";
const char* password = "Elysian.30";

// 🔹 ThingSpeak API Key
String apiKey = "C7WZQ52EKT33NZX8"
;

void setup() {
  Serial.begin(115200);

  pinMode(IR_DIGITAL, INPUT);
  pinMode(LED, OUTPUT);

  // 🔹 Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi");
}

void loop() {
  // 🔹 Read Sensor Values
  int digitalValue = digitalRead(IR_DIGITAL);
  int analogValue = analogRead(IR_ANALOG);

  // 🔹 Print Values
  Serial.print("Digital: ");
  Serial.print(digitalValue);
  Serial.print(" | Analog: ");
  Serial.println(analogValue);

  // 🔹 Detection Logic (based on digital)
  if (digitalValue == LOW) {
    Serial.println("Object Detected");
    digitalWrite(LED, HIGH);
  } else {
    Serial.println("No Object");
    digitalWrite(LED, LOW);
  }

  // 🔹 Send Data to ThingSpeak
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = "http://api.thingspeak.com/update?api_key=" + apiKey +
                 "&field1=" + String(digitalValue) +
                 "&field2=" + String(analogValue);

    http.begin(url);
    int httpResponseCode = http.GET();

    Serial.print("HTTP Response: ");
    Serial.println(httpResponseCode);

    http.end();
  } else {
    Serial.println("WiFi Disconnected");
  }

  delay(15000);  // 🔴 Required for ThingSpeak
}
