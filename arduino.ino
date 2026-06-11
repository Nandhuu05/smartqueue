int irEntryPin = 2;
int irExitPin  = 3;

int ledGreen = 12;
int ledRed   = 13;

int detected = 0;
int served = 0;

int lastEntryState = HIGH;
int lastExitState = HIGH;

void setup() {

  pinMode(irEntryPin, INPUT_PULLUP);
  pinMode(irExitPin, INPUT_PULLUP);

  pinMode(ledGreen, OUTPUT);
  pinMode(ledRed, OUTPUT);

  Serial.begin(9600);

  Serial.println("SYSTEM STARTED");
}

void loop() {

  int entryState = digitalRead(irEntryPin);
  int exitState  = digitalRead(irExitPin);

  // ENTRY
  if (entryState == LOW && lastEntryState == HIGH) {
    detected++;
    Serial.println("IN");
    delay(200);
  }

  // EXIT
  if (exitState == LOW && lastExitState == HIGH) {

    if (served < detected) {
      served++;
      Serial.println("OUT");
    }

    delay(200);
  }

  lastEntryState = entryState;
  lastExitState = exitState;

  int queue = detected - served;

  // LED STATUS
  if (queue > 10) {
    digitalWrite(ledRed, HIGH);
    digitalWrite(ledGreen, LOW);
  } else {
    digitalWrite(ledRed, LOW);
    digitalWrite(ledGreen, HIGH);
  }
}
