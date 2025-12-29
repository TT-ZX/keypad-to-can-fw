#define ARDUINO_MAIN

#include "Arduino.h"

#include "App.h"
#include "Assert.h"

void initVariant() __attribute__((weak));
void initVariant()
{
    // Weak empty variant initialization function.
    // May be redefined by variant files.
}

// Initialize C library
extern "C" void __libc_init_array(void);

/*
 * \brief Main entry point of Arduino application
 */
int main( void )
{
    init();

    __libc_init_array();

    initVariant();

    delay(1);

    // Start serial for debugging purposes
    SER_DEV.begin(115200);
    SER_DEV.println("Power Up");
    SER_DEV.print("SystemCoreClock=");
    SER_DEV.println(SystemCoreClock);

    App * app = new App(SER_DEV);
    assert(app);
    
    for (;;)
    {
        app->loop();
        
        if (&serialEventRun) 
        {
            serialEventRun();
        }
    }

    return 0;
}