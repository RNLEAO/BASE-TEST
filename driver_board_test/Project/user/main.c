#include "headfile.h"

#define TEST_LOOP_PERIOD_MS          1U

#define TEST_PWM_FREQUENCY_HZ     17000UL
#define TEST_PWM_DUTY              4000U

/* Verified wiring copied from the main CIJIANKE project. */
#define LEFT_MOTOR_PWM       PWMA_CH3P_P64
#define LEFT_MOTOR_DIR       P66
#define LEFT_MOTOR_DIR_IO    IO_P66
#define RIGHT_MOTOR_PWM      PWMA_CH1P_P60
#define RIGHT_MOTOR_DIR      P62
#define RIGHT_MOTOR_DIR_IO   IO_P62
#define MOTOR_FORWARD_LEVEL  0U

#define EMERGENCY_STOP_PIN   P73
#define EMERGENCY_STOP_IO    IO_P73
#define RUN_STATUS_IO        IO_P74

static uint8 emergency_stop_latched = 0U;

static void driver_test_stop(void)
{
    pwm_set_duty(LEFT_MOTOR_PWM, 0U);
    pwm_set_duty(RIGHT_MOTOR_PWM, 0U);
    gpio_set_level(RUN_STATUS_IO, GPIO_LOW);
}

static void driver_test_run(void)
{
    LEFT_MOTOR_DIR = MOTOR_FORWARD_LEVEL;
    RIGHT_MOTOR_DIR = MOTOR_FORWARD_LEVEL;

    pwm_set_duty(LEFT_MOTOR_PWM, TEST_PWM_DUTY);
    pwm_set_duty(RIGHT_MOTOR_PWM, TEST_PWM_DUTY);
    gpio_set_level(RUN_STATUS_IO, GPIO_HIGH);
}

static void driver_test_init(void)
{
    clock_init(SYSTEM_CLOCK_33_1776M);

    gpio_init(EMERGENCY_STOP_IO, GPI, GPIO_HIGH, GPI_PULL_UP);
    gpio_init(LEFT_MOTOR_DIR_IO, GPO, GPIO_LOW, GPO_PUSH_PULL);
    gpio_init(RIGHT_MOTOR_DIR_IO, GPO, GPIO_LOW, GPO_PUSH_PULL);
    gpio_init(RUN_STATUS_IO, GPO, GPIO_LOW, GPO_PUSH_PULL);

    pwm_init(LEFT_MOTOR_PWM, TEST_PWM_FREQUENCY_HZ, 0U);
    pwm_init(RIGHT_MOTOR_PWM, TEST_PWM_FREQUENCY_HZ, 0U);

    LEFT_MOTOR_DIR = MOTOR_FORWARD_LEVEL;
    RIGHT_MOTOR_DIR = MOTOR_FORWARD_LEVEL;
    driver_test_stop();
}

void main(void)
{
    driver_test_init();

    if (EMERGENCY_STOP_PIN == 0)
    {
        emergency_stop_latched = 1U;
        driver_test_stop();
    }
    else
    {
        driver_test_run();
    }

    while (1)
    {
        if (!emergency_stop_latched && EMERGENCY_STOP_PIN == 0)
        {
            emergency_stop_latched = 1U;
            driver_test_stop();
        }

        system_delay_ms(TEST_LOOP_PERIOD_MS);
    }
}
