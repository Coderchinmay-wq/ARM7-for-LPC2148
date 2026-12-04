#include <LPC214x.h>

#define LEDS  (0x000F0000)   // P0.16 to P0.19

void delay(unsigned int count)
{
    unsigned int i, j;

    for(i = 0; i < count; i++)
        for(j = 0; j < 6000; j++);
}

int main(void)
{
    // P0.16-P0.19 as GPIO
    PINSEL1 &= ~(0xFF);

    // P0.16-P0.19 as output
    IODIR0 |= LEDS;

    while(1)
    {
        IOSET0 = LEDS;       // All LEDs ON
        delay(100);

        IOCLR0 = LEDS;       // All LEDs OFF
        delay(100);
    }
}
