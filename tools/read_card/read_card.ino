#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

void setup() {
  Serial.begin(9600);
  while (!Serial); // Wait for Serial Monitor
  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("Scan an RFID card to read data...");

  // Initialize key to default 0xFFFFFFFFFFFF
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
}

void loop() {
  // Look for a new card
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) return;

  Serial.println("\nCard detected! Reading data...");

  // Print the UID in the format smart_gate expects
  Serial.print("UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();

  // Read and print each block
  readDataFromBlock(4, "Name");
  readDataFromBlock(5, "Registration Number");
  readDataFromBlock(6, "University (Part 1)");
  readDataFromBlock(8, "University (Part 2)");

  // End communication
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  Serial.println("Reading complete. Remove card.\n");
  
  delay(3000); // Small delay before reading another card
}

// Function to read a block from the RFID card
void readDataFromBlock(byte block, String label) {
  MFRC522::StatusCode status;
  byte buffer[18]; // MIFARE_Read() needs an 18-byte buffer
  byte bufferSize = sizeof(buffer);

  // Authenticate before reading
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, block, &key, &(mfrc522.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Auth failed for block "); Serial.print(block); Serial.print(": ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  // Read the block
  status = mfrc522.MIFARE_Read(block, buffer, &bufferSize);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Read failed for block "); Serial.print(block); Serial.print(": ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  // Print the data as a string
  Serial.print(label); Serial.print(": ");
  for (int i = 0; i < 16; i++) {
    Serial.print((char)buffer[i]); // Convert byte to char
  }
  Serial.println();
}
