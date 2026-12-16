#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>
#include <Servo.h>

// ----- RFID Setup -----
#define SS_PIN 10
#define RST_PIN 9
MFRC522 mfrc522(SS_PIN, RST_PIN);

// ----- Keypad Setup (4x3 keypad) -----
// Keypad layout and connections:
const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};
// Rows on analog pins A0-A3
byte rowPins[ROWS] = {A0, A1, A2, A3};
// Columns on A4, A5, and digital pin 7
byte colPins[COLS] = {A4, A5, 7};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ----- Servo Setup -----
Servo doorServo;
#define SERVO_PIN 6

// ----- Indicator & Buzzer Pins -----
#define GREEN_LED_PIN 2    // Indicates door unlocked
#define RED_LED_PIN 4      // Indicates door locked
#define BUZZER_PIN 5       // Buzzer for audio feedback

// ----- Ultrasonic Sensor Pins -----
#define ULTRASONIC_TRIG_PIN 8  // Ultrasonic sensor trigger
#define ULTRASONIC_ECHO_PIN 3  // Ultrasonic sensor echo

// ----- Other Settings -----
const int unlockAngle = 0;  // Angle for servo when door is unlocked
const int lockAngle = 90;     // Angle for servo when door is locked
String correctPin = "1234";  // Keypad PIN: change it before you install the gate

// UIDs of the cards allowed to open the gate. Read yours with tools/read_card.
const char* allowedCards[] = {"824B3300", "73D74506"};
const int allowedCardCount = sizeof(allowedCards) / sizeof(allowedCards[0]);
const int safeDistance = 15; // Minimum safe distance (in cm) required to close the door

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  doorServo.attach(SERVO_PIN);
  doorServo.write(lockAngle);  // Start with door locked

  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Setup ultrasonic sensor pins
  pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);

  // Initialize indicators: door locked (red LED ON)
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);

  Serial.println("RFID & Keypad Smart Door System Initialized.");
}

void loop() {
  // Check for authentication via either RFID or keypad.
  bool authResult = authenticate();
  if (authResult) {
    unlockDoor();
  } else {
    indicateFailure();
  }
  delay(500);  // Brief pause before next authentication cycle
}

bool authenticate() {
  Serial.println("Awaiting authentication (RFID or Keypad)...");
  unsigned long startTime = millis();
  String enteredPin = "";
  bool authenticated = false;

  while (!authenticated) {
    // ----- RFID Check -----
    if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      Serial.println("RFID card detected.");

      // Convert scanned UID to HEX format with leading zeros
      String scannedUID = "";
      for (byte i = 0; i < mfrc522.uid.size; i++) {
        if (mfrc522.uid.uidByte[i] < 0x10) {
          scannedUID += "0";
        }
        scannedUID += String(mfrc522.uid.uidByte[i], HEX);
      }
      scannedUID.toUpperCase(); // Convert to uppercase for consistency

      Serial.print("Scanned UID: ");
      Serial.println(scannedUID);


      if (isAllowedCard(scannedUID)) {
        authenticated = true;
        Serial.println("RFID Authentication successful.");
      } else {
        Serial.println("Unauthorized RFID tag.");
      }
      mfrc522.PICC_HaltA();
      break;
    }

    // ----- Keypad Check -----
    char key = keypad.getKey();
    if (key) {
      Serial.print("Key pressed: ");
      Serial.println(key);
      if (key == '#') {  // '#' used as termination key
        enteredPin.trim();
        Serial.print("Entered PIN: ");
        Serial.println(enteredPin);
        if (enteredPin == correctPin) {
          authenticated = true;
          Serial.println("Keypad Authentication successful.");
        } else {
          Serial.println("Incorrect PIN.");
          break;
        }
      }
      else if (key == '*') {
        enteredPin = "";
        Serial.println("PIN entry cleared.");
      }
      else {
        enteredPin += key;
      }
    }
  }
  return authenticated;
}
bool isAllowedCard(const String& uid) {
  for (int i = 0; i < allowedCardCount; i++) {
    if (uid == allowedCards[i]) return true;
  }
  return false;
}

void unlockDoor() {
  Serial.println("Authentication successful. Unlocking door...");
  // Indicate success: Green LED ON, Red LED OFF, and play success tone.
  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);
  tone(BUZZER_PIN, 1500, 300);  // 1500Hz tone for 300ms

  doorServo.write(unlockAngle);
  delay(500);   // Short delay for servo movement
  // Keep door unlocked for 5 seconds
  delay(5000);

  // Use ultrasonic sensor to ensure no object is in the way before closing
  int dist = measureDistance();
  while (dist < safeDistance) {
    Serial.print("Object detected at ");
    Serial.print(dist);
    Serial.println(" cm. Waiting to close door...");
    delay(500);
    dist = measureDistance();
  }

  // Relock door when clear
  doorServo.write(lockAngle);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);
  Serial.println("Door relocked.");
}

void indicateFailure() {
  Serial.println("Authentication failed.");
  // Flash the red LED and play a wrong authentication tone.
  for (int i = 0; i < 3; i++) {
    digitalWrite(RED_LED_PIN, HIGH);
    tone(BUZZER_PIN, 500, 300);  // 500Hz tone for 300ms
    delay(300);
    digitalWrite(RED_LED_PIN, LOW);
    delay(300);
  }
}

int measureDistance() {
  // Trigger the ultrasonic sensor
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  // Read the echo pin; pulseIn returns the time in microseconds
  long duration = pulseIn(ULTRASONIC_ECHO_PIN, HIGH, 30000); // timeout after 30ms
  if (duration == 0) return 999;  // no echo means nothing in range, so the path is clear
  int distance = duration * 0.034 / 2;  // Convert time to distance in centimeters
  return distance;
}
