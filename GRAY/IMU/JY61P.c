#include "JY61P.h"

JY61P_Angle g_Angle = {0, 0, 0};
unsigned char g_JY61P_DataReady = 0;

static unsigned char rx_buf[11];
static unsigned char rx_idx = 0;

void JY61P_Init(void)
{
    rx_idx = 0;
    g_JY61P_DataReady = 0;
    DL_UART_Main_enableInterrupt(JY61P_UART_INST, DL_UART_MAIN_INTERRUPT_RX);
    NVIC_EnableIRQ(JY61P_UART_INST_INT_IRQN);
}

/* UART0 → JY61P (PA10 TX, PA11 RX) */
void UART0_IRQHandler(void)
{
    unsigned char chksum;
    unsigned char i;

    switch (DL_UART_Main_getPendingInterrupt(JY61P_UART_INST)) {
    case DL_UART_MAIN_IIDX_RX:
        rx_buf[rx_idx] = DL_UART_Main_receiveDataBlocking(JY61P_UART_INST);

        if (rx_idx == 0) {
            if (rx_buf[0] == JY61P_HEADER)
                rx_idx = 1;
        } else {
            rx_idx++;
            if (rx_idx >= JY61P_FRAME_LEN) {
                rx_idx = 0;
                chksum = 0;
                for (i = 0; i < JY61P_FRAME_LEN - 1; i++)
                    chksum += rx_buf[i];
                if (chksum == rx_buf[JY61P_FRAME_LEN - 1]) {
                    if (rx_buf[1] == JY61P_TYPE_ANGLE) {
                        short raw;
                        raw = (short)((rx_buf[3] << 8) | rx_buf[2]);
                        g_Angle.roll  = raw / 32768.0f * 180.0f;
                        raw = (short)((rx_buf[5] << 8) | rx_buf[4]);
                        g_Angle.pitch = raw / 32768.0f * 180.0f;
                        raw = (short)((rx_buf[7] << 8) | rx_buf[6]);
                        g_Angle.yaw   = raw / 32768.0f * 180.0f;
                        g_JY61P_DataReady = 1;
                    }
                }
            }
        }
        break;
    default:
        break;
    }
}

float JY61P_GetYaw(void)
{
    return g_Angle.yaw;
}

float JY61P_GetPitch(void)
{
    return g_Angle.pitch;
}

float JY61P_GetRoll(void)
{
    return g_Angle.roll;
}
