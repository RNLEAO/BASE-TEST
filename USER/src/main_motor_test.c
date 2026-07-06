#include "headfile.h"

/*
 * Minimal chassis motor test:
 * 1. Only initialize board and motor control.
 * 2. Drive both motors continuously with a small PWM.
 */
void main(void)
{
    WTST = 0;
    DisableGlobalIRQ();

    board_init();
    Cotrl_Init();

    EnableGlobalIRQ();

    Cotrl_pwm(300, 300);

    while (1)
    {
        Cotrl_pwm(300, 300);
    }
}
