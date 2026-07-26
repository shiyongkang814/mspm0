#ifndef _USER_CONFIG_H_
#define _USER_CONFIG_H_

#include "ti_msp_dl_config.h"

/* ===== UART 映射 ===== */
/* UART0 (PA10 TX, PA11 RX) → JY61P 姿态传感器 */
#define JY61P_UART_INST                                                UART_0_INST
#define JY61P_UART_INST_INT_IRQN                              UART_0_INST_INT_IRQN
/* UART1 (PA8 TX, PA9 RX) → CH340 → PC 上位机 */
#define PC_UART_INST                                                    UART_1_INST
#define PC_UART_INST_INT_IRQN                                  UART_1_INST_INT_IRQN

/* LED GPIOs (active-low) */
#define LED_L0_PORT                                                        GPIOB
#define LED_L0_PIN                                                  DL_GPIO_PIN_0
#define LED_L0_IOMUX                                                  (IOMUX_PINCM12)
#define LED_L1_PORT                                                        GPIOB
#define LED_L1_PIN                                                  DL_GPIO_PIN_1
#define LED_L1_IOMUX                                                  (IOMUX_PINCM13)
#define LED_L2_PORT                                                        GPIOB
#define LED_L2_PIN                                                  DL_GPIO_PIN_2
#define LED_L2_IOMUX                                                  (IOMUX_PINCM15)

/* Beeper GPIO (active-high) */
#define BEEP_PORT                                                          GPIOB
#define BEEP_PIN_0_PIN                                              DL_GPIO_PIN_3
#define BEEP_IOMUX                                                   (IOMUX_PINCM16)

/* Motor direction GPIOs — verified on hardware */
#define MOTOR_DIR_M1_DIR1_PORT                                             GPIOB
#define MOTOR_DIR_M1_DIR1_PIN                                      DL_GPIO_PIN_13
#define MOTOR_DIR_M1_DIR1_IOMUX                                     (IOMUX_PINCM30)
#define MOTOR_DIR_M1_DIR2_PORT                                             GPIOB
#define MOTOR_DIR_M1_DIR2_PIN                                      DL_GPIO_PIN_12
#define MOTOR_DIR_M1_DIR2_IOMUX                                     (IOMUX_PINCM29)
#define MOTOR_DIR_M2_DIR1_PORT                                             GPIOA
#define MOTOR_DIR_M2_DIR1_PIN                                      DL_GPIO_PIN_27
#define MOTOR_DIR_M2_DIR1_IOMUX                                     (IOMUX_PINCM60)
#define MOTOR_DIR_M2_DIR2_PORT                                             GPIOB
#define MOTOR_DIR_M2_DIR2_PIN                                      DL_GPIO_PIN_19
#define MOTOR_DIR_M2_DIR2_IOMUX                                     (IOMUX_PINCM45)

/* Timer instances (MSPM0G3507: TIMG0, TIMG6, TIMG7, TIMG8, TIMG12) */
#define MOTOR_PWM_INST                                                      TIMA0
#define MOTOR_PWM_INST_INT_IRQN                                    TIMA0_INT_IRQn
#define SYS_TIMER_INST                                                      TIMG0
#define SYS_TIMER_INST_INT_IRQN                                    TIMG0_INT_IRQn
#define SERVO1_PWM_INST                                                     TIMG6
#define SERVO2_PWM_INST                                                     TIMG7

void User_GPIO_init(void);

#endif
