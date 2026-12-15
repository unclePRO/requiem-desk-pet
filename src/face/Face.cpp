#include "Face.h"
#include "utils/utils.h"
#include "config.h"

Face::Face(Adafruit_SSD1306& d, unsigned long bi)
    : display(d), lastBlink(0), blinkInterval(bi) {}


void Face::eye(int x1, int y1, int h, int w) {
  display.fillRoundRect(utils::cx(x1 - (w / 2)), utils::cy(y1 + (h / 2)), w, h, 6, ON);
}

void Face::blink() {
  const int n = 7;
  int hs[n] = {15, 10, 5, 2, 5, 10, 15};

  for (int i = 0; i < n; i++) {
    int t = hs[i];
    display.clearDisplay();
    eye(-30, 10, t, 30);
    eye(30, 10, t, 30);
    display.display();
    delay(6);
  }
  drawOpen();
}

void Face::update() {
  if (millis() - lastBlink >= blinkInterval) {
    lastBlink = millis();   // remember when this happened
    this->blink();
  }
}

void Face::drawOpen() {
  display.clearDisplay();
  int h = 20;
  eye(-30, 10, h, 30);
  eye(30, 10, h, 30);
  display.display();
}