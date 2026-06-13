#define IR_SENSOR 25   // GPIO 25

void setup() {
  Serial.begin(115200);
  pinMode(IR_SENSOR, INPUT);
}

void loop() {
  int value = digitalRead(IR_SENSOR);

  if (value == LOW) {
    Serial.println("Object Detected");
  } else {
    Serial.println("No Object");
  }

  delay(300);
