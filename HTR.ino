
#include <Servo.h>

Servo launcherServoX;  // Horizontal movement (pin 5)
Servo launcherServoY;  // Vertical movement (pin 2)

const int trigPin = 9;
const int echoPin = 10;

const int launcherServoXPin = 5;
const int launcherServoYPin = 2;

const int launcherXCenter = 100;
const int launcherYCenter = 90;

const int launcherXRange = 180;
const int launcherYRange = 180;

void setup() {
  launcherServoX.attach(launcherServoXPin);
  launcherServoY.attach(launcherServoYPin);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  launcherServoX.write(launcherXCenter);
  launcherServoY.write(launcherYCenter);

  Serial.begin(9600);
}

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

void loop() {
  long distance = getDistance();
  Serial.print("DIST:");
  Serial.println(distance);

  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');
    int commaIndex = data.indexOf(',');
    if (commaIndex > 0) {
      int angleX = data.substring(0, commaIndex).toInt();
      int angleY = data.substring(commaIndex + 1).toInt();
      
      angleX = constrain(angleX, 0, launcherXRange);
      angleY = constrain(angleY, 0, launcherYRange);

      launcherServoX.write(angleX);
      launcherServoY.write(angleY);
    }
  }
}
