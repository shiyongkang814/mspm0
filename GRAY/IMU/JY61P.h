#ifndef _JY61P_H_
#define _JY61P_H_

#include "../user_config.h"

#define JY61P_FRAME_LEN     11
#define JY61P_HEADER        0x55

/* 数据类型标识 */
#define JY61P_TYPE_ACCEL    0x51
#define JY61P_TYPE_GYRO     0x52
#define JY61P_TYPE_ANGLE    0x53

typedef struct {
    float roll;
    float pitch;
    float yaw;
} JY61P_Angle;

extern JY61P_Angle g_Angle;
extern unsigned char g_JY61P_DataReady;

void JY61P_Init(void);
float JY61P_GetYaw(void);
float JY61P_GetPitch(void);
float JY61P_GetRoll(void);

#endif
