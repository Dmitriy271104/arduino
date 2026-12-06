const int ledPin = 10;
const int buttonPin = 2;
const int potPin = A0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  if (digitalRead(buttonPin) == HIGH) {
    int potValue = analogRead(potPin);
    int brightness = map(potValue, 0, 1023, 0, 255);
    
    analogWrite(ledPin, brightness);
    Serial.println(potValue);
  } else {
    Serial.println("Изменение яркости невозможно!");
  }
  
  delay(100);
}
