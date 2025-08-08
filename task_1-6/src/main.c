#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include <stdio.h>
#include <stdint.h>



uint8_t reverseBits(uint8_t input) {
    uint8_t result = 0;
    for (int i = 0; i < 8; i++) {
        if ((input >> i) & 1) {
            result |= (1 << (7 - i));
        }
    }
    return result;
}
void printBinary(uint8_t val) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (val >> i) & 1);
    }}

int main() {
    uint8_t input = 0b11010010;  
    uint8_t output = reverseBits(input);

    printf("Original : 0x%02X (", input);
    printBinary(input);
    printf(")\n");

    printf("Reversed : 0x%02X (",output);
    printBinary(output);
    printf(")\n");

    return 0;
}
