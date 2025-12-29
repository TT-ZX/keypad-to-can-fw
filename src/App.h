#include <Keypad.h>
#include <STM32_CAN.h>

#include "pins.h"
#include "Buzzer.h"


class App
{
public:
    App(Stream &serialDev);
    
    void loop();

private:
    static const byte ROWS = 4; //four rows
    static const byte COLS = 3; //four columns
    //define the cymbols on the buttons of the keypads
    char hexaKeys[ROWS][COLS] =
    {
        {'1','2','3'},
        {'4','5','6'},
        {'7','8','9'},
        {'E','0','F'}
    };

    // Connect to the row pinouts of the keypad
    byte rowPins[ROWS] =
    {
        static_cast<int>(Pins::K_A),
        static_cast<int>(Pins::K_B),
        static_cast<int>(Pins::K_C),
        static_cast<int>(Pins::K_D)
    };
    
    // Connect to the column pinouts of the keypad
    byte colPins[COLS] =
    {
        static_cast<int>(Pins::K_1),
        static_cast<int>(Pins::K_2),
        static_cast<int>(Pins::K_3)
    };
    
    // Initialize an instance of class NewKeypad
    Keypad *customKeypad = nullptr;
    
    Stream &m_serialDev;

    STM32_CAN * m_canDev = nullptr;
    const uint32_t CAN_BAUD_RATE = 250000;

    Buzzer * m_buzzer = nullptr;
    const uint32_t BUZZ_TIME_ms = 100;

    void sendCanMsg(char key);
};
