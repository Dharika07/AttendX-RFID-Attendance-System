t# AttendX – RFID Based Attendance System with Google Sheets

An IoT-based attendance system built with a **NodeMCU ESP8266** and an **RC522 RFID reader**. When a student taps an RFID card, the UID is read, matched with the student's name, shown on a 16x2 LCD, confirmed with a buzzer, and uploaded over Wi-Fi to a **Google Sheet** through a **Google Apps Script** web app.

Project submitted at **K.R. Mangalam University, Gurugram** (B.Tech CSE – AI & ML).

## Features
- Fast, contactless and automatic attendance marking
- Real-time cloud storage in Google Sheets (date, time, UID, name)
- Instant feedback via LCD display and buzzer
- Unregistered cards are saved as "Unknown"
- Low-cost and easy to expand

## Components
| Component | Purpose |
|---|---|
| NodeMCU ESP8266 | Main controller with built-in Wi-Fi |
| RC522 RFID Kit (13.56 MHz) | Reads the card UID |
| 16x2 LCD with I2C | Shows status and student name |
| 5V Active Buzzer | Audio confirmation |
| Breadboard and jumper wires | Connections |
| Google Sheets + Apps Script | Cloud database and web service |

## Circuit Connections
| RC522 | NodeMCU | LCD I2C / Buzzer | NodeMCU |
|---|---|---|---|
| SDA | D8 | LCD GND | GND |
| SCK | D5 | LCD VCC | VIN (5V) |
| MOSI | D7 | LCD SDA | D2 |
| MISO | D6 | LCD SCL | D1 |
| RST | D3 | Buzzer + | D4 |
| 3.3V / GND | 3V3 / GND | Buzzer - | GND |

> **Note:** The RC522 works only on 3.3V. Never connect it to 5V.

## How It Works
1. NodeMCU connects to Wi-Fi and the LCD shows "Scan Your Card".
2. The RC522 reads the card's UID.
3. The UID is matched with the stored name, shown on the LCD, and the buzzer beeps once.
4. The ESP8266 sends the UID and name to the Apps Script web app over HTTPS.
5. The script adds a new row (date, time, UID, name) to the Google Sheet.
6. LCD shows "Attendance Done" with two beeps. On failure, an error and three beeps.

## Software and Tools
- Arduino IDE (MFRC522 and LiquidCrystal I2C libraries)
- Google Apps Script (`doGet()` web app)
- Google Sheets

## Limitations
- Needs a 2.4 GHz Wi-Fi connection
- A lost or lent card can be misused
- Names are stored in code, so adding a student needs a re-upload

## Future Scope
- Fetch student names directly from Google Sheets
- Check-in / check-out tracking
- Email/SMS alerts for absentees
- Dashboard with attendance percentage
- Fingerprint or face verification

## Team AttendX
| Name | Roll No. |
|---|---|
| Dharika | 2601730396 |
| Kishman | 2601730397 |
| Tisya | 2601730474 |
| Aayushi | 2601730468 |

**Faculty:** Dr. Niraj Kumar Pathak | **Section:** G

## Documentation
See the full project report: [`AttendX_RFID_Attendance_Report_updated.pdf`](./AttendX_RFID_Attendance_Report_updated.pdf)
