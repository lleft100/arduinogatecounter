#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int beamPin = 4;
unsigned long objectCount = 0;
int clearBeamState;
bool wasBlocked = false;

void showCount() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(4);
  display.setCursor(0, 0);
  display.print(F("Count"));

  display.setTextSize(2);
  display.setCursor(0, 38);
  display.print(objectCount);

  display.display();
}

void setup() {
  Serial.begin(9600);
  pinMode(beamPin, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED failed"));
    while (true) {
      delay(100);
    }
  }

  // Read the sensor with the beam clear at startup.
  delay(250);
  clearBeamState = digitalRead(beamPin);
  showCount();
}

void loop() {
  bool isBlocked = digitalRead(beamPin) != clearBeamState;

  // Count only when the beam changes from clear to blocked.
  if (isBlocked && !wasBlocked) {
    objectCount++;
    showCount();

    Serial.print(F("Object detected. Count: "));
    Serial.println(objectCount);

    Serial.println(digitalRead(beamPin));
  delay(200);
  }

  wasBlocked = isBlocked;
}
