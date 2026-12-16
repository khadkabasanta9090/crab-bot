#include <Arduino.h>
#include "crab_legs.h"
#include "iot_dashboard.h"
#include "WiFi.h"
#include "LCD.h"
#include "microphone.h"
#include "claw.h"
#include "speaker.h"
#include "touch.h"
#include "pinConfiguration.h"

// Main firmware orchestration.
// Coordinates gait updates, sensors, LCD, web control, and speaker triggers.

LCD lcd;
Microphone mic;
TouchSensor touchSensor;

static float gaitPhaseForLeg(uint8_t legIndex, bool rightSide, float globalPhase) {
    // Tripod gait grouping for synchronized alternating leg sets.
    // Requested tripod sets:
    // Set A: LM + RF + RR move together.
    // Set B: LF + LR + RM move together.
    bool setA = (!rightSide && (legIndex == 1)) ||
                (rightSide && (legIndex == 0 || legIndex == 2));
    float phase = setA ? globalPhase : (globalPhase + 0.5f);
    if (phase >= 1.0f) phase -= 1.0f;
    return phase;
}

static void updateWalkGait() {
    // Generate a time-based tripod gait and map each leg to an XYZ target.
    const float cycleMs = 1000.0f;
    const float stanceRatio = 0.50f;
    const float xCenter = 98.0f;
    const float stepLen = 34.0f;
    const float zStand = -52.0f;
    const float zLift = 30.0f;
    const float yAmplitude = 14.0f;
    const float lateralShift = 8.0f;

    WalkCommand command = getWalkCommand();

    if (command == WALK_STOP) {
        for (uint8_t leg = 0; leg < 3; ++leg) {
            for (uint8_t side = 0; side < 2; ++side) {
                bool rightSide = (side == 1);
                moveLegToXYZ(leg, rightSide, xCenter, 40.0f, -70.0f);
            }
        }
        return;
    }

    float phaseDirection = (command == WALK_BACKWARD) ? -1.0f : 1.0f;
    float commandYOffset = 0.0f;
    if (command == WALK_LEFT) {
        commandYOffset = -lateralShift;
    } else if (command == WALK_RIGHT) {
        commandYOffset = lateralShift;
    }

    float globalPhase = fmodf(((float)millis() / cycleMs) * phaseDirection, 1.0f);
    if (globalPhase < 0.0f) {
        globalPhase += 1.0f;
    }

    for (uint8_t leg = 0; leg < 3; ++leg) {
        for (uint8_t side = 0; side < 2; ++side) {
            bool rightSide = (side == 1);
            float phase = gaitPhaseForLeg(leg, rightSide, globalPhase);

            float x;
            float y;
            float z;

            if (phase < stanceRatio) {
                float u = phase / stanceRatio;
                x = xCenter + (0.5f - u) * stepLen;
                y = (rightSide ? -1.0f : 1.0f) * yAmplitude * (0.5f - u) + commandYOffset;
                z = zStand;
            } else {
                float u = (phase - stanceRatio) / (1.0f - stanceRatio);
                x = xCenter + (u - 0.5f) * stepLen;
                y = (rightSide ? -1.0f : 1.0f) * yAmplitude * (u - 0.5f) + commandYOffset;
                z = zStand + sinf(u * PI) * zLift;
            }

            moveLegToXYZ(leg, rightSide, x, y, z);
        }
    }
}

void lcdTask(void *param) {
    while(true) {
        lcd.update();               // handle blinking, animations
        vTaskDelay(100 / portTICK_PERIOD_MS); // non-blocking delay
    }
}

void micTask(void *param) {
    while(true) {
        mic.lastLevel = mic.readAverage();                                                // EDITED BY CLAUDE
        Serial.println(mic.lastLevel);                                                      // EDITED BY CLAUDE
        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}

void setup() 
{
    // Hardware and subsystem initialization order matters for visible boot logs.
    Serial.begin(115200);
    lcd.begin();                  // Initialize LCD first so startup logs can be shown

    //iotDashboardBegin("BELL018","29442A37321C");
    iotDashboardBegin("SUJAN","ssssssss");

    crab_legs_pin();              // Initialize crab legs
    clawBegin();                  // Initialize claw servos
    updateWalkGait();             // Start from a valid IK pose

    mic.begin();
    lcd.logStatus("I2S Microphone initialized");
    delay(200);                  // Wait a bit before testing

    speakerBegin();
    lcd.logStatus("Speaker I2S initialized");

    touchSensor.begin(TOUCH_GPIO_PIN, 0);
    lcd.logStatus("Touch sensor initialized");

    // Run LCD and mic in separate tasks
    xTaskCreatePinnedToCore(lcdTask, "LCD_Task", 4096, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(micTask, "Mic_Task", 4096, NULL, 1, NULL, 1);
}

void loop()
{
    // Touch drives face feedback and press/release speaker behavior.
    static bool wasTouching = false;

    touchSensor.update();
    bool touchingNow = touchSensor.isTouched();

    if (touchingNow) {
        // Keep extending happy state while the touch wire is held.
        lcd.forceHappy(250);
    }

    if (touchingNow && !wasTouching) {
        speakerStartMelody();
    } else if (!touchingNow && wasTouching) {
        speakerStopMelody();
    }
    wasTouching = touchingNow;

    updateWalkGait();
    iotDashboardLoop();
    vTaskDelay(10 / portTICK_PERIOD_MS); // tiny non-blocking delay
}