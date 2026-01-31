#ifndef __OLEDDISPLAY__H
#define __OLEDDISPLAY__H

#include <Wire.h>
#include <RtcDS1302.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Arduino.h>

class OLEDDISPLAY {
public:
    OLEDDISPLAY();
    ~OLEDDISPLAY();

    void initDisplay();
    void initRTC();
    void shows(float foodWeight, float temp, float humid, float distance);
    bool isScheduleToDispense();

private:
    void drawDateTime();
    void drawFoodWeight(float foodWeight);
    void drawDistance(float distance);
    void drawTempHumid(float temp, float humid);

    // DS1302 RTC
    ThreeWire myWire;
    RtcDS1302<ThreeWire> rtc;

    // OLED
    Adafruit_SH1106G oled;

    int lastDispenseDay = -1;
    bool morningDone = false;
    bool afternoonDone = false;
    bool eveningDone = false;
};

#endif
