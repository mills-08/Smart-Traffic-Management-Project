// Pin connections
int red = 2;
int yellow = 3;
int green = 4;

void setup() {
  Serial.begin(9600);

  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);

  // Default: RED ON
  digitalWrite(red, HIGH);
  digitalWrite(yellow, LOW);
  digitalWrite(green, LOW);
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    // EMERGENCY DETECTED → GREEN
    if (command == 'G') {
      digitalWrite(red, LOW);
      digitalWrite(yellow, LOW);
      digitalWrite(green, HIGH);
    }

    // NO EMERGENCY → RED
    if (command == 'R') {
      digitalWrite(red, HIGH);
      digitalWrite(yellow, LOW);
      digitalWrite(green, LOW);
    }
  }
}