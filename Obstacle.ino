#define TRIG  A4  
#define ECHO  A5

long duration;
float distance;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.println("Ultrasonic Ready");
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH);

  distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < 30) {
    reverseRobot();        
  } 
  else {
    moveForward();           
  }

  delay(80);
}

void moveForward() {
  digitalWrite(1, HIGH); digitalWrite(2, LOW);  analogWrite(3, 80);
  digitalWrite(12, HIGH); digitalWrite(13, LOW); analogWrite(11, 80);
}

void reverseRobot() {
  digitalWrite(1, LOW); digitalWrite(2, HIGH);  analogWrite(3, 160);
  digitalWrite(12, LOW); digitalWrite(13, HIGH); analogWrite(11, 150);

  delay(500);

  stopMotors();
}

void stopMotors() {
  analogWrite(3, 0);
  analogWrite(11, 0);

  digitalWrite(1, LOW);
  digitalWrite(2, LOW);

  digitalWrite(12, LOW);
  digitalWrite(13, LOW);
}
