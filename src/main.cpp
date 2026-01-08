#define TFT_WIDTH 135
#define TFT_HEIGHT 240

#include <Arduino.h>
#include <WiFi.h>
#include <TFT_eSPI.h>
#include "secrets.h"

#define TFT_BL 4  // Define backlight pin

TFT_eSPI tft = TFT_eSPI();  // Invoke library, pins defined in User_Setup.h
#define TFT_BLACK 0x0000 // black

const int pwmFreq = 10000;
const int pwmResolution = 8;
const int pwmLedChannelTFT = 0;

// put function declarations here:
int myFunction(int, int);

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  pinMode(TFT_BL, OUTPUT);      // TTGO T-Display enable Backlight pin 4
  digitalWrite(TFT_BL, HIGH);   // T-Display turn on Backlight

  Serial.begin(115200);
  Serial.printf("Connecting to %s  ", wifi_ssid);
  WiFi.begin(wifi_ssid, wifi_password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" CONNECTED");

  int result = myFunction(2, 3);
  Serial.printf("The result is: %d\n", result);
}

void loop() {
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0, 2);
  tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.setTextSize(2);
  tft.println("Hello, World!");
  delay(2000);
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}