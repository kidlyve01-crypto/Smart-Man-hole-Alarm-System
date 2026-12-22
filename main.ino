// Smart Manhole Alert System
// ESP32 + 2 Float Sensors + Relay + Solenoid Valve + GSM (SIM800L)

#include <HardwareSerial.h>
HardwareSerial gsmSerial(2); // TX=17, RX=16

#define F1_PIN 32
#define F2_PIN 33
#define RELAY_PIN 26

String AUTHORITY_NUMBER = "+91XXXXXXXXXX";
String NODE_ID = "NODE-01 - KPRIET";

unsigned long debounceTime = 3000;
unsigned long lastWarningSMS = 0;
unsigned long lastCriticalSMS = 0;
unsigned long smsCooldown = 60000;

bool valveOpen = false;
bool warningSent = false;
bool criticalSent = false;

void setup() {
  Serial.begin(115200);
  gsmSerial.begin(9600, SERIAL_8N1, 16, 17);
  pinMode(F1_PIN, INPUT_PULLUP);
  pinMode(F2_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);
  Serial.println("Smart Manhole System Started...");
  delay(2000);
  gsmSerial.println("AT");
  delay(1000);
  gsmSerial.println("AT+CMGF=1");
  delay(1000);
  Serial.println("GSM Ready");
}

void loop() {
  bool f1Wet = (digitalRead(F1_PIN) == LOW);
  bool f2Wet = (digitalRead(F2_PIN) == LOW);

  if (f1Wet && f2Wet) {
    if (isStable(f1Wet, f2Wet)) {
      openValve();
      if (!criticalSent && millis() - lastCriticalSMS > smsCooldown) {
        sendSMS("CRITICAL ALERT! " + NODE_ID + " - Water at CRITICAL level. Both floats wet. Valve OPEN. Immediate action needed.");
        lastCriticalSMS = millis();
        criticalSent = true;
        warningSent = true;
      }
    }
  }
  else if (f1Wet && !f2Wet) {
    if (isStable(f1Wet, f2Wet)) {
      openValve();
      if (!warningSent && millis() - lastWarningSMS > smsCooldown) {
        sendSMS("WARNING! " + NODE_ID + " - Water at WARNING level. F1 wet. Valve OPENED, relief line active.");
        lastWarningSMS = millis();
        warningSent = true;
      }
      criticalSent = false;
    }
  }
  else {
    closeValve();
    warningSent = false;
    criticalSent = false;
  }
  delay(1000);
}

bool isStable(bool f1, bool f2) {
  unsigned long start = millis();
  while (millis() - start < debounceTime) {
    bool c1 = (digitalRead(F1_PIN) == LOW);
    bool c2 = (digitalRead(F2_PIN) == LOW);
    if (c1 != f1 || c2 != f2) return false;
    delay(100);
  }
  return true;
}

void openValve() {
  if (!valveOpen) {
    digitalWrite(RELAY_PIN, LOW);
    valveOpen = true;
    Serial.println("VALVE OPENED");
  }
}

void closeValve() {
  if (valveOpen) {
    digitalWrite(RELAY_PIN, HIGH);
    valveOpen = false;
    Serial.println("VALVE CLOSED");
  }
}

void sendSMS(String message) {
  Serial.println("Sending SMS: " + message);
  gsmSerial.println("AT+CMGF=1");
  delay(500);
  gsmSerial.println("AT+CMGS=\"" + AUTHORITY_NUMBER + "\"");
  delay(500);
  gsmSerial.print(message);
  delay(500);
  gsmSerial.write(26);
  delay(3000);
  Serial.println("SMS Sent!");
}
