#include "../user_config.h"
#include "MOTOR.h"

void Motor_Init(void)
{
    /* 1. Direction pins: GPIO output, initially LOW */
    DL_GPIO_initDigitalOutput(MOTOR_DIR_M1_DIR1_IOMUX);
    DL_GPIO_initDigitalOutput(MOTOR_DIR_M1_DIR2_IOMUX);
    DL_GPIO_initDigitalOutput(MOTOR_DIR_M2_DIR1_IOMUX);
    DL_GPIO_initDigitalOutput(MOTOR_DIR_M2_DIR2_IOMUX);
    DL_GPIO_clearPins(MOTOR_DIR_M1_DIR1_PORT, MOTOR_DIR_M1_DIR1_PIN);
    DL_GPIO_clearPins(MOTOR_DIR_M1_DIR2_PORT, MOTOR_DIR_M1_DIR2_PIN);
    DL_GPIO_clearPins(MOTOR_DIR_M2_DIR1_PORT, MOTOR_DIR_M2_DIR1_PIN);
    DL_GPIO_clearPins(MOTOR_DIR_M2_DIR2_PORT, MOTOR_DIR_M2_DIR2_PIN);
    DL_GPIO_enableOutput(MOTOR_DIR_M1_DIR1_PORT, MOTOR_DIR_M1_DIR1_PIN);
    DL_GPIO_enableOutput(MOTOR_DIR_M1_DIR2_PORT, MOTOR_DIR_M1_DIR2_PIN);
    DL_GPIO_enableOutput(MOTOR_DIR_M2_DIR1_PORT, MOTOR_DIR_M2_DIR1_PIN);
    DL_GPIO_enableOutput(MOTOR_DIR_M2_DIR2_PORT, MOTOR_DIR_M2_DIR2_PIN);

    /* 2. PWM pins: PB12(CC2), PB13(CC3) — peripheral output WITH output enable */
    DL_GPIO_initPeripheralOutputFunction(IOMUX_PINCM29, IOMUX_PINCM29_PF_TIMA0_CCP2);
    DL_GPIO_enableOutput(GPIOB, DL_GPIO_PIN_12);
    DL_GPIO_initPeripheralOutputFunction(IOMUX_PINCM30, IOMUX_PINCM30_PF_TIMA0_CCP3);
    DL_GPIO_enableOutput(GPIOB, DL_GPIO_PIN_13);

    /* 3. TIMA0 power + reset */
    DL_TimerA_enablePower(MOTOR_PWM_INST);
    DL_TimerA_reset(MOTOR_PWM_INST);
}

void Timer_PWM_Start(void)
{
    /* Complete TIMA0 PWM initialization — mirrors working project's SYSCFG_DL_MOTOR_PWM_init() + Timer_Start() */

    /* Clock: BUSCLK / 1 = 32MHz */
    static const DL_TimerA_ClockConfig clkCfg = {
        .clockSel = DL_TIMER_CLOCK_BUSCLK,
        .divideRatio = DL_TIMER_CLOCK_DIVIDE_1,
        .prescale = 0U
    };
    DL_TimerA_setClockConfig(MOTOR_PWM_INST, (DL_TimerA_ClockConfig *)&clkCfg);

    /* PWM mode: edge-align, period=8000, 4CC */
    static const DL_TimerA_PWMConfig pwmCfg = {
        .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN,
        .period = 8000,
        .isTimerWithFourCC = true,
        .startTimer = DL_TIMER_STOP
    };
    DL_TimerA_initPWMMode(MOTOR_PWM_INST, (DL_TimerA_PWMConfig *)&pwmCfg);

    /* CC2 output: init=LOW, inverted, source=funcval */
    DL_TimerA_setCaptureCompareOutCtl(MOTOR_PWM_INST,
        DL_TIMER_CC_OCTL_INIT_VAL_LOW, DL_TIMER_CC_OCTL_INV_OUT_ENABLED,
        DL_TIMER_CC_OCTL_SRC_FUNCVAL, DL_TIMERA_CAPTURE_COMPARE_2_INDEX);
    DL_TimerA_setCaptCompUpdateMethod(MOTOR_PWM_INST,
        DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_2_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, 8000, DL_TIMER_CC_2_INDEX);

    /* CC3 output */
    DL_TimerA_setCaptureCompareOutCtl(MOTOR_PWM_INST,
        DL_TIMER_CC_OCTL_INIT_VAL_LOW, DL_TIMER_CC_OCTL_INV_OUT_ENABLED,
        DL_TIMER_CC_OCTL_SRC_FUNCVAL, DL_TIMERA_CAPTURE_COMPARE_3_INDEX);
    DL_TimerA_setCaptCompUpdateMethod(MOTOR_PWM_INST,
        DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_3_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, 8000, DL_TIMER_CC_3_INDEX);

    DL_TimerA_enableClock(MOTOR_PWM_INST);
    DL_TimerA_setCCPDirection(MOTOR_PWM_INST, DL_TIMER_CC2_OUTPUT | DL_TIMER_CC3_OUTPUT);

    /* Cross-trigger for CC2/CC3 */
    DL_TimerA_configCrossTrigger(MOTOR_PWM_INST, DL_TIMER_CROSS_TRIG_SRC_FSUB0,
        DL_TIMER_CROSS_TRIGGER_INPUT_DISABLED, DL_TIMER_CROSS_TRIGGER_MODE_ENABLED);
    DL_TimerA_setCaptureCompareInput(MOTOR_PWM_INST,
        DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_IN_SEL_TRIG, DL_TIMER_CC_2_INDEX);
    DL_TimerA_setCaptureCompareInput(MOTOR_PWM_INST,
        DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_IN_SEL_TRIG, DL_TIMER_CC_3_INDEX);
    DL_TimerA_setExternalTriggerEvent(MOTOR_PWM_INST, DL_TIMER_EXT_TRIG_SEL_TRIG_0);
    DL_TimerA_enableExternalTrigger(MOTOR_PWM_INST);
    uint32_t temp;
    temp = DL_TimerA_getCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_2_INDEX);
    DL_TimerA_setCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_MODE_COMPARE,
        temp | (uint32_t)DL_TIMER_CC_LCOND_TRIG_RISE, DL_TIMER_CC_2_INDEX);
    temp = DL_TimerA_getCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_3_INDEX);
    DL_TimerA_setCaptureCompareCtl(MOTOR_PWM_INST, DL_TIMER_CC_MODE_COMPARE,
        temp | (uint32_t)DL_TIMER_CC_LCOND_TRIG_RISE, DL_TIMER_CC_3_INDEX);

    /* Start counter — motor starts with 0% duty (compare=8000) */
    DL_TimerA_startCounter(MOTOR_PWM_INST);
}

void Set_PWM(unsigned char pwm0, unsigned char pwm1)
{
    DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, pwm0, DL_TIMER_CC_2_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, pwm1, DL_TIMER_CC_3_INDEX);
}

void Set_Motor(int PMW0, int PMW1)
{
    if (PMW0 < -7999) PMW0 = -7999;
    if (PMW0 >  7999) PMW0 =  7999;
    if (PMW1 < -7999) PMW1 = -7999;
    if (PMW1 >  7999) PMW1 =  7999;

    if (PMW0 > 0) {
        M1_DIR1_0; M1_DIR2_1;
    } else if (PMW0 < 0) {
        M1_DIR1_1; M1_DIR2_0;
        PMW0 = -PMW0;
    } else {
        M1_DIR1_1; M1_DIR2_1;
    }

    if (PMW1 > 0) {
        M2_DIR1_1; M2_DIR2_0;
    } else if (PMW1 < 0) {
        M2_DIR1_0; M2_DIR2_1;
        PMW1 = -PMW1;
    } else {
        M2_DIR1_1; M2_DIR2_1;
    }

    DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, PMW0, DL_TIMER_CC_2_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_PWM_INST, PMW1, DL_TIMER_CC_3_INDEX);
}
