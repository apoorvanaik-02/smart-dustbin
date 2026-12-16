//SMART DUSTBIN WORKING CODE USED:

#include <Servo.h>
Servo servo1;
const int trigPin = 12;
const int echoPin = 11;
const int potPin = A0;
long duration;
int distance;
int soilRaw;
int moisturePercent;
const int maxDryValue = 45;  // % threshold for dry waste
const int Ultra_Distance = 8; // cm
void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  servo1.attach(8);
  servo1.write(90);  // Neutral position
  Serial.println("Soil Sensor + Ultrasonic + Servo Initialized");
}
void loop() {
  distance = getDistance();
  if (distance > 0 && distance < Ultra_Distance) {
    Serial.println("Object detected. Checking moisture...");
    delay(500);
    moisturePercent = readSoilMoisture();
    Serial.print("Moisture (%): ");
    Serial.println(moisturePercent);
    Serial.print("Distance (cm): ");
    Serial.println(distance);
    if (moisturePercent > maxDryValue) {
      Serial.println("=> WET Waste Detected");
      servo1.write(120);  // Wet side
    } else {
      Serial.println("=> DRY Waste Detected");
      servo1.write(60);   // Dry side
    }
    delay(3000);  // Wait before resetting
    servo1.write(90);  // Reset position
    delay(1000);  // Prevent repeated detection
  }
  delay(200);
}
// Function to get average ultrasonic distance
int getDistance() {
  long sum = 0;
  for (int i = 0; i < 3; i++) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH, 20000);  // Timeout added
    if (duration == 0) continue;
    sum += (duration * 0.034 / 2);
    delay(50);
  }
  if (sum == 0) return -1; // No object detected
  return sum / 3;
}
// Function to read and map soil moisture
int readSoilMoisture() {
  long total = 0;
  for (int i = 0; i < 5; i++) {
    soilRaw = analogRead(potPin);
    soilRaw = constrain(soilRaw, 250, 850);
    total += map(soilRaw, 250, 850, 100, 0);  // Moisture %
    delay(50);
  }
  return total / 5;
}
