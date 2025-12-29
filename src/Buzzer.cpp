#include "Buzzer.h"

Buzzer::Buzzer(Pins pin) :
m_buzzerPin(pin)
{
    pinMode(static_cast<uint32_t>(m_buzzerPin), OUTPUT);
    digitalWrite(static_cast<uint32_t>(m_buzzerPin), LOW);
}

void Buzzer::loop()
{
    if (m_state && m_onTime_ms &&
         millis() - m_timeOn_ms >= m_onTime_ms)
    {
        m_state = LOW;
        digitalWrite(static_cast<uint32_t>(m_buzzerPin), m_state);
    }
}

void Buzzer::set(bool state, uint32_t onTime_ms)
{
    m_state = state;
    digitalWrite(static_cast<uint32_t>(m_buzzerPin), m_state);

    if (m_state)
    {
        m_timeOn_ms = millis();
        m_onTime_ms = onTime_ms;
    }
}

bool Buzzer::get()
{
    return m_state;
}
