#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key; // Properly defining the key structure

void setup() {
  Serial.begin(9600);
  while (!Serial); // Wait for Serial Monitor
  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("Place your card to write data...");

  // Initialize key to default 0xFFFFFFFFFFFF
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
}

void loop() {
  // Look for a new card
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) return;
  
  Serial.println("Card detected. Writing data...");

  // Function calls for writing data
  writeDataToBlock(4, "Breye Foka L.");
  writeDataToBlock(5, "2401000120");
  writeDataToBlock(6, "Uni. of Kigali");
 

  // End communication
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  Serial.println("Data writing complete. Remove card.");

  // Stop further processing
  while (1);
}

// Function to write data to a block
void writeDataToBlock(byte block, String data) {
  MFRC522::StatusCode status;
  
  // Fill the 16-byte data array
  byte buffer[16];
  for (int i = 0; i < 16; i++) buffer[i] = ' '; // Empty spaces
  int len = data.length();
  if (len > 16) len = 16;
  for (int i = 0; i < len; i++) {
    buffer[i] = data[i];
  }

  // Authenticate before writing
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, block, &key, &(mfrc522.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Auth failed for block "); Serial.print(block); Serial.print(": ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  // Write to block
  status = mfrc522.MIFARE_Write(block, buffer, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Write failed for block "); Serial.print(block); Serial.print(": ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }
  
  Serial.print("Data written to block "); Serial.println(block);
}
