Intrusion Detection
Description

This project implements a real-time intrusion detection system using the ESP32-CAM (AI-Thinker module) with an OV2640 camera sensor. The system continuously streams live video over Wi-Fi while simultaneously monitoring motion using a PIR sensor.

When motion is detected, the system:

Activates the onboard flash LED
Captures an image using the camera
Stores the image on an SD card with a unique filename

The project demonstrates key embedded operating system concepts such as multitasking, interrupt handling, real-time processing, and I/O management using the ESP32's underlying FreeRTOS environment.

Screenshots

Note: Screenshots will be added here.

Live video stream in browser
Serial monitor output (motion detection logs)
Saved images on SD card
Setup & Installation
1. Hardware Requirements
ESP32-CAM (AI-Thinker)
PIR Motion Sensor
MicroSD Card
FTDI Programmer (for uploading code)
Jumper wires
2. Software Requirements
Arduino IDE
ESP32 Board Package installed
3. Wiring
PIR Sensor OUT → GPIO 13
Flash LED → GPIO 4 (built-in)
Ensure proper power supply (5V recommended)
4. Configure Wi-Fi

Update the following in the code:

#define WIFI_SSID "wifi"
#define WIFI_PASS "pw"
5. Upload Code
Select board: AI Thinker ESP32-CAM
Connect ESP32-CAM via FTDI
Put board in flashing mode (GPIO 0 → GND)
Upload the code
Remove GPIO 0 from GND and reset
6. Run the System
Open Serial Monitor (115200 baud)
Wait for Wi-Fi connection
Note the IP address displayed
Usage

Open a browser and enter:

http://<ESP32-IP>

to view the live video stream

When motion is detected:
Flash LED turns ON
Image is captured and saved to SD card
Serial monitor logs the event

Captured images are stored as:

/photo1.jpg, /photo2.jpg, ...