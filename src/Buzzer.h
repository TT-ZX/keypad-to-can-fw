#ifndef BUZZER_H
#define BUZZER_H

#include <stdint.h>
#include <Arduino.h>

#include "pins.h"

class Buzzer
{
public:
    Buzzer(Pins pin);

    void loop();
    void set(bool state, uint32_t onTime_ms = 0);
    bool get();

private:
    const Pins m_buzzerPin;
    uint32_t m_timeOn_ms = 0;
    uint32_t m_onTime_ms = 0;
    bool m_state = LOW;
};


#endif // BUZZER_H
