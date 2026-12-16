#include <Wire.h>
#include <math.h>
#include <Adafruit_PWMServoDriver.h>
#include "crab_legs.h"
#include "pinConfiguration.h"

// Leg subsystem implementation.
// Handles servo driver setup, IK solving, and per-leg XYZ commands.


// Servo pulse range (adjust after testing)
#define SERVO_MIN 100
#define SERVO_MAX 500

// Servo frequency (Hz)
#define SERVO_FREQ 50

Adafruit_PWMServoDriver pwm1 = Adafruit_PWMServoDriver(0x40);
Adafruit_PWMServoDriver pwm2 = Adafruit_PWMServoDriver(0x41);

static volatile WalkCommand gWalkCommand = WALK_FORWARD;

static float clampf(float value, float minValue, float maxValue)
{
  // Utility clamp used by IK and servo angle conversion.
  if (value < minValue) return minValue;
  if (value > maxValue) return maxValue;
  return value;
}

static int angleToServoRange(float angleDeg)
{
  return (int)clampf(angleDeg, 0.0f, 180.0f);
}

static uint8_t legChannels[3][3] = {
  {L_FRONT_HIP_YAW, L_FRONT_HIP_PITCH, L_FRONT_KNEE},
  {L_MID_HIP_YAW,   L_MID_HIP_PITCH,   L_MID_KNEE},
  {L_BACK_HIP_YAW,  L_BACK_HIP_PITCH,  L_BACK_KNEE}
};

// [side][leg][joint] side: 0=left, 1=right. joint: 0=hip, 1=middle, 2=tibia.
static bool legReverse[2][3][3] = {
  {
    {false, false, false},
    {false, false, false},
    {false, false, false}
  },
  {
    {true, false, true},
    {true, false, true},
    {true, false, true}
  }
};

// Knee offset keeps tibia strongly tucked for a walkable bent stance.
static int legOffsetDeg[2][3][3] = {
  {
    {0, 0, -55},
    {0, 0, -55},
    {0, 0, -55}
  },
  {
    {0, 0, -55},
    {0, 0, -55},
    {0, 0, -55}
  }
};

// Convert angle (0–180°) to PCA9685 pulse length
uint16_t angleToPulse(int angle) 
{
  return map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
}

void crab_legs_pin() 
{
  // Initialize both PCA9685 boards and center all channels.
  Wire.begin(SERVO_SDA_GPIO , SERVO_SCL_GPIO);
  pwm1.begin();
  pwm2.begin();
  pwm1.setPWMFreq(SERVO_FREQ);
  pwm2.setPWMFreq(SERVO_FREQ);

  delay(10);

  // ============================================================
  // ACTIVE: 90-DEGREE SERVO CENTERING
  // ============================================================

  int angle = 90;

  // LEFT SIDE (channels 0–8)
  for (int ch = 0; ch < 9; ch++) {
      pwm1.setPWM(ch, 0, angleToPulse(angle));
  }

  // RIGHT SIDE (channels 0–8)
  // Hip yaw reversed: channels 0, 3, 6
  for (int ch = 0; ch < 9; ch++) {
      bool isHipYaw = (ch == 0 || ch == 3 || ch == 6);
      uint16_t pulse = isHipYaw 
                       ? map(angle, 0, 180, SERVO_MAX, SERVO_MIN)  // reversed
                       : angleToPulse(angle);                      // normal
      pwm2.setPWM(ch, 0, pulse);
  }
}

void setServo(uint8_t channel, int angle, bool rightSide, bool reversed)
{
  int clampedAngle = angleToServoRange((float)angle);
  int outputAngle = reversed ? (180 - clampedAngle) : clampedAngle;
  uint16_t pulse = angleToPulse(outputAngle);

  if (rightSide) {
    pwm2.setPWM(channel, 0, pulse);
  } else {
    pwm1.setPWM(channel, 0, pulse);
  }
}

void setWalkCommand(WalkCommand command)
{
  gWalkCommand = command;
}

WalkCommand getWalkCommand()
{
  return gWalkCommand;
}

LegIKResult solveLegIK(float xMm, float yMm, float zMm)
{
  // Standard 3DOF leg IK with coxa offset and femur/tibia law-of-cosines solve.
  LegIKResult out = {};

  const float L1 = LEG_COXA_MM;
  const float L2 = 70.0f;
  const float L3 = LEG_TIBIA_MM;

  float Q1 = atan2f(yMm, xMm);
  float r = sqrtf((xMm * xMm) + (yMm * yMm)) - L1;

  float D = (r * r + zMm * zMm - L2 * L2 - L3 * L3) / (2.0f * L2 * L3);
  out.reachable = (D >= -1.0f && D <= 1.0f);
  D = clampf(D, -1.0f, 1.0f);

  float Q3 = atan2f(-sqrtf(1.0f - D * D), D);
  float alpha = atan2f(zMm, r);
  float beta = atan2f(L3 * sinf(Q3), L2 + L3 * cosf(Q3));
  float Q2 = alpha - beta;

  const float RAD2DEG = 180.0f / PI;
  float Q1d = Q1 * RAD2DEG;
  float Q2d = Q2 * RAD2DEG;
  float Q3d = Q3 * RAD2DEG;

  float k1 = -1.0f;
  float k2 = 1.0f;
  float k3 = -1.0f;

  out.hipYawDeg = clampf(90.0f + (k1 * Q1d), 0.0f, 180.0f);
  out.hipPitchDeg = clampf(90.0f + (k2 * Q2d), 0.0f, 180.0f);
  out.kneeDeg = clampf(90.0f + (k3 * Q3d), 0.0f, 180.0f);

  return out;
}

bool moveLegToXYZ(uint8_t legIndex, bool rightSide, float xMm, float yMm, float zMm)
{
  if (legIndex > 2) {
    return false;
  }

  LegIKResult ik = solveLegIK(xMm, yMm, zMm);
  uint8_t sideIndex = rightSide ? 1 : 0;

  uint8_t yawCh = legChannels[legIndex][0];
  uint8_t pitchCh = legChannels[legIndex][1];
  uint8_t kneeCh = legChannels[legIndex][2];

  int yawAngle = angleToServoRange(ik.hipYawDeg + legOffsetDeg[sideIndex][legIndex][0]);
  int pitchAngle = angleToServoRange(ik.hipPitchDeg + legOffsetDeg[sideIndex][legIndex][1]);
  int kneeAngle = angleToServoRange(ik.kneeDeg + legOffsetDeg[sideIndex][legIndex][2]);

  setServo(yawCh, yawAngle, rightSide, legReverse[sideIndex][legIndex][0]);
  setServo(pitchCh, pitchAngle, rightSide, legReverse[sideIndex][legIndex][1]);
  setServo(kneeCh, kneeAngle, rightSide, legReverse[sideIndex][legIndex][2]);

  return ik.reachable;
}


// ============================================================
// ORIGINAL MOVEMENT CODE — COMMENTED OUT (PRESERVED)
// ============================================================

/*
void crab_legs_test_run() 
{
  // Phase 1: Initialize position
  for (int i = 0; i <= 100; i++) 
  {
    setServo(0, 70);
    setServo(1, 90);
    setServo(2, 100 - (0.4 * i));
    setServo(3, 110 + (0.2 * i));
    setServo(4, 80 + (0.3 * i));
    setServo(5, 90 - (0.2 * i));
    delay(4);
  }

  // Phase 2: Transition movement
  for (int i = 0; i <= 100; i++) 
  {
    setServo(0, 100 + (0.3 * i));
    setServo(1, 90 - (0.5 * i));
    setServo(2, 70 - (0.1 * i));
    setServo(3, 130 + (0.4 * i));
    setServo(4, 110 + (0.2 * i));
    setServo(5, 60 + (0.3 * i));
    delay(4);
  }

  // Phase 3: Extended movement
  for (int i = 0; i <= 100; i++) 
  {
    setServo(0, 130 - (0.6 * i));
    setServo(1, 40 + (0.5 * i));
    setServo(2, 80 + (0.3 * i));
    setServo(3, 170 - (0.4 * i));
    setServo(4, 130 - (0.2 * i));
    setServo(5, 90 + (0.4 * i));
    delay(8);
  }
}
*/

