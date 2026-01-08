#define TFT_WIDTH 135
#define TFT_HEIGHT 240

#include <Arduino.h>
#include <WiFi.h>
#include <TFT_eSPI.h>
#include <Dexcom.h>

#include "secrets.h"

#define TFT_BL 4  // Define backlight pin

TFT_eSPI tft = TFT_eSPI();  // Invoke library, pins defined in User_Setup.h
Dexcom dexcom;
#define TFT_BLACK 0x0000 // black

const int pwmFreq = 10000;
const int pwmResolution = 8;
const int pwmLedChannelTFT = 0;

// put function declarations here:
int myFunction(int, int);
void displayStatus(const char* message);

void setup() {
  Serial.begin(115200);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.setTextSize(3);

  pinMode(TFT_BL, OUTPUT);      // TTGO T-Display enable Backlight pin 4
  digitalWrite(TFT_BL, HIGH);   // T-Display turn on Backlight

  displayStatus("Connecting to WiFi...");
  Serial.printf("Connecting to %s  ", wifi_ssid);
  WiFi.begin(wifi_ssid, wifi_password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" CONNECTED");

  displayStatus("Connecting to Dexcom...");
  Serial.printf("Connecting to Dexcom account %s ", dexcom_username);
  dexcom.createSession(dexcom_username, dexcom_password);
  if (dexcom.accountStatus == DexcomStatus::LoggedIn) {
    displayStatus("Connected!");
  } else {
    switch (dexcom.accountStatus) {
        case DexcomStatus::SessionNotValid:   displayStatus("Session ID invalid"); break;
        case DexcomStatus::SessionNotFound:   displayStatus("Session not found"); break;
        case DexcomStatus::AccountNotFound:   displayStatus("Account not found"); break;
        case DexcomStatus::PasswordInvalid:   displayStatus("Password invalid"); break;
        case DexcomStatus::MaxAttempts:       displayStatus("Maximum authentication attempts exceeded"); break;
        case DexcomStatus::UsernameNullEmpty: displayStatus("Username NULL or empty"); break;
        case DexcomStatus::PasswordNullEmpty: displayStatus("Password NULL or empty"); break;
        default: displayStatus("Unknown error"); break;
    }
  }

  int result = myFunction(2, 3);
  Serial.printf("The result is: %d\n", result);
}

void loop() {
  if (dexcom.accountStatus != DexcomStatus::LoggedIn) {
    return;
  }

  displayStatus("Getting data...");

  GlucoseData d = dexcom.getLastGlucose();
  if (d.glucose == -1) return;
  Serial.print("Glucose: ");
  Serial.println(d.glucose);

  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0, 2);

  tft.printf("Glucose:\n%d mg/dL", d.glucose);

  // Serial.print("Trend: ");     printTrend(d.trend);
  // Serial.print("Adv Trend: "); printAdvTrend(d.advTrend);
  // Serial.print("Range: ");     printRange(d.range);
  // Serial.print("Timestamp: "); Serial.println(d.timestamp);

  delay(15000);
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}

void displayStatus(const char* message) {
  Serial.println(message);
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0, 2);
  tft.println(message);
}