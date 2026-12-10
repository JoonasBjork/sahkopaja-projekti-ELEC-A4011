#include <Servo.h>
#include "detection.h"

// Servo that aims the ultrasonic sensor
Servo radarServo;
// current servo position (degrees)
int radarServoPos = 0;

// Servo that aims the lighthouse's light
Servo lightServo;

// Piezo buzzer pin
#define BUZZER_PIN 6

// Closer than this (cm), the buzzer pulses on and off. Otherwise it is silent.
#define BUZZER_ALARM_CM 20
// Half-period of the on/off pulsing (ms)
#define BUZZER_PULSE_MS 250

// Last reading of the previous sweep (cm). 0 = no response.
int buzzerDistance = 0;

// Remember the distance that controls the buzzer until the next update.
void updateBuzzer(int distanceCm) {
  buzzerDistance = distanceCm;
}

// Drive the buzzer from buzzerDistance. Call often (every sweep step).
void serviceBuzzer() {
  // 0 means no echo, so only 1..19 cm triggers the alarm
  if (buzzerDistance > 0 && buzzerDistance < BUZZER_ALARM_CM) {
    bool on = (millis() / BUZZER_PULSE_MS) % 2 == 0;
    // Passive piezos need an oscillating signal to make a tone. A steady HIGH
    // only clicks. analogWrite gives a ~980 Hz square wave on pin 6.
    analogWrite(BUZZER_PIN, on ? 128 : 0);
  } else {
    analogWrite(BUZZER_PIN, 0);
  }
}

void setup() {
  pinMode(3, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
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
  int lastDistance = 0;

  // Forward sweep
  for (radarServoPos = 0; radarServoPos <= 180; radarServoPos += 1) {
    radarServo.write(radarServoPos);

    // LED on for the first half of the sweep (0-90 deg), off for the second half
    digitalWrite(3, radarServoPos <= 90 ? HIGH : LOW);

    // Wait for the servo to get into position before taking the measure
    delay(10);
    serviceBuzzer();

    // Record the distance
    lastDistance = readDistanceAt(radarServoPos);
  }
  updateBuzzer(lastDistance);
  aimLightAtClosest();

  // Backward sweep
  for (radarServoPos = 180; radarServoPos > 0; radarServoPos -= 1) {
    radarServo.write(radarServoPos);

    // LED on for the first half of the sweep (180-91 deg), off for the second half
    digitalWrite(3, radarServoPos > 90 ? HIGH : LOW);

    // Wait for the servo to get into position before taking the measure
    delay(10);
    serviceBuzzer();

    // Record the distance
    lastDistance = readDistanceAt(radarServoPos);
  }
  updateBuzzer(lastDistance);
  aimLightAtClosest();
}
