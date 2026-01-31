#include "OLEDDISPLAY.h"
#include "servoControl.h"
#include <DHT22.h>

OLEDDISPLAY display;
SERVOCONTROL servoCntrl;

#define pinDATA 2
DHT22 dht22(pinDATA);

float foodWeightValue = 0;
int distanceValue = 0;

String lastMsg = "";

void setup() {
  Serial.begin(9600); // Receive from Slave
  display.initDisplay();
  display.initRTC();
}

void loop() {
  // 1️⃣ Read from Slave
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();

    if (msg != lastMsg) { // only update if new
      lastMsg = msg;

      // Parse CSV "weight,distance"
      int commaIndex = msg.indexOf(',');
      if (commaIndex > 0) {
        foodWeightValue = msg.substring(0, commaIndex).toFloat();
        distanceValue = msg.substring(commaIndex + 1).toInt();
      }

      Serial.print("Food weight: "); Serial.println(foodWeightValue);
      Serial.print("Distance: "); Serial.println(distanceValue);
    }
  }

  // 2️⃣ DHT22 readings
  float t = dht22.getTemperature();
  float h = dht22.getHumidity();
  if (dht22.getLastError() != dht22.OK) {
    Serial.print("DHT22 error: "); Serial.println(dht22.getLastError());
  }

  Serial.print("Temp: "); Serial.print(t,1);
  Serial.print("\tHumidity: "); Serial.println(h,1);

  // 3️⃣ Update OLED
  display.shows(foodWeightValue, t, h, distanceValue);

  // 4️⃣ Servo control
  if (display.isScheduleToDispense() && distanceValue > 20 && foodWeightValue > 5.0) {
    servoCntrl.enabledServo(true, foodWeightValue);
  }

  delay(500);
}
