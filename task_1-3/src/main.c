#include <avr/io.h>
#include <util/delay.h> 


void wait(uint16_t millis);


int main(void)
{
    DDRF |= (1 << DDF5);

    while (1)
    {
        PORTF ^= (1 << PORTF5); // Toggle LED
        wait(1000);          // Wait 1000 ms (1 second)
    }
}


void wait(uint16_t millis)
{
    uint16_t i;
    while (millis--)
    {
        
        for (i = 0; i <= 3200; i++)
        {
            asm volatile("nop"); 
        }
    }
}