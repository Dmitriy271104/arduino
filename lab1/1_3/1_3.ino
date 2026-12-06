const int LED = 13;
const int BTN = 2;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  bool pressed = (digitalRead(BTN) == LOW); // кнопка нажата?
  digitalWrite(LED, pressed ? HIGH : LOW);  // светодиод = состояние кнопки

  if (pressed) Serial.println("Кнопка нажата");
  else         Serial.println("Кнопка не нажата");

  delay(100); // антидребезг + не засорять консоль
}