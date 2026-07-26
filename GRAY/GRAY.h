#ifndef _GRAY_H_
#define _GRAY_H_

#include "user_config.h"
#include "oled_user.h"
#include "MOTOR/MOTOR.h"

/* 8路灰度传感器直接读电平 (低=黑线, 高=白线) */

/* CH1 最左 */  #define GRAY_CH0_PORT   GPIOB
                 #define GRAY_CH0_PIN    DL_GPIO_PIN_2
                 #define GRAY_CH0_IOMUX  IOMUX_PINCM15
                 #define GRAY_CH0_IOMUX_FUNC  IOMUX_PINCM15_PF_GPIOB_DIO02
/* CH2 */        #define GRAY_CH1_PORT   GPIOB
                 #define GRAY_CH1_PIN    DL_GPIO_PIN_4
                 #define GRAY_CH1_IOMUX  IOMUX_PINCM17
                 #define GRAY_CH1_IOMUX_FUNC  IOMUX_PINCM17_PF_GPIOB_DIO04
/* CH3 */        #define GRAY_CH2_PORT   GPIOA
                 #define GRAY_CH2_PIN    DL_GPIO_PIN_24
                 #define GRAY_CH2_IOMUX  IOMUX_PINCM54
                 #define GRAY_CH2_IOMUX_FUNC  IOMUX_PINCM54_PF_GPIOA_DIO24
/* CH4 */        #define GRAY_CH3_PORT   GPIOA
                 #define GRAY_CH3_PIN    DL_GPIO_PIN_26
                 #define GRAY_CH3_IOMUX  IOMUX_PINCM59
                 #define GRAY_CH3_IOMUX_FUNC  IOMUX_PINCM59_PF_GPIOA_DIO26
/* CH5 */        #define GRAY_CH4_PORT   GPIOA
                 #define GRAY_CH4_PIN    DL_GPIO_PIN_25
                 #define GRAY_CH4_IOMUX  IOMUX_PINCM55
                 #define GRAY_CH4_IOMUX_FUNC  IOMUX_PINCM55_PF_GPIOA_DIO25
/* CH6 */        #define GRAY_CH5_PORT   GPIOA
                 #define GRAY_CH5_PIN    DL_GPIO_PIN_15
                 #define GRAY_CH5_IOMUX  IOMUX_PINCM37
                 #define GRAY_CH5_IOMUX_FUNC  IOMUX_PINCM37_PF_GPIOA_DIO15
/* CH7 */        #define GRAY_CH6_PORT   GPIOA
                 #define GRAY_CH6_PIN    DL_GPIO_PIN_17
                 #define GRAY_CH6_IOMUX  IOMUX_PINCM39
                 #define GRAY_CH6_IOMUX_FUNC  IOMUX_PINCM39_PF_GPIOA_DIO17
/* CH8 最右 */  #define GRAY_CH7_PORT   GPIOB
                 #define GRAY_CH7_PIN    DL_GPIO_PIN_18
                 #define GRAY_CH7_IOMUX  IOMUX_PINCM44
                 #define GRAY_CH7_IOMUX_FUNC  IOMUX_PINCM44_PF_GPIOB_DIO18

extern int Error;
extern unsigned char gray_map;

void GRAY_Init(void);
void GRAY_Read(void);
void Display_Gray(void);
void Binarization_Display(unsigned char xx, unsigned char yy, unsigned char Sc);
void Display_Threshold(void);

#endif
