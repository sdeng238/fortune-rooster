# Fortune Rooster 招財雞
<img width="800" height="450" alt="fortuneroostergif-ezgif com-video-to-gif-converter (1)" src="https://github.com/user-attachments/assets/cd151b7c-81ee-4a47-aee7-bd4439d3b1e1" />
The fortune rooster expresses its mood through wing movements in response to real-time weather conditions. It conveys more detailed weather information and a fortune message through the ESP32 board display held in its other wing. 

## Requirements
### Software:

Arduino 2.3.10 (may support lower)
ESP32 boards package by Espressif Systems
TTGO T-Display USB-to-serial driver (CHXXX)

### Hardware:

LILYGO ESP32 TTGO T-Display board
A USB-C cable for power and communication

## Setup
### Software

1. Download and install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Follow the [Arduino-ESP32 installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) to add ESP32 board support.
3. Clone this repository and open `fortune_rooster/fortune_rooster.ino` in the Arduino IDE.
4. Connect the TTGO T-Display and select:
   - **Board:** ESP32 Dev Module
   - **Upload Speed:** 115200
   - **Flash Size:** 4 MB
   - **PSRAM:** Disabled
   - **Port:** The port connected to the board
5. Compile and upload the sketch.

> **Note:** Demo mode allows the simulation of the entire range of weather conditions and thus different rooster moods. To toggle to demo mode, set `DEMO_MODE` to `true` in `fortune_rooster.ino`. Then, press and hold the left button on the ESP32 board until the weather changes on the display. 

### Hardware

1. Download and install UltiMaker Cura: 3D Printing and Slicing Software.
