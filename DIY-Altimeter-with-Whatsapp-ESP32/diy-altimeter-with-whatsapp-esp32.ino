/*
Tech Trends Shameer

ESP32 + MS5611 DIY Altimeter
WhatsApp Monitoring using ThingESP and Twilio

Features:

* Temperature monitoring
* Atmospheric pressure monitoring
* Altitude calculation
* 16x2 I2C LCD display
* WhatsApp commands using ThingESP

Required Libraries:

1. ThingESP
2. MS5611 by Rob Tillaart
3. LiquidCrystal_I2C
4. WiFi
5. Wire
   */

#include <WiFi.h>
#include <ThingESP.h>
#include <Wire.h>
#include <MS5611.h>
#include <LiquidCrystal_I2C.h>

// ---------------- WiFi ----------------

char ssid[] = "WiFi Username";
char pass[] = "WiFi Password";

// ---------------- ThingESP ----------------

ThingESP32 thing("Username", "Project Name", "Device Credentials");

// ---------------- MS5611 ----------------

MS5611 MS5611(0x77);

// ---------------- LCD ----------------

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- Settings ----------------

const float SEA_LEVEL_PRESSURE = 1013.25;

const unsigned long READ_INTERVAL_MS = 1000;

unsigned long lastReadTime = 0;

// ---------------- Sensor Variables ----------------

float temperature = 0.0;
float pressure = 0.0;
float altitude = 0.0;

bool sensorAvailable = false;

// ---------------- Degree Symbol ----------------

byte degreeSymbol[8] = {
0b01100,
0b10010,
0b10010,
0b01100,
0b00000,
0b00000,
0b00000,
0b00000
};

// ---------------- Altitude Calculation ----------------

float calculateAltitude(float pressure, float seaLevelPressure) {

return 44330.0 *
(1.0 - pow(pressure / seaLevelPressure, 0.1903));

}

// ---------------- Setup ----------------

void setup() {

Serial.begin(115200);

Wire.begin(21, 22);

// Initialize LCD

lcd.init();
lcd.backlight();

lcd.createChar(0, degreeSymbol);

lcd.setCursor(0, 0);
lcd.print("MS5611 Init...");

// Initialize MS5611

if (!MS5611.begin()) {


Serial.println("MS5611 not found. Check wiring.");

lcd.setCursor(0, 1);
lcd.print("Sensor not found");

sensorAvailable = false;


} else {


Serial.println("MS5611 initialized.");

MS5611.setOversampling(OSR_ULTRA_HIGH);

sensorAvailable = true;

lcd.clear();

lcd.setCursor(3, 0);
lcd.print("Tech Trends");

lcd.setCursor(5, 1);
lcd.print("Shameer");

delay(1500);


}

// Connect to WiFi

thing.SetWiFi(ssid, pass);

// Initialize ThingESP

thing.initDevice();

Serial.println("ThingESP initialized.");

}

// ---------------- Read Sensor ----------------

bool readSensor() {

if (!sensorAvailable) {
return false;
}

int result = MS5611.read();

if (result != MS5611_READ_OK) {


Serial.print("MS5611 Read Error: ");
Serial.println(result);

return false;


}

temperature = MS5611.getTemperature();

pressure = MS5611.getPressure();

altitude = calculateAltitude(
pressure,
SEA_LEVEL_PRESSURE
);

return true;

}

// ---------------- Update LCD ----------------

void updateLCD() {

lcd.setCursor(0, 0);

lcd.print("T:");
lcd.print(temperature, 1);
lcd.write((byte)0);
lcd.print("C P:");
lcd.print(pressure, 0);
lcd.print("   ");

lcd.setCursor(0, 1);

lcd.print("Alt:");
lcd.print(altitude, 2);
lcd.print("m   ");

}

// ---------------- Serial Monitor ----------------

void printReadings() {

Serial.print("Temperature: ");
Serial.print(temperature, 2);
Serial.println(" C");

Serial.print("Pressure: ");
Serial.print(pressure, 2);
Serial.println(" hPa");

Serial.print("Altitude: ");
Serial.print(altitude, 2);
Serial.println(" m");

Serial.println("----------------------");

}

// ---------------- WhatsApp Response ----------------

String HandleResponse(String query) {

query.trim();
query.toLowerCase();

Serial.print("WhatsApp Query: ");
Serial.println(query);

// Read the latest sensor values

if (!readSensor()) {


return "MS5611 sensor error. Please check the sensor and wiring.";


}

// Temperature

if (query == "temperature") {


String response = "";

response += "Temperature Monitor\n\n";

response += "Temperature: ";
response += String(temperature, 2);
response += " °C";

return response;


}

// Pressure

else if (query == "pressure") {


String response = "";

response += "Pressure Monitor\n\n";

response += "Atmospheric Pressure: ";
response += String(pressure, 2);
response += " hPa";

return response;


}

// Altitude

else if (query == "altitude") {


String response = "";

response += "Altimeter\n\n";

response += "Altitude: ";
response += String(altitude, 2);
response += " meters";

return response;


}

// All readings

else if (query == "status") {


String response = "";

response += "MS5611 Altimeter\n\n";

response += "Temperature: ";
response += String(temperature, 2);
response += " °C\n";

response += "Pressure: ";
response += String(pressure, 2);
response += " hPa\n";

response += "Altitude: ";
response += String(altitude, 2);
response += " m";

return response;


}

// Help command

else if (query == "help") {


String response = "";

response += "Available Commands:\n\n";

response += "temperature\n";
response += "pressure\n";
response += "altitude\n";
response += "status\n";

return response;


}

// Invalid command

else {


return "Invalid command.\n\nType help to see available commands.";


}

}

// ---------------- Main Loop ----------------

void loop() {

// Handle ThingESP and WhatsApp requests

thing.Handle();

// Update LCD periodically

if (millis() - lastReadTime >= READ_INTERVAL_MS) {


lastReadTime = millis();

if (readSensor()) {

  updateLCD();

  printReadings();

}


}

}
