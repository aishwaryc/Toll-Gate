#include <Servo.h>

Servo myservo;   
int pos = 0;
int cm = 0;

// Function to read ultrasonic distance/.....
long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT); 
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  return pulseIn(echoPin, HIGH);
}

void setup() {
  myservo.attach(9);  // Attach servo to pin 9
  Serial.begin(9600);
  myservo.write(0);   // Start with servo in the closed position
}

void loop() {
  cm = 0.01723 * readUltrasonicDistance(6, 7); // Convert pulse duration to cm

  Serial.print(cm);
  Serial.println(" cm");

  if (cm < 30) {
    // Object detected: open the servo
    myservo.write(120); // Open position
    Serial.println("Object detected! Servo opened.");
  } 
  else {
    // No object detected: close the servo
    myservo.write(0);   // Closed position
    Serial.println("No object detected. Servo closed.");
  }

  delay(2000); // Delay to prevent jittering
}
