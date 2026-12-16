#ifndef PIN_CONFIGURATION_H
#define PIN_CONFIGURATION_H

// Central hardware pin and channel mapping for CRAB-BOT.

// Camera pins (ESP32-S3-CAM built-in)
#define Y2_GPIO_NUM     11
#define Y3_GPIO_NUM     9
#define Y4_GPIO_NUM     8
#define Y5_GPIO_NUM     10
#define Y6_GPIO_NUM     12
#define Y7_GPIO_NUM     18
#define Y8_GPIO_NUM     17
#define Y9_GPIO_NUM     16

#define XCLK_GPIO_NUM   15
#define PCLK_GPIO_NUM   13
#define VSYNC_GPIO_NUM  6
#define HREF_GPIO_NUM   7
#define SIOD_GPIO_NUM   4   // SDA (I2C)
#define SIOC_GPIO_NUM   5   // SCL (I2C)
#define PWDN_GPIO_NUM   -1  // Not used
#define RESET_GPIO_NUM  -1  // Not used

// Servo driver pins
#define SERVO_SDA_GPIO  42
#define SERVO_SCL_GPIO  41

//LCD pins
#define LCD_DIN_PIN 40
#define LCD_CLK_PIN 39
#define LCD_CS_PIN 38
#define LCD_DC_PIN 45
#define LCD_RST_PIN 47

//Microphone pin
#define MIC_PIN_SD 21
#define MIC_PIN_SCK 20
#define MIC_PIN_WS 19

//Speaker pin
#define SPEAKER_LRC_PIN 3
#define SPEAKER_BCLK_PIN 2
#define SPEAKER_DIN_PIN 14

//Touch sensor pin
#define TOUCH_GPIO_PIN 1

// =========================
// LEFT SIDE SERVO CHANNELS
// =========================
#define L_MID_HIP_YAW       0
#define L_MID_HIP_PITCH     1
#define L_MID_KNEE          2

#define L_FRONT_HIP_YAW     3
#define L_FRONT_HIP_PITCH   4
#define L_FRONT_KNEE        5

#define L_BACK_HIP_YAW      6
#define L_BACK_HIP_PITCH    7
#define L_BACK_KNEE         8

// =========================
// RIGHT SIDE SERVO CHANNELS
// =========================
#define R_MID_HIP_YAW       0
#define R_MID_HIP_PITCH     1
#define R_MID_KNEE          2

#define R_FRONT_HIP_YAW     3
#define R_FRONT_HIP_PITCH   4
#define R_FRONT_KNEE        5

#define R_BACK_HIP_YAW      6
#define R_BACK_HIP_PITCH    7
#define R_BACK_KNEE         8

// Hip yaw reversal helper
#define IS_HIP_YAW(ch) (ch == 0 || ch == 3 || ch == 6)

#endif