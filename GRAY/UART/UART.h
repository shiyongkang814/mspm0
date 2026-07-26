#ifndef _UART_H_
#define _UART_H_

#include <stdint.h>

void UART_Test(void);
void UART1_SendChar(char c);
void UART1_SendString(const char *str);
void UART1_SendData(const uint8_t *data, uint16_t len);

#endif
