//#include <Servo.h>
//#include <SPI.h>
//#include <MFRC522.h>
//
//// Pin definitions
//const int echoPin = 2;
//const int servoPin = 3;
//const int trigPin = 4;
//const int redLed   = 7;
//const int greenLed = 8;
//#define SS_PIN 10
//#define RST_PIN 9
//
//Servo gateServo;
//MFRC522 rfid(SS_PIN, RST_PIN);
//
//long duration;
//float distance;
//
//void setup() {
//  Serial.begin(9600);
//  
//  pinMode(trigPin, OUTPUT);
//  pinMode(echoPin, INPUT);
//  pinMode(redLed, OUTPUT);
//  pinMode(greenLed, OUTPUT);
//
//  gateServo.attach(servoPin);
//  gateServo.write(0); // Start with gate closed
//
//  SPI.begin();
//  rfid.PCD_Init();
//
//  // Initial LED state: red means closed
//  digitalWrite(redLed, HIGH);
//  digitalWrite(greenLed, LOW);
//
//  Serial.println("Smart Gate System Initialized");
//}
//
//void loop() {
//  // Check for RFID tag
//  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
//    Serial.print("RFID tag detected. UID: ");
//    for (byte i = 0; i < rfid.uid.size; i++) {
//      Serial.print(rfid.uid.uidByte[i], HEX);
//      Serial.print(" ");
//    }
//    Serial.println();
//
//    // For demonstration, assume all tags are valid
//    // Open gate: green LED on, red LED off
//    digitalWrite(greenLed, HIGH);
//    digitalWrite(redLed, LOW);
//    gateServo.write(90); // Open position
//    delay(3000);         // Gate remains open for 3 seconds
//
//    // Optional: Check distance (e.g., to ensure the gate area is clear)
//    distance = measureDistance();
//    Serial.print("Measured distance: ");
//    Serial.print(distance);
//    Serial.println(" cm");
//
//    // Close gate: restore LED states
//    gateServo.write(0);  // Closed position
//    digitalWrite(greenLed, LOW);
//    digitalWrite(redLed, HIGH);
//    delay(1000);
//
//    rfid.PICC_HaltA();
//  }
//  
//  // You may also continuously monitor distance if required
//  distance = measureDistance();
//  Serial.print("Distance: ");
//  Serial.print(distance);
//  Serial.println(" cm");
//  delay(500);
//}
//
//float measureDistance() {
//  digitalWrite(trigPin, LOW);
//  delayMicroseconds(2);
//  digitalWrite(trigPin, HIGH);
//  delayMicroseconds(10);
//  digitalWrite(trigPin, LOW);
//  
//  duration = pulseIn(echoPin, HIGH);
//  return (duration * 0.0343) / 2;
//}


//#include <Servo.h>
//
//Servo myServo;
//const int servoPin = 3;
//
//void setup() {
//  Serial.begin(9600);
//  myServo.attach(servoPin);
//  Serial.println("Servo Test Starting...");
//}
//
//void loop() {
//  Serial.println("Moving to 0 degrees");
//  myServo.write(0);
//  delay(1000);
//  
//  Serial.println("Moving to 90 degrees");
//  myServo.write(90);
//  delay(1000);
//  
//  Serial.println("Moving to 180 degrees");
//  myServo.write(180);
//  delay(1000);
//  
//  Serial.println("Moving back to 90 degrees");
//  myServo.write(90);
//  delay(1000);
//}

const int trigPin = 4;
const int echoPin = 2;
long duration;
float distance;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.println("Ultrasonic Sensor Test Starting...");
}

void loop() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Generate a 10 microsecond pulse on the trigPin
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read the echoPin, returns the sound wave travel time in microseconds
  duration = pulseIn(echoPin, HIGH);
  
  // Calculate the distance in centimeters
  // Sound speed = 343 m/s = 0.0343 cm/µs; distance = (duration * 0.0343) / 2
  distance = (duration * 0.0343) / 2;
  
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  
  delay(500); // Wait for 500ms before next measurement
}
