#include "STC32Gxx.h"
#include "board.h"
#include "common.h"
#include "zf_gpio.h"
#include "zf_delay.h"
#include "negative_pressure_stage1.h"

#define NEG_PRESSURE_TRIGGER_KEY_PIN     P7_0
#define NEG_PRESSURE_TRIGGER_KEY_IN      P70
#define NEG_PRESSURE_KEY_PRESSED         0
#define NEG_PRESSURE_KEY_RELEASED        1

static void negative_pressure_key_init(void)
{
    gpio_mode(NEG_PRESSURE_TRIGGER_KEY_PIN, GPIO);
}

static uint8 negative_pressure_key_pressed_once(void)
{
    if(NEG_PRESSURE_KEY_PRESSED == NEG_PRESSURE_TRIGGER_KEY_IN)
    {
        delay_ms(20);
        if(NEG_PRESSURE_KEY_PRESSED == NEG_PRESSURE_TRIGGER_KEY_IN)
        {
            return 1u;
        }
    }
    return 0u;
}

static void negative_pressure_wait_key_release(void)
{
    while(NEG_PRESSURE_KEY_PRESSED == NEG_PRESSURE_TRIGGER_KEY_IN)
    {
        negative_pressure_stage1_off();
        delay_ms(5);
    }
    delay_ms(20);
}

void main(void)
{
    WTST = 0;
    DisableGlobalIRQ();

    board_init();
    delay_ms(200);
    negative_pressure_stage1_init();
    negative_pressure_key_init();

    EnableGlobalIRQ();

    while(1)
    {
        negative_pressure_stage1_off();

        if(negative_pressure_key_pressed_once())
        {
            negative_pressure_stage1_burst(NEG_PRESSURE_STAGE1_DUTY_PERCENT,
                                           NEG_PRESSURE_STAGE1_BURST_TIME_MS);
            negative_pressure_wait_key_release();
        }

        delay_ms(10);
    }
}
