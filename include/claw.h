#ifndef CLAW_H
#define CLAW_H

#include <Arduino.h>

// Claw control API.
// Handles base rotation, lift, wrist, and gripper via PCA9685 outputs.

// Initialize claw drivers and move all joints to home pose.
void clawBegin();
// Reset all claw joints to calibrated home angles.
void clawHome();

// Incremental base rotation controls.
void clawBaseLeft();
void clawBaseRight();
// Incremental lift controls.
void clawLiftUp();
void clawLiftDown();
// Incremental wrist controls.
void clawWristLeft();
void clawWristRight();
// Incremental gripper controls.
void clawGripOpen();
void clawGripClose();

#endif
