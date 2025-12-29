#include <Arduino.h>

#include "Assert.h"

#ifndef SER_DEV
#define SER_DEV Serial
#endif

void __assert_func(const char *file, int line, const char *func, const char *failedexpr)
{
    while (1)
    {
        SER_DEV.print("Critical system error in file ");
        SER_DEV.print(file);
        SER_DEV.print(", at line number ");
        SER_DEV.print(line);
        SER_DEV.println(".");
        SER_DEV.print("Assert failed function ");
        SER_DEV.print(func);
        SER_DEV.print(", failed expression was ");
        SER_DEV.print(failedexpr);
        SER_DEV.println(".");
        delay(1000);

        #ifdef RST_ON_ASSERT
        NVIC_SystemReset();  // Processor software reset
        #endif
    }
}
