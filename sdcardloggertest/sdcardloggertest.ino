#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>

const int beamPin = 4;
const int sdChipSelect = 10;
const char logName[] = "COUNTS.CSV";

SSD1306AsciiWire oled;
unsigned long count = 0;
int clearBeamState;
bool wasBlocked = false;
bool sdReady;

void showCount() {
  oled.clear();
  oled.println(F("Count"));
  oled.println(count);
}

void logCount(unsigned long elapsedMs) {
  File logFile = SD.open(logName, FILE_WRITE);
  if (!logFile) {
    Serial.println(F("Could not open COUNTS.CSV"));
    return;
  }

  if (logFile.size() == 0) {
    logFile.println(F("count,elapsed_ms"));
  }

  logFile.print(count);
  logFile.print(',');
  logFile.println(elapsedMs);
  logFile.close();
}

void setup() {
  Serial.begin(9600);
  pinMode(beamPin, INPUT_PULLUP);

  Wire.begin();
  oled.begin(&Adafruit128x64, 0x3C);
  oled.setFont(System5x7);
  oled.set2X();
  showCount();

  sdReady = SD.begin(sdChipSelect);
  if (sdReady) {
    Serial.println(F("SD ready"));
  } else {
    Serial.println(F("SD init failed"));
  }

  delay(250);
  clearBeamState = digitalRead(beamPin);
}

void loop() {
  bool blocked = digitalRead(beamPin) != clearBeamState;

  if (blocked && !wasBlocked) {
    unsigned long elapsedMs = millis();
    count++;

    showCount();
    Serial.println(count);

    if (sdReady) {
      logCount(elapsedMs);
    }
  }

  wasBlocked = blocked;
}
