# MSPM0G3507 循迹小车

基于 TI MSPM0G3507 LaunchPad 的 8 路灰度传感器循迹小车。

## 硬件

| 组件 | 型号/说明 |
|------|-----------|
| MCU | MSPM0G3507 (LaunchPad LP-MSPM0G3507) |
| 编译器 | ti-cgt-armllvm 5.1.1.LTS (ticlang) |
| SDK | mspm0_sdk_2_11_00_07 |
| 电机驱动 | TB6612 (H 桥) ×2, 双路全桥 PWM |
| 循迹 | 8 路灰度传感器模块 (CH1-CH8) |
| 姿态 | JY61P IMU (UART0) |
| 通信 | CH340 USB-UART (UART1 → PC) |

## 引脚映射

### 电机 (TIMA0 PWM)

| 引脚 | 信号 | 说明 |
|------|------|------|
| PB12 | TIMA0_CCP2 → M1 PWMA | 左轮 PWM, 4-CC cross-trigger |
| PB13 | TIMA0_CCP3 → M2 PWMB | 右轮 PWM, 4-CC cross-trigger |
| PB8 | M1_DIR2 | 左轮方向 |
| PB9 | M1_DIR1 | 左轮方向 |
| PA27 | M2_DIR1 | 右轮方向 |
| PB19 | M2_DIR2 | 右轮方向 |

PWM 参数: SysConfig `/ti/driverlib/PWM`, TIMA0, 4-CC 模式, FSUB0 交叉触发, period=8000, BUSCLK 40MHz → 5kHz.

### 灰度传感器

| 通道 | 引脚 | IOMUX |
|------|------|-------|
| CH1 (最左) | PA2 | PINCM7 |
| CH2 | PB4 | PINCM17 |
| CH3 | PA24 | PINCM54 |
| CH4 | PA26 | PINCM59 |
| CH5 | PA25 | PINCM55 |
| CH6 | PA15 | PINCM37 |
| CH7 | PA18 | PINCM40 |
| CH8 (最右) | PB18 | PINCM44 |

低电平=黑线检测, 内部上拉。边沿传感器(CH5-8/CH1-4)全黑=直角弯触发。

### 串口

| 外设 | TX | RX | 用途 |
|------|----|----|------|
| UART0 | PA10 | PA11 | JY61P IMU |
| UART1 | PA8 | PA9 | CH340 → PC |

### 其他

| 引脚 | 功能 |
|------|------|
| PA0 | LaunchPad 板载 LED (active-low) |

## 控制逻辑

1. **直线巡线**: PID 差速控制 (Kp=150, output ±400), 8 位灰度传感器质心计算偏差
2. **直角弯**: 半侧传感器全黑触发 → 直走预延时 ~1s (后轮就位) → 内侧反转+外侧正转原地转向
3. **十字路口**: 8 路全黑 → 强制直走
4. **脱线记忆**: 全白 >8 帧 → 按上一次方向原地转向找线
5. **线回到中心**: 连续 6+ 帧在中心 → 退出转向, 恢复巡线

## 文件结构

```
empty.c              # 主程序 (PWM 初始化 + 传感器读取 + 控制状态机)
empty.syscfg         # SysConfig 配置 (时钟 80MHz SYSPLL + TIMA0 PWM + UART)
GRAY/
  GRAY.c/h           # 灰度传感器读取与处理
  MOTOR/MOTOR.c/h    # 电机驱动 (方向 + PWM)
  IMU/JY61P.c/h      # JY61P 姿态传感器 (UART0)
  UART/UART.c/h      # UART 通信封装
  LED/LED.c/h        # 状态指示灯
  Timer/Timer.c/h    # 定时器辅助
  user_config.c/h    # 引脚宏定义
  delay.c/h          # 微秒/毫秒延时
  oled_user.c/h      # OLED 显示 (预留)
  runtime_stubs.c    # 运行时桩函数
targetConfigs/
  MSPM0G3507.ccxml   # CCS 调试器配置文件
```

## 编译 & 烧录

1. CCS Theia 打开项目目录
2. Project → Build Project (Ctrl+B)
3. Debug → 连接 XDS110 → 烧录

## PWM 调试备忘

TIMA0 4-CC 模式下 SysConfig 生成的代码**不包含** cross-trigger 配置和 `startCounter()`, 必须手动在 `main()` 里补齐:

```c
DL_TimerA_configCrossTrigger(MOTOR_PWM_INST, DL_TIMER_CROSS_TRIG_SRC_FSUB0, ...);
DL_TimerA_setCaptureCompareInput(MOTOR_PWM_INST, ..., DL_TIMER_CC_IN_SEL_TRIG, ...);
DL_TimerA_setExternalTriggerEvent(MOTOR_PWM_INST, DL_TIMER_EXT_TRIG_SEL_TRIG_0);
DL_TimerA_enableExternalTrigger(MOTOR_PWM_INST);
// ... LCOND_TRIG_RISE for each CC channel ...
DL_TimerA_startCounter(MOTOR_PWM_INST);
```

compare=0→100% duty, compare=8000→0% duty (edge-align, INV_DISABLED).
