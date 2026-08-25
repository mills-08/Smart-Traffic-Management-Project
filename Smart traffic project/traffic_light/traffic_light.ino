int red = 2;
int yellow = 3;
int green = 4;
char command;

void setup() {
  Serial.begin(9600);

  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);

  // Default state = RED
  digitalWrite(red, HIGH);
  digitalWrite(yellow, LOW);
  digitalWrite(green, LOW);
}

void loop() {
  if (Serial.available()) {
    command = Serial.read();

    if (command == 'E') {   // Emergency detected
      digitalWrite(red, LOW);
      digitalWrite(yellow, LOW);
      digitalWrite(green, HIGH);
    }

    if (command == 'N') {   // Normal traffic
      digitalWrite(red, HIGH);
      digitalWrite(yellow, LOW);
      digitalWrite(green, LOW);
    }
  }
}