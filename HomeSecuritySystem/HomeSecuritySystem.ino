#define TRIG_PIN 7
#define ECHO_PIN 8
#define BUZZER_PIN 11

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
}

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  long distance = getDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < 30) {
    // closer = higher pitch
    if (distance < 10) {
      tone(BUZZER_PIN, 2000); // 2 kHz
    } else if (distance < 20) {
      tone(BUZZER_PIN, 1500); // 1.5 kHz
    } else {
      tone(BUZZER_PIN, 1000); // 1 kHz
    }
  } else {
    noTone(BUZZER_PIN); // buzzer OFF
  }

  delay(100);
}
