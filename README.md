# Smart gate

An Arduino door lock that opens with an RFID card or a PIN on a keypad. A servo moves the bolt. Before it locks again, an ultrasonic sensor checks that nothing is standing in the doorway.

## How it works

1. The gate waits for a card or a PIN. Type the PIN and press `#` to send it, or `*` to clear it.
2. If the card is on the allowed list or the PIN is right, the servo unlocks the door. The green LED comes on and the buzzer gives a short high beep.
3. After 5 seconds it measures the doorway. If something is closer than 15 cm, it waits and measures again every half second.
4. When the doorway is clear, it locks again and the red LED comes back on.

A wrong card or PIN flashes the red LED three times with a low beep.

## Parts

- Arduino Uno
- MFRC522 RFID reader and cards
- 4x3 membrane keypad
- SG90 servo (or any small servo)
- HC-SR04 ultrasonic sensor
- Red and green LEDs with 220 Ω resistors
- Piezo buzzer

## Wiring

| Part | Pins |
| --- | --- |
| MFRC522 | SDA/SS 10, RST 9, SCK 13, MOSI 11, MISO 12, 3.3 V |
| Keypad rows | A0, A1, A2, A3 |
| Keypad columns | A4, A5, 7 |
| Servo | signal 6 |
| HC-SR04 | trig 8, echo 3 |
| Green LED | 2 |
| Red LED | 4 |
| Buzzer | 5 |

The MFRC522 runs on 3.3 V. Don't connect it to 5 V.

## Setup

Install the `MFRC522`, `Keypad` and `Servo` libraries from the Arduino Library Manager.

1. Upload `tools/read_card` and scan each card you want to allow. It prints the card's UID in the Serial Monitor.
2. Put those UIDs in `allowedCards` at the top of `smart_gate/smart_gate.ino`, and change `correctPin`.
3. Upload `smart_gate`.

With arduino-cli:

```bash
arduino-cli lib install MFRC522 Keypad Servo
arduino-cli compile -b arduino:avr:uno smart_gate
arduino-cli upload -b arduino:avr:uno -p /dev/ttyACM0 smart_gate
```

## Folders

| Folder | What it is |
| --- | --- |
| `smart_gate/` | The finished gate |
| `prototype/smart_gate_v1/` | The first version: the ultrasonic sensor on its own, before the RFID reader and keypad were added |
| `tools/read_card/` | Prints a card's UID and the text stored on it |
| `tools/write_card/` | Writes text to a card |

## Limits

The PIN and card list are compiled into the sketch, so changing them means uploading again. Card UIDs can be copied, so this is fine for a room or a cupboard, not for anything that needs real security.
