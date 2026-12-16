#ifndef MICROPHONE_H
#define MICROPHONE_H

#include <Arduino.h>
#include <driver/i2s.h>

// I2S microphone reader with averaged amplitude output.

class Microphone 
{
public:
    Microphone();
    // Initialize I2S peripheral and microphone pins.
    void begin();
    // Capture a buffer and return average absolute amplitude.
    int readAverage();
    volatile int lastLevel = 0; // latest reading, updated by micTask                    // EDITED BY CLAUDE

private:
    void initI2S();

    // I2S config
    static const int SAMPLE_RATE = 16000;
    static const i2s_port_t I2S_NUM = I2S_NUM_0;
    static const int BUFFER_SIZE = 1024;
};

#endif