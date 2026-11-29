/*
 * ============================================================================
 *  RFID Individual Identification Demo (ESP32 + RC522)
 * ============================================================================
 *
 *  Reads RFID tags with an RC522 reader and identifies each tag by its
 *  unique ID. Known tags are shown by name in the Serial Monitor and
 *  light up their own LED. Unknown tags are reported with their ID.
 *
 *  See README.md for hardware, wiring and setup.
 *
 *  Board setting in Arduino IDE: "ESP32 Dev Module"
 *  Library: "MFRC522" by GithubCommunity (install via Library Manager)
 *  Serial Monitor speed: 115200 baud
 * ============================================================================
 */

#include <SPI.h>       // SPI: the communication method the RC522 uses
#include <MFRC522.h>   // RFID reader library

// ============================================================================
//  PIN DEFINITIONS
// ============================================================================

#define SS_PIN     5   // RC522 SDA (also called SS) -> ESP32 D5
#define RST_PIN   22   // RC522 RST                  -> ESP32 D22
// The other SPI pins use the ESP32 defaults:
//   SCK -> D18, MOSI -> D23, MISO -> D19

#define LED_ROBIN 25   // LED for "Robin" (through a 220 ohm resistor)
#define LED_DUCK  26   // LED for "Duck"  (through a 220 ohm resistor)

MFRC522 rfid(SS_PIN, RST_PIN);

// ============================================================================
//  KNOWN TAGS
// ============================================================================
//  Each entry: tag ID, a name, and which LED to light for that tag.
//  To find a tag's ID, hold it near the reader: unknown tags are printed
//  in the Serial Monitor. Copy the ID exactly, including the spaces.

struct Tag {
  const char* id;
  const char* name;
  int led;
};

Tag knownTags[] = {
  { "27 8E 4C 6D", "Robin", LED_ROBIN },
  { "91 EE 74 6D", "Duck",  LED_DUCK  },
};

// Number of entries in the list (calculated automatically)
const int numTags = sizeof(knownTags) / sizeof(knownTags[0]);

void setup() {
  Serial.begin(115200);
  SPI.begin();          // Start the SPI bus
  rfid.PCD_Init();      // Start the RFID reader

  pinMode(LED_ROBIN, OUTPUT);
  pinMode(LED_DUCK, OUTPUT);

  Serial.println("Hold a tag near the reader...");
}

void loop() {
  // Check whether a new tag is near the reader. If not, try again.
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  // Convert the tag's ID (a list of bytes) into text like "27 8E 4C 6D".
  String id = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) id += "0";   // add leading zero
    id += String(rfid.uid.uidByte[i], HEX);      // byte as hexadecimal
    if (i < rfid.uid.size - 1) id += " ";        // space between bytes
  }
  id.toUpperCase();

  // Look up the ID in the list of known tags.
  bool found = false;
  for (int i = 0; i < numTags; i++) {
    if (id == knownTags[i].id) {
      Serial.print("Hello, ");
      Serial.println(knownTags[i].name);

      digitalWrite(knownTags[i].led, HIGH);   // LED on
      delay(1000);                            // keep it on for 1 second
      digitalWrite(knownTags[i].led, LOW);    // LED off

      found = true;
    }
  }

  // The tag is not in the list: print its ID so it can be added.
  if (!found) {
    Serial.print("Unknown tag: ");
    Serial.println(id);
  }

  rfid.PICC_HaltA();   // Stop reading this tag until it is removed
  delay(500);
}
