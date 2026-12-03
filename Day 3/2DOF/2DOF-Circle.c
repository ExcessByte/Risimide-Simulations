#include "halo.h"
#include <stdio.h>
#include <math.h>

#define PI 3.141592653589793
#define RAD_TO_DEG(rad) ((rad) * 180.0 / PI)

#define L1 10.0
#define L2 10.0

/* Convert servo angle to PWM duty cycle */
unsigned int angle_to_duty_us(unsigned int angle)
{
    if (angle > 180) angle = 180;
    return 40000 + (angle * 40000) / 180;
}

/* Inverse kinematics */
void inverse_kinematics(float x, float y, float* t1, float* t2)
{
    float d = (x*x + y*y - L1*L1 - L2*L2) / (2*L1*L2);

    if (d >  1.0) d =  1.0;
    if (d < -1.0) d = -1.0;

    float theta2 = acos(d);
    float theta1 = atan2(y, x) -
                   atan2(L2 * sin(theta2), L1 + L2 * cos(theta2));

    *t1 = RAD_TO_DEG(theta1);
    *t2 = RAD_TO_DEG(theta2);
}

/* Move end-effector */
void move_to(float x, float y)
{
    float t1, t2;
    inverse_kinematics(x, y, &t1, &t2);

    if (t1 < 0)   t1 = 0;
    if (t1 > 180) t1 = 180;
    if (t2 < 0)   t2 = 0;
    if (t2 > 180) t2 = 180;

    WRITE_REGISTER(0x40004004, angle_to_duty_us((unsigned int)t1));
    WRITE_REGISTER(0x40004044, angle_to_duty_us((unsigned int)t2));

    delay_us(20);
}

/* PWM init */
void initialize_pwm(void)
{
    WRITE_REGISTER(0x40004000, 800000);
    WRITE_REGISTER(0x40004040, 800000);
    WRITE_REGISTER(0x40004008, 0x01);
    WRITE_REGISTER(0x40004048, 0x01);
}

/* Linear interpolation */
void move_line(float xs, float ys, float xe, float ye, int steps)
{
    for (int i = 0; i <= steps; i++)
    {
        float x = xs + i * (xe - xs) / steps;
        float y = ys + i * (ye - ys) / steps;
        move_to(x, y);
    }
}

/* Draw circle */
void draw_circle(void)
{
    int segments = 10;
    int steps = 15;
    float cx = -7.5, cy = 12.5; // Center of the circle
    float radius = 2.5;

    float px = cx + radius;
    float py = cy;

    for (int i = 1; i <= segments; i++) {
        int theta = (2.0 * PI * i) / segments;
        float nx = cx + radius * cos(theta);
        float ny = cy + radius * sin(theta);

        move_line(px, py, nx, ny, steps);

        px = nx;
        py = ny;
    }
}

/* Main */
void fw_main(void)
{
    initialize_pwm();

    while (1)
    {
        draw_circle();
    }
}
