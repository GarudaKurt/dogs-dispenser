#include "OLEDDISPLAY.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C   // try 0x3D if blank

// DS1302 pins
#define DS1302_IO   10
#define DS1302_SCLK 9
#define DS1302_CE  11

OLEDDISPLAY::OLEDDISPLAY()
  : myWire(DS1302_IO, DS1302_SCLK, DS1302_CE),
    rtc(myWire),
    oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1)
{}

OLEDDISPLAY::~OLEDDISPLAY() {}

// Initialize OLED
void OLEDDISPLAY::initDisplay() {
    Wire.begin();
    if (!oled.begin(OLED_ADDR, true)) {
        Serial.println("SH1106 OLED not found!");
        while (true);
    }
    oled.clearDisplay();
    oled.setTextColor(SH110X_WHITE);
    oled.display();
}

// Initialize RTC
void OLEDDISPLAY::initRTC() {
    rtc.Begin();
    RtcDateTime compiled = RtcDateTime(__DATE__, __TIME__);
    if (!rtc.IsDateTimeValid()) rtc.SetDateTime(compiled);
    if (rtc.GetIsWriteProtected()) rtc.SetIsWriteProtected(false);
    if (!rtc.GetIsRunning()) rtc.SetIsRunning(true);
    RtcDateTime now = rtc.GetDateTime();
    if (now < compiled) rtc.SetDateTime(compiled);
}

// Draw food weight
void OLEDDISPLAY::drawFoodWeight(float foodWeight) {
    oled.setTextSize(1);
    oled.setCursor(0, 16);
    oled.print("Food: ");
    if (foodWeight < 0) oled.print("--.- g");
    else {
        oled.print(foodWeight, 1);
        oled.print(" g");
    }
}

// Draw distance
void OLEDDISPLAY::drawDistance(float distance) {
    oled.setTextSize(1);
    oled.setCursor(0, 28);
    oled.print("Distance: ");
    oled.print(distance);
    oled.println(" cm");
}

// Draw temperature and humidity
void OLEDDISPLAY::drawTempHumid(float temp, float humid) {
    oled.setTextSize(1);
    oled.setCursor(0, 40);
    oled.print("Temp: ");
    oled.print(temp, 1);
    oled.print(" C");

    oled.setCursor(0, 52);
    oled.print("Hum: ");
    oled.print(humid, 1);
    oled.println(" %");
}

// Draw date and time
void OLEDDISPLAY::drawDateTime() {
    RtcDateTime now = rtc.GetDateTime();
    oled.setTextSize(1);

    // Top-left: Date
    oled.setCursor(0, 0);
    oled.print("Date: ");
    oled.print(now.Year()); oled.print("-");
    if (now.Month() < 10) oled.print("0");
    oled.print(now.Month()); oled.print("-");
    if (now.Day() < 10) oled.print("0");
    oled.print(now.Day());

    // Top-right: Time
    oled.setCursor(80, 0);
    if (now.Hour() < 10) oled.print("0");
    oled.print(now.Hour()); oled.print(":");
    if (now.Minute() < 10) oled.print("0");
    oled.print(now.Minute()); oled.print(":");
    if (now.Second() < 10) oled.print("0");
    oled.print(now.Second());
}

// Main display function
void OLEDDISPLAY::shows(float foodWeight, float temp, float humid, float distance) {
    oled.clearDisplay();
    drawDateTime();
    drawFoodWeight(foodWeight);
    drawDistance(distance);
    drawTempHumid(temp, humid);
    oled.display();
}

// Feeding schedule logic
bool OLEDDISPLAY::isScheduleToDispense() {
    RtcDateTime now = rtc.GetDateTime();
    int hour = now.Hour();
    int today = now.Day();

    if (today != lastDispenseDay) {
        morningDone = false;
        afternoonDone = false;
        eveningDone = false;
        lastDispenseDay = today;
    }

    if (hour >= 6 && hour < 12 && !morningDone) {
        morningDone = true;
        return true;
    }
    if (hour >= 12 && hour < 17 && !afternoonDone) {
        afternoonDone = true;
        return true;
    }
    if (hour >= 17 && hour < 24 && !eveningDone) {
        eveningDone = true;
        return true;
    }

    return false;
}
