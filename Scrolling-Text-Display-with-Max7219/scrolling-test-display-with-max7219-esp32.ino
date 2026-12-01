#include <MD_Parola.h>
#include <MD_MAX72XX.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1  // 1 Display
#define CS_PIN 5

// DIN = 23, CLK = 18, CS = 5 (Hardware SPI)
MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void setup() {
  Serial.begin(115200);
  P.begin();
  P.setIntensity(5); // Brightness 0-15
  P.displayClear();
  P.displayText("Tech Trends Shameer", PA_CENTER, 50, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
}

void loop() {
  if (P.displayAnimate()) {
    P.displayReset();
  }
}
