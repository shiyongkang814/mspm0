#ifndef _MOTOR_H
#define _MOTOR_H

#include "../user_config.h"

/* M1 direction pins: PB8=DIR1, PB9=DIR2 */
#define M1_DIR1_0  DL_GPIO_clearPins(MOTOR_DIR_M1_DIR1_PORT, MOTOR_DIR_M1_DIR1_PIN)
#define M1_DIR1_1  DL_GPIO_setPins  (MOTOR_DIR_M1_DIR1_PORT, MOTOR_DIR_M1_DIR1_PIN)
#define M1_DIR2_0  DL_GPIO_clearPins(MOTOR_DIR_M1_DIR2_PORT, MOTOR_DIR_M1_DIR2_PIN)
#define M1_DIR2_1  DL_GPIO_setPins  (MOTOR_DIR_M1_DIR2_PORT, MOTOR_DIR_M1_DIR2_PIN)

/* M2 direction pins: PA27=DIR1, PB19=DIR2 (motor mounted mirrored vs M1) */
#define M2_DIR1_0  DL_GPIO_clearPins(MOTOR_DIR_M2_DIR1_PORT, MOTOR_DIR_M2_DIR1_PIN)
#define M2_DIR1_1  DL_GPIO_setPins  (MOTOR_DIR_M2_DIR1_PORT, MOTOR_DIR_M2_DIR1_PIN)
#define M2_DIR2_0  DL_GPIO_clearPins(MOTOR_DIR_M2_DIR2_PORT, MOTOR_DIR_M2_DIR2_PIN)
#define M2_DIR2_1  DL_GPIO_setPins  (MOTOR_DIR_M2_DIR2_PORT, MOTOR_DIR_M2_DIR2_PIN)

#define M1_FORWARD()   do { M1_DIR1_0; M1_DIR2_1; } while(0)  /* PB8=low, PB9=high */
#define M1_REVERSE()   do { M1_DIR1_1; M1_DIR2_0; } while(0)
#define M1_BRAKE()     do { M1_DIR1_1; M1_DIR2_1; } while(0)

#define M2_FORWARD()   do { M2_DIR1_1; M2_DIR2_0; } while(0)  /* PA27=high, PB19=low */
#define M2_REVERSE()   do { M2_DIR1_0; M2_DIR2_1; } while(0)
#define M2_BRAKE()     do { M2_DIR1_1; M2_DIR2_1; } while(0)

void Motor_Init(void);
void Timer_PWM_Start(void);
void Set_PWM(unsigned char pwm0, unsigned char pwm1);
void Set_Motor(int PMW0, int PMW1);

#endif
