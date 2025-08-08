#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


int main(void) {
    uint8_t var;

    // 1. Set bit 3
    var = 0b10101010;
    var |= (1 << 3);
    printf("1. Set bit 3:        0x%02X\n", var);

    // 2. Set bits 4 and 6 
    var = 0b10101010;
    var |= (1 << 4) | (1 << 6);
    printf("2. Set bits 4 & 6:   0x%02X\n", var);

    // 3. Clear bit 2
    var = 0b10101110;
    var &= ~(1 << 2);
    printf("3. Clear bit 2:      0x%02X\n", var);

    // 4. Clear bits 2 and 7
    var = 0b10101110;
    var &= ~((1 << 2) | (1 << 7));
    printf("4. Clear bits 2+7:   0x%02X\n", var);

    // 5. Toggle bit 3
    var = 0b10101010;
    var ^= (1 << 3);
    printf("5. Toggle bit 3:     0x%02X\n", var);

    // 6. Set bit 2 and clear bits 5 and 7
    var = 0b11100000;
    var = (var | (1 << 2)) & ~((1 << 5) | (1 << 7));
    printf("6. Set 2, Clear 5+7: 0x%02X\n", var);

    // 7. Swap bits 3–5 with bits 0–2
    var = 0b00111001; 

    // Extract the two bit groups
    uint8_t high = (var >> 3) & 0x07;  // bits 5–3
    uint8_t low  = var & 0x07;         // bits 2–0

    // Clear both bit fields
    var &= ~0x3F;  // clear bits 5–0

    // Set them swapped
    var |= (low << 3) | high;

    printf("Swapped 3:5 with 0:2: 0x%02X\n", var);


    return 0;
}
