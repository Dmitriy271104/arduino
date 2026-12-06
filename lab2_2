const int redPin = 10;
const int yellowPin = 9;
const int greenPin = 8;
const int buttonPin = 2;
const int emergPin = 3;

enum State { S_GREEN, S_YELLOW, S_RED, S_WARNING, NUM_STATES };
enum Event { E_NONE, E_TIMER, E_PED, E_EMERGENCY_ON, E_EMERGENCY_OFF, E_NIGHT_TOGGLE, NUM_EVENTS };

State currentState = S_GREEN;
unsigned long stateStart = 0;
unsigned long stateDur = 0;
unsigned long blinkMillis = 0;
int yellowBlinkState = LOW;

bool pedRequest = false;
bool emergencyActive = false;
bool nightActive = false;

int lastBtnReading = HIGH;
int stableBtnState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long pressStartTime = 0;
bool longPressHandled = false;

const char* stateNames[] = { "S_GREEN", "S_YELLOW", "S_RED", "S_WARNING" };

typedef void (*Handler)(void);
Handler fsmTable[NUM_STATES][NUM_EVENTS];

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

void changeState(State s, unsigned long dur, const char* reason) {
  currentState = s;
  stateDur = dur;
  stateStart = millis();
  setOutputsForState(s);

  Serial.print("[");
  Serial.print(stateStart);
  Serial.print(" ms] State: ");
  Serial.print(stateNames[s]);
  Serial.print(" | Reason: ");
  Serial.println(reason);
}

void onGreenTimer() {
  changeState(S_YELLOW, 3000, "E_TIMER");
}

void onYellowTimer() {
  if (pedRequest) {
    pedRequest = false;
    changeState(S_RED, 15000, "E_TIMER (Pedestrian +5s)");
  } else {
    changeState(S_RED, 10000, "E_TIMER");
  }
}

void onRedTimer() {
  changeState(S_GREEN, 10000, "E_TIMER");
}

void onWarningTimer() {
  yellowBlinkState = (yellowBlinkState == LOW) ? HIGH : LOW;
  digitalWrite(yellowPin, yellowBlinkState);
  stateStart = millis();
}

void onPedButton() {
  pedRequest = true;
  Serial.println("Event: E_PED_REQ flagged");
}

void onAnyEmergencyOn() {
  emergencyActive = true;
  if (currentState != S_WARNING) {
    changeState(S_WARNING, 500, "E_EMERGENCY_ON");
  }
}

void onWarningEmergencyOff() {
  emergencyActive = false;
  if (!nightActive) {
    changeState(S_GREEN, 10000, "E_EMERGENCY_OFF");
  }
}

void onNightToggle() {
  nightActive = !nightActive;
  if (nightActive) {
    if (currentState != S_WARNING) {
      changeState(S_WARNING, 500, "E_NIGHT_MODE_ON");
    }
  } else if (!emergencyActive) {
    changeState(S_GREEN, 10000, "E_NIGHT_MODE_OFF");
  }
}

void setupTable() {
  for (int s = 0; s < NUM_STATES; ++s) {
    for (int e = 0; e < NUM_EVENTS; ++e) {
      fsmTable[s][e] = NULL;
    }
  }

  fsmTable[S_GREEN][E_TIMER] = onGreenTimer;
  fsmTable[S_YELLOW][E_TIMER] = onYellowTimer;
  fsmTable[S_RED][E_TIMER] = onRedTimer;
  fsmTable[S_WARNING][E_TIMER] = onWarningTimer;

  fsmTable[S_GREEN][E_PED] = onPedButton;
  fsmTable[S_YELLOW][E_PED] = onPedButton;
  fsmTable[S_RED][E_PED] = onPedButton;

  for (int s = 0; s < NUM_STATES; ++s) {
    fsmTable[s][E_EMERGENCY_ON] = onAnyEmergencyOn;
    fsmTable[s][E_NIGHT_TOGGLE] = onNightToggle;
  }
  fsmTable[S_WARNING][E_EMERGENCY_OFF] = onWarningEmergencyOff;
}

Event pollEvent() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == '1' && !emergencyActive) return E_EMERGENCY_ON;
    if (cmd == '0' && emergencyActive) return E_EMERGENCY_OFF;
  }

  bool pinEmerg = (digitalRead(emergPin) == LOW);
  if (pinEmerg && !emergencyActive) return E_EMERGENCY_ON;
  if (!pinEmerg && emergencyActive && Serial.available() == 0) {
  }

  int reading = digitalRead(buttonPin);
  if (reading != lastBtnReading) {
    lastDebounceTime = millis();
  }

  Event btnEvent = E_NONE;
  if ((millis() - lastDebounceTime) > 50) {
    if (reading != stableBtnState) {
      stableBtnState = reading;
      if (stableBtnState == LOW) {
        pressStartTime = millis();
        longPressHandled = false;
      } else {
        if (!longPressHandled) {
          btnEvent = E_PED;
        }
      }
    }
  }

  if (stableBtnState == LOW && !longPressHandled && (millis() - pressStartTime >= 1500)) {
    longPressHandled = true;
    btnEvent = E_NIGHT_TOGGLE;
  }

  lastBtnReading = reading;
  if (btnEvent != E_NONE) return btnEvent;

  if (millis() - stateStart >= stateDur) {
    return E_TIMER;
  }

  return E_NONE;
}

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(emergPin, INPUT_PULLUP);
  Serial.begin(9600);

  setupTable();
  changeState(S_GREEN, 10000, "INIT");
}

void loop() {
  Event ev = pollEvent();
  if (ev != E_NONE) {
    Handler h = fsmTable[currentState][ev];
    if (h) h();
  }
}
