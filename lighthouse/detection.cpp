#include "detection.h"
#include <NewPing.h>

// The ultrasonic sensor
static NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

// Measurements for each angle (including d=0 and d=180)
// 0 means no response received
static int distances[181];

// Fire one ping and store the result
int readDistanceAt(int angle) {
  if (angle < 0 || angle > 180) return 0;
  distances[angle] = sonar.ping_cm();
  return distances[angle];
}

// Find the closest object and return the angle of its center.
int detectClosest() {
  // Find the angle of the measurement with the lowest distance
  int centerAngle = -1;
  int bestDist = 0;
  for (int angle = 0; angle <= 180; angle++) {
    int dist = distances[angle];

    // Set a new bestDist if we find a new closest distance or if the closest angle has not bee seen yet. 
    if (dist > 0 && (centerAngle == -1 || dist < bestDist)) {
      bestDist = dist;
      centerAngle = angle;
    }
  }

  // If no valid angle was found, do nothing
  // TODO: We could turn off the light when this occurs. 
  if (centerAngle == -1) return -1;

  // Grow left until we reach the end of the closest object
  int leftAngle = centerAngle;
  while (leftAngle > 0 && distances[leftAngle - 1] > 0 && abs(distances[leftAngle - 1] - bestDist) <= TOLERANCE) {
    leftAngle--;
  }

  // Grow right until we reach the end of the closest object
  int rightAngle = centerAngle;
  while (rightAngle < 180 && distances[rightAngle + 1] > 0 && abs(distances[rightAngle + 1] - bestDist) <= TOLERANCE) {
    rightAngle++;
  }

  // Aim at the middle of the closest object
  return (leftAngle + rightAngle) / 2;
}
