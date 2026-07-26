#include "delay.h"
#include "user_config.h"

void delay_ms(unsigned int ms)
{
    unsigned int i;
    for (i = 0; i < ms; i++) {
        delay_cycles(32000);
    }
}

void delay_us(unsigned int us)
{
    unsigned int i;
    for (i = 0; i < us; i++) {
        delay_cycles(32);
    }
}
