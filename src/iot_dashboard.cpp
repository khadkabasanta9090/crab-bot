#include "iot_dashboard.h"
#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"
#include "driver/gpio.h"                                                                                 
#include "pinConfiguration.h"
#include "iot_html.h"
#include "microphone.h"
#include "LCD.h"                                                                                         
#include "crab_legs.h"
#include "claw.h"
#include "speaker.h"

// IoT dashboard implementation.
// Serves the web UI, camera stream, and remote-control API endpoints.

extern Microphone mic;
extern LCD lcd;                                                                                          


static WebServer server(80);
static WebServer streamServer(81);                                                                      // EDITED BY CLAUDE - separate server for camera
static void (*lcdBackgroundCallback)(const char*) = nullptr;

static void startupLog(const String &line)
{
    // Mirror startup logs to both serial and LCD status area.
    Serial.println(line);
    lcd.logStatus(line);
}
 
static void handleRoot()
{
    server.send(200, "text/html", INDEX_HTML);
}

static void handleStream()
{
    WiFiClient client = streamServer.client();                                                           // EDITED BY CLAUDE - use streamServer

    const char* header =                                                                                // CO-PILOT GENERATED - DO NOT EDIT
        "HTTP/1.1 200 OK\r\n"                                                                           // CO-PILOT GENERATED - DO NOT EDIT
        "Content-Type: multipart/x-mixed-replace; boundary=123456789000000000000987654321\r\n"          // CO-PILOT GENERATED - DO NOT EDIT
        "Access-Control-Allow-Origin: *\r\n\r\n";

    client.write(header);

    const char* boundary = "\r\n--123456789000000000000987654321\r\n";                                  // CO-PILOT GENERATED - DO NOT EDIT

    client.setTimeout(1);                                                                                // EDITED BY CLAUDE

    while (client.connected()) {
        camera_fb_t *fb = esp_camera_fb_get();
        if (!fb) {
            Serial.println("Camera capture failed");
            break;
        }

        char part[128];
        int hlen = snprintf(part, sizeof(part),                                                     // CO-PILOT GENERATED - DO NOT EDIT
        "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",                                   // CO-PILOT GENERATED - DO NOT EDIT
        (unsigned)fb->len);

        if (!client.connected()) { esp_camera_fb_return(fb); break; }                                    // EDITED BY CLAUDE
        client.write(boundary);
        client.write(part, hlen);
        size_t sent = client.write(fb->buf, fb->len);                                                    // EDITED BY CLAUDE

        esp_camera_fb_return(fb);

        if (sent == 0) break;                                                                            // EDITED BY CLAUDE
    }
}

static void handleLcdBackgroundBlack()
{
    server.send(200, "text/plain", "BLACK");
}

static void handleLcdBackgroundWhite()
{
    server.send(200, "text/plain", "WHITE");
}

static void handleLcdBackgroundRed()
{
    server.send(200, "text/plain", "RED");
}

static void startCameraServer()
{
    // Primary UI endpoint and REST-like API routes.
    server.on("/", HTTP_GET, handleRoot);
    
    // Add these new routes
    server.on("/lcd/background/BLACK", HTTP_POST, handleLcdBackgroundBlack);
    server.on("/lcd/background/WHITE", HTTP_POST, handleLcdBackgroundWhite);
    server.on("/lcd/background/RED", HTTP_POST, handleLcdBackgroundRed);

    startupLog("Registering /api/mic");
    server.on("/api/mic", HTTP_GET, []() {
    int value = mic.lastLevel;                                                         // EDITED BY CLAUDE - use cached value, don't block on I2S
    String json = "{\"mic\":" + String(value) + "}";
    server.send(200, "application/json", json);
    });
    server.on("/api/status", HTTP_GET, []() {
    bool muted = !speakerIsMelodyPlaying();
    String speakerStatus = muted ? "Muted" : "Playing";
    String json = String("{\"device_status\":\"online\",\"speaker_status\":\"") +
                  speakerStatus + "\",\"muted\":" + (muted ? "true" : "false") + "}";
    server.send(200, "application/json", json);
    });

    server.on("/api/mute/state", HTTP_GET, []() {
        bool muted = !speakerIsMelodyPlaying();
        String json = String("{\"muted\":") + (muted ? "true" : "false") + "}";
        server.send(200, "application/json", json);
    });

    server.on("/api/volume", HTTP_GET, []() {
        if (server.hasArg("value")) {
            int volume = server.arg("value").toInt();
            if (volume < 0) {
                volume = 0;
            }
            if (volume > 100) {
                volume = 100;
            }
            speakerSetVolume((uint8_t)volume);
        }

        String json = String("{\"volume\":") + String((int)speakerGetVolume()) + "}";
        server.send(200, "application/json", json);
    });

    // EDITED BY CLAUDE - d-pad remote control handler
    server.on("/api/remote", HTTP_GET, []() {
        String cmd = server.arg("cmd");
        Serial.println("Remote cmd: " + cmd);                                                            // EDITED BY CLAUDE - debug
        bool handled = false;
        if (cmd == "walk_forward") {
            setWalkCommand(WALK_FORWARD);
            handled = true;
        } else if (cmd == "walk_backward") {
            setWalkCommand(WALK_BACKWARD);
            handled = true;
        } else if (cmd == "walk_left") {
            setWalkCommand(WALK_LEFT);
            handled = true;
        } else if (cmd == "walk_right") {
            setWalkCommand(WALK_RIGHT);
            handled = true;
        } else if (cmd == "walk_stop") {
            setWalkCommand(WALK_STOP);
            handled = true;
        } else if (cmd == "left") {
            speakerToggleMelody();
            handled = true;
        } else if (cmd == "triangle") {
            clawBaseLeft();
            handled = true;
        } else if (cmd == "circle") {
            clawBaseRight();
            handled = true;
        } else if (cmd == "square") {
            clawGripOpen();
            handled = true;
        } else if (cmd == "cross") {
            clawGripClose();
            handled = true;
        } else if (cmd == "claw_lift_up") {
            clawLiftUp();
            handled = true;
        } else if (cmd == "claw_lift_down") {
            clawLiftDown();
            handled = true;
        } else if (cmd == "claw_base_left") {
            clawBaseLeft();
            handled = true;
        } else if (cmd == "claw_base_right") {
            clawBaseRight();
            handled = true;
        } else if (cmd == "claw_wrist_left") {
            clawWristLeft();
            handled = true;
        } else if (cmd == "claw_wrist_right") {
            clawWristRight();
            handled = true;
        } else if (cmd == "claw_grip_open") {
            clawGripOpen();
            handled = true;
        } else if (cmd == "claw_grip_close") {
            clawGripClose();
            handled = true;
        }
        bool muted = !speakerIsMelodyPlaying();
        String json = String("{\"ok\":") + (handled ? "true" : "false") + ",\"muted\":" + (muted ? "true" : "false") + "}";
        server.send(200, "application/json", json);
    });

    server.begin();

    // EDITED BY CLAUDE - API server in its own task so crab_legs doesn't block buttons
    xTaskCreatePinnedToCore([](void*) {
        while (true) {
            server.handleClient();
            vTaskDelay(1);
        }
    }, "ApiTask", 4096, NULL, 2, NULL, 0);                                                              // EDITED BY CLAUDE

    streamServer.on("/stream", HTTP_GET, handleStream);
    streamServer.begin();
    startupLog("Stream server started on port 81");                         // EDITED BY CLAUDE - stream server on port 81 in its own task

    xTaskCreatePinnedToCore([](void*) {
        while (true) {
            streamServer.handleClient();
            vTaskDelay(1);
        }
    }, "StreamTask", 16384, NULL, 1, NULL, 0);                                                          // EDITED BY CLAUDE - 16KB stack for camera frames
}

static void initCamera()
{
    gpio_reset_pin((gpio_num_t)SIOD_GPIO_NUM);
    gpio_reset_pin((gpio_num_t)SIOC_GPIO_NUM);

    camera_config_t config = {};
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer   = LEDC_TIMER_0;
    config.pin_d0       = Y2_GPIO_NUM;
    config.pin_d1       = Y3_GPIO_NUM;
    config.pin_d2       = Y4_GPIO_NUM;
    config.pin_d3       = Y5_GPIO_NUM;
    config.pin_d4       = Y6_GPIO_NUM;
    config.pin_d5       = Y7_GPIO_NUM;
    config.pin_d6       = Y8_GPIO_NUM;
    config.pin_d7       = Y9_GPIO_NUM;
    config.pin_xclk     = XCLK_GPIO_NUM;
    config.pin_pclk     = PCLK_GPIO_NUM;
    config.pin_vsync    = VSYNC_GPIO_NUM;
    config.pin_href     = HREF_GPIO_NUM;
    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn     = PWDN_GPIO_NUM;
    config.pin_reset    = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;

    if (psramFound()) 
    {
        config.frame_size = FRAMESIZE_HVGA;                                                 //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
        config.jpeg_quality = 4;                                                            //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
        config.fb_count = 1;                                                                //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
        config.grab_mode = CAMERA_GRAB_LATEST;                                              //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
    } else {
        config.frame_size = FRAMESIZE_HD;                                                   //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
        config.jpeg_quality = 4;                                                            //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
        config.fb_count = 1;                                                                //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
        config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;                                          //FROM ARDUINO EXAMPLE - WEBSERVER CAMERA
    }

    esp_err_t err = esp_camera_init(&config);
    if (err != ESP_OK) {
        Serial.printf("Camera init failed: 0x%x\n", err);
        return;                                                                                          
    }

    sensor_t *s = esp_camera_sensor_get();
    if (!s) { Serial.println("Camera sensor is NULL"); return; }                                         // EDITED BY CLAUDE - safety check
    s->set_vflip(s, 1); // 1 = flip vertically 
    s->set_hmirror(s, 1); // 1 = mirror horizontally (optional)
}

void iotDashboardBegin(const char *ssid, const char *password)
{
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false); // Disable Wi-Fi sleep to improve performance
    WiFi.begin(ssid, password);

    startupLog(String("Connecting to ") + ssid + ".");
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20)
     {
        delay(500);
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        String ipText = WiFi.localIP().toString();
        startupLog(String("IP address: ") + ipText);
        lcd.setIpAddress(ipText);
        
        startupLog("Initializing camera...");
        initCamera();
        startupLog("Camera initialized");
        
        startCameraServer();
    } 
    else 
    {
        startupLog("Failed to connect to WiFi");
    }
}

void iotDashboardLoop(void)
{
    // Both servers run in their own FreeRTOS tasks now                                                   // EDITED BY CLAUDE
}

// Add this function to set the callback
void setLcdBackgroundCallback(void (*callback)(const char*))
{
    lcdBackgroundCallback = callback;
}