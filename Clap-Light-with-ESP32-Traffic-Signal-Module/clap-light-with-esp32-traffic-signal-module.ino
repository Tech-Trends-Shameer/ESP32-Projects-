// Clap Light with Traffic Light Module - ESP32
// Clap 1 = Green, Clap 2 = Yellow, Clap 3 = Red, Clap 4 = OFF

#define SOUND_PIN 32 // Sound Sensor DO pin
#define RED_PIN 25 // Traffic Light Red
#define YELLOW_PIN 26 // Traffic Light Yellow
#define GREEN_PIN 27 // Traffic Light Green

int lightState = 0; // 0=OFF, 1=Green, 2=Yellow, 3=Red
unsigned long lastClap = 0;

void setLight(int r, int y, int g) {
  digitalWrite(RED_PIN, r);
  digitalWrite(YELLOW_PIN, y);
  digitalWrite(GREEN_PIN, g);
}

void setup() {
  Serial.begin(115200);
  pinMode(SOUND_PIN, INPUT);
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);

  setLight(0, 0, 0); // Start with all OFF
  Serial.println("Clap Light Ready! Clap to change light");
}

void loop() {
  int sound = digitalRead(SOUND_PIN);

  // Sound sensor gives LOW when it hears a loud sound (clap)
  if (sound == LOW && millis() - lastClap > 600) {
    lastClap = millis();
    lightState++;

    if (lightState > 3) {
      lightState = 0;
    }

    if (lightState == 0) {
      setLight(0, 0, 0);
      Serial.println("Clap -> All OFF");
    }
    if (lightState == 1) {
      setLight(0, 0, 1);
      Serial.println("Clap -> Green ON");
    }
    if (lightState == 2) {
      setLight(0, 1, 0);
      Serial.println("Clap -> Yellow ON");
    }
    if (lightState == 3) {
      setLight(1, 0, 0);
      Serial.println("Clap -> Red ON");
    }

    delay(100);
  }
}
