# Fortune Rooster 招財雞

Inspired by the traditional fortune cat (*maneki-neko*), the Fortune Rooster is an ESP32-powered, weather-responsive companion that expresses its mood through wing movements. It retrieves real-time weather data from the Open-Meteo API and communicates weather conditions through expressive gestures, while displaying detailed weather information and a personalized fortune message on the screen held in its other wing.

<img width="800" height="450" alt="Fortune Rooster demonstration" src="https://github.com/user-attachments/assets/cd151b7c-81ee-4a47-aee7-bd4439d3b1e1" />

## Features

- Retrieves weather data from the [Open-Meteo API](https://open-meteo.com/) every 15 minutes
- Displays the current temperature, weather conditions, daily high and low temperatures, and precipitation probability
- Adapts its display colors, weather icons, and fortune messages to its mood
- Supports a demo mode for simulating different weather conditions
- Expresses five distinct moods through servo-controlled wing movements:

| Weather | Mood | Wing Movement |
| --- | --- | --- |
| Sunny | Happy | Fast, enthusiastic waving |
| Cloudy | Relaxed | Slow, gentle waving |
| Rainy | Sad | Slowly drooping to rest |
| Stormy | Nervous | Short, jittery movements |
| Snowy | Cold | Small, rapid shivers |

## Requirements

### Software

- Arduino IDE 2.3.10 (earlier versions may also be compatible)
- ESP32 boards package by Espressif Systems
- TTGO T-Display-compatible USB-to-serial driver (CHxxx, if required)
- Arduino libraries:
  - `ESP32Servo`
  - `TFT_eSPI`
  - `Arduino_JSON`
- UltiMaker Cura

### Hardware & Materials

- LILYGO ESP32 TTGO T-Display board
- USB-C cable for power and programming
- SG90 micro servo motor and servo horn
- 3 × male-to-female jumper wires
- 3D printer
- White PLA filament
- Hot glue gun and glue sticks
- Pliers and flush cutters for support removal
- Yellow, pink, and black markers

## Setup

### Software

1. Download and install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Follow the [Arduino-ESP32 installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) to add ESP32 board support.
3. Install the required Arduino libraries through the Library Manager.
4. Configure the `TFT_eSPI` library for the TTGO T-Display.
5. Clone this repository and open `fortune_rooster/fortune_rooster.ino` in the Arduino IDE.
6. Update the Wi-Fi credentials and, if desired, the latitude, longitude, and timezone in the sketch to retrieve weather data for your location.
7. Connect the TTGO T-Display to your computer and configure the following settings:
   - **Board:** ESP32 Dev Module
   - **Upload Speed:** 115200
   - **Flash Size:** 4 MB
   - **PSRAM:** Disabled
   - **Port:** The port connected to the board
8. Compile and upload the sketch.

> **Note:** Demo mode allows you to simulate all five weather conditions and their corresponding rooster moods without relying on live weather data or a Wi-Fi connection. To enable demo mode, set DEMO_MODE to true in `fortune_rooster.ino`. Press and hold the left button on the ESP32 to cycle through the weather conditions, as shown in the GIF. 

### Hardware

#### 3D Printing

The rooster enclosure is adapted from [this 3D model on Thingiverse](https://www.thingiverse.com/thing:6048816) and modified in Onshape to accommodate the servo motor and internal wiring.
1. Download and install [UltiMaker Cura](https://ultimaker.com/software/ultimaker-cura/).
2. Download and extract `3d_cads.zip`.
3. Import `3d_cads/rooster_body.stl` and `3d_cads/rooster_wing.stl` into UltiMaker Cura.
4. Configure the following slicing settings:
   - **Printing material:** White PLA
   - **Infill density:** 10%
   - **Support structure:** Tree
5. Slice the models and transfer the generated print file to your 3D printer. For the UltiMaker printer used in this project, the `.ufp` file can be transferred via a USB drive.
6. Print the models. The original print took approximately 9 hours, although printing time may vary depending on the printer and slicing settings.

#### Assembly

1. Carefully remove the support structures using pliers and flush cutters.
2. Color the rooster's facial features and other details using markers.
3. Secure the SG90 servo motor inside the hollow rooster body, aligning its output shaft with the side opening.
4. Attach the servo horn to the moving wing using hot glue, then secure the horn onto the servo shaft.
5. Connect the servo motor to the ESP32 using jumper wires according to the diagram below.
6. Route the wires through the hollow body and position the ESP32 vertically against the stationary wing. 
7. Connect the ESP32 to your computer and verify that the moving wing can rotate freely. Adjust the servo angles if necessary.
<img width="4272" height="3204" alt="CDDF1B01-7DD5-492D-B4D1-5A94AC6E46B6_1_201_a" src="https://github.com/user-attachments/assets/2f643238-01ff-42dc-a5b9-a099fb9acf3a" />
