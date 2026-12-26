/**
  ******************************************************************************
  * @file    stm32f4xx_hal_tim.h
  * @author  MCD Application Team
  * @brief   TIM HAL 驱动模块头文件。
  * @note    【STM32F407 定时器时钟与硬件避坑】
  *          - 时钟树：当 APB1 分频大于 1（通常 ÷4 = 42MHz）时，APB1 定时器时钟倍频为 84MHz
  *            （TIM2~TIM7、TIM12~TIM14）；APB2 分频大于 1（通常 ÷2 = 84MHz）时，
  *            APB2 定时器时钟倍频为 168MHz（TIM1、TIM8~TIM11）。
  *          - 计数器位宽：TIM2 与 TIM5 为 32 位计数器（ARR/CCR 可达 0xFFFFFFFF），
  *            其余定时器均为 16 位计数器（上限 0xFFFF）。
  *          - 高级定时器（TIM1/TIM8）输出 PWM 时必须使能主输出 MOE（BDTR.MOE）；
  *            HAL_TIM_PWM_Start() 已自动开启，但直接操作寄存器配置时极易遗漏导致无波形输出。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* 防止递归包含 -------------------------------------*/
#ifndef STM32F4xx_HAL_TIM_H
#define STM32F4xx_HAL_TIM_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup TIM
  * @{
  */

/* 导出类型 ------------------------------------------------------------*/
/** @defgroup TIM_Exported_Types TIM 导出类型
  * @{
  */

/**
  * @brief  TIM 时基单元配置结构体定义
  */
typedef struct
{
  uint32_t Prescaler;         /*!< 预分频系数（PSC），实际分频比为 Prescaler + 1。
                                   取值范围：0x0000 ~ 0xFFFF */

  uint32_t CounterMode;       /*!< 计数模式（向上/向下/中心对齐）。
                                   参数取值：@ref TIM_Counter_Mode */

  uint32_t Period;            /*!< 自动重装载值（ARR），决定定时周期（计满 Period + 1 个脉冲）。
                                   @note F407 的 TIM2/TIM5 为 32 位计数器（可达 0xFFFFFFFF），
                                         其余定时器均为 16 位计数器（0x0000 ~ 0xFFFF）。 */

  uint32_t ClockDivision;     /*!< 时钟分频因子（CKD），仅影响数字滤波器采样与死区时钟 tDTS。
                                   参数取值：@ref TIM_ClockDivision */

  uint32_t RepetitionCounter;  /*!< 重复计数器值（RCR，仅高级定时器 TIM1/TIM8 有效）。
                                    每当 RCR 向下计数到 0 时产生一次更新事件并从 N 重新加载；
                                    PWM 模式下 (N+1) 对应边沿对齐模式的周期数或中心对齐模式的半周期数。
                                    取值范围：0x00 ~ 0xFF（部分高级定时器手册规定为 8 位）。 */

  uint32_t AutoReloadPreload;  /*!< 自动重装载寄存器（ARR）预装载使能（缓冲开关）。
                                   开启后修改 ARR 会在下一次更新事件生效，防止运行中周期突变。
                                   参数取值：@ref TIM_AutoReloadPreload */
} TIM_Base_InitTypeDef;

/**
  * @brief  TIM 输出比较 / PWM 配置结构体定义
  */
typedef struct
{
  uint32_t OCMode;        /*!< 输出比较或 PWM 工作模式。
                               参数取值：@ref TIM_Output_Compare_and_PWM_modes */

  uint32_t Pulse;         /*!< 捕获/比较寄存器（CCRx）初值，在 PWM 模式下决定占空比。
                               @note TIM2/TIM5 为 32 位，其余定时器为 16 位（0x0000 ~ 0xFFFF）。 */

  uint32_t OCPolarity;    /*!< 主输出通道极性（高有效/低有效）。
                               参数取值：@ref TIM_Output_Compare_Polarity */

  uint32_t OCNPolarity;   /*!< 互补输出通道极性（仅带刹车死区的高级定时器 TIM1/TIM8 有效）。
                               参数取值：@ref TIM_Output_Compare_N_Polarity */

  uint32_t OCFastMode;    /*!< 快速模式使能（仅在 PWM1/PWM2 模式下有效）。
                               参数取值：@ref TIM_Output_Fast_State */


  uint32_t OCIdleState;   /*!< 空闲状态（MOE=0）下的主输出引脚电平（仅高级定时器有效）。
                               参数取值：@ref TIM_Output_Compare_Idle_State */

  uint32_t OCNIdleState;  /*!< 空闲状态（MOE=0）下的互补输出引脚电平（仅高级定时器有效）。
                               参数取值：@ref TIM_Output_Compare_N_Idle_State */
} TIM_OC_InitTypeDef;

/**
  * @brief  TIM 单脉冲模式（OPM）配置结构体定义
  */
typedef struct
{
  uint32_t OCMode;        /*!< 输出比较或 PWM 工作模式。
                               参数取值：@ref TIM_Output_Compare_and_PWM_modes */

  uint32_t Pulse;         /*!< 写入捕获/比较寄存器的脉冲比较值（16 位定时器 0x0000 ~ 0xFFFF）。 */

  uint32_t OCPolarity;    /*!< 主输出极性。
                               参数取值：@ref TIM_Output_Compare_Polarity */

  uint32_t OCNPolarity;   /*!< 互补输出极性（仅高级定时器 TIM1/TIM8 有效）。
                               参数取值：@ref TIM_Output_Compare_N_Polarity */

  uint32_t OCIdleState;   /*!< 空闲状态下的主输出电平（仅高级定时器有效）。
                               参数取值：@ref TIM_Output_Compare_Idle_State */

  uint32_t OCNIdleState;  /*!< 空闲状态下的互补输出电平（仅高级定时器有效）。
                               参数取值：@ref TIM_Output_Compare_N_Idle_State */

  uint32_t ICPolarity;    /*!< 触发输入信号的有效边沿。
                               参数取值：@ref TIM_Input_Capture_Polarity */

  uint32_t ICSelection;   /*!< 输入捕获通道映射选择。
                              参数取值：@ref TIM_Input_Capture_Selection */

  uint32_t ICFilter;      /*!< 输入捕获数字滤波系数（0x0 ~ 0xF）。 */
} TIM_OnePulse_InitTypeDef;

/**
  * @brief  TIM 输入捕获配置结构体定义
  */
typedef struct
{
  uint32_t  ICPolarity;  /*!< 输入信号捕获有效边沿。
                              参数取值：@ref TIM_Input_Capture_Polarity */

  uint32_t ICSelection;  /*!< 输入通道映射（直连/交叉/TRC）。
                              参数取值：@ref TIM_Input_Capture_Selection */

  uint32_t ICPrescaler;  /*!< 输入捕获预分频系数。
                              参数取值：@ref TIM_Input_Capture_Prescaler */

  uint32_t ICFilter;     /*!< 输入捕获数字滤波系数（0x0 ~ 0xF）。 */
} TIM_IC_InitTypeDef;

/**
  * @brief  TIM 正交编码器接口配置结构体定义
  */
typedef struct
{
  uint32_t EncoderMode;   /*!< 编码器计数模式（TI1/TI2 双倍频或 TI12 四倍频）。
                               参数取值：@ref TIM_Encoder_Mode */

  uint32_t IC1Polarity;   /*!< 输入通道 1 极性。
                               参数取值：@ref TIM_Encoder_Input_Polarity */

  uint32_t IC1Selection;  /*!< 输入通道 1 映射选择。
                               参数取值：@ref TIM_Input_Capture_Selection */

  uint32_t IC1Prescaler;  /*!< 输入通道 1 预分频系数。
                               参数取值：@ref TIM_Input_Capture_Prescaler */

  uint32_t IC1Filter;     /*!< 输入通道 1 数字滤波系数（0x0 ~ 0xF）。 */

  uint32_t IC2Polarity;   /*!< 输入通道 2 极性。
                               参数取值：@ref TIM_Encoder_Input_Polarity */

  uint32_t IC2Selection;  /*!< 输入通道 2 映射选择。
                              参数取值：@ref TIM_Input_Capture_Selection */

  uint32_t IC2Prescaler;  /*!< 输入通道 2 预分频系数。
                               参数取值：@ref TIM_Input_Capture_Prescaler */

  uint32_t IC2Filter;     /*!< 输入通道 2 数字滤波系数（0x0 ~ 0xF）。 */
} TIM_Encoder_InitTypeDef;

/**
  * @brief  TIM 时钟源配置结构体定义
  */
typedef struct
{
  uint32_t ClockSource;     /*!< TIM 时钟源选择。
                                 参数取值：@ref TIM_Clock_Source */
  uint32_t ClockPolarity;   /*!< TIM 外部时钟极性。
                                 参数取值：@ref TIM_Clock_Polarity */
  uint32_t ClockPrescaler;  /*!< TIM 外部时钟预分频系数。
                                 参数取值：@ref TIM_Clock_Prescaler */
  uint32_t ClockFilter;     /*!< TIM 外部时钟数字滤波系数（0x0 ~ 0xF）。 */
} TIM_ClockConfigTypeDef;

/**
  * @brief  TIM 清除输入（OCREF_CLR）配置结构体定义
  */
typedef struct
{
  uint32_t ClearInputState;      /*!< 清除输入使能状态（ENABLE 或 DISABLE）。 */
  uint32_t ClearInputSource;     /*!< 清除输入源。
                                      参数取值：@ref TIM_ClearInput_Source */
  uint32_t ClearInputPolarity;   /*!< 清除输入极性。
                                      参数取值：@ref TIM_ClearInput_Polarity */
  uint32_t ClearInputPrescaler;  /*!< 清除输入预分频系数。
                                      使用 ETR 源实现 OCRef 清零时必须设为 0（关闭预分频）。 */
  uint32_t ClearInputFilter;     /*!< 清除输入数字滤波系数（0x0 ~ 0xF）。 */
} TIM_ClearInputConfigTypeDef;

/**
  * @brief  TIM 主模式配置结构体定义
  */
typedef struct
{
  uint32_t  MasterOutputTrigger;   /*!< 触发输出（TRGO）事件选择。
                                        参数取值：@ref TIM_Master_Mode_Selection */
  uint32_t  MasterSlaveMode;       /*!< 主/从模式同步开关。
                                        参数取值：@ref TIM_Master_Slave_Mode
                                        @note 开启后对 TRGI 事件的响应会略微延迟，以保证主从定时器通过 TRGO 精准同步。 */
} TIM_MasterConfigTypeDef;

/**
  * @brief  TIM 从模式配置结构体定义
  */
typedef struct
{
  uint32_t  SlaveMode;         /*!< 从模式选择。
                                    参数取值：@ref TIM_Slave_Mode */
  uint32_t  InputTrigger;      /*!< 输入触发源（TRGI）。
                                    参数取值：@ref TIM_Trigger_Selection */
  uint32_t  TriggerPolarity;   /*!< 输入触发极性。
                                    参数取值：@ref TIM_Trigger_Polarity */
  uint32_t  TriggerPrescaler;  /*!< 输入触发预分频系数。
                                    参数取值：@ref TIM_Trigger_Prescaler */
  uint32_t  TriggerFilter;     /*!< 输入触发数字滤波系数（0x0 ~ 0xF）。 */

} TIM_SlaveConfigTypeDef;

/**
  * @brief  TIM 刹车输入与死区时间配置结构体定义
  * @note   仅高级定时器（TIM1/TIM8）支持刹车与互补死区配置。
  */
typedef struct
{
  uint32_t OffStateRunMode;      /*!< 运行模式下关闭状态选择，参数取值：@ref TIM_OSSR_Off_State_Selection_for_Run_mode_state */

  uint32_t OffStateIDLEMode;     /*!< 空闲模式下关闭状态选择，参数取值：@ref TIM_OSSI_Off_State_Selection_for_Idle_mode_state */

  uint32_t LockLevel;            /*!< 寄存器写保护锁定等级，参数取值：@ref TIM_Lock_level */

  uint32_t DeadTime;             /*!< 死区时间编码值（0x00 ~ 0xFF，非线性分段映射，详见参考手册 BDTR.DTG 位说明） */

  uint32_t BreakState;           /*!< 刹车输入使能状态，参数取值：@ref TIM_Break_Input_enable_disable */

  uint32_t BreakPolarity;        /*!< 刹车输入有效极性，参数取值：@ref TIM_Break_Polarity */

  uint32_t BreakFilter;          /*!< 刹车输入数字滤波系数（0x0 ~ 0xF） */


  uint32_t AutomaticOutput;      /*!< 自动输出使能（AOE），参数取值：@ref TIM_AOE_Bit_Set_Reset */

} TIM_BreakDeadTimeConfigTypeDef;

/**
  * @brief  HAL TIM 状态枚举定义
  */
typedef enum
{
  HAL_TIM_STATE_RESET             = 0x00U,    /*!< 外设尚未初始化或已禁用 */
  HAL_TIM_STATE_READY             = 0x01U,    /*!< 外设已初始化并就绪     */
  HAL_TIM_STATE_BUSY              = 0x02U,    /*!< 内部处理进行中         */
  HAL_TIM_STATE_TIMEOUT           = 0x03U,    /*!< 超时状态               */
  HAL_TIM_STATE_ERROR             = 0x04U     /*!< 错误状态               */
} HAL_TIM_StateTypeDef;

/**
  * @brief  TIM 通道状态枚举定义
  */
typedef enum
{
  HAL_TIM_CHANNEL_STATE_RESET             = 0x00U,    /*!< TIM 通道初始状态       */
  HAL_TIM_CHANNEL_STATE_READY             = 0x01U,    /*!< TIM 通道就绪可用       */
  HAL_TIM_CHANNEL_STATE_BUSY              = 0x02U,    /*!< TIM 通道正在处理中     */
} HAL_TIM_ChannelStateTypeDef;

/**
  * @brief  DMA 突发传输状态枚举定义
  */
typedef enum
{
  HAL_DMA_BURST_STATE_RESET             = 0x00U,    /*!< DMA 突发初始状态 */
  HAL_DMA_BURST_STATE_READY             = 0x01U,    /*!< DMA 突发就绪可用 */
  HAL_DMA_BURST_STATE_BUSY              = 0x02U,    /*!< DMA 突发正在进行 */
} HAL_TIM_DMABurstStateTypeDef;

/**
  * @brief  HAL 当前活动通道枚举定义
  */
typedef enum
{
  HAL_TIM_ACTIVE_CHANNEL_1        = 0x01U,    /*!< 当前活动通道为通道 1 */
  HAL_TIM_ACTIVE_CHANNEL_2        = 0x02U,    /*!< 当前活动通道为通道 2 */
  HAL_TIM_ACTIVE_CHANNEL_3        = 0x04U,    /*!< 当前活动通道为通道 3 */
  HAL_TIM_ACTIVE_CHANNEL_4        = 0x08U,    /*!< 当前活动通道为通道 4 */
  HAL_TIM_ACTIVE_CHANNEL_CLEARED  = 0x00U     /*!< 清除所有活动通道     */
} HAL_TIM_ActiveChannel;

/**
  * @brief  TIM 句柄结构体定义
  */
#if (USE_HAL_TIM_REGISTER_CALLBACKS == 1)
typedef struct __TIM_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_TIM_REGISTER_CALLBACKS */
{
  TIM_TypeDef                        *Instance;         /*!< 寄存器基地址                                      */
  TIM_Base_InitTypeDef               Init;              /*!< TIM 时基基础配置参数                              */
  HAL_TIM_ActiveChannel              Channel;           /*!< 当前触发回调的活动通道                            */
  DMA_HandleTypeDef                  *hdma[7];          /*!< DMA 句柄数组，索引详见 @ref DMA_Handle_index      */
  HAL_LockTypeDef                    Lock;              /*!< 互斥锁对象                                        */
  __IO HAL_TIM_StateTypeDef          State;             /*!< TIM 整体运行状态                                  */
  __IO HAL_TIM_ChannelStateTypeDef   ChannelState[4];   /*!< 主输出/输入通道（CH1~CH4）状态数组                */
  __IO HAL_TIM_ChannelStateTypeDef   ChannelNState[4];  /*!< 互补输出通道（CH1N~CH4N）状态数组                 */
  __IO HAL_TIM_DMABurstStateTypeDef  DMABurstState;     /*!< DMA 突发传输状态                                  */

#if (USE_HAL_TIM_REGISTER_CALLBACKS == 1)
  void (* Base_MspInitCallback)(struct __TIM_HandleTypeDef *htim);              /*!< TIM 时基 MspInit 回调                                   */
  void (* Base_MspDeInitCallback)(struct __TIM_HandleTypeDef *htim);            /*!< TIM 时基 MspDeInit 回调                                 */
  void (* IC_MspInitCallback)(struct __TIM_HandleTypeDef *htim);                /*!< TIM 输入捕获 MspInit 回调                               */
  void (* IC_MspDeInitCallback)(struct __TIM_HandleTypeDef *htim);              /*!< TIM 输入捕获 MspDeInit 回调                             */
  void (* OC_MspInitCallback)(struct __TIM_HandleTypeDef *htim);                /*!< TIM 输出比较 MspInit 回调                               */
  void (* OC_MspDeInitCallback)(struct __TIM_HandleTypeDef *htim);              /*!< TIM 输出比较 MspDeInit 回调                             */
  void (* PWM_MspInitCallback)(struct __TIM_HandleTypeDef *htim);               /*!< TIM PWM MspInit 回调                                    */
  void (* PWM_MspDeInitCallback)(struct __TIM_HandleTypeDef *htim);             /*!< TIM PWM MspDeInit 回调                                  */
  void (* OnePulse_MspInitCallback)(struct __TIM_HandleTypeDef *htim);          /*!< TIM 单脉冲 MspInit 回调                                 */
  void (* OnePulse_MspDeInitCallback)(struct __TIM_HandleTypeDef *htim);        /*!< TIM 单脉冲 MspDeInit 回调                               */
  void (* Encoder_MspInitCallback)(struct __TIM_HandleTypeDef *htim);           /*!< TIM 编码器 MspInit 回调                                 */
  void (* Encoder_MspDeInitCallback)(struct __TIM_HandleTypeDef *htim);         /*!< TIM 编码器 MspDeInit 回调                               */
  void (* HallSensor_MspInitCallback)(struct __TIM_HandleTypeDef *htim);        /*!< TIM 霍尔传感器 MspInit 回调                             */
  void (* HallSensor_MspDeInitCallback)(struct __TIM_HandleTypeDef *htim);      /*!< TIM 霍尔传感器 MspDeInit 回调                           */
  void (* PeriodElapsedCallback)(struct __TIM_HandleTypeDef *htim);             /*!< TIM 周期溢出（更新事件）回调                            */
  void (* PeriodElapsedHalfCpltCallback)(struct __TIM_HandleTypeDef *htim);     /*!< TIM 更新 DMA 半传输完成回调                             */
  void (* TriggerCallback)(struct __TIM_HandleTypeDef *htim);                   /*!< TIM 触发事件回调                                        */
  void (* TriggerHalfCpltCallback)(struct __TIM_HandleTypeDef *htim);           /*!< TIM 触发 DMA 半传输完成回调                             */
  void (* IC_CaptureCallback)(struct __TIM_HandleTypeDef *htim);                /*!< TIM 输入捕获回调                                        */
  void (* IC_CaptureHalfCpltCallback)(struct __TIM_HandleTypeDef *htim);        /*!< TIM 输入捕获 DMA 半传输完成回调                         */
  void (* OC_DelayElapsedCallback)(struct __TIM_HandleTypeDef *htim);           /*!< TIM 输出比较匹配回调                                    */
  void (* PWM_PulseFinishedCallback)(struct __TIM_HandleTypeDef *htim);         /*!< TIM PWM 脉冲完成回调                                    */
  void (* PWM_PulseFinishedHalfCpltCallback)(struct __TIM_HandleTypeDef *htim); /*!< TIM PWM DMA 半传输完成回调                              */
  void (* ErrorCallback)(struct __TIM_HandleTypeDef *htim);                     /*!< TIM 错误回调                                            */
  void (* CommutationCallback)(struct __TIM_HandleTypeDef *htim);               /*!< TIM 换相事件回调                                        */
  void (* CommutationHalfCpltCallback)(struct __TIM_HandleTypeDef *htim);       /*!< TIM 换相 DMA 半传输完成回调                             */
  void (* BreakCallback)(struct __TIM_HandleTypeDef *htim);                     /*!< TIM 刹车事件回调                                        */
#endif /* USE_HAL_TIM_REGISTER_CALLBACKS */
} TIM_HandleTypeDef;

#if (USE_HAL_TIM_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL TIM 回调 ID 枚举定义
  */
typedef enum
{
  HAL_TIM_BASE_MSPINIT_CB_ID              = 0x00U   /*!< TIM 时基 MspInit 回调 ID         */
  , HAL_TIM_BASE_MSPDEINIT_CB_ID          = 0x01U   /*!< TIM 时基 MspDeInit 回调 ID       */
  , HAL_TIM_IC_MSPINIT_CB_ID              = 0x02U   /*!< TIM 输入捕获 MspInit 回调 ID     */
  , HAL_TIM_IC_MSPDEINIT_CB_ID            = 0x03U   /*!< TIM 输入捕获 MspDeInit 回调 ID   */
  , HAL_TIM_OC_MSPINIT_CB_ID              = 0x04U   /*!< TIM 输出比较 MspInit 回调 ID     */
  , HAL_TIM_OC_MSPDEINIT_CB_ID            = 0x05U   /*!< TIM 输出比较 MspDeInit 回调 ID   */
  , HAL_TIM_PWM_MSPINIT_CB_ID             = 0x06U   /*!< TIM PWM MspInit 回调 ID          */
  , HAL_TIM_PWM_MSPDEINIT_CB_ID           = 0x07U   /*!< TIM PWM MspDeInit 回调 ID        */
  , HAL_TIM_ONE_PULSE_MSPINIT_CB_ID       = 0x08U   /*!< TIM 单脉冲 MspInit 回调 ID       */
  , HAL_TIM_ONE_PULSE_MSPDEINIT_CB_ID     = 0x09U   /*!< TIM 单脉冲 MspDeInit 回调 ID     */
  , HAL_TIM_ENCODER_MSPINIT_CB_ID         = 0x0AU   /*!< TIM 编码器 MspInit 回调 ID       */
  , HAL_TIM_ENCODER_MSPDEINIT_CB_ID       = 0x0BU   /*!< TIM 编码器 MspDeInit 回调 ID     */
  , HAL_TIM_HALL_SENSOR_MSPINIT_CB_ID     = 0x0CU   /*!< TIM 霍尔传感器 MspInit 回调 ID   */
  , HAL_TIM_HALL_SENSOR_MSPDEINIT_CB_ID   = 0x0DU   /*!< TIM 霍尔传感器 MspDeInit 回调 ID */
  , HAL_TIM_PERIOD_ELAPSED_CB_ID          = 0x0EU   /*!< TIM 周期溢出回调 ID              */
  , HAL_TIM_PERIOD_ELAPSED_HALF_CB_ID     = 0x0FU   /*!< TIM 更新 DMA 半完成回调 ID       */
  , HAL_TIM_TRIGGER_CB_ID                 = 0x10U   /*!< TIM 触发事件回调 ID              */
  , HAL_TIM_TRIGGER_HALF_CB_ID            = 0x11U   /*!< TIM 触发 DMA 半完成回调 ID       */
  , HAL_TIM_IC_CAPTURE_CB_ID              = 0x12U   /*!< TIM 输入捕获回调 ID              */
  , HAL_TIM_IC_CAPTURE_HALF_CB_ID         = 0x13U   /*!< TIM 输入捕获 DMA 半完成回调 ID   */
  , HAL_TIM_OC_DELAY_ELAPSED_CB_ID        = 0x14U   /*!< TIM 输出比较匹配回调 ID          */
  , HAL_TIM_PWM_PULSE_FINISHED_CB_ID      = 0x15U   /*!< TIM PWM 脉冲完成回调 ID          */
  , HAL_TIM_PWM_PULSE_FINISHED_HALF_CB_ID = 0x16U   /*!< TIM PWM DMA 半完成回调 ID        */
  , HAL_TIM_ERROR_CB_ID                   = 0x17U   /*!< TIM 错误回调 ID                  */
  , HAL_TIM_COMMUTATION_CB_ID             = 0x18U   /*!< TIM 换相回调 ID                  */
  , HAL_TIM_COMMUTATION_HALF_CB_ID        = 0x19U   /*!< TIM 换相 DMA 半完成回调 ID       */
  , HAL_TIM_BREAK_CB_ID                   = 0x1AU   /*!< TIM 刹车回调 ID                  */
} HAL_TIM_CallbackIDTypeDef;

/**
  * @brief  HAL TIM 回调函数指针定义
  */
typedef  void (*pTIM_CallbackTypeDef)(TIM_HandleTypeDef *htim);  /*!< 指向 TIM 回调函数的指针 */

#endif /* USE_HAL_TIM_REGISTER_CALLBACKS */

/**
  * @}
  */
/* 导出类型结束 -----------------------------------------------------*/

/* 导出常量 --------------------------------------------------------*/
/** @defgroup TIM_Exported_Constants TIM 导出常量
  * @{
  */

/** @defgroup TIM_ClearInput_Source TIM 清除输入源
  * @{
  */
/** @brief 禁用 OCREF_CLR */
#define TIM_CLEARINPUTSOURCE_NONE           0x00000000U
/** @brief OCREF_CLR 连接到 ETRF 输入 */
#define TIM_CLEARINPUTSOURCE_ETR            0x00000001U
/**
  * @}
  */

/** @defgroup TIM_DMA_Base_address TIM DMA 突发传输基地址偏移
  * @{
  */
#define TIM_DMABASE_CR1                    0x00000000U
#define TIM_DMABASE_CR2                    0x00000001U
#define TIM_DMABASE_SMCR                   0x00000002U
#define TIM_DMABASE_DIER                   0x00000003U
#define TIM_DMABASE_SR                     0x00000004U
#define TIM_DMABASE_EGR                    0x00000005U
#define TIM_DMABASE_CCMR1                  0x00000006U
#define TIM_DMABASE_CCMR2                  0x00000007U
#define TIM_DMABASE_CCER                   0x00000008U
#define TIM_DMABASE_CNT                    0x00000009U
#define TIM_DMABASE_PSC                    0x0000000AU
#define TIM_DMABASE_ARR                    0x0000000BU
#define TIM_DMABASE_RCR                    0x0000000CU
#define TIM_DMABASE_CCR1                   0x0000000DU
#define TIM_DMABASE_CCR2                   0x0000000EU
#define TIM_DMABASE_CCR3                   0x0000000FU
#define TIM_DMABASE_CCR4                   0x00000010U
#define TIM_DMABASE_BDTR                   0x00000011U
#define TIM_DMABASE_DCR                    0x00000012U
#define TIM_DMABASE_DMAR                   0x00000013U
/**
  * @}
  */

/** @defgroup TIM_Event_Source TIM 软件事件源
  * @{
  */
/** @brief 重新初始化计数器并触发寄存器更新事件（UG） */
#define TIM_EVENTSOURCE_UPDATE              TIM_EGR_UG
/** @brief 在通道 1 产生捕获/比较事件 */
#define TIM_EVENTSOURCE_CC1                 TIM_EGR_CC1G
/** @brief 在通道 2 产生捕获/比较事件 */
#define TIM_EVENTSOURCE_CC2                 TIM_EGR_CC2G
/** @brief 在通道 3 产生捕获/比较事件 */
#define TIM_EVENTSOURCE_CC3                 TIM_EGR_CC3G
/** @brief 在通道 4 产生捕获/比较事件 */
#define TIM_EVENTSOURCE_CC4                 TIM_EGR_CC4G
/** @brief 产生换相事件（COM） */
#define TIM_EVENTSOURCE_COM                 TIM_EGR_COMG
/** @brief 产生触发事件（TG） */
#define TIM_EVENTSOURCE_TRIGGER             TIM_EGR_TG
/** @brief 产生刹车事件（BG） */
#define TIM_EVENTSOURCE_BREAK               TIM_EGR_BG
/**
  * @}
  */

/** @defgroup TIM_Input_Channel_Polarity TIM 输入通道极性
  * @{
  */
/** @brief TIx 上升沿有效 */
#define  TIM_INPUTCHANNELPOLARITY_RISING      0x00000000U
/** @brief TIx 下降沿有效 */
#define  TIM_INPUTCHANNELPOLARITY_FALLING     TIM_CCER_CC1P
/** @brief TIx 双边沿有效 */
#define  TIM_INPUTCHANNELPOLARITY_BOTHEDGE    (TIM_CCER_CC1P | TIM_CCER_CC1NP)
/**
  * @}
  */

/** @defgroup TIM_ETR_Polarity TIM ETR 外部触发极性
  * @{
  */
/** @brief ETR 反相（低电平或下降沿有效） */
#define TIM_ETRPOLARITY_INVERTED              TIM_SMCR_ETP
/** @brief ETR 不反相（高电平或上升沿有效） */
#define TIM_ETRPOLARITY_NONINVERTED           0x00000000U
/**
  * @}
  */

/** @defgroup TIM_ETR_Prescaler TIM ETR 外部触发预分频
  * @{
  */
/** @brief 不分频 */
#define TIM_ETRPRESCALER_DIV1                 0x00000000U
/** @brief ETR 输入 2 分频 */
#define TIM_ETRPRESCALER_DIV2                 TIM_SMCR_ETPS_0
/** @brief ETR 输入 4 分频 */
#define TIM_ETRPRESCALER_DIV4                 TIM_SMCR_ETPS_1
/** @brief ETR 输入 8 分频 */
#define TIM_ETRPRESCALER_DIV8                 TIM_SMCR_ETPS
/**
  * @}
  */

/** @defgroup TIM_Counter_Mode TIM 计数模式
  * @{
  */
/** @brief 向上计数模式 */
#define TIM_COUNTERMODE_UP                 0x00000000U
/** @brief 向下计数模式 */
#define TIM_COUNTERMODE_DOWN               TIM_CR1_DIR
/** @brief 中心对齐模式 1（向下计数时置位比较中断标志） */
#define TIM_COUNTERMODE_CENTERALIGNED1     TIM_CR1_CMS_0
/** @brief 中心对齐模式 2（向上计数时置位比较中断标志） */
#define TIM_COUNTERMODE_CENTERALIGNED2     TIM_CR1_CMS_1
/** @brief 中心对齐模式 3（向上和向下计数时均置位比较中断标志） */
#define TIM_COUNTERMODE_CENTERALIGNED3     TIM_CR1_CMS
/**
  * @}
  */

/** @defgroup TIM_ClockDivision TIM 时钟分频因子
  * @{
  */
/** @brief tDTS = tCK_INT */
#define TIM_CLOCKDIVISION_DIV1             0x00000000U
/** @brief tDTS = 2 * tCK_INT */
#define TIM_CLOCKDIVISION_DIV2             TIM_CR1_CKD_0
/** @brief tDTS = 4 * tCK_INT */
#define TIM_CLOCKDIVISION_DIV4             TIM_CR1_CKD_1
/**
  * @}
  */

/** @defgroup TIM_Output_Compare_State TIM 输出比较使能状态
  * @{
  */
/** @brief 禁用捕获/比较主输出通道 */
#define TIM_OUTPUTSTATE_DISABLE            0x00000000U
/** @brief 使能捕获/比较主输出通道 */
#define TIM_OUTPUTSTATE_ENABLE             TIM_CCER_CC1E
/**
  * @}
  */

/** @defgroup TIM_AutoReloadPreload TIM 自动重装载预装载
  * @{
  */
/** @brief 禁用 ARR 缓冲（写入 ARR 立即生效） */
#define TIM_AUTORELOAD_PRELOAD_DISABLE                0x00000000U
/** @brief 使能 ARR 缓冲（写入 ARR 在下一次更新事件生效） */
#define TIM_AUTORELOAD_PRELOAD_ENABLE                 TIM_CR1_ARPE

/**
  * @}
  */

/** @defgroup TIM_Output_Fast_State TIM 输出比较快速模式
  * @{
  */
/** @brief 禁用输出比较快速模式 */
#define TIM_OCFAST_DISABLE                 0x00000000U
/** @brief 使能输出比较快速模式 */
#define TIM_OCFAST_ENABLE                  TIM_CCMR1_OC1FE
/**
  * @}
  */

/** @defgroup TIM_Output_Compare_N_State TIM 互补输出比较状态
  * @{
  */
/** @brief 禁用互补输出通道 OCxN */
#define TIM_OUTPUTNSTATE_DISABLE           0x00000000U
/** @brief 使能互补输出通道 OCxN */
#define TIM_OUTPUTNSTATE_ENABLE            TIM_CCER_CC1NE
/**
  * @}
  */

/** @defgroup TIM_Output_Compare_Polarity TIM 主输出比较极性
  * @{
  */
/** @brief 输出高电平有效 */
#define TIM_OCPOLARITY_HIGH                0x00000000U
/** @brief 输出低电平有效 */
#define TIM_OCPOLARITY_LOW                 TIM_CCER_CC1P
/**
  * @}
  */

/** @defgroup TIM_Output_Compare_N_Polarity TIM 互补输出比较极性
  * @{
  */
/** @brief 互补输出高电平有效 */
#define TIM_OCNPOLARITY_HIGH               0x00000000U
/** @brief 互补输出低电平有效 */
#define TIM_OCNPOLARITY_LOW                TIM_CCER_CC1NP
/**
  * @}
  */

/** @defgroup TIM_Output_Compare_Idle_State TIM 主输出空闲状态
  * @{
  */
/** @brief 空闲状态（MOE=0）：OCx = 1 */
#define TIM_OCIDLESTATE_SET                TIM_CR2_OIS1
/** @brief 空闲状态（MOE=0）：OCx = 0 */
#define TIM_OCIDLESTATE_RESET              0x00000000U
/**
  * @}
  */

/** @defgroup TIM_Output_Compare_N_Idle_State TIM 互补输出空闲状态
  * @{
  */
/** @brief 空闲状态（MOE=0）：OCxN = 1 */
#define TIM_OCNIDLESTATE_SET               TIM_CR2_OIS1N
/** @brief 空闲状态（MOE=0）：OCxN = 0 */
#define TIM_OCNIDLESTATE_RESET             0x00000000U
/**
  * @}
  */

/** @defgroup TIM_Input_Capture_Polarity TIM 输入捕获极性
  * @{
  */
/** @brief 上升沿触发捕获 */
#define  TIM_ICPOLARITY_RISING             TIM_INPUTCHANNELPOLARITY_RISING
/** @brief 下降沿触发捕获 */
#define  TIM_ICPOLARITY_FALLING            TIM_INPUTCHANNELPOLARITY_FALLING
/** @brief 上升沿与下降沿均触发捕获 */
#define  TIM_ICPOLARITY_BOTHEDGE           TIM_INPUTCHANNELPOLARITY_BOTHEDGE
/**
  * @}
  */

/** @defgroup TIM_Encoder_Input_Polarity TIM 编码器输入极性
  * @{
  */
/** @brief 编码器输入上升沿（不反相） */
#define  TIM_ENCODERINPUTPOLARITY_RISING   TIM_INPUTCHANNELPOLARITY_RISING
/** @brief 编码器输入下降沿（反相） */
#define  TIM_ENCODERINPUTPOLARITY_FALLING  TIM_INPUTCHANNELPOLARITY_FALLING
/**
  * @}
  */

/** @defgroup TIM_Input_Capture_Selection TIM 输入捕获通道映射
  * @{
  */
/** @brief 直连：TI1/TI2/TI3/TI4 分别映射到 IC1/IC2/IC3/IC4 */
#define TIM_ICSELECTION_DIRECTTI           TIM_CCMR1_CC1S_0
/** @brief 交叉：TI1/TI2/TI3/TI4 分别映射到 IC2/IC1/IC4/IC3（常用于 PWM 输入模式测频测占空比） */
#define TIM_ICSELECTION_INDIRECTTI         TIM_CCMR1_CC1S_1
/** @brief 映射到内部触发 TRC */
#define TIM_ICSELECTION_TRC                TIM_CCMR1_CC1S
/**
  * @}
  */

/** @defgroup TIM_Input_Capture_Prescaler TIM 输入捕获预分频
  * @{
  */
/** @brief 每个有效边沿都执行捕获 */
#define TIM_ICPSC_DIV1                     0x00000000U
/** @brief 每 2 个有效事件捕获一次 */
#define TIM_ICPSC_DIV2                     TIM_CCMR1_IC1PSC_0
/** @brief 每 4 个有效事件捕获一次 */
#define TIM_ICPSC_DIV4                     TIM_CCMR1_IC1PSC_1
/** @brief 每 8 个有效事件捕获一次 */
#define TIM_ICPSC_DIV8                     TIM_CCMR1_IC1PSC
/**
  * @}
  */

/** @defgroup TIM_One_Pulse_Mode TIM 单脉冲模式
  * @{
  */
/** @brief 单次模式：在下一次更新事件时停止计数 */
#define TIM_OPMODE_SINGLE                  TIM_CR1_OPM
/** @brief 重复模式：更新事件时不停止计数 */
#define TIM_OPMODE_REPETITIVE              0x00000000U
/**
  * @}
  */

/** @defgroup TIM_Encoder_Mode TIM 编码器模式
  * @{
  */
/** @brief 正交编码器模式 1（2 倍频）：仅在 TI1FP1 边沿依据 TI2FP2 电平加/减计数 */
#define TIM_ENCODERMODE_TI1                      TIM_SMCR_SMS_0
/** @brief 正交编码器模式 2（2 倍频）：仅在 TI2FP2 边沿依据 TI1FP1 电平加/减计数 */
#define TIM_ENCODERMODE_TI2                      TIM_SMCR_SMS_1
/** @brief 正交编码器模式 3（4 倍频）：在 TI1FP1 和 TI2FP2 双边沿依据另一路电平加/减计数 */
#define TIM_ENCODERMODE_TI12                     (TIM_SMCR_SMS_1 | TIM_SMCR_SMS_0)
/**
  * @}
  */

/** @defgroup TIM_Interrupt_definition TIM 中断定义
  * @{
  */
/** @brief 更新中断 */
#define TIM_IT_UPDATE                      TIM_DIER_UIE
/** @brief 捕获/比较 1 中断 */
#define TIM_IT_CC1                         TIM_DIER_CC1IE
/** @brief 捕获/比较 2 中断 */
#define TIM_IT_CC2                         TIM_DIER_CC2IE
/** @brief 捕获/比较 3 中断 */
#define TIM_IT_CC3                         TIM_DIER_CC3IE
/** @brief 捕获/比较 4 中断 */
#define TIM_IT_CC4                         TIM_DIER_CC4IE
/** @brief 换相中断 */
#define TIM_IT_COM                         TIM_DIER_COMIE
/** @brief 触发中断 */
#define TIM_IT_TRIGGER                     TIM_DIER_TIE
/** @brief 刹车中断 */
#define TIM_IT_BREAK                       TIM_DIER_BIE
/**
  * @}
  */

/** @defgroup TIM_Commutation_Source  TIM 换相源
  * @{
  */
/** @brief 预装载的捕获/比较控制位在置位 COMG 或 TRGI 上升沿时更新 */
#define TIM_COMMUTATION_TRGI              TIM_CR2_CCUS
/** @brief 预装载的捕获/比较控制位仅在软件置位 COMG 时更新 */
#define TIM_COMMUTATION_SOFTWARE          0x00000000U
/**
  * @}
  */

/** @defgroup TIM_DMA_sources TIM DMA 请求源
  * @{
  */
/** @brief 更新事件触发 DMA 请求 */
#define TIM_DMA_UPDATE                     TIM_DIER_UDE
/** @brief 捕获/比较 1 事件触发 DMA 请求 */
#define TIM_DMA_CC1                        TIM_DIER_CC1DE
/** @brief 捕获/比较 2 事件触发 DMA 请求 */
#define TIM_DMA_CC2                        TIM_DIER_CC2DE
/** @brief 捕获/比较 3 事件触发 DMA 请求 */
#define TIM_DMA_CC3                        TIM_DIER_CC3DE
/** @brief 捕获/比较 4 事件触发 DMA 请求 */
#define TIM_DMA_CC4                        TIM_DIER_CC4DE
/** @brief 换相事件触发 DMA 请求 */
#define TIM_DMA_COM                        TIM_DIER_COMDE
/** @brief 触发事件触发 DMA 请求 */
#define TIM_DMA_TRIGGER                    TIM_DIER_TDE
/**
  * @}
  */

/** @defgroup TIM_CC_DMA_Request CCx DMA 请求触发源选择
  * @{
  */
/** @brief 捕获或比较匹配事件发生时发出 CCx DMA 请求 */
#define TIM_CCDMAREQUEST_CC                 0x00000000U
/** @brief 更新事件发生时发出 CCx DMA 请求 */
#define TIM_CCDMAREQUEST_UPDATE             TIM_CR2_CCDS
/**
  * @}
  */

/** @defgroup TIM_Flag_definition TIM 标志位定义
  * @{
  */
/** @brief 更新中断标志 */
#define TIM_FLAG_UPDATE                    TIM_SR_UIF
/** @brief 捕获/比较 1 中断标志 */
#define TIM_FLAG_CC1                       TIM_SR_CC1IF
/** @brief 捕获/比较 2 中断标志 */
#define TIM_FLAG_CC2                       TIM_SR_CC2IF
/** @brief 捕获/比较 3 中断标志 */
#define TIM_FLAG_CC3                       TIM_SR_CC3IF
/** @brief 捕获/比较 4 中断标志 */
#define TIM_FLAG_CC4                       TIM_SR_CC4IF
/** @brief 换相中断标志 */
#define TIM_FLAG_COM                       TIM_SR_COMIF
/** @brief 触发中断标志 */
#define TIM_FLAG_TRIGGER                   TIM_SR_TIF
/** @brief 刹车中断标志 */
#define TIM_FLAG_BREAK                     TIM_SR_BIF
/** @brief 捕获 1 重复捕获（过捕获）标志 */
#define TIM_FLAG_CC1OF                     TIM_SR_CC1OF
/** @brief 捕获 2 重复捕获（过捕获）标志 */
#define TIM_FLAG_CC2OF                     TIM_SR_CC2OF
/** @brief 捕获 3 重复捕获（过捕获）标志 */
#define TIM_FLAG_CC3OF                     TIM_SR_CC3OF
/** @brief 捕获 4 重复捕获（过捕获）标志 */
#define TIM_FLAG_CC4OF                     TIM_SR_CC4OF
/**
  * @}
  */

/** @defgroup TIM_Channel TIM 通道编号
  * @{
  */
/** @brief 捕获/比较通道 1 */
#define TIM_CHANNEL_1                      0x00000000U
/** @brief 捕获/比较通道 2 */
#define TIM_CHANNEL_2                      0x00000004U
/** @brief 捕获/比较通道 3 */
#define TIM_CHANNEL_3                      0x00000008U
/** @brief 捕获/比较通道 4 */
#define TIM_CHANNEL_4                      0x0000000CU
/** @brief 全部捕获/比较通道 */
#define TIM_CHANNEL_ALL                    0x0000003CU
/**
  * @}
  */

/** @defgroup TIM_Clock_Source TIM 时钟源
  * @{
  */
/** @brief 内部时钟源（APB1 定时器通常 84MHz，APB2 定时器通常 168MHz） */
#define TIM_CLOCKSOURCE_INTERNAL    TIM_SMCR_ETPS_0
/** @brief 外部时钟模式 1（ETRF） */
#define TIM_CLOCKSOURCE_ETRMODE1    TIM_TS_ETRF
/** @brief 外部时钟模式 2（ETR） */
#define TIM_CLOCKSOURCE_ETRMODE2    TIM_SMCR_ETPS_1
/** @brief 外部时钟模式 1（TI1F_ED 边沿检测） */
#define TIM_CLOCKSOURCE_TI1ED       TIM_TS_TI1F_ED
/** @brief 外部时钟模式 1（TI1FP1） */
#define TIM_CLOCKSOURCE_TI1         TIM_TS_TI1FP1
/** @brief 外部时钟模式 1（TI2FP2） */
#define TIM_CLOCKSOURCE_TI2         TIM_TS_TI2FP2
/** @brief 外部时钟模式 1（内部触发 ITR0） */
#define TIM_CLOCKSOURCE_ITR0        TIM_TS_ITR0
/** @brief 外部时钟模式 1（内部触发 ITR1） */
#define TIM_CLOCKSOURCE_ITR1        TIM_TS_ITR1
/** @brief 外部时钟模式 1（内部触发 ITR2） */
#define TIM_CLOCKSOURCE_ITR2        TIM_TS_ITR2
/** @brief 外部时钟模式 1（内部触发 ITR3） */
#define TIM_CLOCKSOURCE_ITR3        TIM_TS_ITR3
/**
  * @}
  */

/** @defgroup TIM_Clock_Polarity TIM 时钟极性
  * @{
  */
/** @brief ETRx 时钟源反相 */
#define TIM_CLOCKPOLARITY_INVERTED           TIM_ETRPOLARITY_INVERTED
/** @brief ETRx 时钟源不反相 */
#define TIM_CLOCKPOLARITY_NONINVERTED        TIM_ETRPOLARITY_NONINVERTED
/** @brief TIx 时钟源上升沿 */
#define TIM_CLOCKPOLARITY_RISING             TIM_INPUTCHANNELPOLARITY_RISING
/** @brief TIx 时钟源下降沿 */
#define TIM_CLOCKPOLARITY_FALLING            TIM_INPUTCHANNELPOLARITY_FALLING
/** @brief TIx 时钟源双边沿 */
#define TIM_CLOCKPOLARITY_BOTHEDGE           TIM_INPUTCHANNELPOLARITY_BOTHEDGE
/**
  * @}
  */

/** @defgroup TIM_Clock_Prescaler TIM 外部时钟预分频
  * @{
  */
/** @brief 不分频 */
#define TIM_CLOCKPRESCALER_DIV1                 TIM_ETRPRESCALER_DIV1
/** @brief 外部 ETR 时钟 2 分频 */
#define TIM_CLOCKPRESCALER_DIV2                 TIM_ETRPRESCALER_DIV2
/** @brief 外部 ETR 时钟 4 分频 */
#define TIM_CLOCKPRESCALER_DIV4                 TIM_ETRPRESCALER_DIV4
/** @brief 外部 ETR 时钟 8 分频 */
#define TIM_CLOCKPRESCALER_DIV8                 TIM_ETRPRESCALER_DIV8
/**
  * @}
  */

/** @defgroup TIM_ClearInput_Polarity TIM 清除输入极性
  * @{
  */
/** @brief ETRx 引脚反相 */
#define TIM_CLEARINPUTPOLARITY_INVERTED           TIM_ETRPOLARITY_INVERTED
/** @brief ETRx 引脚不反相 */
#define TIM_CLEARINPUTPOLARITY_NONINVERTED        TIM_ETRPOLARITY_NONINVERTED
/**
  * @}
  */

/** @defgroup TIM_ClearInput_Prescaler TIM 清除输入预分频
  * @{
  */
/** @brief 不分频 */
#define TIM_CLEARINPUTPRESCALER_DIV1              TIM_ETRPRESCALER_DIV1
/** @brief 外部 ETR 引脚 2 分频 */
#define TIM_CLEARINPUTPRESCALER_DIV2              TIM_ETRPRESCALER_DIV2
/** @brief 外部 ETR 引脚 4 分频 */
#define TIM_CLEARINPUTPRESCALER_DIV4              TIM_ETRPRESCALER_DIV4
/** @brief 外部 ETR 引脚 8 分频 */
#define TIM_CLEARINPUTPRESCALER_DIV8              TIM_ETRPRESCALER_DIV8
/**
  * @}
  */

/** @defgroup TIM_OSSR_Off_State_Selection_for_Run_mode_state 运行模式关闭状态选择（OSSR）
  * @{
  */
/** @brief 非活动状态下 OC/OCN 仍由定时器驱动输出无效电平 */
#define TIM_OSSR_ENABLE                          TIM_BDTR_OSSR
/** @brief 非活动状态下禁用 OC/OCN 输出（不再由定时器控制） */
#define TIM_OSSR_DISABLE                         0x00000000U
/**
  * @}
  */

/** @defgroup TIM_OSSI_Off_State_Selection_for_Idle_mode_state 空闲模式关闭状态选择（OSSI）
  * @{
  */
/** @brief 空闲非活动状态下 OC/OCN 仍由定时器驱动输出空闲电平 */
#define TIM_OSSI_ENABLE                          TIM_BDTR_OSSI
/** @brief 空闲非活动状态下禁用 OC/OCN 输出（不再由定时器控制） */
#define TIM_OSSI_DISABLE                         0x00000000U
/**
  * @}
  */
/** @defgroup TIM_Lock_level  TIM 写保护锁定等级
  * @{
  */
/** @brief 关闭锁定 */
#define TIM_LOCKLEVEL_OFF                  0x00000000U
/** @brief 锁定等级 1 */
#define TIM_LOCKLEVEL_1                    TIM_BDTR_LOCK_0
/** @brief 锁定等级 2 */
#define TIM_LOCKLEVEL_2                    TIM_BDTR_LOCK_1
/** @brief 锁定等级 3 */
#define TIM_LOCKLEVEL_3                    TIM_BDTR_LOCK
/**
  * @}
  */

/** @defgroup TIM_Break_Input_enable_disable TIM 刹车输入使能
  * @{
  */
/** @brief 使能刹车输入 BRK */
#define TIM_BREAK_ENABLE                   TIM_BDTR_BKE
/** @brief 禁用刹车输入 BRK */
#define TIM_BREAK_DISABLE                  0x00000000U
/**
  * @}
  */

/** @defgroup TIM_Break_Polarity TIM 刹车输入极性
  * @{
  */
/** @brief 刹车输入 BRK 低电平有效 */
#define TIM_BREAKPOLARITY_LOW              0x00000000U
/** @brief 刹车输入 BRK 高电平有效 */
#define TIM_BREAKPOLARITY_HIGH             TIM_BDTR_BKP
/**
  * @}
  */

/** @defgroup TIM_AOE_Bit_Set_Reset TIM 自动输出使能
  * @{
  */
/** @brief MOE 仅能由软件置位 */
#define TIM_AUTOMATICOUTPUT_DISABLE        0x00000000U
/** @brief MOE 可由软件置位，或在无有效刹车信号时于下一次更新事件自动置位 */
#define TIM_AUTOMATICOUTPUT_ENABLE         TIM_BDTR_AOE
/**
  * @}
  */

/** @defgroup TIM_Master_Mode_Selection TIM 主模式触发输出（TRGO）选择
  * @{
  */
/** @brief TIMx_EGR.UG 位作为 TRGO 输出 */
#define TIM_TRGO_RESET            0x00000000U
/** @brief TIMx_CR1.CEN 使能信号作为 TRGO 输出 */
#define TIM_TRGO_ENABLE           TIM_CR2_MMS_0
/** @brief 更新事件作为 TRGO 输出（常用于定时触发 ADC/DAC） */
#define TIM_TRGO_UPDATE           TIM_CR2_MMS_1
/** @brief 捕获/比较 1 匹配作为 TRGO 输出 */
#define TIM_TRGO_OC1              (TIM_CR2_MMS_1 | TIM_CR2_MMS_0)
/** @brief OC1REF 信号作为 TRGO 输出 */
#define TIM_TRGO_OC1REF           TIM_CR2_MMS_2
/** @brief OC2REF 信号作为 TRGO 输出 */
#define TIM_TRGO_OC2REF           (TIM_CR2_MMS_2 | TIM_CR2_MMS_0)
/** @brief OC3REF 信号作为 TRGO 输出 */
#define TIM_TRGO_OC3REF           (TIM_CR2_MMS_2 | TIM_CR2_MMS_1)
/** @brief OC4REF 信号作为 TRGO 输出 */
#define TIM_TRGO_OC4REF           (TIM_CR2_MMS_2 | TIM_CR2_MMS_1 | TIM_CR2_MMS_0)
/**
  * @}
  */

/** @defgroup TIM_Master_Slave_Mode TIM 主/从同步模式
  * @{
  */
/** @brief 使能主/从模式（延迟 TRGI 响应以与从定时器精准同步） */
#define TIM_MASTERSLAVEMODE_ENABLE         TIM_SMCR_MSM
/** @brief 禁用主/从模式（无延迟同步动作） */
#define TIM_MASTERSLAVEMODE_DISABLE        0x00000000U
/**
  * @}
  */

/** @defgroup TIM_Slave_Mode TIM 从模式
  * @{
  */
/** @brief 禁用从模式 */
#define TIM_SLAVEMODE_DISABLE                0x00000000U
/** @brief 复位模式（TRGI 上升沿复位计数器并触发更新） */
#define TIM_SLAVEMODE_RESET                  TIM_SMCR_SMS_2
/** @brief 门控模式（TRGI 高电平期间使能计数） */
#define TIM_SLAVEMODE_GATED                  (TIM_SMCR_SMS_2 | TIM_SMCR_SMS_0)
/** @brief 触发模式（TRGI 上升沿启动计数） */
#define TIM_SLAVEMODE_TRIGGER                (TIM_SMCR_SMS_2 | TIM_SMCR_SMS_1)
/** @brief 外部时钟模式 1（TRGI 上升沿驱动计数器） */
#define TIM_SLAVEMODE_EXTERNAL1              (TIM_SMCR_SMS_2 | TIM_SMCR_SMS_1 | TIM_SMCR_SMS_0)
/**
  * @}
  */

/** @defgroup TIM_Output_Compare_and_PWM_modes TIM 输出比较与 PWM 模式
  * @{
  */
/** @brief 冻结模式（仅产生比较事件，不影响输出引脚） */
#define TIM_OCMODE_TIMING                   0x00000000U
/** @brief 匹配时置有效电平 */
#define TIM_OCMODE_ACTIVE                   TIM_CCMR1_OC1M_0
/** @brief 匹配时置无效电平 */
#define TIM_OCMODE_INACTIVE                 TIM_CCMR1_OC1M_1
/** @brief 匹配时翻转输出电平 */
#define TIM_OCMODE_TOGGLE                   (TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_0)
/** @brief PWM 模式 1（向上计数时 CNT < CCRx 为有效电平，否则无效） */
#define TIM_OCMODE_PWM1                     (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1)
/** @brief PWM 模式 2（向上计数时 CNT < CCRx 为无效电平，否则有效） */
#define TIM_OCMODE_PWM2                     (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_0)
/** @brief 强制输出有效电平 */
#define TIM_OCMODE_FORCED_ACTIVE            (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_0)
/** @brief 强制输出无效电平 */
#define TIM_OCMODE_FORCED_INACTIVE          TIM_CCMR1_OC1M_2
/**
  * @}
  */

/** @defgroup TIM_Trigger_Selection TIM 触发输入源选择
  * @{
  */
/** @brief 内部触发 0（ITR0） */
#define TIM_TS_ITR0          0x00000000U
/** @brief 内部触发 1（ITR1） */
#define TIM_TS_ITR1          TIM_SMCR_TS_0
/** @brief 内部触发 2（ITR2） */
#define TIM_TS_ITR2          TIM_SMCR_TS_1
/** @brief 内部触发 3（ITR3） */
#define TIM_TS_ITR3          (TIM_SMCR_TS_0 | TIM_SMCR_TS_1)
/** @brief TI1 边沿检测器（TI1F_ED） */
#define TIM_TS_TI1F_ED       TIM_SMCR_TS_2
/** @brief 滤波后的定时器输入 1（TI1FP1） */
#define TIM_TS_TI1FP1        (TIM_SMCR_TS_0 | TIM_SMCR_TS_2)
/** @brief 滤波后的定时器输入 2（TI2FP2） */
#define TIM_TS_TI2FP2        (TIM_SMCR_TS_1 | TIM_SMCR_TS_2)
/** @brief 滤波后的外部触发输入（ETRF） */
#define TIM_TS_ETRF          (TIM_SMCR_TS_0 | TIM_SMCR_TS_1 | TIM_SMCR_TS_2)
/** @brief 未选择触发源 */
#define TIM_TS_NONE          0x0000FFFFU
/**
  * @}
  */

/** @defgroup TIM_Trigger_Polarity TIM 触发极性
  * @{
  */
/** @brief ETRx 触发源反相 */
#define TIM_TRIGGERPOLARITY_INVERTED           TIM_ETRPOLARITY_INVERTED
/** @brief ETRx 触发源不反相 */
#define TIM_TRIGGERPOLARITY_NONINVERTED        TIM_ETRPOLARITY_NONINVERTED
/** @brief TIxFPx / TI1_ED 触发源上升沿 */
#define TIM_TRIGGERPOLARITY_RISING             TIM_INPUTCHANNELPOLARITY_RISING
/** @brief TIxFPx / TI1_ED 触发源下降沿 */
#define TIM_TRIGGERPOLARITY_FALLING            TIM_INPUTCHANNELPOLARITY_FALLING
/** @brief TIxFPx / TI1_ED 触发源双边沿 */
#define TIM_TRIGGERPOLARITY_BOTHEDGE           TIM_INPUTCHANNELPOLARITY_BOTHEDGE
/**
  * @}
  */

/** @defgroup TIM_Trigger_Prescaler TIM 触发预分频
  * @{
  */
/** @brief 不分频 */
#define TIM_TRIGGERPRESCALER_DIV1             TIM_ETRPRESCALER_DIV1
/** @brief 外部 ETR 触发 2 分频 */
#define TIM_TRIGGERPRESCALER_DIV2             TIM_ETRPRESCALER_DIV2
/** @brief 外部 ETR 触发 4 分频 */
#define TIM_TRIGGERPRESCALER_DIV4             TIM_ETRPRESCALER_DIV4
/** @brief 外部 ETR 触发 8 分频 */
#define TIM_TRIGGERPRESCALER_DIV8             TIM_ETRPRESCALER_DIV8
/**
  * @}
  */

/** @defgroup TIM_TI1_Selection TIM TI1 输入选择
  * @{
  */
/** @brief TIMx_CH1 引脚直接连到 TI1 输入 */
#define TIM_TI1SELECTION_CH1               0x00000000U
/** @brief TIMx_CH1/CH2/CH3 异或后连到 TI1 输入（霍尔传感器接口常用） */
#define TIM_TI1SELECTION_XORCOMBINATION    TIM_CR2_TI1S
/**
  * @}
  */

/** @defgroup TIM_DMA_Burst_Length TIM DMA 突发传输长度
  * @{
  */
/** @brief 从 TIMx_CR1 + TIMx_DCR.DBA 起连续传输 1 个寄存器 */
#define TIM_DMABURSTLENGTH_1TRANSFER       0x00000000U
/** @brief 从基址起连续传输 2 个寄存器 */
#define TIM_DMABURSTLENGTH_2TRANSFERS      0x00000100U
/** @brief 从基址起连续传输 3 个寄存器 */
#define TIM_DMABURSTLENGTH_3TRANSFERS      0x00000200U
/** @brief 从基址起连续传输 4 个寄存器 */
#define TIM_DMABURSTLENGTH_4TRANSFERS      0x00000300U
/** @brief 从基址起连续传输 5 个寄存器 */
#define TIM_DMABURSTLENGTH_5TRANSFERS      0x00000400U
/** @brief 从基址起连续传输 6 个寄存器 */
#define TIM_DMABURSTLENGTH_6TRANSFERS      0x00000500U
/** @brief 从基址起连续传输 7 个寄存器 */
#define TIM_DMABURSTLENGTH_7TRANSFERS      0x00000600U
/** @brief 从基址起连续传输 8 个寄存器 */
#define TIM_DMABURSTLENGTH_8TRANSFERS      0x00000700U
/** @brief 从基址起连续传输 9 个寄存器 */
#define TIM_DMABURSTLENGTH_9TRANSFERS      0x00000800U
/** @brief 从基址起连续传输 10 个寄存器 */
#define TIM_DMABURSTLENGTH_10TRANSFERS     0x00000900U
/** @brief 从基址起连续传输 11 个寄存器 */
#define TIM_DMABURSTLENGTH_11TRANSFERS     0x00000A00U
/** @brief 从基址起连续传输 12 个寄存器 */
#define TIM_DMABURSTLENGTH_12TRANSFERS     0x00000B00U
/** @brief 从基址起连续传输 13 个寄存器 */
#define TIM_DMABURSTLENGTH_13TRANSFERS     0x00000C00U
/** @brief 从基址起连续传输 14 个寄存器 */
#define TIM_DMABURSTLENGTH_14TRANSFERS     0x00000D00U
/** @brief 从基址起连续传输 15 个寄存器 */
#define TIM_DMABURSTLENGTH_15TRANSFERS     0x00000E00U
/** @brief 从基址起连续传输 16 个寄存器 */
#define TIM_DMABURSTLENGTH_16TRANSFERS     0x00000F00U
/** @brief 从基址起连续传输 17 个寄存器 */
#define TIM_DMABURSTLENGTH_17TRANSFERS     0x00001000U
/** @brief 从基址起连续传输 18 个寄存器 */
#define TIM_DMABURSTLENGTH_18TRANSFERS     0x00001100U
/**
  * @}
  */

/** @defgroup DMA_Handle_index TIM DMA 句柄数组索引
  * @{
  */
/** @brief 更新事件 DMA 句柄索引 */
#define TIM_DMA_ID_UPDATE                ((uint16_t) 0x0000)
/** @brief 捕获/比较 1 DMA 句柄索引 */
#define TIM_DMA_ID_CC1                   ((uint16_t) 0x0001)
/** @brief 捕获/比较 2 DMA 句柄索引 */
#define TIM_DMA_ID_CC2                   ((uint16_t) 0x0002)
/** @brief 捕获/比较 3 DMA 句柄索引 */
#define TIM_DMA_ID_CC3                   ((uint16_t) 0x0003)
/** @brief 捕获/比较 4 DMA 句柄索引 */
#define TIM_DMA_ID_CC4                   ((uint16_t) 0x0004)
/** @brief 换相事件 DMA 句柄索引 */
#define TIM_DMA_ID_COMMUTATION           ((uint16_t) 0x0005)
/** @brief 触发事件 DMA 句柄索引 */
#define TIM_DMA_ID_TRIGGER               ((uint16_t) 0x0006)
/**
  * @}
  */

/** @defgroup Channel_CC_State TIM 捕获/比较通道状态
  * @{
  */
/** @brief 主通道已使能 */
#define TIM_CCx_ENABLE                   0x00000001U
/** @brief 主通道已禁用 */
#define TIM_CCx_DISABLE                  0x00000000U
/** @brief 互补输出通道已使能 */
#define TIM_CCxN_ENABLE                  0x00000004U
/** @brief 互补输出通道已禁用 */
#define TIM_CCxN_DISABLE                 0x00000000U
/**
  * @}
  */

/**
  * @}
  */
/* 导出常量结束 -------------------------------------------------*/

/* 导出宏 -----------------------------------------------------------*/
/** @defgroup TIM_Exported_Macros TIM 导出宏
  * @{
  */

/** @brief  复位 TIM 句柄状态。
  * @param  __HANDLE__ TIM 句柄。
  * @retval None
  */
#if (USE_HAL_TIM_REGISTER_CALLBACKS == 1)
#define __HAL_TIM_RESET_HANDLE_STATE(__HANDLE__) do {                                                               \
                                                      (__HANDLE__)->State            = HAL_TIM_STATE_RESET;         \
                                                      (__HANDLE__)->ChannelState[0]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelState[1]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelState[2]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelState[3]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[0] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[1] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[2] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[3] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->DMABurstState    = HAL_DMA_BURST_STATE_RESET;   \
                                                      (__HANDLE__)->Base_MspInitCallback         = NULL;            \
                                                      (__HANDLE__)->Base_MspDeInitCallback       = NULL;            \
                                                      (__HANDLE__)->IC_MspInitCallback           = NULL;            \
                                                      (__HANDLE__)->IC_MspDeInitCallback         = NULL;            \
                                                      (__HANDLE__)->OC_MspInitCallback           = NULL;            \
                                                      (__HANDLE__)->OC_MspDeInitCallback         = NULL;            \
                                                      (__HANDLE__)->PWM_MspInitCallback          = NULL;            \
                                                      (__HANDLE__)->PWM_MspDeInitCallback        = NULL;            \
                                                      (__HANDLE__)->OnePulse_MspInitCallback     = NULL;            \
                                                      (__HANDLE__)->OnePulse_MspDeInitCallback   = NULL;            \
                                                      (__HANDLE__)->Encoder_MspInitCallback      = NULL;            \
                                                      (__HANDLE__)->Encoder_MspDeInitCallback    = NULL;            \
                                                      (__HANDLE__)->HallSensor_MspInitCallback   = NULL;            \
                                                      (__HANDLE__)->HallSensor_MspDeInitCallback = NULL;            \
                                                     } while(0)
#else
#define __HAL_TIM_RESET_HANDLE_STATE(__HANDLE__) do {                                                               \
                                                      (__HANDLE__)->State            = HAL_TIM_STATE_RESET;         \
                                                      (__HANDLE__)->ChannelState[0]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelState[1]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelState[2]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelState[3]  = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[0] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[1] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[2] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->ChannelNState[3] = HAL_TIM_CHANNEL_STATE_RESET; \
                                                      (__HANDLE__)->DMABurstState    = HAL_DMA_BURST_STATE_RESET;   \
                                                     } while(0)
#endif /* USE_HAL_TIM_REGISTER_CALLBACKS */

/**
  * @brief  使能 TIM 外设计数器（置位 CR1.CEN）。
  * @param  __HANDLE__ TIM 句柄
  * @retval None
  */
#define __HAL_TIM_ENABLE(__HANDLE__)                 ((__HANDLE__)->Instance->CR1|=(TIM_CR1_CEN))

/**
  * @brief  使能高级定时器（TIM1/TIM8）主输出 MOE（置位 BDTR.MOE）。
  * @param  __HANDLE__ TIM 句柄
  * @retval None
  * @note   HAL_TIM_PWM_Start() 已自动开启；直接操作寄存器输出 PWM 时切勿遗漏。
  */
#define __HAL_TIM_MOE_ENABLE(__HANDLE__)             ((__HANDLE__)->Instance->BDTR|=(TIM_BDTR_MOE))

/**
  * @brief  禁用 TIM 外设计数器（仅在所有 CCx/CCxN 通道均关闭时生效）。
  * @param  __HANDLE__ TIM 句柄
  * @retval None
  */
#define __HAL_TIM_DISABLE(__HANDLE__) \
  do { \
    if (((__HANDLE__)->Instance->CCER & TIM_CCER_CCxE_MASK) == 0UL) \
    { \
      if(((__HANDLE__)->Instance->CCER & TIM_CCER_CCxNE_MASK) == 0UL) \
      { \
        (__HANDLE__)->Instance->CR1 &= ~(TIM_CR1_CEN); \
      } \
    } \
  } while(0)

/**
  * @brief  禁用 TIM 主输出 MOE。
  * @param  __HANDLE__ TIM 句柄
  * @retval None
  * @note   仅在所有 CCx 与 CCxN 通道都已禁用时才会清零 MOE。
  */
#define __HAL_TIM_MOE_DISABLE(__HANDLE__) \
  do { \
    if (((__HANDLE__)->Instance->CCER & TIM_CCER_CCxE_MASK) == 0UL) \
    { \
      if(((__HANDLE__)->Instance->CCER & TIM_CCER_CCxNE_MASK) == 0UL) \
      { \
        (__HANDLE__)->Instance->BDTR &= ~(TIM_BDTR_MOE); \
      } \
    } \
  } while(0)

/**
  * @brief  无条件强制禁用 TIM 主输出 MOE。
  * @param  __HANDLE__ TIM 句柄
  * @retval None
  */
#define __HAL_TIM_MOE_DISABLE_UNCONDITIONALLY(__HANDLE__)  (__HANDLE__)->Instance->BDTR &= ~(TIM_BDTR_MOE)

/** @brief  使能指定的 TIM 中断。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __INTERRUPT__ 待使能的 TIM 中断源：
  *            @arg TIM_IT_UPDATE: 更新中断
  *            @arg TIM_IT_CC1:    捕获/比较 1 中断
  *            @arg TIM_IT_CC2:    捕获/比较 2 中断
  *            @arg TIM_IT_CC3:    捕获/比较 3 中断
  *            @arg TIM_IT_CC4:    捕获/比较 4 中断
  *            @arg TIM_IT_COM:    换相中断
  *            @arg TIM_IT_TRIGGER: 触发中断
  *            @arg TIM_IT_BREAK:  刹车中断
  * @retval None
  */
#define __HAL_TIM_ENABLE_IT(__HANDLE__, __INTERRUPT__)    ((__HANDLE__)->Instance->DIER |= (__INTERRUPT__))

/** @brief  禁用指定的 TIM 中断。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __INTERRUPT__ 待禁用的 TIM 中断源：
  *            @arg TIM_IT_UPDATE: 更新中断
  *            @arg TIM_IT_CC1:    捕获/比较 1 中断
  *            @arg TIM_IT_CC2:    捕获/比较 2 中断
  *            @arg TIM_IT_CC3:    捕获/比较 3 中断
  *            @arg TIM_IT_CC4:    捕获/比较 4 中断
  *            @arg TIM_IT_COM:    换相中断
  *            @arg TIM_IT_TRIGGER: 触发中断
  *            @arg TIM_IT_BREAK:  刹车中断
  * @retval None
  */
#define __HAL_TIM_DISABLE_IT(__HANDLE__, __INTERRUPT__)   ((__HANDLE__)->Instance->DIER &= ~(__INTERRUPT__))

/** @brief  使能指定的 TIM DMA 请求。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __DMA__ 待使能的 DMA 请求源：
  *            @arg TIM_DMA_UPDATE:  更新事件 DMA 请求
  *            @arg TIM_DMA_CC1:     捕获/比较 1 DMA 请求
  *            @arg TIM_DMA_CC2:     捕获/比较 2 DMA 请求
  *            @arg TIM_DMA_CC3:     捕获/比较 3 DMA 请求
  *            @arg TIM_DMA_CC4:     捕获/比较 4 DMA 请求
  *            @arg TIM_DMA_COM:     换相事件 DMA 请求
  *            @arg TIM_DMA_TRIGGER: 触发事件 DMA 请求
  * @retval None
  */
#define __HAL_TIM_ENABLE_DMA(__HANDLE__, __DMA__)         ((__HANDLE__)->Instance->DIER |= (__DMA__))

/** @brief  禁用指定的 TIM DMA 请求。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __DMA__ 待禁用的 DMA 请求源：
  *            @arg TIM_DMA_UPDATE:  更新事件 DMA 请求
  *            @arg TIM_DMA_CC1:     捕获/比较 1 DMA 请求
  *            @arg TIM_DMA_CC2:     捕获/比较 2 DMA 请求
  *            @arg TIM_DMA_CC3:     捕获/比较 3 DMA 请求
  *            @arg TIM_DMA_CC4:     捕获/比较 4 DMA 请求
  *            @arg TIM_DMA_COM:     换相事件 DMA 请求
  *            @arg TIM_DMA_TRIGGER: 触发事件 DMA 请求
  * @retval None
  */
#define __HAL_TIM_DISABLE_DMA(__HANDLE__, __DMA__)        ((__HANDLE__)->Instance->DIER &= ~(__DMA__))

/** @brief  检查指定的 TIM 标志位是否置位。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __FLAG__ 待查询的 TIM 标志位（TIM_FLAG_*）。
  * @retval 标志位状态（TRUE 或 FALSE）。
  */
#define __HAL_TIM_GET_FLAG(__HANDLE__, __FLAG__)          (((__HANDLE__)->Instance->SR &(__FLAG__)) == (__FLAG__))

/** @brief  清除指定的 TIM 标志位。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __FLAG__ 待清除的 TIM 标志位（TIM_FLAG_*）。
  * @retval None
  */
#define __HAL_TIM_CLEAR_FLAG(__HANDLE__, __FLAG__)        ((__HANDLE__)->Instance->SR = ~(__FLAG__))

/**
  * @brief  检查指定的 TIM 中断源是否已使能。
  * @param  __HANDLE__ TIM 句柄
  * @param  __INTERRUPT__ 待检查的 TIM 中断源（TIM_IT_*）。
  * @retval 中断使能状态（SET 或 RESET）。
  */
#define __HAL_TIM_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) ((((__HANDLE__)->Instance->DIER & (__INTERRUPT__)) \
                                                             == (__INTERRUPT__)) ? SET : RESET)

/** @brief 清除 TIM 中断挂起位。
  * @param  __HANDLE__ TIM 句柄
  * @param  __INTERRUPT__ 待清除的中断挂起位（TIM_IT_*）。
  * @retval None
  */
#define __HAL_TIM_CLEAR_IT(__HANDLE__, __INTERRUPT__)      ((__HANDLE__)->Instance->SR = ~(__INTERRUPT__))

/**
  * @brief  判断 TIM 计数器当前是否处于向下计数状态。
  * @param  __HANDLE__ TIM 句柄。
  * @retval False（向上计数）或 True（向下计数）
  * @note   在中心对齐模式或正交编码器模式下尤其有用。
  */
#define __HAL_TIM_IS_TIM_COUNTING_DOWN(__HANDLE__)    (((__HANDLE__)->Instance->CR1 &(TIM_CR1_DIR)) == (TIM_CR1_DIR))

/**
  * @brief  运行时设置 TIM 预分频系数（PSC）。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __PRESC__ 新的预分频值。
  * @retval None
  */
#define __HAL_TIM_SET_PRESCALER(__HANDLE__, __PRESC__)       ((__HANDLE__)->Instance->PSC = (__PRESC__))

/**
  * @brief  运行时设置 TIM 计数器当前值（CNT）。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __COUNTER__ 新的计数值。
  * @retval None
  */
#define __HAL_TIM_SET_COUNTER(__HANDLE__, __COUNTER__)  ((__HANDLE__)->Instance->CNT = (__COUNTER__))

/**
  * @brief  运行时读取 TIM 计数器当前值（CNT）。
  * @param  __HANDLE__ TIM 句柄。
  * @retval TIMx_CNT 值（TIM2/TIM5 为 32 位，其余为 16 位）
  */
#define __HAL_TIM_GET_COUNTER(__HANDLE__)  ((__HANDLE__)->Instance->CNT)

/**
  * @brief  运行时设置 TIM 自动重装载值（ARR），无需重新调用 Init 函数。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __AUTORELOAD__ 新的 ARR 值。
  * @retval None
  */
#define __HAL_TIM_SET_AUTORELOAD(__HANDLE__, __AUTORELOAD__) \
  do{                                                    \
    (__HANDLE__)->Instance->ARR = (__AUTORELOAD__);  \
    (__HANDLE__)->Init.Period = (__AUTORELOAD__);    \
  } while(0)

/**
  * @brief  运行时读取 TIM 自动重装载值（ARR）。
  * @param  __HANDLE__ TIM 句柄。
  * @retval TIMx_ARR 值（TIM2/TIM5 为 32 位，其余为 16 位）
  */
#define __HAL_TIM_GET_AUTORELOAD(__HANDLE__)  ((__HANDLE__)->Instance->ARR)

/**
  * @brief  运行时设置 TIM 时钟分频因子（CKD）。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CKD__ 时钟分频值（TIM_CLOCKDIVISION_DIV1/DIV2/DIV4）。
  * @retval None
  */
#define __HAL_TIM_SET_CLOCKDIVISION(__HANDLE__, __CKD__) \
  do{                                                   \
    (__HANDLE__)->Instance->CR1 &= (~TIM_CR1_CKD);  \
    (__HANDLE__)->Instance->CR1 |= (__CKD__);       \
    (__HANDLE__)->Init.ClockDivision = (__CKD__);   \
  } while(0)

/**
  * @brief  运行时读取 TIM 时钟分频因子（CKD）。
  * @param  __HANDLE__ TIM 句柄。
  * @retval TIM_CLOCKDIVISION_DIV1 / DIV2 / DIV4
  */
#define __HAL_TIM_GET_CLOCKDIVISION(__HANDLE__)  ((__HANDLE__)->Instance->CR1 & TIM_CR1_CKD)

/**
  * @brief  运行时设置指定通道的输入捕获预分频系数。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @param  __ICPSC__ 输入捕获预分频值（TIM_ICPSC_DIV1/DIV2/DIV4/DIV8）。
  * @retval None
  */
#define __HAL_TIM_SET_ICPRESCALER(__HANDLE__, __CHANNEL__, __ICPSC__) \
  do{                                                    \
    TIM_RESET_ICPRESCALERVALUE((__HANDLE__), (__CHANNEL__));  \
    TIM_SET_ICPRESCALERVALUE((__HANDLE__), (__CHANNEL__), (__ICPSC__)); \
  } while(0)

/**
  * @brief  运行时读取指定通道的输入捕获预分频系数。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @retval 输入捕获预分频值（TIM_ICPSC_DIV1/DIV2/DIV4/DIV8）
  */
#define __HAL_TIM_GET_ICPRESCALER(__HANDLE__, __CHANNEL__)  \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCMR1 & TIM_CCMR1_IC1PSC) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? (((__HANDLE__)->Instance->CCMR1 & TIM_CCMR1_IC2PSC) >> 8U) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCMR2 & TIM_CCMR2_IC3PSC) :\
   (((__HANDLE__)->Instance->CCMR2 & TIM_CCMR2_IC4PSC)) >> 8U)

/**
  * @brief  运行时设置捕获/比较寄存器（CCRx）值，常用于动态调节 PWM 占空比。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @param  __COMPARE__ 新的比较值。
  * @retval None
  */
#define __HAL_TIM_SET_COMPARE(__HANDLE__, __CHANNEL__, __COMPARE__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCR1 = (__COMPARE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCR2 = (__COMPARE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCR3 = (__COMPARE__)) :\
   ((__HANDLE__)->Instance->CCR4 = (__COMPARE__)))

/**
  * @brief  运行时读取捕获/比较寄存器（CCRx）值。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @retval TIMx_CCRy 值（TIM2/TIM5 为 32 位，其余为 16 位）
  */
#define __HAL_TIM_GET_COMPARE(__HANDLE__, __CHANNEL__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCR1) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCR2) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCR3) :\
   ((__HANDLE__)->Instance->CCR4))

/**
  * @brief  使能指定通道的输出比较预装载（CCRx 缓冲）。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @retval None
  */
#define __HAL_TIM_ENABLE_OCxPRELOAD(__HANDLE__, __CHANNEL__)    \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCMR1 |= TIM_CCMR1_OC1PE) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCMR1 |= TIM_CCMR1_OC2PE) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCMR2 |= TIM_CCMR2_OC3PE) :\
   ((__HANDLE__)->Instance->CCMR2 |= TIM_CCMR2_OC4PE))

/**
  * @brief  禁用指定通道的输出比较预装载（CCRx 缓冲）。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @retval None
  */
#define __HAL_TIM_DISABLE_OCxPRELOAD(__HANDLE__, __CHANNEL__)    \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCMR1 &= ~TIM_CCMR1_OC1PE) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCMR1 &= ~TIM_CCMR1_OC2PE) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCMR2 &= ~TIM_CCMR2_OC3PE) :\
   ((__HANDLE__)->Instance->CCMR2 &= ~TIM_CCMR2_OC4PE))

/**
  * @brief  使能指定通道的快速输出模式（仅 PWM1/PWM2 模式有效）。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @note   开启后触发输入有效边沿可将激活 CCx 输出的延时缩短至 3 个时钟周期。
  * @retval None
  */
#define __HAL_TIM_ENABLE_OCxFAST(__HANDLE__, __CHANNEL__)    \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCMR1 |= TIM_CCMR1_OC1FE) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCMR1 |= TIM_CCMR1_OC2FE) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCMR2 |= TIM_CCMR2_OC3FE) :\
   ((__HANDLE__)->Instance->CCMR2 |= TIM_CCMR2_OC4FE))

/**
  * @brief  禁用指定通道的快速输出模式。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @retval None
  */
#define __HAL_TIM_DISABLE_OCxFAST(__HANDLE__, __CHANNEL__)    \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCMR1 &= ~TIM_CCMR1_OC1FE) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCMR1 &= ~TIM_CCMR1_OC2FE) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCMR2 &= ~TIM_CCMR2_OC3FE) :\
   ((__HANDLE__)->Instance->CCMR2 &= ~TIM_CCMR2_OC4FE))

/**
  * @brief  置位 CR1.URS（仅计数器上溢/下溢产生更新中断或 DMA 请求）。
  * @param  __HANDLE__ TIM 句柄。
  * @retval None
  */
#define __HAL_TIM_URS_ENABLE(__HANDLE__)  ((__HANDLE__)->Instance->CR1|= TIM_CR1_URS)

/**
  * @brief  清零 CR1.URS（溢出、软件 UG 置位或从模式更新均可产生更新中断/DMA 请求）。
  * @param  __HANDLE__ TIM 句柄。
  * @retval None
  */
#define __HAL_TIM_URS_DISABLE(__HANDLE__)  ((__HANDLE__)->Instance->CR1&=~TIM_CR1_URS)

/**
  * @brief  运行时设置指定输入捕获通道的触发极性。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CHANNEL__ TIM 通道（TIM_CHANNEL_1 ~ TIM_CHANNEL_4）。
  * @param  __POLARITY__ 极性（TIM_INPUTCHANNELPOLARITY_RISING/FALLING/BOTHEDGE）。
  * @retval None
  */
#define __HAL_TIM_SET_CAPTUREPOLARITY(__HANDLE__, __CHANNEL__, __POLARITY__)    \
  do{                                                                     \
    TIM_RESET_CAPTUREPOLARITY((__HANDLE__), (__CHANNEL__));               \
    TIM_SET_CAPTUREPOLARITY((__HANDLE__), (__CHANNEL__), (__POLARITY__)); \
  }while(0)

/** @brief  选择捕获/比较 DMA 请求触发源。
  * @param  __HANDLE__ TIM 句柄。
  * @param  __CCDMA__ DMA 请求源（TIM_CCDMAREQUEST_CC 或 TIM_CCDMAREQUEST_UPDATE）。
  * @retval None
  */
#define __HAL_TIM_SELECT_CCDMAREQUEST(__HANDLE__, __CCDMA__)    \
  MODIFY_REG((__HANDLE__)->Instance->CR2, TIM_CR2_CCDS, (__CCDMA__))

/**
  * @}
  */
/* 导出宏结束 ----------------------------------------------------*/

/* 私有常量 ---------------------------------------------------------*/
/** @defgroup TIM_Private_Constants TIM 私有常量
  * @{
  */
/* 仅在所有 CCx 与 CCxN 通道均已关闭时才会停止定时器计数器 */
#define TIM_CCER_CCxE_MASK  ((uint32_t)(TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC3E | TIM_CCER_CC4E))
#define TIM_CCER_CCxNE_MASK ((uint32_t)(TIM_CCER_CC1NE | TIM_CCER_CC2NE | TIM_CCER_CC3NE))
/**
  * @}
  */
/* 私有常量结束 --------------------------------------------------*/

/* 私有宏 ------------------------------------------------------------*/
/** @defgroup TIM_Private_Macros TIM 私有宏
  * @{
  */
#define IS_TIM_CLEARINPUT_SOURCE(__MODE__)  (((__MODE__) == TIM_CLEARINPUTSOURCE_NONE)      || \
                                             ((__MODE__) == TIM_CLEARINPUTSOURCE_ETR))

#define IS_TIM_DMA_BASE(__BASE__) (((__BASE__) == TIM_DMABASE_CR1)   || \
                                   ((__BASE__) == TIM_DMABASE_CR2)   || \
                                   ((__BASE__) == TIM_DMABASE_SMCR)  || \
                                   ((__BASE__) == TIM_DMABASE_DIER)  || \
                                   ((__BASE__) == TIM_DMABASE_SR)    || \
                                   ((__BASE__) == TIM_DMABASE_EGR)   || \
                                   ((__BASE__) == TIM_DMABASE_CCMR1) || \
                                   ((__BASE__) == TIM_DMABASE_CCMR2) || \
                                   ((__BASE__) == TIM_DMABASE_CCER)  || \
                                   ((__BASE__) == TIM_DMABASE_CNT)   || \
                                   ((__BASE__) == TIM_DMABASE_PSC)   || \
                                   ((__BASE__) == TIM_DMABASE_ARR)   || \
                                   ((__BASE__) == TIM_DMABASE_RCR)   || \
                                   ((__BASE__) == TIM_DMABASE_CCR1)  || \
                                   ((__BASE__) == TIM_DMABASE_CCR2)  || \
                                   ((__BASE__) == TIM_DMABASE_CCR3)  || \
                                   ((__BASE__) == TIM_DMABASE_CCR4)  || \
                                   ((__BASE__) == TIM_DMABASE_BDTR))

#define IS_TIM_EVENT_SOURCE(__SOURCE__) ((((__SOURCE__) & 0xFFFFFF00U) == 0x00000000U) && ((__SOURCE__) != 0x00000000U))

#define IS_TIM_COUNTER_MODE(__MODE__)      (((__MODE__) == TIM_COUNTERMODE_UP)              || \
                                            ((__MODE__) == TIM_COUNTERMODE_DOWN)            || \
                                            ((__MODE__) == TIM_COUNTERMODE_CENTERALIGNED1)  || \
                                            ((__MODE__) == TIM_COUNTERMODE_CENTERALIGNED2)  || \
                                            ((__MODE__) == TIM_COUNTERMODE_CENTERALIGNED3))

#define IS_TIM_CLOCKDIVISION_DIV(__DIV__)  (((__DIV__) == TIM_CLOCKDIVISION_DIV1) || \
                                            ((__DIV__) == TIM_CLOCKDIVISION_DIV2) || \
                                            ((__DIV__) == TIM_CLOCKDIVISION_DIV4))

#define IS_TIM_AUTORELOAD_PRELOAD(PRELOAD) (((PRELOAD) == TIM_AUTORELOAD_PRELOAD_DISABLE) || \
                                            ((PRELOAD) == TIM_AUTORELOAD_PRELOAD_ENABLE))

#define IS_TIM_FAST_STATE(__STATE__)       (((__STATE__) == TIM_OCFAST_DISABLE) || \
                                            ((__STATE__) == TIM_OCFAST_ENABLE))

#define IS_TIM_OC_POLARITY(__POLARITY__)   (((__POLARITY__) == TIM_OCPOLARITY_HIGH) || \
                                            ((__POLARITY__) == TIM_OCPOLARITY_LOW))

#define IS_TIM_OCN_POLARITY(__POLARITY__)  (((__POLARITY__) == TIM_OCNPOLARITY_HIGH) || \
                                            ((__POLARITY__) == TIM_OCNPOLARITY_LOW))

#define IS_TIM_OCIDLE_STATE(__STATE__)     (((__STATE__) == TIM_OCIDLESTATE_SET) || \
                                            ((__STATE__) == TIM_OCIDLESTATE_RESET))

#define IS_TIM_OCNIDLE_STATE(__STATE__)    (((__STATE__) == TIM_OCNIDLESTATE_SET) || \
                                            ((__STATE__) == TIM_OCNIDLESTATE_RESET))

#define IS_TIM_ENCODERINPUT_POLARITY(__POLARITY__)   (((__POLARITY__) == TIM_ENCODERINPUTPOLARITY_RISING)   || \
                                                      ((__POLARITY__) == TIM_ENCODERINPUTPOLARITY_FALLING))

#define IS_TIM_IC_POLARITY(__POLARITY__)   (((__POLARITY__) == TIM_ICPOLARITY_RISING)   || \
                                            ((__POLARITY__) == TIM_ICPOLARITY_FALLING)  || \
                                            ((__POLARITY__) == TIM_ICPOLARITY_BOTHEDGE))

#define IS_TIM_IC_SELECTION(__SELECTION__) (((__SELECTION__) == TIM_ICSELECTION_DIRECTTI) || \
                                            ((__SELECTION__) == TIM_ICSELECTION_INDIRECTTI) || \
                                            ((__SELECTION__) == TIM_ICSELECTION_TRC))

#define IS_TIM_IC_PRESCALER(__PRESCALER__) (((__PRESCALER__) == TIM_ICPSC_DIV1) || \
                                            ((__PRESCALER__) == TIM_ICPSC_DIV2) || \
                                            ((__PRESCALER__) == TIM_ICPSC_DIV4) || \
                                            ((__PRESCALER__) == TIM_ICPSC_DIV8))

#define IS_TIM_OPM_MODE(__MODE__)          (((__MODE__) == TIM_OPMODE_SINGLE) || \
                                            ((__MODE__) == TIM_OPMODE_REPETITIVE))

#define IS_TIM_ENCODER_MODE(__MODE__)      (((__MODE__) == TIM_ENCODERMODE_TI1) || \
                                            ((__MODE__) == TIM_ENCODERMODE_TI2) || \
                                            ((__MODE__) == TIM_ENCODERMODE_TI12))

#define IS_TIM_DMA_SOURCE(__SOURCE__) ((((__SOURCE__) & 0xFFFF80FFU) == 0x00000000U) && ((__SOURCE__) != 0x00000000U))

#define IS_TIM_CHANNELS(__CHANNEL__)       (((__CHANNEL__) == TIM_CHANNEL_1) || \
                                            ((__CHANNEL__) == TIM_CHANNEL_2) || \
                                            ((__CHANNEL__) == TIM_CHANNEL_3) || \
                                            ((__CHANNEL__) == TIM_CHANNEL_4) || \
                                            ((__CHANNEL__) == TIM_CHANNEL_ALL))

#define IS_TIM_OPM_CHANNELS(__CHANNEL__)   (((__CHANNEL__) == TIM_CHANNEL_1) || \
                                            ((__CHANNEL__) == TIM_CHANNEL_2))

#define IS_TIM_PERIOD(__HANDLE__, __PERIOD__) ((IS_TIM_32B_COUNTER_INSTANCE(((__HANDLE__)->Instance)) == 0U) ? \
                                               (((__PERIOD__) > 0U) && ((__PERIOD__) <= 0x0000FFFFU)) :        \
                                               ((__PERIOD__) > 0U))

#define IS_TIM_COMPLEMENTARY_CHANNELS(__CHANNEL__) (((__CHANNEL__) == TIM_CHANNEL_1) || \
                                                    ((__CHANNEL__) == TIM_CHANNEL_2) || \
                                                    ((__CHANNEL__) == TIM_CHANNEL_3))

#define IS_TIM_CLOCKSOURCE(__CLOCK__) (((__CLOCK__) == TIM_CLOCKSOURCE_INTERNAL) || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_ETRMODE1) || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_ETRMODE2) || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_TI1ED)    || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_TI1)      || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_TI2)      || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_ITR0)     || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_ITR1)     || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_ITR2)     || \
                                       ((__CLOCK__) == TIM_CLOCKSOURCE_ITR3))

#define IS_TIM_CLOCKPOLARITY(__POLARITY__) (((__POLARITY__) == TIM_CLOCKPOLARITY_INVERTED)    || \
                                            ((__POLARITY__) == TIM_CLOCKPOLARITY_NONINVERTED) || \
                                            ((__POLARITY__) == TIM_CLOCKPOLARITY_RISING)      || \
                                            ((__POLARITY__) == TIM_CLOCKPOLARITY_FALLING)     || \
                                            ((__POLARITY__) == TIM_CLOCKPOLARITY_BOTHEDGE))

#define IS_TIM_CLOCKPRESCALER(__PRESCALER__) (((__PRESCALER__) == TIM_CLOCKPRESCALER_DIV1) || \
                                              ((__PRESCALER__) == TIM_CLOCKPRESCALER_DIV2) || \
                                              ((__PRESCALER__) == TIM_CLOCKPRESCALER_DIV4) || \
                                              ((__PRESCALER__) == TIM_CLOCKPRESCALER_DIV8))

#define IS_TIM_CLOCKFILTER(__ICFILTER__)      ((__ICFILTER__) <= 0xFU)

#define IS_TIM_CLEARINPUT_POLARITY(__POLARITY__) (((__POLARITY__) == TIM_CLEARINPUTPOLARITY_INVERTED) || \
                                                  ((__POLARITY__) == TIM_CLEARINPUTPOLARITY_NONINVERTED))

#define IS_TIM_CLEARINPUT_PRESCALER(__PRESCALER__) (((__PRESCALER__) == TIM_CLEARINPUTPRESCALER_DIV1) || \
                                                    ((__PRESCALER__) == TIM_CLEARINPUTPRESCALER_DIV2) || \
                                                    ((__PRESCALER__) == TIM_CLEARINPUTPRESCALER_DIV4) || \
                                                    ((__PRESCALER__) == TIM_CLEARINPUTPRESCALER_DIV8))

#define IS_TIM_CLEARINPUT_FILTER(__ICFILTER__) ((__ICFILTER__) <= 0xFU)

#define IS_TIM_OSSR_STATE(__STATE__)       (((__STATE__) == TIM_OSSR_ENABLE) || \
                                            ((__STATE__) == TIM_OSSR_DISABLE))

#define IS_TIM_OSSI_STATE(__STATE__)       (((__STATE__) == TIM_OSSI_ENABLE) || \
                                            ((__STATE__) == TIM_OSSI_DISABLE))

#define IS_TIM_LOCK_LEVEL(__LEVEL__)       (((__LEVEL__) == TIM_LOCKLEVEL_OFF) || \
                                            ((__LEVEL__) == TIM_LOCKLEVEL_1)   || \
                                            ((__LEVEL__) == TIM_LOCKLEVEL_2)   || \
                                            ((__LEVEL__) == TIM_LOCKLEVEL_3))

#define IS_TIM_BREAK_FILTER(__BRKFILTER__) ((__BRKFILTER__) <= 0xFUL)

#define IS_TIM_BREAK_STATE(__STATE__)      (((__STATE__) == TIM_BREAK_ENABLE) || \
                                            ((__STATE__) == TIM_BREAK_DISABLE))

#define IS_TIM_BREAK_POLARITY(__POLARITY__) (((__POLARITY__) == TIM_BREAKPOLARITY_LOW) || \
                                             ((__POLARITY__) == TIM_BREAKPOLARITY_HIGH))

#define IS_TIM_AUTOMATIC_OUTPUT_STATE(__STATE__) (((__STATE__) == TIM_AUTOMATICOUTPUT_ENABLE) || \
                                                  ((__STATE__) == TIM_AUTOMATICOUTPUT_DISABLE))

#define IS_TIM_TRGO_SOURCE(__SOURCE__) (((__SOURCE__) == TIM_TRGO_RESET)  || \
                                        ((__SOURCE__) == TIM_TRGO_ENABLE) || \
                                        ((__SOURCE__) == TIM_TRGO_UPDATE) || \
                                        ((__SOURCE__) == TIM_TRGO_OC1)    || \
                                        ((__SOURCE__) == TIM_TRGO_OC1REF) || \
                                        ((__SOURCE__) == TIM_TRGO_OC2REF) || \
                                        ((__SOURCE__) == TIM_TRGO_OC3REF) || \
                                        ((__SOURCE__) == TIM_TRGO_OC4REF))

#define IS_TIM_MSM_STATE(__STATE__)      (((__STATE__) == TIM_MASTERSLAVEMODE_ENABLE) || \
                                          ((__STATE__) == TIM_MASTERSLAVEMODE_DISABLE))

#define IS_TIM_SLAVE_MODE(__MODE__) (((__MODE__) == TIM_SLAVEMODE_DISABLE)   || \
                                     ((__MODE__) == TIM_SLAVEMODE_RESET)     || \
                                     ((__MODE__) == TIM_SLAVEMODE_GATED)     || \
                                     ((__MODE__) == TIM_SLAVEMODE_TRIGGER)   || \
                                     ((__MODE__) == TIM_SLAVEMODE_EXTERNAL1))

#define IS_TIM_PWM_MODE(__MODE__) (((__MODE__) == TIM_OCMODE_PWM1)               || \
                                   ((__MODE__) == TIM_OCMODE_PWM2))

#define IS_TIM_OC_MODE(__MODE__)  (((__MODE__) == TIM_OCMODE_TIMING)             || \
                                   ((__MODE__) == TIM_OCMODE_ACTIVE)             || \
                                   ((__MODE__) == TIM_OCMODE_INACTIVE)           || \
                                   ((__MODE__) == TIM_OCMODE_TOGGLE)             || \
                                   ((__MODE__) == TIM_OCMODE_FORCED_ACTIVE)      || \
                                   ((__MODE__) == TIM_OCMODE_FORCED_INACTIVE))

#define IS_TIM_TRIGGER_SELECTION(__SELECTION__) (((__SELECTION__) == TIM_TS_ITR0)    || \
                                                 ((__SELECTION__) == TIM_TS_ITR1)    || \
                                                 ((__SELECTION__) == TIM_TS_ITR2)    || \
                                                 ((__SELECTION__) == TIM_TS_ITR3)    || \
                                                 ((__SELECTION__) == TIM_TS_TI1F_ED) || \
                                                 ((__SELECTION__) == TIM_TS_TI1FP1)  || \
                                                 ((__SELECTION__) == TIM_TS_TI2FP2)  || \
                                                 ((__SELECTION__) == TIM_TS_ETRF))

#define IS_TIM_INTERNAL_TRIGGEREVENT_SELECTION(__SELECTION__) (((__SELECTION__) == TIM_TS_ITR0) || \
                                                               ((__SELECTION__) == TIM_TS_ITR1) || \
                                                               ((__SELECTION__) == TIM_TS_ITR2) || \
                                                               ((__SELECTION__) == TIM_TS_ITR3) || \
                                                               ((__SELECTION__) == TIM_TS_NONE))

#define IS_TIM_TRIGGERPOLARITY(__POLARITY__)   (((__POLARITY__) == TIM_TRIGGERPOLARITY_INVERTED   ) || \
                                                ((__POLARITY__) == TIM_TRIGGERPOLARITY_NONINVERTED) || \
                                                ((__POLARITY__) == TIM_TRIGGERPOLARITY_RISING     ) || \
                                                ((__POLARITY__) == TIM_TRIGGERPOLARITY_FALLING    ) || \
                                                ((__POLARITY__) == TIM_TRIGGERPOLARITY_BOTHEDGE   ))

#define IS_TIM_TRIGGERPRESCALER(__PRESCALER__) (((__PRESCALER__) == TIM_TRIGGERPRESCALER_DIV1) || \
                                                ((__PRESCALER__) == TIM_TRIGGERPRESCALER_DIV2) || \
                                                ((__PRESCALER__) == TIM_TRIGGERPRESCALER_DIV4) || \
                                                ((__PRESCALER__) == TIM_TRIGGERPRESCALER_DIV8))

#define IS_TIM_TRIGGERFILTER(__ICFILTER__) ((__ICFILTER__) <= 0xFU)

#define IS_TIM_TI1SELECTION(__TI1SELECTION__)  (((__TI1SELECTION__) == TIM_TI1SELECTION_CH1) || \
                                                ((__TI1SELECTION__) == TIM_TI1SELECTION_XORCOMBINATION))

#define IS_TIM_DMA_LENGTH(__LENGTH__)      (((__LENGTH__) == TIM_DMABURSTLENGTH_1TRANSFER)   || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_2TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_3TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_4TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_5TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_6TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_7TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_8TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_9TRANSFERS)  || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_10TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_11TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_12TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_13TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_14TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_15TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_16TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_17TRANSFERS) || \
                                            ((__LENGTH__) == TIM_DMABURSTLENGTH_18TRANSFERS))

#define IS_TIM_DMA_DATA_LENGTH(LENGTH) (((LENGTH) >= 0x1U) && ((LENGTH) < 0x10000U))

#define IS_TIM_IC_FILTER(__ICFILTER__)   ((__ICFILTER__) <= 0xFU)

#define IS_TIM_DEADTIME(__DEADTIME__)    ((__DEADTIME__) <= 0xFFU)

#define IS_TIM_SLAVEMODE_TRIGGER_ENABLED(__TRIGGER__) ((__TRIGGER__) == TIM_SLAVEMODE_TRIGGER)

#define TIM_SET_ICPRESCALERVALUE(__HANDLE__, __CHANNEL__, __ICPSC__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCMR1 |= (__ICPSC__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCMR1 |= ((__ICPSC__) << 8U)) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCMR2 |= (__ICPSC__)) :\
   ((__HANDLE__)->Instance->CCMR2 |= ((__ICPSC__) << 8U)))

#define TIM_RESET_ICPRESCALERVALUE(__HANDLE__, __CHANNEL__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCMR1 &= ~TIM_CCMR1_IC1PSC) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCMR1 &= ~TIM_CCMR1_IC2PSC) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCMR2 &= ~TIM_CCMR2_IC3PSC) :\
   ((__HANDLE__)->Instance->CCMR2 &= ~TIM_CCMR2_IC4PSC))

#define TIM_SET_CAPTUREPOLARITY(__HANDLE__, __CHANNEL__, __POLARITY__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCER |= (__POLARITY__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCER |= ((__POLARITY__) << 4U)) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCER |= ((__POLARITY__) << 8U)) :\
   ((__HANDLE__)->Instance->CCER |= (((__POLARITY__) << 12U))))

#define TIM_RESET_CAPTUREPOLARITY(__HANDLE__, __CHANNEL__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCER &= ~(TIM_CCER_CC1P | TIM_CCER_CC1NP)) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCER &= ~(TIM_CCER_CC2P | TIM_CCER_CC2NP)) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCER &= ~(TIM_CCER_CC3P | TIM_CCER_CC3NP)) :\
   ((__HANDLE__)->Instance->CCER &= ~(TIM_CCER_CC4P | TIM_CCER_CC4NP)))

#define TIM_CHANNEL_STATE_GET(__HANDLE__, __CHANNEL__)\
  (((__CHANNEL__) == TIM_CHANNEL_1) ? (__HANDLE__)->ChannelState[0] :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? (__HANDLE__)->ChannelState[1] :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? (__HANDLE__)->ChannelState[2] :\
   (__HANDLE__)->ChannelState[3])

#define TIM_CHANNEL_STATE_SET(__HANDLE__, __CHANNEL__, __CHANNEL_STATE__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->ChannelState[0] = (__CHANNEL_STATE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->ChannelState[1] = (__CHANNEL_STATE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->ChannelState[2] = (__CHANNEL_STATE__)) :\
   ((__HANDLE__)->ChannelState[3] = (__CHANNEL_STATE__)))

#define TIM_CHANNEL_STATE_SET_ALL(__HANDLE__,  __CHANNEL_STATE__)\
  do {\
    (__HANDLE__)->ChannelState[0]  = (__CHANNEL_STATE__);\
    (__HANDLE__)->ChannelState[1]  = (__CHANNEL_STATE__);\
    (__HANDLE__)->ChannelState[2]  = (__CHANNEL_STATE__);\
    (__HANDLE__)->ChannelState[3]  = (__CHANNEL_STATE__);\
  } while(0)

#define TIM_CHANNEL_N_STATE_GET(__HANDLE__, __CHANNEL__)\
  (((__CHANNEL__) == TIM_CHANNEL_1) ? (__HANDLE__)->ChannelNState[0] :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? (__HANDLE__)->ChannelNState[1] :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? (__HANDLE__)->ChannelNState[2] :\
   (__HANDLE__)->ChannelNState[3])

#define TIM_CHANNEL_N_STATE_SET(__HANDLE__, __CHANNEL__, __CHANNEL_STATE__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->ChannelNState[0] = (__CHANNEL_STATE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->ChannelNState[1] = (__CHANNEL_STATE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->ChannelNState[2] = (__CHANNEL_STATE__)) :\
   ((__HANDLE__)->ChannelNState[3] = (__CHANNEL_STATE__)))

#define TIM_CHANNEL_N_STATE_SET_ALL(__HANDLE__,  __CHANNEL_STATE__)\
  do {\
    (__HANDLE__)->ChannelNState[0] = (__CHANNEL_STATE__);  \
    (__HANDLE__)->ChannelNState[1] = (__CHANNEL_STATE__);  \
    (__HANDLE__)->ChannelNState[2] = (__CHANNEL_STATE__);  \
    (__HANDLE__)->ChannelNState[3] = (__CHANNEL_STATE__);  \
  } while(0)

/**
  * @}
  */
/* 私有宏结束 -----------------------------------------------------*/

/* 包含 TIM HAL 扩展模块 */
#include "stm32f4xx_hal_tim_ex.h"

/* 导出函数 --------------------------------------------------------*/
/** @addtogroup TIM_Exported_Functions TIM 导出函数
  * @{
  */

/** @addtogroup TIM_Exported_Functions_Group1 TIM 时基函数
  *  @brief   时基函数
  * @{
  */
/* 时基函数 ********************************************************/
HAL_StatusTypeDef HAL_TIM_Base_Init(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_Base_DeInit(TIM_HandleTypeDef *htim);
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef *htim);
/* 阻塞模式：轮询 */
HAL_StatusTypeDef HAL_TIM_Base_Start(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_Base_Stop(TIM_HandleTypeDef *htim);
/* 非阻塞模式：中断 */
HAL_StatusTypeDef HAL_TIM_Base_Start_IT(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_Base_Stop_IT(TIM_HandleTypeDef *htim);
/* 非阻塞模式：DMA */
HAL_StatusTypeDef HAL_TIM_Base_Start_DMA(TIM_HandleTypeDef *htim, const uint32_t *pData, uint16_t Length);
HAL_StatusTypeDef HAL_TIM_Base_Stop_DMA(TIM_HandleTypeDef *htim);
/**
  * @}
  */

/** @addtogroup TIM_Exported_Functions_Group2 TIM 输出比较函数
  *  @brief   TIM 输出比较函数
  * @{
  */
/* 定时器输出比较函数 *********************************************/
HAL_StatusTypeDef HAL_TIM_OC_Init(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_OC_DeInit(TIM_HandleTypeDef *htim);
void HAL_TIM_OC_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_OC_MspDeInit(TIM_HandleTypeDef *htim);
/* 阻塞模式：轮询 */
HAL_StatusTypeDef HAL_TIM_OC_Start(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_OC_Stop(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：中断 */
HAL_StatusTypeDef HAL_TIM_OC_Start_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_OC_Stop_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：DMA */
HAL_StatusTypeDef HAL_TIM_OC_Start_DMA(TIM_HandleTypeDef *htim, uint32_t Channel, const uint32_t *pData,
                                       uint16_t Length);
HAL_StatusTypeDef HAL_TIM_OC_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup TIM_Exported_Functions_Group3 TIM PWM 函数
  *  @brief   TIM PWM 函数（调用 Start 时自动使能 TIM1/TIM8 主输出 MOE）
  * @{
  */
/* 定时器 PWM 函数 ********************************************************/
HAL_StatusTypeDef HAL_TIM_PWM_Init(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_PWM_DeInit(TIM_HandleTypeDef *htim);
void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_PWM_MspDeInit(TIM_HandleTypeDef *htim);
/* 阻塞模式：轮询 */
HAL_StatusTypeDef HAL_TIM_PWM_Start(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_PWM_Stop(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：中断 */
HAL_StatusTypeDef HAL_TIM_PWM_Start_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_PWM_Stop_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：DMA */
HAL_StatusTypeDef HAL_TIM_PWM_Start_DMA(TIM_HandleTypeDef *htim, uint32_t Channel, const uint32_t *pData,
                                        uint16_t Length);
HAL_StatusTypeDef HAL_TIM_PWM_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup TIM_Exported_Functions_Group4 TIM 输入捕获函数
  *  @brief   TIM 输入捕获函数
  * @{
  */
/* 定时器输入捕获函数 **********************************************/
HAL_StatusTypeDef HAL_TIM_IC_Init(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_IC_DeInit(TIM_HandleTypeDef *htim);
void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_IC_MspDeInit(TIM_HandleTypeDef *htim);
/* 阻塞模式：轮询 */
HAL_StatusTypeDef HAL_TIM_IC_Start(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_IC_Stop(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：中断 */
HAL_StatusTypeDef HAL_TIM_IC_Start_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_IC_Stop_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：DMA */
HAL_StatusTypeDef HAL_TIM_IC_Start_DMA(TIM_HandleTypeDef *htim, uint32_t Channel, uint32_t *pData, uint16_t Length);
HAL_StatusTypeDef HAL_TIM_IC_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup TIM_Exported_Functions_Group5 TIM 单脉冲函数
  *  @brief   TIM 单脉冲函数
  * @{
  */
/* 定时器单脉冲函数 **************************************************/
HAL_StatusTypeDef HAL_TIM_OnePulse_Init(TIM_HandleTypeDef *htim, uint32_t OnePulseMode);
HAL_StatusTypeDef HAL_TIM_OnePulse_DeInit(TIM_HandleTypeDef *htim);
void HAL_TIM_OnePulse_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_OnePulse_MspDeInit(TIM_HandleTypeDef *htim);
/* 阻塞模式：轮询 */
HAL_StatusTypeDef HAL_TIM_OnePulse_Start(TIM_HandleTypeDef *htim, uint32_t OutputChannel);
HAL_StatusTypeDef HAL_TIM_OnePulse_Stop(TIM_HandleTypeDef *htim, uint32_t OutputChannel);
/* 非阻塞模式：中断 */
HAL_StatusTypeDef HAL_TIM_OnePulse_Start_IT(TIM_HandleTypeDef *htim, uint32_t OutputChannel);
HAL_StatusTypeDef HAL_TIM_OnePulse_Stop_IT(TIM_HandleTypeDef *htim, uint32_t OutputChannel);
/**
  * @}
  */

/** @addtogroup TIM_Exported_Functions_Group6 TIM 正交编码器函数
  *  @brief   TIM 正交编码器函数
  * @{
  */
/* 定时器正交编码器函数 ****************************************************/
HAL_StatusTypeDef HAL_TIM_Encoder_Init(TIM_HandleTypeDef *htim, const TIM_Encoder_InitTypeDef *sConfig);
HAL_StatusTypeDef HAL_TIM_Encoder_DeInit(TIM_HandleTypeDef *htim);
void HAL_TIM_Encoder_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_Encoder_MspDeInit(TIM_HandleTypeDef *htim);
/* 阻塞模式：轮询 */
HAL_StatusTypeDef HAL_TIM_Encoder_Start(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_Encoder_Stop(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：中断 */
HAL_StatusTypeDef HAL_TIM_Encoder_Start_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_Encoder_Stop_IT(TIM_HandleTypeDef *htim, uint32_t Channel);
/* 非阻塞模式：DMA */
HAL_StatusTypeDef HAL_TIM_Encoder_Start_DMA(TIM_HandleTypeDef *htim, uint32_t Channel, uint32_t *pData1,
                                            uint32_t *pData2, uint16_t Length);
HAL_StatusTypeDef HAL_TIM_Encoder_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup TIM_Exported_Functions_Group7 TIM 中断处理管理
  *  @brief   中断处理函数
  * @{
  */
/* 中断处理函数 ***********************************************/
void HAL_TIM_IRQHandler(TIM_HandleTypeDef *htim);
/**
  * @}
  */

/** @defgroup TIM_Exported_Functions_Group8 TIM 外设控制函数
  *  @brief   外设控制函数
  * @{
  */
/* 控制函数 *********************************************************/
HAL_StatusTypeDef HAL_TIM_OC_ConfigChannel(TIM_HandleTypeDef *htim, const TIM_OC_InitTypeDef *sConfig,
                                           uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_PWM_ConfigChannel(TIM_HandleTypeDef *htim, const TIM_OC_InitTypeDef *sConfig,
                                            uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_IC_ConfigChannel(TIM_HandleTypeDef *htim, const TIM_IC_InitTypeDef *sConfig,
                                           uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_OnePulse_ConfigChannel(TIM_HandleTypeDef *htim, TIM_OnePulse_InitTypeDef *sConfig,
                                                 uint32_t OutputChannel,  uint32_t InputChannel);
HAL_StatusTypeDef HAL_TIM_ConfigOCrefClear(TIM_HandleTypeDef *htim,
                                           const TIM_ClearInputConfigTypeDef *sClearInputConfig,
                                           uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_ConfigClockSource(TIM_HandleTypeDef *htim, const TIM_ClockConfigTypeDef *sClockSourceConfig);
HAL_StatusTypeDef HAL_TIM_ConfigTI1Input(TIM_HandleTypeDef *htim, uint32_t TI1_Selection);
HAL_StatusTypeDef HAL_TIM_SlaveConfigSynchro(TIM_HandleTypeDef *htim, const TIM_SlaveConfigTypeDef *sSlaveConfig);
HAL_StatusTypeDef HAL_TIM_SlaveConfigSynchro_IT(TIM_HandleTypeDef *htim, const TIM_SlaveConfigTypeDef *sSlaveConfig);
HAL_StatusTypeDef HAL_TIM_DMABurst_WriteStart(TIM_HandleTypeDef *htim, uint32_t BurstBaseAddress,
                                              uint32_t BurstRequestSrc, const uint32_t  *BurstBuffer,
                                              uint32_t  BurstLength);
HAL_StatusTypeDef HAL_TIM_DMABurst_MultiWriteStart(TIM_HandleTypeDef *htim, uint32_t BurstBaseAddress,
                                                   uint32_t BurstRequestSrc, const uint32_t *BurstBuffer,
                                                   uint32_t BurstLength,  uint32_t DataLength);
HAL_StatusTypeDef HAL_TIM_DMABurst_WriteStop(TIM_HandleTypeDef *htim, uint32_t BurstRequestSrc);
HAL_StatusTypeDef HAL_TIM_DMABurst_ReadStart(TIM_HandleTypeDef *htim, uint32_t BurstBaseAddress,
                                             uint32_t BurstRequestSrc, uint32_t  *BurstBuffer, uint32_t  BurstLength);
HAL_StatusTypeDef HAL_TIM_DMABurst_MultiReadStart(TIM_HandleTypeDef *htim, uint32_t BurstBaseAddress,
                                                  uint32_t BurstRequestSrc, uint32_t  *BurstBuffer,
                                                  uint32_t  BurstLength, uint32_t  DataLength);
HAL_StatusTypeDef HAL_TIM_DMABurst_ReadStop(TIM_HandleTypeDef *htim, uint32_t BurstRequestSrc);
HAL_StatusTypeDef HAL_TIM_GenerateEvent(TIM_HandleTypeDef *htim, uint32_t EventSource);
uint32_t HAL_TIM_ReadCapturedValue(const TIM_HandleTypeDef *htim, uint32_t Channel);
/**
  * @}
  */

/** @defgroup TIM_Exported_Functions_Group9 TIM 回调函数
  *  @brief   TIM 回调函数
  * @{
  */
/* 非阻塞模式（中断与 DMA）回调函数 *************************/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_PeriodElapsedHalfCpltCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_IC_CaptureHalfCpltCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_PWM_PulseFinishedHalfCpltCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_TriggerCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_TriggerHalfCpltCallback(TIM_HandleTypeDef *htim);
void HAL_TIM_ErrorCallback(TIM_HandleTypeDef *htim);

/* 回调注册/注销函数 ***********************************/
#if (USE_HAL_TIM_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL_TIM_RegisterCallback(TIM_HandleTypeDef *htim, HAL_TIM_CallbackIDTypeDef CallbackID,
                                           pTIM_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_TIM_UnRegisterCallback(TIM_HandleTypeDef *htim, HAL_TIM_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_TIM_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @defgroup TIM_Exported_Functions_Group10 TIM 外设状态函数
  *  @brief  外设状态函数
  * @{
  */
/* 外设状态函数 ************************************************/
HAL_TIM_StateTypeDef HAL_TIM_Base_GetState(const TIM_HandleTypeDef *htim);
HAL_TIM_StateTypeDef HAL_TIM_OC_GetState(const TIM_HandleTypeDef *htim);
HAL_TIM_StateTypeDef HAL_TIM_PWM_GetState(const TIM_HandleTypeDef *htim);
HAL_TIM_StateTypeDef HAL_TIM_IC_GetState(const TIM_HandleTypeDef *htim);
HAL_TIM_StateTypeDef HAL_TIM_OnePulse_GetState(const TIM_HandleTypeDef *htim);
HAL_TIM_StateTypeDef HAL_TIM_Encoder_GetState(const TIM_HandleTypeDef *htim);

/* 通道与 DMA 突发状态查询函数 ************************************************/
HAL_TIM_ActiveChannel HAL_TIM_GetActiveChannel(const TIM_HandleTypeDef *htim);
HAL_TIM_ChannelStateTypeDef HAL_TIM_GetChannelState(const TIM_HandleTypeDef *htim,  uint32_t Channel);
HAL_TIM_DMABurstStateTypeDef HAL_TIM_DMABurstState(const TIM_HandleTypeDef *htim);
/**
  * @}
  */

/**
  * @}
  */
/* 导出函数结束 -------------------------------------------------*/

/* 私有函数 ----------------------------------------------------------*/
/** @defgroup TIM_Private_Functions TIM 私有函数
  * @{
  */
void TIM_Base_SetConfig(TIM_TypeDef *TIMx, const TIM_Base_InitTypeDef *Structure);
void TIM_TI1_SetConfig(TIM_TypeDef *TIMx, uint32_t TIM_ICPolarity, uint32_t TIM_ICSelection, uint32_t TIM_ICFilter);
void TIM_OC2_SetConfig(TIM_TypeDef *TIMx, const TIM_OC_InitTypeDef *OC_Config);
void TIM_ETR_SetConfig(TIM_TypeDef *TIMx, uint32_t TIM_ExtTRGPrescaler,
                       uint32_t TIM_ExtTRGPolarity, uint32_t ExtTRGFilter);

void TIM_DMADelayPulseHalfCplt(DMA_HandleTypeDef *hdma);
void TIM_DMAError(DMA_HandleTypeDef *hdma);
void TIM_DMACaptureCplt(DMA_HandleTypeDef *hdma);
void TIM_DMACaptureHalfCplt(DMA_HandleTypeDef *hdma);
void TIM_CCxChannelCmd(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t ChannelState);

#if (USE_HAL_TIM_REGISTER_CALLBACKS == 1)
void TIM_ResetCallback(TIM_HandleTypeDef *htim);
#endif /* USE_HAL_TIM_REGISTER_CALLBACKS */

/**
  * @}
  */
/* 私有函数结束 --------------------------------------------------*/

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* STM32F4xx_HAL_TIM_H */
