const int redPin = 10;
const int yellowPin = 9;
const int greenPin = 8;
const int totalTime = 6;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  for (int i = totalTime; i > 0; i--) {
    Serial.print("Зеленый: ");
    Serial.println(i);
    
    if (i <= 3) {
      digitalWrite(greenPin, LOW);
      delay(500);
      digitalWrite(greenPin, HIGH);
      delay(500);
    } else {
      digitalWrite(greenPin, HIGH);
      delay(1000);
    }
  }
  digitalWrite(greenPin, LOW);

  digitalWrite(yellowPin, HIGH);
  delay(1000);
  digitalWrite(yellowPin, LOW);

  digitalWrite(redPin, HIGH);
  for (int i = totalTime; i > 0; i--) {
    Serial.print("Красный: ");
    Serial.println(i);
    
    if (i == 1) {
      digitalWrite(yellowPin, HIGH);
    }
    delay(1000);
  }
  digitalWrite(redPin, LOW);
  digitalWrite(yellowPin, LOW);
}
