const int redPin = 10;
const int yellowPin = 9;
const int greenPin = 8;
const int buttonPin = 2;
const int emergPin = 3;

enum State { S_GREEN, S_YELLOW, S_RED, S_WARNING };
State currentState = S_GREEN;

unsigned long stateStart = 0;
unsigned long duration = 0;
unsigned long blinkMillis = 0;
int yellowBlinkState = LOW;

bool pedRequest = false;
bool emergency = false;
bool nightMode = false;

int lastBtnReading = HIGH;
int stableBtnState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long pressStartTime = 0;
bool longPressHandled = false;

const char* stateNames[] = { "S_GREEN", "S_YELLOW", "S_RED", "S_WARNING" };

void setOutputsForState(State s) {
  digitalWrite(redPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(greenPin, LOW);

  if (s == S_GREEN) digitalWrite(greenPin, HIGH);
  if (s == S_YELLOW) digitalWrite(yellowPin, HIGH);
  if (s == S_RED) digitalWrite(redPin, HIGH);
  if (s == S_WARNING) {
    yellowBlinkState = HIGH;
    digitalWrite(yellowPin, yellowBlinkState);
    blinkMillis = millis();
  }
}

void goToState(State s, unsigned long dur, const char* reason) {
  currentState = s;
  stateStart = millis();
  duration = dur;
  setOutputsForState(s);

  Serial.print("[");
  Serial.print(stateStart);
  Serial.print(" ms] State: ");
  Serial.print(stateNames[s]);
  Serial.print(" | Reason: ");
  Serial.println(reason);
}

void readInputs() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == '1') emergency = true;
    if (cmd == '0') emergency = false;
  }
  if (digitalRead(emergPin) == LOW) {
    emergency = true;
  }

  int reading = digitalRead(buttonPin);
  if (reading != lastBtnReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > 50) {
    if (reading != stableBtnState) {
      stableBtnState = reading;
      if (stableBtnState == LOW) {
        pressStartTime = millis();
        longPressHandled = false;
      } else {
        if (!longPressHandled && !emergency && !nightMode) {
          pedRequest = true;
          Serial.println("Event: E_PED_REQ (Short press)");
        }
      }
    }
  }

  if (stableBtnState == LOW && !longPressHandled && (millis() - pressStartTime >= 1500)) {
    longPressHandled = true;
    nightMode = !nightMode;
    Serial.print("Event: E_NIGHT_MODE_TOGGLE -> ");
    Serial.println(nightMode ? "ON" : "OFF");
  }

  lastBtnReading = reading;
}

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(emergPin, INPUT_PULLUP);
  Serial.begin(9600);

  goToState(S_GREEN, 10000, "INIT");
}

void loop() {
  readInputs();

  if (emergency || nightMode) {
    if (currentState != S_WARNING) {
      goToState(S_WARNING, 500, emergency ? "E_EMERGENCY_ON" : "E_NIGHT_MODE_ON");
    }
  } else {
    if (currentState == S_WARNING) {
      goToState(S_GREEN, 10000, "WARNING_EXIT");
    }
  }

  switch (currentState) {
    case S_GREEN:
      if (millis() - stateStart >= duration) {
        goToState(S_YELLOW, 3000, "E_TIMER_EXPIRE");
      }
      break;

    case S_YELLOW:
      if (millis() - stateStart >= duration) {
        if (pedRequest) {
          pedRequest = false;
          goToState(S_RED, 15000, "E_TIMER_EXPIRE (Pedestrian +5s)");
        } else {
          goToState(S_RED, 10000, "E_TIMER_EXPIRE");
        }
      }
      break;

    case S_RED:
      if (millis() - stateStart >= duration) {
        goToState(S_GREEN, 10000, "E_TIMER_EXPIRE");
      }
      break;

    case S_WARNING:
      if (millis() - blinkMillis >= duration) {
        blinkMillis = millis();
        yellowBlinkState = (yellowBlinkState == LOW) ? HIGH : LOW;
        digitalWrite(yellowPin, yellowBlinkState);
      }
      break;
  }
}

 
