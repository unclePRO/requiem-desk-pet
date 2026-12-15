#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

class Face {
private:
    Adafruit_SSD1306& display;
    unsigned long int lastBlink;
    unsigned long int blinkInterval;

public:
    Face(Adafruit_SSD1306& d, unsigned long bi);
    void eye(int x1, int y1, int h, int w);
    void blink();
    void update();
    void drawOpen();
};