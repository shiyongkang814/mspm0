#include "GRAY.h"
#include "LED/LED.h"
#include "user_config.h"

int Error = 0;
unsigned char gray_map = 0x00;

void GRAY_Init(void)
{
    /* GPIO 数字输入 + 上拉，_reset 已释放外设，PF 字段由 initDigitalInput 自动设置 */
    DL_GPIO_initDigitalInput(GRAY_CH0_IOMUX);
    DL_GPIO_initDigitalInput(GRAY_CH1_IOMUX);
    DL_GPIO_initDigitalInput(GRAY_CH2_IOMUX);
    DL_GPIO_initDigitalInput(GRAY_CH3_IOMUX);
    DL_GPIO_initDigitalInput(GRAY_CH4_IOMUX);
    DL_GPIO_initDigitalInput(GRAY_CH5_IOMUX);
    DL_GPIO_initDigitalInput(GRAY_CH6_IOMUX);
    DL_GPIO_initDigitalInput(GRAY_CH7_IOMUX);

    DL_GPIO_setDigitalInternalResistor(GRAY_CH0_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
    DL_GPIO_setDigitalInternalResistor(GRAY_CH1_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
    DL_GPIO_setDigitalInternalResistor(GRAY_CH2_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
    DL_GPIO_setDigitalInternalResistor(GRAY_CH3_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
    DL_GPIO_setDigitalInternalResistor(GRAY_CH4_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
    DL_GPIO_setDigitalInternalResistor(GRAY_CH5_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
    DL_GPIO_setDigitalInternalResistor(GRAY_CH6_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
    DL_GPIO_setDigitalInternalResistor(GRAY_CH7_IOMUX, DL_GPIO_RESISTOR_PULL_UP);
}

void GRAY_Read(void)
{
    unsigned char map = 0;
    uint32_t pa, pb;

    pa = DL_GPIO_readPins(GPIOA, 0xFFFFFFFF);
    pb = DL_GPIO_readPins(GPIOB, 0xFFFFFFFF);

    if (!(pa & DL_GPIO_PIN_8))  map |= 0x80;   /* CH1 PA8  */
    if (!(pb & DL_GPIO_PIN_4))  map |= 0x40;   /* CH2 PB4  */
    if (!(pa & DL_GPIO_PIN_24)) map |= 0x20;   /* CH3 PA24 */
    if (!(pa & DL_GPIO_PIN_26)) map |= 0x10;   /* CH4 PA26 */
    if (!(pa & DL_GPIO_PIN_25)) map |= 0x08;   /* CH5 PA25 */
    if (!(pa & DL_GPIO_PIN_15)) map |= 0x04;   /* CH6 PA15 */
    if (!(pa & DL_GPIO_PIN_17)) map |= 0x02;   /* CH7 PA17 */
    if (!(pb & DL_GPIO_PIN_18)) map |= 0x01;   /* CH8 PB18 */

    gray_map = map;

    switch (map) {
        case 0x80: Error = -8; break;
        case 0x40: Error = -6; break;
        case 0x20: Error = -4; break;
        case 0x10: Error = -2; break;
        case 0x08: Error =  2; break;
        case 0x04: Error =  4; break;
        case 0x02: Error =  6; break;
        case 0x01: Error =  8; break;

        case 0x18: Error =  0; break;
        case 0x30: Error = -1; break;
        case 0x0C: Error =  1; break;
        case 0x60: Error = -3; break;
        case 0x06: Error =  3; break;
        case 0xC0: Error = -5; break;
        case 0x03: Error =  5; break;

        case 0x38: Error = -1; break;
        case 0x1C: Error =  1; break;
        case 0x70: Error = -2; break;
        case 0x0E: Error =  2; break;
        case 0xE0: Error = -4; break;
        case 0x07: Error =  4; break;

        case 0x78: Error = -1; break;
        case 0x3C: Error =  0; break;
        case 0x1E: Error =  1; break;
        case 0xF0: Error = -3; break;
        case 0x0F: Error =  3; break;

        case 0xF8: Error = -1; break;
        case 0x7C: Error =  0; break;
        case 0x3E: Error =  1; break;
        case 0xFC: Error =  0; break;
        case 0x7E: Error =  0; break;
        case 0xFE: Error =  0; break;
        case 0xFF: Error =  0; break;

        case 0x00: break;

        default: {
            int n, left = -1, right = -1;
            unsigned char m;
            for (n = 0, m = 0x80; n < 8; n++, m >>= 1) {
                if (map & m) {
                    if (left == -1) left = n;
                    right = n;
                }
            }
            if (left >= 0 && right >= 0)
                Error = (left + right - 7);
        }
        break;
    }
}

void Display_Gray(void)
{
    unsigned char nn;
    for (nn = 0; nn < 4; nn++) {
        OLEDLCD_Put6x7Num(0, 10 + 9 * nn,
            (gray_map & (0x80 >> nn)) ? 1 : 0, 1, 1);
    }
    for (nn = 0; nn < 4; nn++) {
        OLEDLCD_Put6x7Num(50, 10 + 9 * nn,
            (gray_map & (0x08 >> nn)) ? 1 : 0, 1, 1);
    }
}

void Binarization_Display(unsigned char xx, unsigned char yy, unsigned char Sc)
{
    unsigned char nn;
    for (nn = 0; nn < 8; nn++) {
        OLEDLCD_Put6x7ENstr(xx + nn * 6, yy,
            (gray_map & (0x80 >> nn)) ? "*" : "-", 1);
    }
    if (Sc == 1)
        OLEDLCD_Put6x12Num(90, 2, Error, 3, 1);
}

void Display_Threshold(void)
{
}
