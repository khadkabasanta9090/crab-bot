#include "claw.h"

// Claw actuator implementation.
// Provides incremental joint motion and home-position management.

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#include "pinConfiguration.h"

static constexpr uint8_t CLAW_BASE_CHANNEL = 9;
static constexpr uint8_t CLAW_LIFT_CHANNEL = 10;
static constexpr uint8_t CLAW_GRIP_CHANNEL = 11;
static constexpr uint8_t CLAW_WRIST_CHANNEL = 9;

static constexpr uint8_t CLAW_BASE_BOARD = 0;
static constexpr uint8_t CLAW_LIFT_BOARD = 0;
static constexpr uint8_t CLAW_GRIP_BOARD = 0;
static constexpr uint8_t CLAW_WRIST_BOARD = 1;

static constexpr int SERVO_MIN = 100;
static constexpr int SERVO_MAX = 500;
static constexpr int SERVO_FREQ = 50;

static constexpr int BASE_HOME = 90;
static constexpr int LIFT_HOME = 90;
static constexpr int WRIST_HOME = 90;
static constexpr int GRIP_HOME = 35;

static constexpr int STEP_DEGREES = 6;

static Adafruit_PWMServoDriver clawBoard0(0x40);
static Adafruit_PWMServoDriver clawBoard1(0x41);

static int baseAngle = BASE_HOME;
static int liftAngle = LIFT_HOME;
static int wristAngle = WRIST_HOME;
static int gripAngle = GRIP_HOME;

static int clampAngle(int angle)
{
	// Keep servo commands in valid mechanical range.
	if (angle < 0) {
		return 0;
	}
	if (angle > 180) {
		return 180;
	}
	return angle;
}

static uint16_t angleToPulse(int angle)
{
	return map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
}

static void writeServo(uint8_t board, uint8_t channel, int angle)
{
	uint16_t pulse = angleToPulse(clampAngle(angle));
	if (board == 0) {
		clawBoard0.setPWM(channel, 0, pulse);
	} else {
		clawBoard1.setPWM(channel, 0, pulse);
	}
}

static void applyClawPositions()
{
	writeServo(CLAW_BASE_BOARD, CLAW_BASE_CHANNEL, baseAngle);
	writeServo(CLAW_LIFT_BOARD, CLAW_LIFT_CHANNEL, liftAngle);
	writeServo(CLAW_WRIST_BOARD, CLAW_WRIST_CHANNEL, wristAngle);
	writeServo(CLAW_GRIP_BOARD, CLAW_GRIP_CHANNEL, gripAngle);
}

static void stepBase(int delta)
{
	baseAngle = clampAngle(baseAngle + delta);
	writeServo(CLAW_BASE_BOARD, CLAW_BASE_CHANNEL, baseAngle);
}

static void stepLift(int delta)
{
	liftAngle = clampAngle(liftAngle + delta);
	writeServo(CLAW_LIFT_BOARD, CLAW_LIFT_CHANNEL, liftAngle);
}

static void stepWrist(int delta)
{
	wristAngle = clampAngle(wristAngle + delta);
	writeServo(CLAW_WRIST_BOARD, CLAW_WRIST_CHANNEL, wristAngle);
}

static void stepGrip(int delta)
{
	gripAngle = clampAngle(gripAngle + delta);
	writeServo(CLAW_GRIP_BOARD, CLAW_GRIP_CHANNEL, gripAngle);
}

void clawBegin()
{
	// Use shared I2C bus to configure both PCA9685 boards.
	Wire.begin(SERVO_SDA_GPIO, SERVO_SCL_GPIO);
	clawBoard0.begin();
	clawBoard1.begin();
	clawBoard0.setPWMFreq(SERVO_FREQ);
	clawBoard1.setPWMFreq(SERVO_FREQ);
	delay(10);
	clawHome();
}

void clawHome()
{
	baseAngle = BASE_HOME;
	liftAngle = LIFT_HOME;
	wristAngle = WRIST_HOME;
	gripAngle = GRIP_HOME;
	applyClawPositions();
}

void clawBaseLeft()
{
	stepBase(-STEP_DEGREES);
}

void clawBaseRight()
{
	stepBase(STEP_DEGREES);
}

void clawLiftUp()
{
	stepLift(-STEP_DEGREES);
}

void clawLiftDown()
{
	stepLift(STEP_DEGREES);
}

void clawWristLeft()
{
	stepWrist(-STEP_DEGREES);
}

void clawWristRight()
{
	stepWrist(STEP_DEGREES);
}

void clawGripOpen()
{
	stepGrip(STEP_DEGREES);
}

void clawGripClose()
{
	stepGrip(-STEP_DEGREES);
}
