#include "../user_config.h"
#include "UART.h"

uint8_t txData = 0, rxData = 0;

void UART_Test(void)
{
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'M');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'S');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'P');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'M');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, '0');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, ' ');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'U');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'A');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'R');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'T');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, ' ');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'T');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'e');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 's');
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, 'T');
}

void UART1_SendChar(char c)
{
    DL_UART_Main_transmitDataBlocking(PC_UART_INST, c);
}

/* UART1 → CH340 → PC (PA8 TX, PA9 RX) — 发送字符串到上位机 */
void UART1_SendString(const char *str)
{
    while (*str) {
        DL_UART_Main_transmitDataBlocking(PC_UART_INST, *str++);
    }
}

/* UART1 → CH340 → PC — 发送指定长度数据到上位机 */
void UART1_SendData(const uint8_t *data, uint16_t len)
{
    uint16_t i;
    for (i = 0; i < len; i++) {
        DL_UART_Main_transmitDataBlocking(PC_UART_INST, data[i]);
    }
}

/* UART1 → CH340 接收中断（echo 测试） */
void UART1_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(PC_UART_INST))
    {
        case DL_UART_MAIN_IIDX_RX:
            rxData = DL_UART_Main_receiveDataBlocking(PC_UART_INST);
            DL_UART_Main_transmitDataBlocking(PC_UART_INST, rxData);
            break;
        default:
            break;
    }
}
