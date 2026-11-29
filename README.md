# RFID Individual Identification Demo (ESP32 + RC522)

Reads RFID tags and identifies each one by its unique ID. Known tags are shown by name and light their own LED; unknown tags are printed with their ID. This is the basic principle behind automated feeders and puzzle boxes for tagged wild birds.

> This demo uses 13.56 MHz tags. Bird studies usually use low-frequency PIT tags (125/134.2 kHz), but the logic is the same.

```
Hello, Robin
Hello, Duck
Unknown tag: 5A 13 C0 2F
```

## Demo

<p>
  <img height="250" alt="Duck tag" src="https://github.com/user-attachments/assets/98a37d5a-92b9-42c7-bd64-c14d41acc6bf" />
  <img height="250" alt="Robin tag" src="https://github.com/user-attachments/assets/7ae37662-5dd2-46bd-ad09-2cb286565170" />
  <img height="250" alt="Full circuit" src="https://github.com/user-attachments/assets/bc1491d9-1261-4f8d-ba87-025958a413af" />
</p>

Each "bird" has its own tag. When a tag is held near the reader, it recognises the bird, prints its name and lights that bird's LED.

The full circuit: RC522 reader (left), ESP32 on the breadboard, and the two LEDs with their resistors (right).

## Hardware

ESP32 DevKit, RC522 RFID reader with tags, 2 LEDs, 2 × 220 Ω resistors, breadboard and jumper wires.

## Wiring

| RC522 | ESP32 |
|---|---|
| 3.3V ⚠️ (not 5V) | 3V3 |
| GND | GND |
| RST | D22 |
| SDA | D5 |
| SCK | D18 |
| MOSI | D23 |
| MISO | D19 |

LEDs: **D25 / D26 → 220 Ω → LED (+) → LED (−) → GND**

## Setup

1. Arduino IDE with **esp32 by Espressif Systems** and the **MFRC522** library.
2. Board: **ESP32 Dev Module**. Upload `rfid_id_demo.ino`.
3. Serial Monitor at **115200 baud**.

To add a tag: hold it near the reader, copy the printed ID into the `knownTags` list in the code, and upload again.
