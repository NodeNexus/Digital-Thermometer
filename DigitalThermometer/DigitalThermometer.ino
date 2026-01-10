/*
 * Arduino digital thermometer
 * DS18B20 on a 16x2 I2C display, with the lowest and highest reading since start.
 */
#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal_I2C.h>

const byte SENSOR_PIN = 2;  // needs a 4.7k pull-up to 5 V
const unsigned long CONVERSION_MS = 750;  // how long a 12-bit reading takes

OneWire bus(SENSOR_PIN);
DallasTemperature sensors(&bus);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // try 0x3F if the screen stays blank

float lowest = NAN, highest = NAN;
unsigned long requestedAt = 0;

// Writes a full 16 characters so nothing from the previous reading is left behind.
void printLine(byte row, const char *text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", text);
  lcd.setCursor(0, row);
  lcd.print(line);
}

void showReading(float celsius) {
  char now[8], low[8], high[8], text[17];
  dtostrf(celsius, 0, 1, now);
  dtostrf(lowest, 0, 1, low);
  dtostrf(highest, 0, 1, high);
  snprintf(text, sizeof(text), "Now %s%cC", now, 223);  // 223 is the degree sign on these displays
  printLine(0, text);
  snprintf(text, sizeof(text), "%s to %s", low, high);
  printLine(1, text);
  Serial.println(now);
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  sensors.begin();
  sensors.setWaitForConversion(false);
  sensors.requestTemperatures();
  requestedAt = millis();
  printLine(0, "Measuring");
}

void loop() {
  if (millis() - requestedAt < CONVERSION_MS + 250) return;
  const float celsius = sensors.getTempCByIndex(0);
  sensors.requestTemperatures();
  requestedAt = millis();

  // The library returns -127 for a missing sensor. 85 is the power-on value, before any measurement.
  if (celsius == DEVICE_DISCONNECTED_C || (celsius == 85.0f && isnan(lowest))) {
    printLine(0, "No sensor");
    printLine(1, "Check pin 2");
    sensors.begin();  // finds it again once it is plugged back in
    sensors.setWaitForConversion(false);
    return;
  }
  if (isnan(lowest) || celsius < lowest) lowest = celsius;
  if (isnan(highest) || celsius > highest) highest = celsius;
  showReading(celsius);
}
