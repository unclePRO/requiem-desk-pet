#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

enum class State {IDLE, SLEEP};

class Face {
private:
    Adafruit_SSD1306& display;
    State state;
    unsigned long int lastBlink;
    unsigned long int blinkInterval;
    unsigned long int lastAction;
    unsigned long int sleepInterval;

    void fillHalfEllipse(int cx, int cy, int rx, int ry, int cutY);
    void drawEye(int cx, int lidY);
    void drawMouth();
    void render(int lidY);

public:
    Face(Adafruit_SSD1306& d, unsigned long bi, unsigned long si);
    void drawIdle();
    void drawSleep();
    void blink();
    void poke();
    void setState(State s);
    void update();
};