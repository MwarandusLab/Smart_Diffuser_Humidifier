#include "DHT.h"
#include <EEPROM.h>
#include "BluetoothSerial.h"

#define DHTPIN 19

#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

float t;
float h;
int Mode;
int Mode_Address = 1;
int Humidifier = 18;
int Diffuser = 5;

int Green_Led = 33;
int Blue_Led = 32;
int Red_Led = 25;


unsigned long previousMillis = 0;  // Interval in milliseconds (1 second)
const unsigned long interval = 1000;

unsigned long lastDHTReadTime = 0;
const unsigned long DHTReadInterval = 2000;  // 2 seconds

enum State {
  IDLE,
  BLAST,
  MANUAL,
  AUTOMATIC
};

State currentState = IDLE;

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(9600);
  SerialBT.begin("SMART_DEVICE");

  pinMode(Green_Led, OUTPUT);
  pinMode(Blue_Led, OUTPUT);
  pinMode(Red_Led, OUTPUT);
  pinMode(Humidifier, OUTPUT);
  pinMode(Diffuser, OUTPUT);


  digitalWrite(Green_Led, LOW);
  digitalWrite(Blue_Led, LOW);
  digitalWrite(Red_Led, HIGH);

  digitalWrite(Humidifier, LOW);
  digitalWrite(Diffuser, LOW);

  Mode = EEPROM.read(Mode_Address);  // Read saved mode
  if (Mode == 0) {
    currentState = MANUAL;
    Serial.println("Mode was Manual");
  } else if (Mode == 1) {
    currentState = AUTOMATIC;
    Serial.println("Mode was Automatic");
  }

  dht.begin();
}

void loop() {
  readDHT22();
  unsigned long currentMillis = millis();
  // Check if the interval has passed
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;  // Update the last execution time
    check();
    //Serial.println("Function Running");
  }

  // Serial.print("Mode: ");
  // Serial.println(Mode);

  switch (currentState) {
    case IDLE:
      idle();
      break;
    case MANUAL:
      manual();
      break;
    case AUTOMATIC:
      automatic();
      break;
    case BLAST:
      blast();
      break;
  }
}
void idle() {
}
void manual() {
  if (SerialBT.available()) {
    char receivedChar = SerialBT.read();  // Read a single character
    //Serial.println("Received: " + String(receivedChar));
    if (receivedChar == '3') {
      readDHT22();
      digitalWrite(Green_Led, HIGH);
      digitalWrite(Humidifier, HIGH);  // Turn on the Humidifer
    } else if (receivedChar == '4') {
      digitalWrite(Green_Led, LOW);
      digitalWrite(Humidifier, LOW);  // Turn off the Humidifier
    } else if (receivedChar == '5') {
      digitalWrite(Blue_Led, HIGH);
      digitalWrite(Diffuser, HIGH);  // Turn on the Humidifer
    } else if (receivedChar == '6') {
      digitalWrite(Blue_Led, LOW);
      digitalWrite(Diffuser, LOW);  // Turn off the Humidifier
    } else if (receivedChar == '1') {
      Mode = 0;
      if (EEPROM.read(Mode_Address) != Mode) {
        EEPROM.write(Mode_Address, Mode);
      }
      digitalWrite(Green_Led, LOW);
      digitalWrite(Blue_Led, LOW);
      digitalWrite(Diffuser, LOW);
      digitalWrite(Humidifier, LOW);
      Serial.println("Mode Updated to Manual");
      currentState = MANUAL;
    } else if (receivedChar == '2') {
      Mode = 1;
      if (EEPROM.read(Mode_Address) != Mode) {
        EEPROM.write(Mode_Address, Mode);
      }
      digitalWrite(Green_Led, HIGH);
      digitalWrite(Blue_Led, HIGH);
      digitalWrite(Diffuser, HIGH);
      digitalWrite(Humidifier, HIGH);
      Serial.println("Mode Updated to Automatic");
    }
  }
}
void automatic() {
  static unsigned long autoMillis = 0;
  static bool state = false;

  if (millis() - autoMillis >= 10000) {
    autoMillis = millis();
    state = !state;
    digitalWrite(Diffuser, state ? HIGH : LOW);
    digitalWrite(Humidifier, state ? HIGH : LOW);
    digitalWrite(Green_Led, state ? HIGH : LOW);
    digitalWrite(Blue_Led, state ? HIGH : LOW);
  }
}
void check() {
  if (SerialBT.available()) {
    char receivedChar = SerialBT.read();  // Read a single character
    Serial.println("Received: " + String(receivedChar));

    if (receivedChar == '1') {
      Mode = 0;
      if (EEPROM.read(Mode_Address) != Mode) {
        EEPROM.write(Mode_Address, Mode);
      }
      digitalWrite(Green_Led, LOW);
      digitalWrite(Blue_Led, LOW);
      digitalWrite(Diffuser, LOW);
      digitalWrite(Humidifier, LOW);
      Serial.println("Mode Updated to Manual");
      currentState = MANUAL;
    } else if (receivedChar == '2') {
      Mode = 1;
      if (EEPROM.read(Mode_Address) != Mode) {
        EEPROM.write(Mode_Address, Mode);
      }
      digitalWrite(Green_Led, HIGH);
      digitalWrite(Blue_Led, HIGH);
      digitalWrite(Diffuser, HIGH);
      digitalWrite(Humidifier, HIGH);
      Serial.println("Mode Updated to Automatic");
    }
  }
}

void readDHT22() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastDHTReadTime >= DHTReadInterval) {
    lastDHTReadTime = currentMillis;

    h = dht.readHumidity();
    t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      Serial.println(F("Failed to read from DHT sensor!"));
      return;
    }

    SerialBT.print(t, 1);
    SerialBT.print(F("°C                     "));
    SerialBT.print(F("      "));
    SerialBT.print(h, 0);
    SerialBT.println(F("% "));

    if ((h < 40 || h > 60) && Mode == 1) {
      currentState = BLAST;
    } else if((h >= 40 || h <= 60) && Mode == 1){
      currentState = AUTOMATIC;
    }
  }
}
void blast() {
  digitalWrite(Green_Led, HIGH);
  digitalWrite(Blue_Led, HIGH);
  digitalWrite(Diffuser, HIGH);
  digitalWrite(Humidifier, HIGH);
}