#ifndef __SERVOCONTROL__H
#define __SERVOCONTROL__H

class SERVOCONTROL {
  public:
    SERVOCONTROL();
    ~SERVOCONTROL();
    void initServo();
    void enabledServo(bool enabled, float weight);

  private:
    const int pin = 4;
    bool dispensing = false;
};

#endif
