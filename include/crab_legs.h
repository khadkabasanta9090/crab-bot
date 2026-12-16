#ifndef CRAB_LEGS_H
#define CRAB_LEGS_H

#include <Arduino.h>

// Hexapod leg kinematics and low-level servo motion interface.

// Leg geometry in millimeters
constexpr float LEG_COXA_MM = 45.0f;
constexpr float LEG_FEMUR_MM = 69.5f;
constexpr float LEG_TIBIA_MM = 72.0f;

// One leg inverse-kinematics solution in degrees.
struct LegIKResult {
	float hipYawDeg;
	float hipPitchDeg;
	float kneeDeg;
	bool reachable;
};

// High-level gait commands used by the main walking loop.
enum WalkCommand : uint8_t {
	WALK_STOP = 0,
	WALK_FORWARD = 1,
	WALK_BACKWARD = 2,
	WALK_LEFT = 3,
	WALK_RIGHT = 4,
};

// Initialize PCA9685 boards and center all leg servos.
void crab_legs_pin();
// Legacy test routine kept for manual motion experiments.
void crab_legs_test_run();
// Write one servo angle with side/reversal handling.
void setServo(uint8_t channel, int angle, bool rightSide = false, bool reversed = false);
// Set current gait command shared with gait update logic.
void setWalkCommand(WalkCommand command);
// Read current gait command.
WalkCommand getWalkCommand();

// Solve IK for one leg target position.
LegIKResult solveLegIK(float xMm, float yMm, float zMm);
// Move one leg to XYZ target; returns whether target was reachable.
bool moveLegToXYZ(uint8_t legIndex, bool rightSide, float xMm, float yMm, float zMm);

#endif
