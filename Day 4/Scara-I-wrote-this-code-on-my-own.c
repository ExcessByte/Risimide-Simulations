#include "halo.h"

#define printf sim_printf
extern int sim_printf(const char* fmt, ...);

#define GPIO_DIR  0x40000000
#define GPIO_IN   0x40000004
#define GPIO_OUT  0x40000008

void fw_main(void)
{
    int steps = 0, initial_h = 0, rise = 0;

    WRITE_REGISTER(GPIO_DIR, 0x07);
    WRITE_REGISTER(GPIO_OUT, 0x01);
    delay_us(20);

    while (!(READ_REGISTER(GPIO_IN) & 0x08))
    {
        WRITE_REGISTER(GPIO_OUT, 0x05);
        delay_us(20);
        WRITE_REGISTER(GPIO_OUT, 0x01);
        delay_us(200);
        steps++;
    }

    initial_h = steps;
    printf("<t:i> <m:fw> Initial height above ground: %dmm\n", initial_h);

    while (steps > 0) {
        WRITE_REGISTER(GPIO_OUT, 0x07);
        delay_us(20);
        WRITE_REGISTER(GPIO_OUT, 0x03);
        delay_us(200);
        steps--;
    }

    while (!(READ_REGISTER(GPIO_IN) & 0x10))
    {
        WRITE_REGISTER(GPIO_OUT, 0x07);
        delay_us(20);
        WRITE_REGISTER(GPIO_OUT, 0x03);
        delay_us(200);
        steps++;
    }

    rise = steps;
    printf("<t:i> <m:fw> Remaining upward travel from initial position: %dmm\n", rise);

    while (steps > 0) {
        WRITE_REGISTER(GPIO_OUT, 0x05);
        delay_us(20);
        WRITE_REGISTER(GPIO_OUT, 0x01);
        delay_us(200);
        steps--;
    }

    printf("<t:i> <m:fw> Height after 5 steps down from initial position: %dmm\n", initial_h - 5);

    printf("<t:i> <m:fw> Steps to raise 10mm from the home: %d steps\n", 10);

    printf("<t:i> <m:fw> Height after five steps down from the end: %dmm\n", initial_h + rise - 5);

    while (1)
    {
        delay_us(10);
    }
}
