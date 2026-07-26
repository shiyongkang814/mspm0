#ifndef _OLED_USER_H_
#define _OLED_USER_H_

void OLEDLCD_Put6x7Num(unsigned char x, unsigned char y, unsigned char num, unsigned char len, unsigned char mode);
void OLEDLCD_Put6x7ENstr(unsigned char x, unsigned char y, const char *str, unsigned char mode);
void OLEDLCD_Put6x12Num(unsigned char x, unsigned char y, int num, unsigned char len, unsigned char mode);

#endif
