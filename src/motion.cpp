#include <Arduino.h>
#include "config.h"
#include "motion.h"

static unsigned long lastTriggerTime = 0; //this variable remembers the last time motion fired, across function calls.

void motionInit() 
{
    pinMode(PIR_PIN, INPUT);
}

bool motionTriggered() 
{
    bool pinIsHigh = digitalRead(PIR_PIN) == HIGH;
    unsigned long now = millis(); // millis returns how many milliseconds have passed since the board booted up.

    if (pinIsHigh && (now - lastTriggerTime > MOTION_DEBOUNCE_MS)) 
    {
        lastTriggerTime = now;
        return true;
    }
    return false;
}