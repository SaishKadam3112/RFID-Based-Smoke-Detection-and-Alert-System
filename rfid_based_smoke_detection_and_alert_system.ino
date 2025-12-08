#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define RST_PIN 9
#define SS_PIN 10
MFRC522 rfid(SS_PIN, RST_PIN);

Servo gate;

int smokePin = A0;
int buzzerPin = 7;

String allowedUID1 = "23 A1 48 30 ";
String allowedUID2 = "63 E8 6D F5 ";

int thresholdValue = 300;
bool smokeAlert = false;  // flag to track smoke state

void setup() 
{
  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  gate.attach(6);
  gate.write(0);   // Gate closed

  pinMode(buzzerPin, OUTPUT);
  pinMode(smokePin, INPUT);

  Serial.println("System Ready...");
}

void loop() 
{
 // ---------- Smoke Detection ----------
  int smokeValue = analogRead(smokePin);
  Serial.print("Smoke Value: ");
  Serial.println(smokeValue);

  // Smoke detected
  if (smokeValue > thresholdValue && smokeAlert == false)
  {
    smokeAlert = true;
    Serial.println("SMOKE ALERT!");
    digitalWrite(buzzerPin, HIGH);
    gate.write(90);     // Gate opens
  }

 // Smoke cleared
  if (smokeValue <= thresholdValue && smokeAlert == true) 
  {
    smokeAlert = false;
    Serial.println("Smoke Cleared. Closing Gate.");
    digitalWrite(buzzerPin, LOW);
    gate.write(0);      // Gate closes
  }

 // ---------- RFID CARD DETECTION ----------
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;

  String UID = "";
  for (byte i = 0; i < rfid.uid.size; i++)
  {
    UID.concat(String(rfid.uid.uidByte[i], HEX));
    UID.toUpperCase();
    UID += " ";
  }

 Serial.print("Card UID: ");
 Serial.println(UID);

  // ---------- ACCESS CHECK ----------
  if (UID == allowedUID1 || UID == allowedUID2) 
  {
    Serial.println("ACCESS GRANTED");
    gate.write(90);      // open gate
    delay(2000);
    gate.write(0);       // close gate
   } 
 else 
  {
    Serial.println("ACCESS DENIED");
    digitalWrite(buzzerPin, HIGH);
    delay(1000);
    digitalWrite(buzzerPin, LOW);
   }

 rfid.PICC_HaltA();
 rfid.PCD_StopCrypto1();
}
