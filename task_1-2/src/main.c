#include <avr/io.h>
#include <stdint.h>

void shortDelay (void)
{
uint16_t i;
for (i = 0x0100; i > 0; i--) {
// prevent code optimization by using inline assembly
asm volatile ( "nop" ); // one cycle with no operation
}
}

int main(void)
{
    DDRF |= (1 << DDF5);

    while (1)
    {
        PORTF ^= (1 << PORTF5); // Toggle LED
        shortDelay();           // short delay
    }
}
/*00 00        nop              ; 1 cycle
01 97        sbiw r24, 0x01   ; 2 cycles
e9 f7        brne .-6         ; 2 cycles if branch taken
So, total delay cycles ≈ 256 iterations × 5 cycles = 1280 cycles
1 cycle = 1 / 16,000,000 seconds = 62.5 ns
1280 cycles = 1280 × 62.5 ns = 80,000 ns = 80 µs
1 second = 16 million clock cycles at 16 MHz
16,000,000/5 =3,200,000 iterations*/