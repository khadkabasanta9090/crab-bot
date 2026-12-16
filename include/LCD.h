#ifndef LCD_H
#define LCD_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// LCD face/status renderer for robot UI feedback.

class LCD {
public:
    LCD();

    // Initialize display and draw startup overlay.
    void begin();
    // Draw neutral expression.
    void faceNeutral();
    // Draw happy expression.
    void faceHappy();
    // Draw angry expression.
    void faceAngry();
    // Perform one blink animation.
    void blink();
    // Non-blocking periodic UI update.
    void update();
    // Show large center number for quick counters/commands.
    void showNumber(int n);                                                                              // EDITED BY CLAUDE - d-pad number display
    // Update top-bar IP overlay text.
    void setIpAddress(const String &ip);
    // Push one status line into scrolling on-screen log.
    void logStatus(const String &line);
    // Force happy face for a hold interval in milliseconds.
    void forceHappy(uint16_t holdMs = 1500);

    volatile int dpadCmd = 0;     // 0=none, 1=up, 2=down, 3=reset                                      // EDITED BY CLAUDE - d-pad command from web
    int counter = 0;                                                                                     // EDITED BY CLAUDE - d-pad counter
    bool numberMode = false;                                                                             // EDITED BY CLAUDE - true when showing number

private:
    // Screen center for 240x320
    static const int CX = 160;
    static const int CY = 120;

    // Eye parameters
    int eyeSize    = 85;
    int eyeRadius  = 16;
    int eyeOffsetX = 80;
    int eyeY       = 100;

    // Mouth parameters
    int mouthY = 180;
    int mouthW = 100;

    Adafruit_ST7789 tft;

    void drawEye(int cx, int cy, int size, int r, uint16_t color);
    void clearEye(int cx, int cy, int size, int r);
    void drawEyes();
    void clearEyes();

    void drawMouthNeutral(uint16_t color);
    void drawMouthHappy(uint16_t color);
    void drawMouthAngry(uint16_t color);

    unsigned long lastBlink = 0;   // tracks last blink time
    bool eyeClosed = false;        // true if eyes are currently closed
    
    enum Face { NEUTRAL, HAPPY, ANGRY };
    Face currentFace = NEUTRAL;
    unsigned long lastFaceChange = 0;
    unsigned long happyUntilMs = 0;

    static const uint8_t MAX_LOG_LINES = 8;
    String ipAddress;
    String logLines[MAX_LOG_LINES];
    uint8_t logLineCount = 0;

    void drawIpOverlay();
    void redrawLogArea();
};

#endif