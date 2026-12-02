#include "halo.h"

static int is_prime(int n)
{
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int fw_main(void)
{
    // Enable 7-segment display
    WRITE_REGISTER(0x40000000, 0xFF);
    WRITE_REGISTER(0x40000008, 0x00);

    for (int num = 0; num < 100; num++) {
        if (is_prime(num)) {
            int tens = num / 10;
            int ones = num % 10;

            // Tens in upper nibble, ones in lower nibble
            // (swap if your hardware is the other way round)
            WRITE_REGISTER(0x40000008, (ones << 4) | tens);

            delay_us(1000);   // 0.5 s so you can actually see it
        }
    }

    return 0;
}