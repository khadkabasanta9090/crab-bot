<div align="center">
<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f0f0f,100:1a1a1a&height=160&section=header&text=CRAB-BOT&fontSize=35&fontColor=ffffff&animation=fadeIn" width="100%" />
<br>
  
# ✦ CRAB-BOT — Seed Planter ✦
### 静寂の機械 — ✦ Robotic Seed Planter ✦  
<br>

Blending motion, sound, and visual expression in a quiet mechanical world,  
CRAB-BOT explores intelligent locomotion and interactive design.
<br>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:111111,100:000000&height=2" width="20%">
<br>

## ✦ How It Works ✦
1. **Crab Legs Movement** – Multi-leg servos controlled via ESP32-S3 execute realistic crab-like locomotion.  
2. **Visual Feedback** – ST7789 LCD displays facial expressions and blinking animations.  
3. **Audio Capture & Speech Recognition** – I2S microphone records audio, which is sent to DeepSeek/Xaiozhi API for real-time transcription.  
4. **IOT Dashboard** – ESP32 connects to WiFi for remote monitoring, control, and status updates.  
5. **Synchronization** – LCD animations, crab leg movements, and speech feedback operate concurrently in a non-blocking manner.
<br>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:111111,100:000000&height=2" width="20%">
<br>

## ✦ What Has Been Done ✦
- Crab legs prototype built and tested with servos.  
- ST7789 LCD display integrated with facial expressions and blinking animations.  
- Microphone module tested; able to record audio and send for transcription.  
- IOT dashboard connected to ESP32-S3, verified remote control and monitoring.  
- Non-blocking software architecture implemented for smooth simultaneous operations.  
- Initial PCB layouts and power distribution tested for stability.
<br>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:111111,100:000000&height=2" width="20%">
<br>

## ✦ Hardware & Parts Included ✦
- **ESP32-S3 WROOM CAM** – Main controller  
- **ST7789 TFT Display** – 240x320 SPI interface  
- **I2S Microphone** – Digital mic (INMP441/SPH0645)  
- **Crab Legs Mechanism** – Servo motors and mechanical frame  
- **Power Supply** – 3.3V logic, 5V servos  
- **Miscellaneous** – Wires, connectors, breadboard or PCB
<br>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:111111,100:000000&height=2" width="20%">
<br>

## ✦ Progress & Current Status ✦
- ✅ Crab legs movement functional  
- ✅ LCD facial expressions working  
- ✅ Microphone capturing audio  
- ✅ Speech recognition via Xaiozhi API tested  
- ⚠ Integration with full IOT dashboard in progress  
- ⚠ Continuous real-time speech-to-text streaming under development  
- ⚠ Final assembly and optimization ongoing
<br>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:111111,100:000000&height=2" width="20%">
<br>

## ✦ Software Modules ✦
- `main.cpp` – Initializes modules and coordinates IOT loop, crab legs, and LCD.  
- `LCD.h` / `LCD.cpp` – Controls facial expressions and blinking animations.  
- `crab_legs.h` / `crab_legs.cpp` – Servo motion control for crab legs.  
- `iot_dashboard.h` – Remote monitoring and control via WiFi.  
- `microphone module` – Records audio and sends WAV to Xaiozhi/DeepSeek for transcription.
<br>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0a0a0a,100:000000&height=160&section=footer"/>
<br>

### ✦ Licensing ✦
This project is proprietary.  
Intended for internal development and manufacturing testing.  
Do not redistribute or commercialize without express permission.

<br>
### ✦ 在静暗之中，机械复苏。  
### ✦ In the silent dark, mechanical life awakens. ✦
</div>
