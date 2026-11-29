// Live Clock - ESP32 + 2x MAX7219 + WiFi
// Tech Trends Shameer
// Wiring: DIN=23, CS=5, CLK=18, VCC=VIN, GND=GND
// Module 2 DIN -> Module 1 DOUT

#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <WiFi.h>
#include <time.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 2   // <-- You have 2 modules, so 2
#define CS_PIN 5

MD_Parola myDisplay = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// --- CHANGE THIS ONLY ---
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
// ------------------------

// IST = GMT +5:30
const long gmtOffset_sec = 19800;
const int daylightOffset_sec = 0;

void setup() {
  Serial.begin(115200);
  myDisplay.begin();
  myDisplay.setIntensity(5); // Brightness 0 to 15
  myDisplay.displayClear();

  // Show "WiFi" while connecting
  myDisplay.displayText("WiFi", PA_CENTER, 100, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
  while (!myDisplay.displayAnimate()) {}

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  // Get time from internet
  configTime(gmtOffset_sec, daylightOffset_sec, "pool.ntp.org", "time.nist.gov");

  myDisplay.displayText("Ready", PA_CENTER, 100, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
  while (!myDisplay.displayAnimate()) {}
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    myDisplay.displayText("No Time", PA_CENTER, 80, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
    while (!myDisplay.displayAnimate()) {}
    delay(1000);
    return;
  }

  char timeStr[10];
  // %H:%M = 24 Hour format like 14:25
  // If you want 12 Hour like 02:25, change to "%I:%M"
  strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);

  Serial.println(timeStr);

  // Show Time - Scrolling, perfect for 2 modules
  myDisplay.displayText(timeStr, PA_CENTER, 80, 1500, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
  while (!myDisplay.displayAnimate()) {}
}
