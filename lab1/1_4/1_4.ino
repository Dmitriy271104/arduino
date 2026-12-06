const int LED = 13;
const int BTN = 2;

bool ledState = false;
bool lastBtn = HIGH;      // предыдущее состояние кнопки
unsigned long lastChange = 0;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  bool btn = digitalRead(BTN);

  // фиксируем момент нажатия (HIGH -> LOW) с антидребезгом
  if (lastBtn == HIGH && btn == LOW && millis() - lastChange > 50) {
    ledState = !ledState;
    digitalWrite(LED, ledState);
    lastChange = millis();
    Serial.println(ledState ? "Светодиод горит" : "Светодиод не горит");
  }
  lastBtn = btn;
}