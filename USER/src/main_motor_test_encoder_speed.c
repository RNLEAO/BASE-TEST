#include "headfile.h"

#define TEST_STAGE_COUNT      4
#define TEST_BOOT_MS       2000
#define TEST_RUN_MS        3000
#define TEST_STOP_MS       2000
#define TEST_SAMPLE_MS      200

static const int16 stage_pwm_list[TEST_STAGE_COUNT] = {30, 40, 60, 80};

static int32 stage_left_sum[TEST_STAGE_COUNT] = {0};
static int32 stage_right_sum[TEST_STAGE_COUNT] = {0};

static uint8 current_stage_no = 0;
static uint8 current_sample_no = 0;
static int16 current_pwm = 0;
static int16 current_left_count = 0;
static int16 current_right_count = 0;

static void send_text(const char *text)
{
    wireless_uart_send_buff((uint8 *)text, (uint16)strlen(text));
}

static void send_stage_start(uint8 stage_no, int16 pwm)
{
    char message[96];

    sprintf(message,
            "\r\n[START] STAGE=%d PWM=%d RUN=%dms SAMPLE=%dms\r\n",
            (int)stage_no,
            (int)pwm,
            (int)TEST_RUN_MS,
            (int)TEST_SAMPLE_MS);
    send_text(message);
}

static void send_stage_sample(uint8 stage_no, uint8 sample_no, int16 pwm, int16 left_count, int16 right_count)
{
    char message[96];

    sprintf(message,
            "[DATA ] STAGE=%d SAMPLE=%d PWM=%d L=%d R=%d\r\n",
            (int)stage_no,
            (int)sample_no,
            (int)pwm,
            (int)left_count,
            (int)right_count);
    send_text(message);
}

static void send_stage_result(uint8 stage_no, int16 pwm, int32 left_sum, int32 right_sum)
{
    int32 left_cps = 0;
    int32 right_cps = 0;
    char message[128];

    left_cps = left_sum * 1000 / TEST_RUN_MS;
    right_cps = right_sum * 1000 / TEST_RUN_MS;

    sprintf(message,
            "[DONE ] STAGE=%d PWM=%d L_SUM=%d R_SUM=%d L_CPS=%d R_CPS=%d\r\n",
            (int)stage_no,
            (int)pwm,
            (int)left_sum,
            (int)right_sum,
            (int)left_cps,
            (int)right_cps);
    send_text(message);
}

static void send_summary(void)
{
    uint8 i = 0;

    send_text("\r\n===== ENCODER SPEED SUMMARY =====\r\n");
    for (i = 0; i < TEST_STAGE_COUNT; i++)
    {
        send_stage_result((uint8)(i + 1), stage_pwm_list[i], stage_left_sum[i], stage_right_sum[i]);
    }
    send_text("[STOP ] TEST DONE, MOTOR HOLD STOP\r\n");
}

static void screen_show_title(void)
{
    ips114_clear(WHITE);
    ips114_showstr(0, 0, "ENCODER SPEED");
    ips114_showstr(0, 1, "STAGE:");
    ips114_showstr(0, 2, "PWM  :");
    ips114_showstr(0, 3, "LNOW :");
    ips114_showstr(0, 4, "RNOW :");
    ips114_showstr(0, 5, "LSUM :");
    ips114_showstr(0, 6, "RSUM :");
    ips114_showstr(0, 7, "STATE:");
}

static void screen_show_state(const char *state_text)
{
    ips114_showstr(56, 7, "          ");
    ips114_showstr(56, 7, state_text);
}

static void screen_refresh(uint8 stage_no, int16 pwm, int16 left_count, int16 right_count, int32 left_sum, int32 right_sum, const char *state_text)
{
    ips114_showuint16(56, 1, stage_no);
    ips114_showint16(56, 2, pwm);
    ips114_showint16(56, 3, left_count);
    ips114_showint16(56, 4, right_count);
    ips114_showint16(56, 5, (int16)left_sum);
    ips114_showint16(56, 6, (int16)right_sum);
    screen_show_state(state_text);
}

static void reset_encoder_counters(void)
{
    ctimer_count_clean(EncorL);
    ctimer_count_clean(EncorR);
    Encor[0] = 0;
    Encor[1] = 0;
}

static void run_speed_stage(uint8 stage_index)
{
    uint8 sample_total = 0;
    uint8 sample_index = 0;

    current_stage_no = (uint8)(stage_index + 1);
    current_sample_no = 0;
    current_pwm = stage_pwm_list[stage_index];
    current_left_count = 0;
    current_right_count = 0;
    stage_left_sum[stage_index] = 0;
    stage_right_sum[stage_index] = 0;

    send_stage_start(current_stage_no, current_pwm);
    screen_refresh(current_stage_no, current_pwm, 0, 0, 0, 0, "RUN");

    reset_encoder_counters();
    Cotrl_pwm(current_pwm, current_pwm);

    sample_total = (uint8)(TEST_RUN_MS / TEST_SAMPLE_MS);
    for (sample_index = 0; sample_index < sample_total; sample_index++)
    {
        delay_ms(TEST_SAMPLE_MS);
        Encor_Get();

        current_sample_no = (uint8)(sample_index + 1);
        current_left_count = Encor[0];
        current_right_count = Encor[1];
        stage_left_sum[stage_index] += current_left_count;
        stage_right_sum[stage_index] += current_right_count;

        send_stage_sample(current_stage_no, current_sample_no, current_pwm, current_left_count, current_right_count);
        screen_refresh(current_stage_no,
                       current_pwm,
                       current_left_count,
                       current_right_count,
                       stage_left_sum[stage_index],
                       stage_right_sum[stage_index],
                       "RUN");
    }

    Cotrl_pwm(0, 0);
    send_stage_result(current_stage_no, current_pwm, stage_left_sum[stage_index], stage_right_sum[stage_index]);
    screen_refresh(current_stage_no,
                   current_pwm,
                   current_left_count,
                   current_right_count,
                   stage_left_sum[stage_index],
                   stage_right_sum[stage_index],
                   "STOP");
}

void main(void)
{
    uint8 stage_index = 0;

    WTST = 0;
    DisableGlobalIRQ();

    board_init();
    Cotrl_Init();
    ips114_init();
    wireless_uart_init();

    EnableGlobalIRQ();

    screen_show_title();
    screen_refresh(0, 0, 0, 0, 0, 0, "BOOT");
    send_text("\r\n===== ENCODER SPEED TEST =====\r\n");
    send_text("FLOW: BOOT 2S -> PWM30 -> STOP 2S -> PWM40 -> STOP 2S -> PWM60 -> STOP 2S -> PWM80 -> STOP\r\n");

    Cotrl_pwm(0, 0);
    delay_ms(TEST_BOOT_MS);

    for (stage_index = 0; stage_index < TEST_STAGE_COUNT; stage_index++)
    {
        run_speed_stage(stage_index);

        if (stage_index + 1 < TEST_STAGE_COUNT)
        {
            screen_show_state("PAUSE");
            send_text("[WAIT ] NEXT STAGE AFTER 2000ms\r\n");
            delay_ms(TEST_STOP_MS);
        }
    }

    send_summary();

    while (1)
    {
        Cotrl_pwm(0, 0);
        screen_show_state("DONE");
        delay_ms(200);
    }
}
