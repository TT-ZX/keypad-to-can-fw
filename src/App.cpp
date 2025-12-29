#include "App.h"
#include "Assert.h"

App::App(Stream &serialDev) :
    m_serialDev(serialDev)
{
    // Remap pin pair PA11/12 in place of pin pair PA9/10
    #ifdef REMAP_PA11_PA12
    SYSCFG->CFGR1 |= SYSCFG_CFGR1_PA11_PA12_RMP;
    #endif
    
    m_canDev = new STM32_CAN(CAN1, DEF);
    assert(m_canDev);

    m_canDev->begin(false);
    m_canDev->setBaudRate(CAN_BAUD_RATE);

    // Setup CAN termination enable pin (LOW to enable)
    pinMode(static_cast<uint32_t>(Pins::CAN_TERM), OUTPUT);
    digitalWrite(static_cast<uint32_t>(Pins::CAN_TERM), LOW);

    m_buzzer = new Buzzer(Pins::BUZZER);
    assert(m_buzzer);

    // Two beeps on start up
    m_buzzer->set(HIGH, BUZZ_TIME_ms);
    while (m_buzzer->get())
    {
        m_buzzer->loop();
    }

    delay(BUZZ_TIME_ms);

    m_buzzer->set(HIGH, BUZZ_TIME_ms);
    while (m_buzzer->get())
    {
        m_buzzer->loop();
    }

    customKeypad = new Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);
    assert(customKeypad);
}

void App::loop()
{
    char customKey = customKeypad->getKey();
  
    if (customKey)
    {
        m_serialDev.println(customKey);
        sendCanMsg(customKey);
        m_buzzer->set(HIGH, BUZZ_TIME_ms);
    }

    m_buzzer->loop();
}

void App::sendCanMsg(char key)
{
        CAN_message_t CanTxMsg = {0};
        CanTxMsg.id = 0x1A5;
        CanTxMsg.flags.extended = 0;
        CanTxMsg.len = 1;
        CanTxMsg.buf[0] = key;
        m_canDev->write(CanTxMsg);
}
