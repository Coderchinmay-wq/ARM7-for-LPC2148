#include <LPC21xx.h>

void serial(void);
void delay(void);
unsigned char rx;

int main()
{
    unsigned int i;
    unsigned char msg[] = "BVB";

    serial();

    while(1)
    {
        for(i=0; i<3; i++)
        {
            while(!(U0LSR & 0x20));
            U0THR = msg[i];
        }
					
        while(!(U0LSR & 0x01));
				msg[i] = U0RBR;
        U0THR = msg[i];
        delay();
    }
}

void serial()
{
   

    PINSEL0 = 0x00000005;
    U0LCR = 0x83;
    U0DLL = 0x61;
		U0IER = 0x01;
    U0LCR = 0x03;
}

void delay()
{
    volatile unsigned int i;

    for(i=0; i<10000; i++);
}
