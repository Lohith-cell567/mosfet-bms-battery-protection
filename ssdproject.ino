const int comparatorPin = 8;   // LM358 pin 1 -> D8
const int mosfetPin = 9;       // D9 -> 220 ohm -> MOSFET Gate
const int buzzerPin = 10;      // Buzzer +

const int greenLED = 11;       // Normal
const int redLED = 12;         // Critical fault
const int yellowLED = 13;      // Advisory

bool faultLatched = false;
String faultType = "";

void allLEDsOff() {
  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, LOW);
}

void normalState() {
  digitalWrite(mosfetPin, HIGH);
  digitalWrite(buzzerPin, LOW);

  allLEDsOff();
  digitalWrite(greenLED, HIGH);
}

void criticalFault(String name) {
  faultLatched = true;
  faultType = name;

  digitalWrite(mosfetPin, LOW);
  digitalWrite(buzzerPin, HIGH);

  allLEDsOff();
  digitalWrite(redLED, HIGH);

  Serial.print("CRITICAL FAULT: ");
  Serial.println(name);
  Serial.println("MOSFET: OFF");
  Serial.println("RED LED: ON");
  Serial.println("BUZZER: ON");
}

void advisoryFault() {
  faultLatched = true;
  faultType = "TEMPERATURE WARNING";

  digitalWrite(mosfetPin, LOW);
  digitalWrite(buzzerPin, LOW);

  allLEDsOff();
  digitalWrite(yellowLED, HIGH);

  Serial.println("ADVISORY: TEMPERATURE WARNING");
  Serial.println("MOSFET: OFF");
  Serial.println("YELLOW LED: ON");
  Serial.println("BUZZER: OFF");
}

void setup() {
  pinMode(comparatorPin, INPUT);
  pinMode(mosfetPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);

  digitalWrite(mosfetPin, LOW);
  digitalWrite(buzzerPin, LOW);
  allLEDsOff();

  Serial.begin(9600);

  Serial.println();
  Serial.println("================================");
  Serial.println("     BMS PROTECTION SYSTEM");
  Serial.println("================================");
  Serial.println("Commands:");
  Serial.println("NORMAL - Normal battery");
  Serial.println("OV     - Over-voltage fault");
  Serial.println("UV     - Under-voltage fault");
  Serial.println("OC     - Over-current fault");
  Serial.println("SHORT  - Short-circuit fault");
  Serial.println("TEMP   - Temperature warning");
  Serial.println("FAULT  - General fault");
  Serial.println("CLEAR  - Clear fault");
  Serial.println("================================");

  // Start in normal condition if comparator says healthy
  if (digitalRead(comparatorPin) == HIGH) {
    normalState();
    Serial.println("SYSTEM STATUS: NORMAL");
  } else {
    criticalFault("LOW BATTERY / SENSOR FAULT");
  }
}

void loop() {

  if (Serial.available() > 0) {

    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();

    // 1. NORMAL
    if (command == "NORMAL") {

      if (digitalRead(comparatorPin) == HIGH) {
        faultLatched = false;
        faultType = "";

        normalState();

        Serial.println("SYSTEM NORMAL");
        Serial.println("GREEN LED: ON");
        Serial.println("MOSFET: ON");
        Serial.println("BUZZER: OFF");
      }
      else {
        Serial.println("CANNOT SET NORMAL");
        Serial.println("ACTUAL BATTERY CONDITION IS NOT HEALTHY");
      }
    }

    // 2. OVER-VOLTAGE
    else if (command == "OV") {
      criticalFault("OVER-VOLTAGE");
    }

    // 3. UNDER-VOLTAGE
    else if (command == "UV") {
      criticalFault("UNDER-VOLTAGE");
    }

    // 4. OVER-CURRENT
    else if (command == "OC") {
      criticalFault("OVER-CURRENT");
    }

    // 5. SHORT CIRCUIT
    else if (command == "SHORT") {
      criticalFault("SHORT-CIRCUIT");
    }

    // 6. TEMPERATURE
    else if (command == "TEMP") {
      advisoryFault();
    }

    // 7. GENERAL FAULT
    else if (command == "FAULT") {
      criticalFault("GENERAL FAULT");
    }

    // 8. CLEAR
    else if (command == "CLEAR") {

      if (digitalRead(comparatorPin) == HIGH) {

        faultLatched = false;
        faultType = "";

        normalState();

        Serial.println("FAULT CLEARED");
        Serial.println("SYSTEM STATUS: NORMAL");
        Serial.println("GREEN LED: ON");
        Serial.println("MOSFET: ON");
        Serial.println("BUZZER: OFF");
      }
      else {

        Serial.println("FAULT STILL PRESENT");
        Serial.println("CANNOT CLEAR");
        Serial.println("MOSFET REMAINS OFF");
      }
    }

    else {
      Serial.println("UNKNOWN COMMAND");
      Serial.println("Use: NORMAL, OV, UV, OC, SHORT, TEMP, FAULT, CLEAR");
    }
  }

  // Automatic protection from the REAL voltage comparator
  if (!faultLatched && digitalRead(comparatorPin) == LOW) {
    criticalFault("ACTUAL BATTERY VOLTAGE FAULT");
  }

  delay(50);
}
