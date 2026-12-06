const int redPin = 10;
const int yellowPin = 9;
const int greenPin = 8;
const int buttonPin = 2;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  digitalWrite(greenPin, HIGH);

  if (digitalRead(buttonPin) == LOW) {
    delay(5000);

    digitalWrite(greenPin, LOW);
    delay(500);
    digitalWrite(greenPin, HIGH);
    delay(500);
    digitalWrite(greenPin, LOW);
    delay(500);
    digitalWrite(greenPin, HIGH);
    delay(500);
    digitalWrite(greenPin, LOW);
    delay(500);
    digitalWrite(greenPin, HIGH);
    delay(500);
    digitalWrite(greenPin, LOW);

    digitalWrite(yellowPin, HIGH);
    delay(1000);
    digitalWrite(yellowPin, LOW);

    digitalWrite(redPin, HIGH);
    delay(4000);

    digitalWrite(yellowPin, HIGH);
    delay(1000);

    digitalWrite(redPin, LOW);
    digitalWrite(yellowPin, LOW);
  }
}
