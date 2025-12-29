#ifndef PINS_H
#define PINS_H

enum class Pins : uint32_t
{
    K_A,                // PA_0
    K_B,                // PA_1
    USART2_TX,          // PA_2
    USART2_RX,          // PA_3
    K_1,                // PA_4
    K_2,                // PA_5
    K_3,                // PA_6
    K_4,                // PA_7
    PA_9_NOT_USED,      // PA_9
    PA10_NOT_USED,      // PA_10
    SWDIO,              // PA_13
    SWCLK,              // PA_14
    BUZZER,             // PB_1
    CAN_TERM,           // PB_8
    K_D,                // PF_0
    K_C,                // PF_1
    CAN_RX,             // PA_11_R
    CAN_TX              // PA_12_R
};

#endif // PINS_H //