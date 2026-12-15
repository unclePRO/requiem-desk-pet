#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "utils/utils.h"
#include "face/Face.h"
#include "config.h"

const int buttonPin = 18;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
Face face(display, 10000);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(ON);
  display.setCursor(0, 0);
  // display.println("HI DOSTO");
  // display.display();
}

void loop() {
  display.clearDisplay();
  int h = 20;
  face.eye(-30, 10, h, 30);
  face.eye(30, 10, h, 30);
  display.display();
  
  face.update();
}