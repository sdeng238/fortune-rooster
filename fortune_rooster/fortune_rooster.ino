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

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);  

const char* ssid = "Barnard Guest";
const char* password = "";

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
  tft.setRotation(1);  // landscape 240x135
  tft.fillScreen(TFT_BLACK);
  spr.createSprite(240, 135);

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
  } else {
    Serial.println("WiFi not connected");
  }
}

// retrieves chicken mood depending on weather code
Mood getMood(int weather_code) {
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
  switch (mood) {

  }
}

void updateDisplay() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextWrap(true);
  tft.setCursor(5, 10);

  tft.println("Fun fact =^-.-^=");
  tft.println(factStr);
}

void fetchWeather() {
  HTTPClient http;

  const char* url =
    "https://api.open-meteo.com/v1/forecast"
    "?latitude=40.8119&longitude=-73.9546"
    "&current=temperature_2m,weather_code"
    "&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max"
    "&temperature_unit=celsius"
    "&forecast_days=1";
  http.begin(url);

  // Send the request
  int httpResponseCode = http.GET();

  // Check the response
  if (httpResponseCode > 0) {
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
    weather.mood = getMood(cur_condition);
    weather.condition = getWeatherCondition(mood);

    weather.high = (double)responseJSON["daily"]["temperature_2m_max"][0];
    weather.low = (double)responseJSON["daily"]["temperature_2m_min"][0];
    weather.precipProb = (double)responseJSON["daily"]["precipitation_probability_max"][0];

    // update chicken mood
    updateMood();

    // redraw display
    updateDisplay();

    // free resources
    http.end();
  }
}

void loop() {
  // sweep the servo motor from 0 to 180
  for (int pos = 0; pos <= 180; pos += 1) {
    servo.write(pos);
    delay(10);
  }
  // sweep the servo motor from 180 back to 0
  for (int pos = 180; pos >= 0; pos -= 1) {
    servo.write(pos);
    delay(10);
  }
}

void drawFrame(int pos) {
  
}