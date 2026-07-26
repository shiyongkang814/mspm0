#include "ti_msp_dl_config.h"

static void pwm_init(void)
{
    DL_TimerA_configCrossTrigger(MOTOR_PWM_INST,
        DL_TIMER_CROSS_TRIG_SRC_FSUB0,
        DL_TIMER_CROSS_TRIGGER_INPUT_DISABLED,
        DL_TIMER_CROSS_TRIGGER_MODE_ENABLED);
    DL_TimerA_setCaptureCompareInput(MOTOR_PWM_INST,
        DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_IN_SEL_TRIG, DL_TIMER_CC_2_INDEX);
    DL_TimerA_setCaptureCompareInput(MOTOR_PWM_INST,
        DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_IN_SEL_TRIG, DL_TIMER_CC_3_INDEX);
    DL_TimerA_setExternalTriggerEvent(MOTOR_PWM_INST, DL_TIMER_EXT_TRIG_SEL_TRIG_0);
    DL_TimerA_enableExternalTrigger(MOTOR_PWM_INST);

    uint32_t t2 = DL_TimerA_getCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_2_INDEX);
    DL_TimerA_setCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_MODE_COMPARE,
        t2 | (uint32_t)DL_TIMER_CC_LCOND_TRIG_RISE, DL_TIMER_CC_2_INDEX);
    uint32_t t3 = DL_TimerA_getCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_3_INDEX);
    DL_TimerA_setCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_MODE_COMPARE,
        t3 | (uint32_t)DL_TIMER_CC_LCOND_TRIG_RISE, DL_TIMER_CC_3_INDEX);

    DL_TimerA_startCounter(MOTOR_PWM_INST);
}

/* -99=all white, 99=cross, -7..+7=line error */
static int gray_read(void)
{
    uint32_t pa = DL_GPIO_readPins(GPIOA, 0xFFFFFFFF);
    uint32_t pb = DL_GPIO_readPins(GPIOB, 0xFFFFFFFF);

    int l = 0, r = 0;
    if (!(pa & DL_GPIO_PIN_2))  l |= 1;
    if (!(pb & DL_GPIO_PIN_4))  l |= 2;
    if (!(pa & DL_GPIO_PIN_24)) l |= 4;
    if (!(pa & DL_GPIO_PIN_26)) l |= 8;
    if (!(pa & DL_GPIO_PIN_25)) r |= 1;
    if (!(pa & DL_GPIO_PIN_15)) r |= 2;
    if (!(pa & DL_GPIO_PIN_18)) r |= 4;
    if (!(pb & DL_GPIO_PIN_18)) r |= 8;

    if (l == 0 && r == 0) return -99;
    if (l == 15 && r == 15) return 99;

    if (r == 15 && l == 0) return 5;
    if (r == 15 && l >= 4) return 5;
    if (l == 15 && r == 0) return -5;
    if (l == 15 && r <= 3) return -5;

    int pos[8]; int cnt = 0;
    if (l & 1) pos[cnt++] = 0;
    if (l & 2) pos[cnt++] = 1;
    if (l & 4) pos[cnt++] = 2;
    if (l & 8) pos[cnt++] = 3;
    if (r & 1) pos[cnt++] = 4;
    if (r & 2) pos[cnt++] = 5;
    if (r & 4) pos[cnt++] = 6;
    if (r & 8) pos[cnt++] = 7;

    return (pos[0] + pos[cnt - 1] - 7);
}

static void m1_fwd(void) { DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_9); DL_GPIO_setPins(GPIOB, DL_GPIO_PIN_8); }
static void m1_rev(void) { DL_GPIO_setPins(GPIOB, DL_GPIO_PIN_9); DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_8); }
static void m2_fwd(void) { DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_27); DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_19); }
static void m2_rev(void) { DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_27); DL_GPIO_setPins(GPIOB, DL_GPIO_PIN_19); }

int main(void)
{
    SYSCFG_DL_init();
    pwm_init();

    DL_GPIO_initDigitalOutput(IOMUX_PINCM1);
    DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_0);
    DL_GPIO_enableOutput(GPIOA, DL_GPIO_PIN_0);

    DL_GPIO_initDigitalOutput(IOMUX_PINCM25); DL_GPIO_enableOutput(GPIOB, DL_GPIO_PIN_8);
    DL_GPIO_initDigitalOutput(IOMUX_PINCM26); DL_GPIO_enableOutput(GPIOB, DL_GPIO_PIN_9);
    DL_GPIO_initDigitalOutput(IOMUX_PINCM60); DL_GPIO_enableOutput(GPIOA, DL_GPIO_PIN_27);
    DL_GPIO_initDigitalOutput(IOMUX_PINCM45); DL_GPIO_enableOutput(GPIOB, DL_GPIO_PIN_19);

    uint32_t sp[] = {IOMUX_PINCM7, IOMUX_PINCM17, IOMUX_PINCM54, IOMUX_PINCM59,
        IOMUX_PINCM55, IOMUX_PINCM37, IOMUX_PINCM40, IOMUX_PINCM44};
    for (int i = 0; i < 8; i++) {
        DL_GPIO_initDigitalInput(sp[i]);
        DL_GPIO_setDigitalInternalResistor(sp[i], DL_GPIO_RESISTOR_PULL_UP);
    }

    /* Startup settle */
    for (int i = 0; i < 100; i++) { delay_cycles(400000); gray_read(); }

    int speed  = 6400;   /* straight */
    int trn_sp = 5000;   /* turn (one fwd + one rev) */

    int turn_state = 0;   /* 0=straight, 1=right, -1=left */
    int turn_cnt   = 0;   /* countdown in current phase */
    int phase      = 0;   /* 0=track, 1=pre_delay, 2=turn */
    int last_dir   = 0;
    int lost       = 0;   /* consecutive white frames */
    int ticks      = 0;

    while (1) {
        int err = gray_read();

        /* Cross → reset */
        if (err >= 99) {
            phase = 0; turn_state = 0; turn_cnt = 0; lost = 0;
            m1_fwd(); m2_fwd();
            DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, speed, DL_TIMER_CC_2_INDEX);
            DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, speed, DL_TIMER_CC_3_INDEX);
            ticks++;
            DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_0);
            delay_cycles(400000);
            continue;
        }

        /* White counting + direction tracking */
        if (err == -99) {
            lost++;
        } else {
            lost = 0;
            last_dir = (err > 0) ? 1 : -1;
        }

        /* === Corner trigger (only in tracking mode) === */
        if ((err > 2 || err < -2) && phase == 0) {
            turn_state = (err > 0) ? 1 : -1;
            phase = 1;          /* enter pre-delay */
            turn_cnt = 60;      /* ~1.0s go straight first */
        }

        /* === Pre-delay: drive straight to let rear wheels reach corner === */
        if (phase == 1) {
            turn_cnt--;
            if (turn_cnt == 0) {
                phase = 2;      /* start turning */
                turn_cnt = 100; /* max turn duration */
            }
            m1_fwd(); m2_fwd();
            DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, speed, DL_TIMER_CC_2_INDEX);
            DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, speed, DL_TIMER_CC_3_INDEX);
        }

        /* === Active turn: counter-rotate in place === */
        if (phase == 2) {
            turn_cnt--;
            /* Exit: line centered for several frames OR timer expired */
            static int center_frames = 0;
            if (err >= -1 && err <= 1 && err != -99) {
                center_frames++;
                if (center_frames > 6 || turn_cnt == 0) {
                    phase = 0; turn_state = 0; center_frames = 0;
                }
            } else {
                center_frames = 0;
            }
            /* Also exit if timer expired and line is visible */
            if (turn_cnt == 0 && err != -99) {
                phase = 0; turn_state = 0;
            }

            if (phase == 2) {
                if (turn_state > 0) { m1_fwd(); m2_rev(); }
                else                { m1_rev(); m2_fwd(); }
                DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, trn_sp, DL_TIMER_CC_2_INDEX);
                DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, trn_sp, DL_TIMER_CC_3_INDEX);
            }
        }

        /* === Memory turn: all-white for too long during tracking → find line === */
        if (lost > 8 && phase == 0 && last_dir != 0) {
            turn_state = last_dir;
            phase = 2;
            turn_cnt = 60;
        }

        /* === Normal line tracking (phase 0 only, no turn active) === */
        if (phase == 0) {
            m1_fwd(); m2_fwd();
            int corr = (err == -99) ? 0 : (int)(err * 60.0f / 7.0f * 400.0f / 1500.0f);
            (void)corr;
            /* Simple P: kp=150, output ±400 */
            int adj = err * 150;
            if (adj > 400) adj = 400;
            if (adj < -400) adj = -400;
            int m1 = speed - adj;
            int m2 = speed + adj;
            if (m1 < 0) m1 = 0; if (m1 > 7999) m1 = 7999;
            if (m2 < 0) m2 = 0; if (m2 > 7999) m2 = 7999;
            DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, m1, DL_TIMER_CC_2_INDEX);
            DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, m2, DL_TIMER_CC_3_INDEX);
        }

        /* LED: slow blink=tracking, fast blink=pre-delay, ON=turn */
        if (phase == 0) {
            if (ticks & 0x1000) DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_0);
            else                DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_0);
        } else if (phase == 1) {
            if (ticks & 0x0200) DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_0);
            else                DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_0);
        } else {
            DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_0);
        }
        ticks++;
        delay_cycles(400000);
    }
}
