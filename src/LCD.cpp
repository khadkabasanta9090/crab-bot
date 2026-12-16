#include "LCD.h"
#include <SPI.h>
#include <math.h>
#include "pinConfiguration.h"

// LCD rendering implementation for expressions, logs, and overlays.



LCD::LCD() : tft(LCD_CS_PIN, LCD_DC_PIN, LCD_RST_PIN) {}

void LCD::begin() {
    // Initialize SPI LCD and draw startup overlay.
    SPI.begin(LCD_CLK_PIN, -1, LCD_DIN_PIN);
    tft.init(240, 320);
    tft.setRotation(1);
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextWrap(false);
    drawIpOverlay();
}

void LCD::drawEye(int cx, int cy, int size, int r, uint16_t color) {
    tft.fillRoundRect(cx - size/2, cy - size/2, size, size, r, color);
}

void LCD::clearEye(int cx, int cy, int size, int r) {
    tft.fillRoundRect(cx - size/2, cy - size/2, size, size, r, ST77XX_BLACK);
}

void LCD::drawEyes() {
    uint16_t color = ST77XX_BLUE;
    drawEye(CX - eyeOffsetX, eyeY, eyeSize, eyeRadius, color);
    drawEye(CX + eyeOffsetX, eyeY, eyeSize, eyeRadius, color);
}

void LCD::clearEyes() {
    clearEye(CX - eyeOffsetX, eyeY, eyeSize, eyeRadius);
    clearEye(CX + eyeOffsetX, eyeY, eyeSize, eyeRadius);
}

void LCD::drawMouthNeutral(uint16_t color) {
    tft.fillRect(CX - mouthW/2, mouthY, mouthW, 12, color);
}

void LCD::drawMouthHappy(uint16_t color) {
    for (int x = -mouthW/2; x < mouthW/2; x++) {
        int y = mouthY + 18 + (int)(sin(x / 25.0) * 12);
        tft.drawPixel(CX + x, y, color);
    }
}

void LCD::drawMouthAngry(uint16_t color) {
    for (int x = -mouthW/2; x < mouthW/2; x++) {
        int y = mouthY + 18 - abs((int)(sin(x / 25.0) * 12));
        tft.drawPixel(CX + x, y, color);
    }
}

void LCD::faceNeutral() {
    tft.fillScreen(ST77XX_BLACK);
    drawEyes();
    drawMouthNeutral(ST77XX_WHITE);
    drawIpOverlay();
}

void LCD::faceHappy() {
    tft.fillScreen(ST77XX_BLACK);
    drawEyes();
    drawMouthHappy(ST77XX_WHITE);
    drawIpOverlay();
}

void LCD::faceAngry() {
    tft.fillScreen(ST77XX_BLACK);
    drawEyes();
    drawMouthAngry(ST77XX_RED);
    drawIpOverlay();
}

void LCD::blink() 
{
    clearEyes();
    delay(120);
    drawEyes();
}

// EDITED BY CLAUDE - d-pad number display
void LCD::showNumber(int n) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(10);
    String text = String(n);
    int16_t x1, y1;
    uint16_t w, h;
    tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor(CX - w / 2, CY - h / 2);
    tft.print(text);
    drawIpOverlay();
}

void LCD::setIpAddress(const String &ip) {
    ipAddress = ip;
    drawIpOverlay();
}

void LCD::drawIpOverlay() {
    tft.fillRect(0, 0, 320, 24, ST77XX_BLACK);
    tft.setTextColor(ST77XX_CYAN);
    tft.setTextSize(2);
    if (ipAddress.length() > 0) {
        int16_t x1, y1;
        uint16_t w, h;
        tft.getTextBounds(ipAddress, 0, 0, &x1, &y1, &w, &h);
        int x = 320 - (int)w - 6;
        if (x < 0) {
            x = 0;
        }
        tft.setCursor(x, 4);
        tft.print(ipAddress);
    }
}

void LCD::redrawLogArea() {
    tft.fillRect(0, 24, 320, 216, ST77XX_BLACK);
    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(2);

    for (uint8_t i = 0; i < logLineCount; i++) {
        tft.setCursor(6, 28 + (i * 26));
        tft.print(logLines[i]);
    }

    drawIpOverlay();
}

void LCD::logStatus(const String &line) {
    if (logLineCount < MAX_LOG_LINES) {
        logLines[logLineCount++] = line;
    } else {
        for (uint8_t i = 1; i < MAX_LOG_LINES; i++) {
            logLines[i - 1] = logLines[i];
        }
        logLines[MAX_LOG_LINES - 1] = line;
    }

    redrawLogArea();
}

void LCD::forceHappy(uint16_t holdMs) {
    unsigned long now = millis();
    happyUntilMs = now + holdMs;
    numberMode = false;
    currentFace = HAPPY;
    faceHappy();
    lastFaceChange = now;
    lastBlink = now;
    eyeClosed = false;
}

void LCD::update() {
    unsigned long now = millis();

    // EDITED BY CLAUDE - handle d-pad commands
    int cmd = dpadCmd;
    if (cmd != 0) {
        dpadCmd = 0;
        if (cmd == 1) {            // up - increment (max 6)
            if (counter < 6) counter++;
            numberMode = true;
            showNumber(counter);
        } else if (cmd == 2) {     // down - decrement (min -5)
            if (counter > -5) counter--;
            numberMode = true;
            showNumber(counter);
        } else if (cmd == 3) {     // left/right - reset to face
            numberMode = false;
            counter = 0;
            currentFace = NEUTRAL;
            faceNeutral();
            lastFaceChange = now;
            lastBlink = now;
        }
        return;
    }

    // Skip face logic when showing a number                                                             // EDITED BY CLAUDE
    if (numberMode) return;

    if (happyUntilMs > now) {
        if (currentFace != HAPPY) {
            currentFace = HAPPY;
            faceHappy();
        }
        return;
    }

    // Blink logic (non-blocking).
    if (!eyeClosed && now - lastBlink > 3000) { // blink every 3s
        clearEyes();
        eyeClosed = true;
        lastBlink = now;
    }

    if (eyeClosed && now - lastBlink > 120) { // eyes closed 120 ms
        drawEyes();
        eyeClosed = false;
        lastBlink = now;
    }

    // Expression cycling (non-blocking).
    if (now - lastFaceChange > 2000) { // change face every 2s
        switch (currentFace) {
            case NEUTRAL:
                faceHappy();
                currentFace = HAPPY;
                break;
            case HAPPY:
                faceAngry();
                currentFace = ANGRY;
                break;
            case ANGRY:
                faceNeutral();
                currentFace = NEUTRAL;
                break;
        }
        lastFaceChange = now;
    }
}