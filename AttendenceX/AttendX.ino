#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN D8
#define RST_PIN D3
#define BUZZER D4

const char* ssid = "OnePlus Nord";
const char* password = "dharika710";
const char* host = "script.google.com";
String GAS_ID = "AKfycbwnu1hvkUzB6_yG5qMZ8ZRH8Dbbk6-XmjmYl_YNmTO1DT_dobdykB4mfGqrJOyd6ply";

MFRC522 rfid(SS_PIN, RST_PIN);
WiFiClientSecure client;
LiquidCrystal_I2C lcd(0x27, 16, 2);

String getName(String uid) {
  if (uid == "E3965FF8") return "Dharika";
  if (uid == "103EE156") return "Kishman";
  if (uid == "C35E8TT1") return "Tisya";
  return "Unknown";
}

String getRoll(String uid) {
  if (uid == "E3965FF8") return "2601730396";
  if (uid == "103EE156") return "2601730397";
  if (uid == "C35E8TT1") return "2601730474";
  return "-";
}

void beep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(150);
    digitalWrite(BUZZER, LOW);
    delay(100);
  }
}

void showMsg(String l1, String l2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(l1);
  lcd.setCursor(0, 1);
  lcd.print(l2);
}

bool sendData(String name, String roll) {
  if (!client.connect(host, 443)) return false;
  String url = "/macros/s/" + GAS_ID + "/exec?name=" + name + "&roll=" + roll;
  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "Connection: close\r\n\r\n");
  delay(500);
  client.stop();
  return true;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  Wire.begin(D2, D1);
  lcd.init();
  lcd.backlight();
  showMsg("RFID Attendance", "Starting...");

  SPI.begin();
  rfid.PCD_Init();

  WiFi.begin(ssid, password);
  showMsg("WiFi Connecting", "Please wait...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  client.setInsecure();
  showMsg("WiFi Connected", "");
  delay(1000);
  showMsg("Scan Your Card", "");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  Serial.println("UID: " + uid);

  String name = getName(uid);
  String roll = getRoll(uid);
  showMsg("Card Detected", name);
  beep(1);

  if (sendData(name, roll)) {
    showMsg("Attendance Done", name);
    beep(2);
  } else {
    showMsg("Error!", "Try Again");
    beep(3);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(2000);
  showMsg("Scan Your Card", "");
}
