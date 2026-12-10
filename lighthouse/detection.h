#ifndef DETECTION_H
#define DETECTION_H

#include <Arduino.h>

// Pins used
#define TRIGGER_PIN  12
#define ECHO_PIN     11

// Maximum distance the sensor waits before moving onto the next measurement
#define MAX_DISTANCE 500

// Readings within TOLERANCE of the closest ping count are the same object.
#define TOLERANCE 15

// Take one distance reading at the given angle index and store it.
// Returns the distance in cm (0 = no response, or invalid angle).
int readDistanceAt(int angle);

// Retunr the angle of the closest object
int detectClosest();

#endif  // DETECTION_H
