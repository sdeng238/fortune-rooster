#include <ESP32Servo.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>

#define PIN_SG90 27

#define PWM_FREQ_HZ   50 // PWM signal frequency required for sg90 servos
#define PULSE_MIN_US  500 
#define PULSE_MAX_US  2400
#define PERIOD_US     (1000000UL / PWM_FREQ_HZ)  

Servo servo;

const bool DEMO_MODE = false;

#define BUTTON_LEFT 0

int demoIndex = -1;
bool lastButtonState = HIGH;

TFT_eSPI tft = TFT_eSPI(); 

const char* ssid = "Barnard Guest";
const char* password = "";

const unsigned long FETCH_INTERVAL = 15UL * 60 * 1000;
unsigned long lastFetch = 0;

enum Mood {
  HAPPY,
  RELAXED,
  SAD,
  NERVOUS,
  COLD,
  UNKNOWN
};

struct Weather {
  float temp;
  String condition;
  float high;
  float low;
  int precipProb;
  Mood mood;
};

Weather weather;

void setup() {
  ESP32PWM::allocateTimer(0);
  servo.setPeriodHertz(PWM_FREQ_HZ);
  servo.attach(PIN_SG90, PULSE_MIN_US, PULSE_MAX_US);

  tft.init();
  tft.setRotation(0);  // portrait 135x240
  tft.fillScreen(TFT_BLACK);

  // connect to wifi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());

  // Send the HTTP POST request
  if (WiFi.status() == WL_CONNECTED) {
    fetchWeather();
    lastFetch = millis();
  } else {
    Serial.println("WiFi not connected");
  }

  pinMode(BUTTON_LEFT, INPUT_PULLUP);

  if (DEMO_MODE) {
    demoWeather();
    return;
  }
}

void demoWeather() {
  demoIndex = (demoIndex + 1) % 5;

  int code;

  switch (demoIndex) {
    case 0: // Sunny
      code = 0;
      weather.temp = 23;
      weather.high = 26;
      weather.low = 18;
      weather.precipProb = 5;
      break;

    case 1: // Cloudy
      code = 3;
      weather.temp = 16;
      weather.high = 19;
      weather.low = 12;
      weather.precipProb = 20;
      break;

    case 2: // Rainy
      code = 63;
      weather.temp = 12;
      weather.high = 15;
      weather.low = 8;
      weather.precipProb = 90;
      break;

    case 3: // Stormy
      code = 95;
      weather.temp = 18;
      weather.high = 21;
      weather.low = 14;
      weather.precipProb = 100;
      break;

    case 4: // Snowy
      code = 73;
      weather.temp = -2;
      weather.high = 0;
      weather.low = -5;
      weather.precipProb = 85;
      break;
  }

  weather.mood = getMood(code);
  weather.condition = getWeatherCondition(weather.mood);

  updateDisplay();
}

// retrieves chicken mood depending on weather code
Mood getMood(int code) {
  if (code == 0 || code == 1) {
    return HAPPY;
  }

  if (code == 2 || code == 3 || code == 45 || code == 48) {
    return RELAXED;
  }

  if ((code >= 51 && code <= 67) || code == 80 || code == 81) {
    return SAD;
  }

  if (code == 82 || (code >= 95 && code <= 99)) {
    return NERVOUS;
  }

  if ((code >= 71 && code <= 77) || code == 85 || code == 86) {
    return COLD;
  }

  return UNKNOWN;
}

const char* getWeatherCondition(Mood mood) {
  switch (mood) {
    case HAPPY:   return "Sunny";
    case RELAXED: return "Cloudy";
    case SAD:     return "Rainy";
    case NERVOUS: return "Stormy";
    case COLD:    return "Snowy";
    default:      return "Unknown";
  }
}

void updateMood() {
  int angleMin;
  int angleMax;
  int stepDelay; // ms per 1º step
  int angleStep = 1;

  switch (weather.mood) {
    // enthusiastic waving
    case HAPPY:
      angleMin = 45;
      angleMax = 115;
      stepDelay = 10;
      angleStep = 5;
      break;
    
    // gentle waving
    case RELAXED:
      angleMin = 65;
      angleMax = 100;
      stepDelay = 35;
      break;
    
    // slowly droops down to rest
    case SAD:
      for (int pos = servo.read(); pos > 20; pos--) {
        servo.write(pos);
        delay(30);
      }
      return;
    
    // rapid, jittery waving
    case NERVOUS:
      angleMin = 80;
      angleMax = 100;
      stepDelay = 5;
      break;

    // small shivers
    case COLD:
      angleMin = 55;
      angleMax = 65;
      stepDelay = 5;
      angleStep = 5;
      break;

    default:
      return;
  }

  // sweep upward
  for (int pos = angleMin; pos <= angleMax; pos += angleStep) {
    servo.write(pos);
    delay(stepDelay);
  }
  // sweep downward
  for (int pos = angleMax; pos >= angleMin; pos -= angleStep) {
    servo.write(pos);
    delay(stepDelay);
  }
}

void drawWeatherIcon(Mood mood, int x, int y,
                     uint16_t bg) {
  uint16_t sunColor = tft.color565(240, 180, 50);
  uint16_t cloudColor = tft.color565(150, 165, 180);
  uint16_t rainColor = tft.color565(65, 130, 200);

  switch (mood) {
    case HAPPY:
      // Sun
      tft.fillCircle(x, y, 18, sunColor);

      // Sun rays
      for (int i = 0; i < 8; i++) {
        float angle = i * PI / 4;

        tft.drawLine(
          x + cos(angle) * 24,
          y + sin(angle) * 24,
          x + cos(angle) * 32,
          y + sin(angle) * 32,
          sunColor
        );
      }
      break;

    case RELAXED:
    case SAD:
    case NERVOUS:
    case COLD:
      // Cloud
      tft.fillCircle(x - 18, y, 13, cloudColor);
      tft.fillCircle(x, y - 10, 19, cloudColor);
      tft.fillCircle(x + 18, y, 13, cloudColor);
      tft.fillRoundRect(x - 28, y, 56, 15, 7,
                        cloudColor);

      if (mood == SAD) {
        // Raindrops
        for (int i = -1; i <= 1; i++) {
          tft.drawWideLine(
            x + i * 17, y + 22,
            x + i * 17 - 5, y + 32,
            3, rainColor, bg
          );
        }
      }

      else if (mood == NERVOUS) {
        // Lightning bolt
        tft.fillTriangle(
          x - 4, y + 13,
          x + 10, y + 13,
          x - 5, y + 30,
          sunColor
        );

        tft.fillTriangle(
          x - 10, y + 24,
          x + 5, y + 24,
          x - 7, y + 39,
          sunColor
        );
      }

      else if (mood == COLD) {
        // Snowflakes
        for (int i = -1; i <= 1; i++) {
          int sx = x + i * 19;
          int sy = y + 26;

          for (int j = 0; j < 3; j++) {
            float angle = j * PI / 3;

            tft.drawLine(
              sx - cos(angle) * 6,
              sy - sin(angle) * 6,
              sx + cos(angle) * 6,
              sy + sin(angle) * 6,
              rainColor
            );
          }
        }
      }
      break;

    default:
      tft.setTextColor(TFT_DARKGREY, bg);
      tft.drawCentreString("?", x, y - 15, 4);
      break;
  }
}

void updateDisplay() {
  uint16_t bg;
  uint16_t fg;
  uint16_t bubbleColor;
  const char* condition;
  const char* reminder1;
  const char* reminder2;

  // determine visual theme based on mood
  switch (weather.mood) {
    case HAPPY:
      bg = tft.color565(255, 242, 213);
      fg = tft.color565(121, 81, 45);
      bubbleColor = tft.color565(255, 227, 168);
      reminder1 = "enjoy the";
      reminder2 = "sunshine!";
      break;

    case RELAXED:
      bg = tft.color565(223, 229, 235);
      fg = tft.color565(83, 101, 121);
      bubbleColor = tft.color565(200, 211, 223);
      reminder1 = "take it easy";
      reminder2 = "today!";
      break;

    case SAD:
      bg = tft.color565(220, 234, 245);
      fg = tft.color565(41, 75, 106);
      bubbleColor = tft.color565(189, 215, 237);
      reminder1 = "bring an";
      reminder2 = "umbrella!";
      break;

    case NERVOUS:
      bg = tft.color565(228, 222, 237);
      fg = tft.color565(81, 66, 104);
      bubbleColor = tft.color565(210, 196, 227);
      reminder1 = "Stay safe";
      reminder2 = "and cozy!";
      break;

    case COLD:
      bg = tft.color565(234, 245, 250);
      fg = tft.color565(73, 126, 152);
      bubbleColor = tft.color565(205, 231, 242);
      reminder1 = "bundle up!";
      reminder2 = "";
      break;

    default:
      bg = TFT_WHITE;
      fg = TFT_DARKGREY;
      bubbleColor = tft.color565(224, 224, 224);
      reminder1 = "Forecast";
      reminder2 = "unavailable";
      break;
  }

  // background and text color
  tft.fillScreen(bg);
  tft.setTextColor(fg, bg);
  tft.setTextSize(1);

  int cx = tft.width() / 2;

  // weather icon
  drawWeatherIcon(weather.mood, cx, 40, bg);

  // weather condition
  tft.drawCentreString(weather.condition, cx, 82, 4);

  // current temperature
  String temp = String(weather.temp, 0);
  int tempWidth = tft.textWidth(temp, 6);
  int unitWidth = tft.textWidth("C", 4);
  int totalWidth = tempWidth + 7 + unitWidth;
  int x = (tft.width() - totalWidth) / 2;

  tft.drawString(temp, x, 112, 6);
  tft.drawCircle(x + tempWidth + 3, 119, 2, fg);
  tft.drawString("C", x + tempWidth + 7, 112, 4);

  // high and low temperatures
  String highLow =
    "H: " + String(weather.high, 0) +
    "  L: " + String(weather.low, 0);

  tft.drawCentreString(highLow, cx, 157, 2);

  // precipitation probability
  String precip =
    "Precip: " +
    String(weather.precipProb) + "%";

  tft.drawCentreString(precip, cx, 173, 2);

  // speech bubble weather reminder
  tft.fillRoundRect(10, 195, 115, 40, 8, bubbleColor);
  tft.fillTriangle(
    101, 197,
    124, 191,
    117, 201,
    bubbleColor
  );

  tft.setTextColor(fg, bubbleColor);
  tft.drawCentreString(reminder1, cx, 201, 2);
  tft.drawCentreString(reminder2, cx, 217, 2);
}

void fetchWeather() {
  HTTPClient http;

  const char* url =
    "https://api.open-meteo.com/v1/forecast"
    "?latitude=40.8119&longitude=-73.9546"
    "&current=temperature_2m,weather_code"
    "&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max"
    "&temperature_unit=celsius"
    "&timezone=America%2FNew_York"
    "&forecast_days=1";
  http.begin(url);

  // Send the request
  int httpResponseCode = http.GET();

  // Check the response
  if (httpResponseCode == 200) {
    String response = http.getString();
    Serial.println(response);
    JSONVar responseJSON = JSON.parse(response);

    if (JSON.typeof(responseJSON) == "undefined") {
      Serial.println("Parsing input failed!");
      return;
    }

    Serial.println(responseJSON);

    // parse response + update weather variables
    weather.temp = (double)responseJSON["current"]["temperature_2m"];
    int cur_weather_code = (int)responseJSON["current"]["weather_code"];
    weather.mood = getMood(cur_weather_code);
    weather.condition = getWeatherCondition(weather.mood);

    weather.high = (double)responseJSON["daily"]["temperature_2m_max"][0];
    weather.low = (double)responseJSON["daily"]["temperature_2m_min"][0];
    weather.precipProb = (double)responseJSON["daily"]["precipitation_probability_max"][0];

    // redraw display
    updateDisplay();
  }

  // free resources
  http.end();
}

void loop() {
  if (DEMO_MODE) {
    bool buttonState = digitalRead(BUTTON_LEFT);

    if (lastButtonState == HIGH && buttonState == LOW) {
      demoWeather();
      delay(30); // basic debounce
    }

    lastButtonState = buttonState;
  }
  else {
    // Fetch live weather every 15 minutes
    if (millis() - lastFetch >= FETCH_INTERVAL) {
      fetchWeather();
      lastFetch = millis();
    }
  }

  updateMood();
}