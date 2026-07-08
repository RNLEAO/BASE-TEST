#include "headfile.h"

#define STAGE2_SENSOR_COUNT        4
#define STAGE2_UART_INTERVAL_MS   60
#define STAGE2_BOOT_DELAY_MS     500

#define STAGE2_MODE_RAW            0
#define STAGE2_MODE_NORMALIZED     1
#define STAGE2_MODE_DELTA          2
#define STAGE2_MODE_COUNT          3

/*
 * Default channel mapping for the four inductive sensors used by the existing
 * steering code path:
 *   L1 -> adc_num[0]
 *   L2 -> adc_num[4]
 *   L3 -> adc_num[1]
 *   L4 -> adc_num[5]
 *
 * If the physical wiring check later shows a different order, only update this
 * table and the rest of the branch can stay unchanged.
 */
static const uint8 k_stage2_sensor_index[STAGE2_SENSOR_COUNT] = {0, 4, 1, 5};

static uint8 stage2_mode = STAGE2_MODE_RAW;
static uint16 stage2_floor_snapshot[STAGE2_SENSOR_COUNT] = {0};
static uint16 stage2_line_snapshot[STAGE2_SENSOR_COUNT] = {0};
static uint8 stage2_floor_ready = 0;
static uint8 stage2_line_ready = 0;

static int16 stage2_read_raw(uint8 logical_index)
{
    return (int16)adc_num[k_stage2_sensor_index[logical_index]];
}

static int16 stage2_read_normalized(uint8 logical_index)
{
    return adc_guiyi_num[k_stage2_sensor_index[logical_index]];
}

static int16 stage2_preview_error(void)
{
    int16 l1 = stage2_read_normalized(0);
    int16 l2 = stage2_read_normalized(1);
    int16 l3 = stage2_read_normalized(2);
    int16 l4 = stage2_read_normalized(3);
    long weighted_sum = (-3L * l1) + (-1L * l2) + (1L * l3) + (3L * l4);
    long total = l1 + l2 + l3 + l4 + 1L;

    return (int16)((weighted_sum * 10L) / total);
}

static void stage2_capture_floor(void)
{
    uint8 i = 0;

    for (i = 0; i < STAGE2_SENSOR_COUNT; ++i)
    {
        stage2_floor_snapshot[i] = (uint16)stage2_read_raw(i);
    }

    stage2_floor_ready = 1;
}

static void stage2_capture_line(void)
{
    uint8 i = 0;

    for (i = 0; i < STAGE2_SENSOR_COUNT; ++i)
    {
        stage2_line_snapshot[i] = (uint16)stage2_read_raw(i);
    }

    stage2_line_ready = 1;
}

static void stage2_handle_keys(void)
{
    if (key1 == 0)
    {
        while (key1 == 0)
        {
        }

        if (stage2_mode == 0)
        {
            stage2_mode = STAGE2_MODE_COUNT - 1;
        }
        else
        {
            stage2_mode -= 1;
        }
    }

    if (key2 == 0)
    {
        while (key2 == 0)
        {
        }

        stage2_mode += 1;
        if (stage2_mode >= STAGE2_MODE_COUNT)
        {
            stage2_mode = 0;
        }
    }

    if (key3 == 0)
    {
        while (key3 == 0)
        {
        }

        stage2_capture_floor();
    }

    if (key4 == 0)
    {
        while (key4 == 0)
        {
        }

        stage2_capture_line();
    }
}

static void stage2_send_raw_page(void)
{
    int16 l1 = stage2_read_raw(0);
    int16 l2 = stage2_read_raw(1);
    int16 l3 = stage2_read_raw(2);
    int16 l4 = stage2_read_raw(3);

    Uart_Sendnum(l1, l2, l3, l4, l1 + l2, l3 + l4);
}

static void stage2_send_normalized_page(void)
{
    int16 l1 = stage2_read_normalized(0);
    int16 l2 = stage2_read_normalized(1);
    int16 l3 = stage2_read_normalized(2);
    int16 l4 = stage2_read_normalized(3);

    Uart_Sendnum(l1, l2, l3, l4, stage2_preview_error(), l1 + l2 + l3 + l4);
}

static void stage2_send_delta_page(void)
{
    int16 l1 = 0;
    int16 l2 = 0;
    int16 l3 = 0;
    int16 l4 = 0;
    int16 min_gap = 0;
    int16 max_gap = 0;
    int16 gap = 0;
    uint8 i = 0;

    if (stage2_floor_ready != 0)
    {
        l1 = stage2_read_raw(0) - (int16)stage2_floor_snapshot[0];
        l2 = stage2_read_raw(1) - (int16)stage2_floor_snapshot[1];
        l3 = stage2_read_raw(2) - (int16)stage2_floor_snapshot[2];
        l4 = stage2_read_raw(3) - (int16)stage2_floor_snapshot[3];
    }

    if ((stage2_floor_ready != 0) && (stage2_line_ready != 0))
    {
        min_gap = (int16)(stage2_line_snapshot[0] - stage2_floor_snapshot[0]);
        max_gap = min_gap;

        for (i = 1; i < STAGE2_SENSOR_COUNT; ++i)
        {
            gap = (int16)(stage2_line_snapshot[i] - stage2_floor_snapshot[i]);

            if (gap < min_gap)
            {
                min_gap = gap;
            }

            if (gap > max_gap)
            {
                max_gap = gap;
            }
        }
    }

    Uart_Sendnum(
        l1,
        l2,
        l3,
        l4,
        min_gap,
        max_gap
    );
}

static void stage2_send_page(void)
{
    switch (stage2_mode)
    {
        case STAGE2_MODE_RAW:
            stage2_send_raw_page();
            break;

        case STAGE2_MODE_NORMALIZED:
            stage2_send_normalized_page();
            break;

        case STAGE2_MODE_DELTA:
            stage2_send_delta_page();
            break;

        default:
            stage2_send_raw_page();
            break;
    }
}

void main(void)
{
    WTST = 0;
    DisableGlobalIRQ();

    board_init();
    Cotrl_Init();
    Dianci_ADC_Init();
    wireless_uart_init();
    key_Init();
    Beep_Init();

    EnableGlobalIRQ();

    Cotrl_pwm(0, 0);
    delay_ms(STAGE2_BOOT_DELAY_MS);

    while (1)
    {
        Cotrl_pwm(0, 0);

        Dianci_Num();
        Dianci_Guiyi();
        dianchi_jc();

        stage2_handle_keys();

        stage2_send_page();
        delay_ms(STAGE2_UART_INTERVAL_MS);
    }
}
