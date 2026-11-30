# RFID Individual Identification Demo (ESP32 + RC522)

Reads RFID tags and identifies each one by its unique ID. Known tags are shown by name and light their own LED; unknown tags are printed with their ID. A second version adds a servo motor that moves only for a chosen individual, as a stand-in for an individual-specific reward door. This is the basic principle behind automated feeders and puzzle boxes for tagged wild birds.

> This demo uses 13.56 MHz tags. Bird studies usually use low-frequency PIT tags (125/134.2 kHz), but the logic is the same.

## Demo

### Identification with LEDs

<p>
  <img height="250" alt="Duck tag" src="https://github.com/user-attachments/assets/98a37d5a-92b9-42c7-bd64-c14d41acc6bf" />
  <img height="250" alt="Robin tag" src="https://github.com/user-attachments/assets/7ae37662-5dd2-46bd-ad09-2cb286565170" />
  <img height="250" alt="Full circuit" src="https://github.com/user-attachments/assets/bc1491d9-1261-4f8d-ba87-025958a413af" />
</p>

Each "bird" has its own tag. When a tag is held near the reader, it recognises the bird, prints its name and lights that bird's LED. Right: the full circuit, with the RC522 reader, the ESP32 on the breadboard, and the two LEDs with their resistors.

```
Hello, Robin
Hello, Duck
Unknown tag: 5A 13 C0 2F
```

### Individual-specific access with a servo

https://github.com/user-attachments/assets/ba05aae0-e48d-4a4b-a79a-2218721481cd

Only the allowed tag (key fob) moves the servo, standing in for opening a reward door. The other tag (card) is recognised, but the servo stays closed. The servo stays open as long as the allowed tag is within range of the reader, closes once it is removed, and the time spent at the reader is logged.

```
Robin arrived: access granted, door open
Robin left after 4.2 s
Duck arrived: access denied
Duck left after 2.1 s
```

## Hardware

ESP32 DevKit, RC522 RFID reader with tags, 2 LEDs, 2 × 220 Ω resistors, SG90 servo motor, breadboard and jumper wires.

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

| Servo wire | ESP32 |
|---|---|
| Brown (GND) | GND |
| Red (power) | VIN |
| Orange (signal) | D13 |

## Setup

1. Arduino IDE with **esp32 by Espressif Systems**, plus the **MFRC522** and **ESP32Servo** libraries.
2. Board: **ESP32 Dev Module**. Upload `rfid_id_demo.ino` (LEDs only) or `rfid_servo_demo.ino` (LEDs + servo).
3. Serial Monitor at **115200 baud**.

To add a tag: hold it near the reader, copy the printed ID into the `knownTags` list in the code, and upload again. In the servo version, set `true` or `false` in the list to choose which individuals may open the door.
