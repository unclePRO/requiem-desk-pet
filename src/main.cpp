#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define ON SSD1306_WHITE
#define OFF SSD1306_BLACK

const int buttonPin = 18;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
unsigned long lastBlink = 0;
const unsigned long blinkInterval = 10000;


// functions to change into 4 quadrant graph system
int x(int x1) {
  return 64 + x1;
}

int y(int y1) {
  return 32 - y1;
}

void eye(int x1, int y1, int h, int w) {
  display.fillRoundRect(x(x1 - (w / 2)), y(y1 + (h / 2)), w, h, 6, ON);
}

void blink(int h) {
  int n = 7;
  int hs[n] = {15, 10, 5, 2, 5, 10, 15};

  for (int i = 0; i < n; i++) {
    int t = hs[i];
    display.clearDisplay();
    eye(-30, 10, t, 30);
    eye(30, 10, t, 30);
    display.display();
    delay(6);
  }
}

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
  eye(-30, 10, h, 30);
  eye(30, 10, h, 30);
  display.display();
  if (millis() - lastBlink >= blinkInterval) {
    lastBlink = millis();   // remember when this happened
    blink(h);
  }
}