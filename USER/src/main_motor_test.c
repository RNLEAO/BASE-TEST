#include "headfile.h"

#define TEST_PWM              95
#define TEST_BOOT_MS         2000
#define TEST_RUN_MS           800
#define TEST_STOP_MS         1500

volatile uint8 stage1_test_step = 0;

static void run_forward_step(uint8 step)
{
    stage1_test_step = step;
    Cotrl_pwm(TEST_PWM, TEST_PWM);
    delay_ms(TEST_RUN_MS);
    Cotrl_pwm(0, 0);
    delay_ms(TEST_STOP_MS);
}

/*
 * Stage 1, next state:
 * 1. Only initialize board and motor control.
 * 2. Keep the chassis stopped first for safe observation.
 * 3. Drive both motor channels forward together.
 * 4. Stop, then drive forward again to verify restart and stop behavior.
 */
void main(void)
{
    WTST = 0;
    DisableGlobalIRQ();

    board_init();
    Cotrl_Init();

    EnableGlobalIRQ();

    Cotrl_pwm(0, 0);
    delay_ms(TEST_BOOT_MS);

    run_forward_step(1);
    run_forward_step(2);

    stage1_test_step = 3;

    while (1)
    {
        Cotrl_pwm(0, 0);
    }
}
