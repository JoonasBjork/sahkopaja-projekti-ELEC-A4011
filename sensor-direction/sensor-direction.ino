#include <Servo.h>
#include "detection.h"

// Servo that aims the ultrasonic sensor
Servo radarServo;
// current servo position (degrees)
int radarServoPos = 0;

// Servo that aims the lighthouse's light
Servo lightServo;

void setup() {
  Serial.begin(115200);
  // Attach radarServo to pin 9 and lightServo to pin 10
  radarServo.attach(9);
  lightServo.attach(10);
}

// Find the closest object from the latest sweep and aim the light at it.
void aimLightAtClosest() {
  int dir = detectClosest();

  // If any object was detected
  if (dir >= 0) {
    lightServo.write(dir);
    Serial.print("Closest object at ");
    Serial.print(dir);
    Serial.println(" deg");
  } else {
    Serial.println("No object detected");
    // TODO: Turn off the light here since nothing is nearby? 
  }
}

void loop() {
  // Forward sweep
  for (radarServoPos = 0; radarServoPos <= 180; radarServoPos += 1) {
    radarServo.write(radarServoPos);

    // Wait for the servo to get into position before taking the measure
    delay(10);

    // Record the distance
    readDistanceAt(radarServoPos);
  }
  aimLightAtClosest();

  // Backward sweep
  for (radarServoPos = 180; radarServoPos > 0; radarServoPos -= 1) {
    radarServo.write(radarServoPos);

    // Wait for the servo to get into position before taking the measure
    delay(10);

    // Record the distance
    readDistanceAt(radarServoPos);
  }
  aimLightAtClosest();
}
