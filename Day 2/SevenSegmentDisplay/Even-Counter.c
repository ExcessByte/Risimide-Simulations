#include <stdio.h>
#include "halo.h"

int fw_main(void)
{
    int num = 0;
    int digit0 = 0;
    int digit1 = 0;

    // Enable 7-segment display
    WRITE_REGISTER(0x40000000, 0xFF);
    WRITE_REGISTER(0x40000008, 0x00);

    while (num < 100)
    {
        if (num % 2 == 0) {
            digit0 = num / 10;
            digit1 = num % 10;
        
            // Display the number
            WRITE_REGISTER(0x40000008, (digit1 << 4) | digit0);
        }

        // Visible delay
        delay_us(100);
        
        num = num + 1;
    }

    return 0;
}