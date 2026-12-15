#include "Face.h"
#include "config.h"
#include "utils/utils.h"

namespace {
const int LEFT_CX  = -32;            // x of center of left eye
const int RIGHT_CX = -LEFT_CX;       //x of center of right eye 
const int EYE_CY   = 8;              // y of center of eye's ellipse
const int EYE_RX   = 10;             // horizontal radius
const int EYE_RY   = 15;             // vertical radius
const int LID_OPEN = 12;             // y of top of eye lid
const int LID_SHUT = -8;             // y of bottom of eye lid
const int LID_HALF = 13;             // half the lid lie's width
}

Face::Face(Adafruit_SSD1306& d, unsigned long bi, unsigned long si)
    : display(d), state(State::IDLE), lastBlink(0), blinkInterval(bi), lastAction(0), sleepInterval(si) {}

void Face::fillHalfEllipse(int cx, int cy, int rx, int ry, int cutY) {
  for (int y = cutY; y >= cy - ry; y--) {
    float dy = (float)(y - cy) / (ry + 0.5f);
    float t = 1.0f - dy * dy;
    if (t < 0) continue;
    int half = (int)(rx * sqrtf(t) + 0.5f);
    display.drawFastHLine(utils::cx(cx - half), utils::cy(y), 2 * half + 1, ON);
  }
}

void Face::drawEye(int cx, int lidY) {
  fillHalfEllipse(cx, EYE_CY, EYE_RX, EYE_RY, lidY);
  display.drawFastHLine(utils::cx(cx - LID_HALF), utils::cy(lidY), 2 * LID_HALF + 1, ON);
}

void Face::drawMouth() {
  display.drawFastHLine(utils::cx(0), utils::cy(-22), 8, ON);
  display.drawLine(utils::cx(8), utils::cy(-22), utils::cx(9), utils::cy(-21), ON);
}

void Face::render(int lidY) {
  display.clearDisplay();
  drawEye(LEFT_CX, lidY);
  drawEye(RIGHT_CX, lidY);
  drawMouth();
  display.display();
}

void Face::drawIdle() {
  render(LID_OPEN);
}

void Face::drawSleep() {
  render(LID_SHUT);
}

void Face::blink() {
  const int n = 7;
  const int lids[n] = {LID_OPEN, 5, -2, LID_SHUT, -2, 5, LID_OPEN};
  for (int i = 0; i < n; i++) {
    render(lids[i]);
    delay(15);
  }
}

void Face::poke() {
  lastAction = millis();
  if (state == State::SLEEP) setState(State::IDLE);
}

void Face::setState(State s) {
  state = s;
  lastAction = millis();
  lastBlink  = millis();

  switch (s)
  {
  case State::IDLE:
    drawIdle();
    break;
  
  case State::SLEEP:
    drawSleep();
    break;

  default:
    break;
  }
}

void Face::update() {
  switch (state)
  {
  case State::IDLE:
    if (millis() - lastBlink >= blinkInterval) {
      lastBlink = millis();
      blink();
    }

    if (millis() - lastAction >= sleepInterval) {
      setState(State::SLEEP);
    }

    break;
  
  case State::SLEEP:

    break;
  default:
    break;
  }
}