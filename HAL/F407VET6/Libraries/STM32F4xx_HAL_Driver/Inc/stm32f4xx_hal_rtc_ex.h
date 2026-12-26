/**
  ******************************************************************************
  * @file    stm32f4xx_hal_rtc_ex.h
  * @author  MCD Application Team
  * @brief   RTC HAL 扩展模块头文件（备份寄存器、时间戳、侵入检测、唤醒定时器与校准）。
  * @note    【F407 硬件特性与翻译说明】
  *          - F407 的 RTC 为 **硬件日历（年/月/日/星期/时/分/秒/亚秒）**，而非 F1 的 32 位秒计数器；
  *            读取时间时务必在 `HAL_RTC_GetTime()` 后紧跟调用 `HAL_RTC_GetDate()` 以解锁影子寄存器。
  *          - `stm32f407xx.h` 已定义 `RTC_TAMPER2_SUPPORT`、`RTC_AF2_SUPPORT` 与 `RTC_BKP_NUMBER = 0x14U`
  *            （共 20 个 32 位备份寄存器 `RTC_BKP_DR0`~`RTC_BKP_DR19`），本文件中无其他 F4 型号专属屏蔽分支。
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

/* 防止头文件递归包含 ---------------------------------------------------------*/
#ifndef STM32F4xx_HAL_RTC_EX_H
#define STM32F4xx_HAL_RTC_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/

#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup RTCEx
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/

/** @defgroup RTCEx_Exported_Types RTCEx 导出类型
  * @{
  */

/**
  * @brief  RTC 侵入检测（Tamper）配置结构体定义
  */
typedef struct
{
  uint32_t Tamper;                      /*!< 指定侵入检测通道引脚。
                                             参数取值：@ref RTCEx_Tamper_Pin_Definitions 中的值。 */

  uint32_t PinSelection;                /*!< 指定侵入检测引脚映射位置（F407 支持 AF1/AF2）。
                                             参数取值：@ref RTCEx_Tamper_Pin_Selection 中的值。 */

  uint32_t Trigger;                     /*!< 指定侵入检测触发方式（边沿或电平）。
                                             参数取值：@ref RTCEx_Tamper_Trigger_Definitions 中的值。 */

  uint32_t Filter;                      /*!< 指定侵入检测数字滤波次数（电平触发时需启用滤波）。
                                             参数取值：@ref RTCEx_Tamper_Filter_Definitions 中的值。 */

  uint32_t SamplingFrequency;           /*!< 指定侵入检测输入采样频率。
                                             参数取值：@ref RTCEx_Tamper_Sampling_Frequencies_Definitions 中的值。 */

  uint32_t PrechargeDuration;           /*!< 指定采样前的引脚预充电时长。
                                             参数取值：@ref RTCEx_Tamper_Pin_Precharge_Duration_Definitions 中的值。 */

  uint32_t TamperPullUp;                /*!< 指定是否使能侵入检测引脚内部上拉（预充电）。
                                             参数取值：@ref RTCEx_Tamper_Pull_Up_Definitions 中的值。 */

  uint32_t TimeStampOnTamperDetection;  /*!< 指定检测到侵入事件时是否同时锁存时间戳。
                                             参数取值：@ref RTCEx_Tamper_TimeStampOnTamperDetection_Definitions 中的值。 */
} RTC_TamperTypeDef;
/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/

/** @defgroup RTCEx_Exported_Constants RTCEx 导出常量
  * @{
  */

/** @defgroup RTCEx_Backup_Registers_Definitions RTCEx 备份寄存器定义
  * @brief F407 共提供 20 个 32 位备份寄存器（由 VBAT 保持，常用于保存日历已初始化标记）
  * @{
  */
#define RTC_BKP_DR0                       0x00000000U
#define RTC_BKP_DR1                       0x00000001U
#define RTC_BKP_DR2                       0x00000002U
#define RTC_BKP_DR3                       0x00000003U
#define RTC_BKP_DR4                       0x00000004U
#define RTC_BKP_DR5                       0x00000005U
#define RTC_BKP_DR6                       0x00000006U
#define RTC_BKP_DR7                       0x00000007U
#define RTC_BKP_DR8                       0x00000008U
#define RTC_BKP_DR9                       0x00000009U
#define RTC_BKP_DR10                      0x0000000AU
#define RTC_BKP_DR11                      0x0000000BU
#define RTC_BKP_DR12                      0x0000000CU
#define RTC_BKP_DR13                      0x0000000DU
#define RTC_BKP_DR14                      0x0000000EU
#define RTC_BKP_DR15                      0x0000000FU
#define RTC_BKP_DR16                      0x00000010U
#define RTC_BKP_DR17                      0x00000011U
#define RTC_BKP_DR18                      0x00000012U
#define RTC_BKP_DR19                      0x00000013U
/**
  * @}
  */

/** @defgroup RTCEx_Timestamp_Edges_Definitions RTCEx 时间戳触发边沿定义
  * @{
  */
/** @brief 上升沿触发时间戳锁存 */
#define RTC_TIMESTAMPEDGE_RISING          0x00000000U
/** @brief 下降沿触发时间戳锁存 */
#define RTC_TIMESTAMPEDGE_FALLING         RTC_CR_TSEDGE
/**
  * @}
  */

/** @defgroup RTCEx_Timestamp_Pin_Selection RTC 时间戳引脚选择
  * @{
  */
/** @brief 默认时间戳引脚（PC13 / RTC_AF1） */
#define RTC_TIMESTAMPPIN_DEFAULT            0x00000000U
#if defined(RTC_AF2_SUPPORT)
/** @brief 备用时间戳引脚（PI8 / RTC_AF2，STM32F407 支持） */
#define RTC_TIMESTAMPPIN_POS1               RTC_TAFCR_TSINSEL
#endif /* RTC_AF2_SUPPORT */
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Pin_Definitions RTCEx 侵入检测引脚定义
  * @{
  */
/** @brief 侵入检测通道 1 */
#define RTC_TAMPER_1                    RTC_TAFCR_TAMP1E
#if defined(RTC_TAMPER2_SUPPORT)
/** @brief 侵入检测通道 2（STM32F407 支持） */
#define RTC_TAMPER_2                    RTC_TAFCR_TAMP2E
#endif /* RTC_TAMPER2_SUPPORT */
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Pin_Selection RTC 侵入检测引脚映射选择
  * @{
  */
/** @brief 默认侵入检测 1 引脚（PC13 / RTC_AF1） */
#define RTC_TAMPERPIN_DEFAULT               0x00000000U
#if defined(RTC_AF2_SUPPORT)
/** @brief 备用侵入检测 1 引脚（PI8 / RTC_AF2，STM32F407 支持） */
#define RTC_TAMPERPIN_POS1                  RTC_TAFCR_TAMP1INSEL
#endif /* RTC_AF2_SUPPORT */
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Interrupt_Definitions RTCEx 侵入检测中断定义
  * @{
  */
/** @brief 使能全局侵入检测中断 */
#define RTC_IT_TAMP                       RTC_TAFCR_TAMPIE
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Trigger_Definitions RTCEx 侵入检测触发方式定义
  * @{
  */
/** @brief 上升沿触发（禁用滤波时生效） */
#define RTC_TAMPERTRIGGER_RISINGEDGE       0x00000000U
/** @brief 下降沿触发（禁用滤波时生效） */
#define RTC_TAMPERTRIGGER_FALLINGEDGE      0x00000002U
/** @brief 低电平触发（启用滤波时生效） */
#define RTC_TAMPERTRIGGER_LOWLEVEL         RTC_TAMPERTRIGGER_RISINGEDGE
/** @brief 高电平触发（启用滤波时生效） */
#define RTC_TAMPERTRIGGER_HIGHLEVEL        RTC_TAMPERTRIGGER_FALLINGEDGE
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Filter_Definitions RTCEx 侵入检测滤波定义
  * @{
  */
/** @brief 禁用侵入检测数字滤波（仅边沿触发） */
#define RTC_TAMPERFILTER_DISABLE   0x00000000U

/** @brief 连续 2 次采样均为有效电平时触发侵入事件 */
#define RTC_TAMPERFILTER_2SAMPLE   RTC_TAFCR_TAMPFLT_0
/** @brief 连续 4 次采样均为有效电平时触发侵入事件 */
#define RTC_TAMPERFILTER_4SAMPLE   RTC_TAFCR_TAMPFLT_1
/** @brief 连续 8 次采样均为有效电平时触发侵入事件 */
#define RTC_TAMPERFILTER_8SAMPLE   RTC_TAFCR_TAMPFLT
/** @brief 屏蔽除 TAMPFLT 字段外的其他位 */
#define RTC_TAMPERFILTER_MASK      RTC_TAFCR_TAMPFLT
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Sampling_Frequencies_Definitions RTCEx 侵入检测采样频率定义
  * @{
  */
/** @brief 侵入输入采样频率 = RTCCLK / 32768（LSE 32.768kHz 时为 1Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV32768  0x00000000U
/** @brief 侵入输入采样频率 = RTCCLK / 16384（LSE 时为 2Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV16384  RTC_TAFCR_TAMPFREQ_0
/** @brief 侵入输入采样频率 = RTCCLK / 8192（LSE 时为 4Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV8192   RTC_TAFCR_TAMPFREQ_1
/** @brief 侵入输入采样频率 = RTCCLK / 4096（LSE 时为 8Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV4096   (RTC_TAFCR_TAMPFREQ_0 | RTC_TAFCR_TAMPFREQ_1)
/** @brief 侵入输入采样频率 = RTCCLK / 2048（LSE 时为 16Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV2048   RTC_TAFCR_TAMPFREQ_2
/** @brief 侵入输入采样频率 = RTCCLK / 1024（LSE 时为 32Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV1024   (RTC_TAFCR_TAMPFREQ_0 | RTC_TAFCR_TAMPFREQ_2)
/** @brief 侵入输入采样频率 = RTCCLK / 512（LSE 时为 64Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV512    (RTC_TAFCR_TAMPFREQ_1 | RTC_TAFCR_TAMPFREQ_2)
/** @brief 侵入输入采样频率 = RTCCLK / 256（LSE 时为 128Hz） */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV256    RTC_TAFCR_TAMPFREQ
/** @brief 屏蔽除 TAMPFREQ 字段外的其他位 */
#define RTC_TAMPERSAMPLINGFREQ_RTCCLK_MASK      RTC_TAFCR_TAMPFREQ
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Pin_Precharge_Duration_Definitions RTCEx 侵入引脚预充电时长定义
  * @{
  */
/** @brief 采样前预充电 1 个 RTCCLK 周期 */
#define RTC_TAMPERPRECHARGEDURATION_1RTCCLK     0x00000000U
/** @brief 采样前预充电 2 个 RTCCLK 周期 */
#define RTC_TAMPERPRECHARGEDURATION_2RTCCLK     RTC_TAFCR_TAMPPRCH_0
/** @brief 采样前预充电 4 个 RTCCLK 周期 */
#define RTC_TAMPERPRECHARGEDURATION_4RTCCLK     RTC_TAFCR_TAMPPRCH_1
/** @brief 采样前预充电 8 个 RTCCLK 周期 */
#define RTC_TAMPERPRECHARGEDURATION_8RTCCLK     RTC_TAFCR_TAMPPRCH
/** @brief 屏蔽除 TAMPPRCH 字段外的其他位 */
#define RTC_TAMPERPRECHARGEDURATION_MASK        RTC_TAFCR_TAMPPRCH
/**
  * @}
  */

/** @defgroup  RTCEx_Tamper_Pull_Up_Definitions RTCEx 侵入引脚上拉定义
  * @{
  */
/** @brief 采样前对侵入检测引脚进行内部预充电（使能上拉） */
#define RTC_TAMPER_PULLUP_ENABLE  0x00000000U
/** @brief 采样前不对侵入检测引脚进行预充电（禁用上拉） */
#define RTC_TAMPER_PULLUP_DISABLE RTC_TAFCR_TAMPPUDIS
/** @brief 屏蔽除 TAMPPUDIS 位外的其他位 */
#define RTC_TAMPER_PULLUP_MASK    RTC_TAFCR_TAMPPUDIS
/**
  * @}
  */

/** @defgroup RTCEx_Tamper_TimeStampOnTamperDetection_Definitions RTCEx 侵入时保存时间戳定义
  * @{
  */
/** @brief 检测到侵入事件时自动锁存当前时间戳 */
#define RTC_TIMESTAMPONTAMPERDETECTION_ENABLE  RTC_TAFCR_TAMPTS
/** @brief 检测到侵入事件时不保存时间戳 */
#define RTC_TIMESTAMPONTAMPERDETECTION_DISABLE 0x00000000U
/** @brief 屏蔽除 TAMPTS 位外的其他位 */
#define RTC_TIMESTAMPONTAMPERDETECTION_MASK    RTC_TAFCR_TAMPTS
/**
  * @}
  */

/** @defgroup RTCEx_Wakeup_Timer_Definitions RTCEx 唤醒定时器时钟源定义
  * @{
  */
/** @brief 唤醒计数器时钟 = RTCCLK / 16 */
#define RTC_WAKEUPCLOCK_RTCCLK_DIV16        0x00000000U
/** @brief 唤醒计数器时钟 = RTCCLK / 8 */
#define RTC_WAKEUPCLOCK_RTCCLK_DIV8         RTC_CR_WUCKSEL_0
/** @brief 唤醒计数器时钟 = RTCCLK / 4 */
#define RTC_WAKEUPCLOCK_RTCCLK_DIV4         RTC_CR_WUCKSEL_1
/** @brief 唤醒计数器时钟 = RTCCLK / 2 */
#define RTC_WAKEUPCLOCK_RTCCLK_DIV2         (RTC_CR_WUCKSEL_0 | RTC_CR_WUCKSEL_1)
/** @brief 唤醒计数器时钟 = ck_spre（通常为 1Hz），16 位计数范围（1s ~ 65536s） */
#define RTC_WAKEUPCLOCK_CK_SPRE_16BITS      RTC_CR_WUCKSEL_2
/** @brief 唤醒计数器时钟 = ck_spre（通常为 1Hz），等效 17 位计数范围（65537s ~ 131072s） */
#define RTC_WAKEUPCLOCK_CK_SPRE_17BITS      (RTC_CR_WUCKSEL_1 | RTC_CR_WUCKSEL_2)
/**
  * @}
  */

/** @defgroup RTCEx_Coarse_Calibration_Definitions RTCEx 粗校准符号定义
  * @{
  */
/** @brief 正向粗校准（加快 RTC 时钟） */
#define RTC_CALIBSIGN_POSITIVE            0x00000000U
/** @brief 负向粗校准（减慢 RTC 时钟） */
#define RTC_CALIBSIGN_NEGATIVE            RTC_CALIBR_DCS
/**
  * @}
  */

/** @defgroup RTCEx_Smooth_calib_period_Definitions RTCEx 平滑校准周期定义
  * @{
  */
/** @brief 若 RTCCLK = 32768Hz，平滑校准窗口周期为 32 秒（否则为 2^20 个 RTCCLK 脉冲） */
#define RTC_SMOOTHCALIB_PERIOD_32SEC   0x00000000U
/** @brief 若 RTCCLK = 32768Hz，平滑校准窗口周期为 16 秒（否则为 2^19 个 RTCCLK 脉冲） */
#define RTC_SMOOTHCALIB_PERIOD_16SEC   RTC_CALR_CALW16
/** @brief 若 RTCCLK = 32768Hz，平滑校准窗口周期为 8 秒（否则为 2^18 个 RTCCLK 脉冲） */
#define RTC_SMOOTHCALIB_PERIOD_8SEC    RTC_CALR_CALW8
/**
  * @}
  */

/** @defgroup RTCEx_Smooth_calib_Plus_pulses_Definitions RTCEx 平滑校准加脉冲定义
  * @{
  */
/** @brief 在 X 秒窗口内额外插入 Y - CALM[8:0] 个 RTCCLK 脉冲（X=32/16/8 时对应 Y=512/256/128） */
#define RTC_SMOOTHCALIB_PLUSPULSES_SET    RTC_CALR_CALP
/** @brief 在 32 秒窗口内扣除 CALM[8:0] 个 RTCCLK 脉冲 */
#define RTC_SMOOTHCALIB_PLUSPULSES_RESET  0x00000000U
/**
  * @}
  */

/** @defgroup RTCEx_Add_1_Second_Parameter_Definitions RTCEx 移位微调加 1 秒参数定义
  * @{
  */
/** @brief 不加 1 秒，仅按 SUBFS 执行向后微调 */
#define RTC_SHIFTADD1S_RESET      0x00000000U
/** @brief 先加 1 秒再按 SUBFS 扣除亚秒（等效向前调快） */
#define RTC_SHIFTADD1S_SET        RTC_SHIFTR_ADD1S
/**
  * @}
  */

/** @defgroup RTCEx_Calib_Output_selection_Definitions RTCEx 校准输出频率选择定义
  * @{
  */
/** @brief 校准引脚输出 512Hz 方波 */
#define RTC_CALIBOUTPUT_512HZ            0x00000000U
/** @brief 校准引脚输出 1Hz 方波 */
#define RTC_CALIBOUTPUT_1HZ              RTC_CR_COSEL
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/

/** @defgroup RTCEx_Exported_Macros RTCEx 导出宏
  * @{
  */

/* ---------------------------------WAKEUPTIMER-------------------------------*/

/** @defgroup RTCEx_WakeUp_Timer RTCEx 唤醒定时器宏
  * @{
  */

/**
  * @brief  使能 RTC 唤醒定时器。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_WAKEUPTIMER_ENABLE(__HANDLE__)                      ((__HANDLE__)->Instance->CR |= (RTC_CR_WUTE))

/**
  * @brief  禁用 RTC 唤醒定时器。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_WAKEUPTIMER_DISABLE(__HANDLE__)                     ((__HANDLE__)->Instance->CR &= ~(RTC_CR_WUTE))

/**
  * @brief  使能 RTC 唤醒定时器中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待使能的中断源：
  *            @arg RTC_IT_WUT: 唤醒定时器中断
  * @retval None
  */
#define __HAL_RTC_WAKEUPTIMER_ENABLE_IT(__HANDLE__, __INTERRUPT__)    ((__HANDLE__)->Instance->CR |= (__INTERRUPT__))

/**
  * @brief  禁用 RTC 唤醒定时器中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待禁用的中断源：
  *            @arg RTC_IT_WUT: 唤醒定时器中断
  * @retval None
  */
#define __HAL_RTC_WAKEUPTIMER_DISABLE_IT(__HANDLE__, __INTERRUPT__)   ((__HANDLE__)->Instance->CR &= ~(__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 唤醒定时器中断是否发生。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待检查的中断：
  *            @arg RTC_IT_WUT: 唤醒定时器中断
  * @retval 1 表示已发生，0 表示未发生。
  */
#define __HAL_RTC_WAKEUPTIMER_GET_IT(__HANDLE__, __INTERRUPT__)          (((((__HANDLE__)->Instance->ISR) & ((__INTERRUPT__) >> 4U)) != 0U) ? 1U : 0U)

/**
  * @brief  检查指定的 RTC 唤醒定时器中断源是否已使能。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待检查的中断源：
  *            @arg RTC_IT_WUT: 唤醒定时器中断
  * @retval 1 表示已使能，0 表示未使能。
  */
#define __HAL_RTC_WAKEUPTIMER_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)   (((((__HANDLE__)->Instance->CR) & (__INTERRUPT__)) != 0U) ? 1U : 0U)

/**
  * @brief  获取指定的 RTC 唤醒定时器状态标志。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待检查的标志：
  *             @arg RTC_FLAG_WUTF:  唤醒定时器中断标志
  *             @arg RTC_FLAG_WUTWF: 唤醒定时器允许写入标志
  * @retval 1 表示置位，0 表示清零。
  */
#define __HAL_RTC_WAKEUPTIMER_GET_FLAG(__HANDLE__, __FLAG__)          (((((__HANDLE__)->Instance->ISR) & (__FLAG__)) != 0U)? 1U : 0U)

/**
  * @brief  清除 RTC 唤醒定时器挂起标志（保留 ISR 的 INIT 位）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待清除的标志：
  *             @arg RTC_FLAG_WUTF: 唤醒定时器中断标志
  * @retval None
  */
#define __HAL_RTC_WAKEUPTIMER_CLEAR_FLAG(__HANDLE__, __FLAG__)            ((__HANDLE__)->Instance->ISR) = (~((__FLAG__) | RTC_ISR_INIT)|((__HANDLE__)->Instance->ISR & RTC_ISR_INIT))

/**
  * @brief  使能 RTC 唤醒定时器关联 EXTI 线（EXTI 线 22）的中断。
  * @retval None
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_ENABLE_IT()       (EXTI->IMR |= RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  禁用 RTC 唤醒定时器关联 EXTI 线（EXTI 线 22）的中断。
  * @retval None
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_DISABLE_IT()      (EXTI->IMR &= ~RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  使能 RTC 唤醒定时器关联 EXTI 线的事件。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_ENABLE_EVENT()    (EXTI->EMR |= RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  禁用 RTC 唤醒定时器关联 EXTI 线的事件。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_DISABLE_EVENT()   (EXTI->EMR &= ~RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  使能 RTC 唤醒定时器关联 EXTI 线的下降沿触发。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_ENABLE_FALLING_EDGE()   (EXTI->FTSR |= RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  禁用 RTC 唤醒定时器关联 EXTI 线的下降沿触发。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_DISABLE_FALLING_EDGE()  (EXTI->FTSR &= ~RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  使能 RTC 唤醒定时器关联 EXTI 线的上升沿触发。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_ENABLE_RISING_EDGE()    (EXTI->RTSR |= RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  禁用 RTC 唤醒定时器关联 EXTI 线的上升沿触发。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_DISABLE_RISING_EDGE()   (EXTI->RTSR &= ~RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief  使能 RTC 唤醒定时器关联 EXTI 线的双边沿触发。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_ENABLE_RISING_FALLING_EDGE() do {                                                   \
                                                                     __HAL_RTC_WAKEUPTIMER_EXTI_ENABLE_RISING_EDGE();  \
                                                                     __HAL_RTC_WAKEUPTIMER_EXTI_ENABLE_FALLING_EDGE(); \
                                                                   } while(0U)

/**
  * @brief  禁用 RTC 唤醒定时器关联 EXTI 线的双边沿触发。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_DISABLE_RISING_FALLING_EDGE() do {                                                    \
                                                                      __HAL_RTC_WAKEUPTIMER_EXTI_DISABLE_RISING_EDGE();  \
                                                                      __HAL_RTC_WAKEUPTIMER_EXTI_DISABLE_FALLING_EDGE(); \
                                                                    } while(0U)

/**
  * @brief 检查 RTC 唤醒定时器关联 EXTI 线的中断挂起标志是否置位。
  * @retval EXTI 线标志状态。
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_GET_FLAG()              (EXTI->PR & RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief 清除 RTC 唤醒定时器关联 EXTI 线的中断挂起标志。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_CLEAR_FLAG()            (EXTI->PR = RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @brief 在 RTC 唤醒定时器关联 EXTI 线上产生一次软件中断。
  * @retval None.
  */
#define __HAL_RTC_WAKEUPTIMER_EXTI_GENERATE_SWIT()         (EXTI->SWIER |= RTC_EXTI_LINE_WAKEUPTIMER_EVENT)

/**
  * @}
  */

/* ---------------------------------TIMESTAMP---------------------------------*/

/** @defgroup RTCEx_Timestamp RTCEx 时间戳宏
  * @{
  */

/**
  * @brief  使能 RTC 时间戳外设功能。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_TIMESTAMP_ENABLE(__HANDLE__)                        ((__HANDLE__)->Instance->CR |= (RTC_CR_TSE))

/**
  * @brief  禁用 RTC 时间戳外设功能。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_TIMESTAMP_DISABLE(__HANDLE__)                       ((__HANDLE__)->Instance->CR &= ~(RTC_CR_TSE))

/**
  * @brief  使能 RTC 时间戳中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待使能的中断源：
  *            @arg RTC_IT_TS: 时间戳中断
  * @retval None
  */
#define __HAL_RTC_TIMESTAMP_ENABLE_IT(__HANDLE__, __INTERRUPT__)      ((__HANDLE__)->Instance->CR |= (__INTERRUPT__))

/**
  * @brief  禁用 RTC 时间戳中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待禁用的中断源：
  *            @arg RTC_IT_TS: 时间戳中断
  * @retval None
  */
#define __HAL_RTC_TIMESTAMP_DISABLE_IT(__HANDLE__, __INTERRUPT__)     ((__HANDLE__)->Instance->CR &= ~(__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 时间戳中断是否发生。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待检查的中断：
  *            @arg RTC_IT_TS: 时间戳中断
  * @retval 1 表示已发生，0 表示未发生。
  */
#define __HAL_RTC_TIMESTAMP_GET_IT(__HANDLE__, __INTERRUPT__)         (((((__HANDLE__)->Instance->ISR) & ((__INTERRUPT__) >> 4U)) != 0U) ? 1U : 0U)

/**
  * @brief  检查指定的 RTC 时间戳中断源是否已使能。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待检查的中断源：
  *            @arg RTC_IT_TS: 时间戳中断
  * @retval 1 表示已使能，0 表示未使能。
  */
#define __HAL_RTC_TIMESTAMP_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)     (((((__HANDLE__)->Instance->CR) & (__INTERRUPT__)) != 0U) ? 1U : 0U)

/**
  * @brief  获取指定的 RTC 时间戳状态标志。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待检查的标志：
  *            @arg RTC_FLAG_TSF:   时间戳中断标志
  *            @arg RTC_FLAG_TSOVF: 时间戳溢出标志
  * @retval 1 表示置位，0 表示清零。
  */
#define __HAL_RTC_TIMESTAMP_GET_FLAG(__HANDLE__, __FLAG__)            (((((__HANDLE__)->Instance->ISR) & (__FLAG__)) != 0U)? 1U : 0U)

/**
  * @brief  清除 RTC 时间戳挂起标志（保留 ISR 的 INIT 位）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待清除的标志：
  *            @arg RTC_FLAG_TSF:   时间戳中断标志
  *            @arg RTC_FLAG_TSOVF: 时间戳溢出标志
  * @retval None
  */
#define __HAL_RTC_TIMESTAMP_CLEAR_FLAG(__HANDLE__, __FLAG__)          ((__HANDLE__)->Instance->ISR) = (~((__FLAG__) | RTC_ISR_INIT)|((__HANDLE__)->Instance->ISR & RTC_ISR_INIT))

/**
  * @}
  */

/* ---------------------------------TAMPER------------------------------------*/

/** @defgroup RTCEx_Tamper RTCEx 侵入检测宏
  * @{
  */

/**
  * @brief  使能 RTC 侵入检测通道 1 输入。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_TAMPER1_ENABLE(__HANDLE__)                         ((__HANDLE__)->Instance->TAFCR |= (RTC_TAFCR_TAMP1E))

/**
  * @brief  禁用 RTC 侵入检测通道 1 输入。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_TAMPER1_DISABLE(__HANDLE__)                        ((__HANDLE__)->Instance->TAFCR &= ~(RTC_TAFCR_TAMP1E))

#if defined(RTC_TAMPER2_SUPPORT)
/**
  * @brief  使能 RTC 侵入检测通道 2 输入（STM32F407 支持）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_TAMPER2_ENABLE(__HANDLE__)                         ((__HANDLE__)->Instance->TAFCR |= (RTC_TAFCR_TAMP2E))

/**
  * @brief  禁用 RTC 侵入检测通道 2 输入（STM32F407 支持）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_TAMPER2_DISABLE(__HANDLE__)                        ((__HANDLE__)->Instance->TAFCR &= ~(RTC_TAFCR_TAMP2E))
#endif /* RTC_TAMPER2_SUPPORT */

/**
  * @brief  使能 RTC 侵入检测中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待使能的侵入中断源：
  *            @arg RTC_IT_TAMP: 侵入检测全局中断
  * @retval None
  */
#define __HAL_RTC_TAMPER_ENABLE_IT(__HANDLE__, __INTERRUPT__)        ((__HANDLE__)->Instance->TAFCR |= (__INTERRUPT__))

/**
  * @brief  禁用 RTC 侵入检测中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待禁用的侵入中断源：
  *            @arg RTC_IT_TAMP: 侵入检测全局中断
  * @retval None
  */
#define __HAL_RTC_TAMPER_DISABLE_IT(__HANDLE__, __INTERRUPT__)       ((__HANDLE__)->Instance->TAFCR &= ~(__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 侵入检测中断源是否已使能。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待检查的侵入中断源：
  *            @arg RTC_IT_TAMP: 侵入检测全局中断
  * @retval 1 表示已使能，0 表示未使能。
  */
#define __HAL_RTC_TAMPER_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)     (((((__HANDLE__)->Instance->TAFCR) & (__INTERRUPT__)) != 0U) ? 1U : 0U)

/**
  * @brief  获取指定的 RTC 侵入检测状态标志。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待检查的标志：
  *             @arg RTC_FLAG_TAMP1F: 侵入检测 1 中断标志
  *             @arg RTC_FLAG_TAMP2F: 侵入检测 2 中断标志（STM32F407 支持）
  * @retval 1 表示置位，0 表示清零。
  */
#define __HAL_RTC_TAMPER_GET_FLAG(__HANDLE__, __FLAG__)               (((((__HANDLE__)->Instance->ISR) & (__FLAG__)) != 0U)? 1U : 0U)

/**
  * @brief  清除 RTC 侵入检测挂起标志（保留 ISR 的 INIT 位）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待清除的标志：
  *             @arg RTC_FLAG_TAMP1F: 侵入检测 1 中断标志
  *             @arg RTC_FLAG_TAMP2F: 侵入检测 2 中断标志（STM32F407 支持）
  * @retval None
  */
#define __HAL_RTC_TAMPER_CLEAR_FLAG(__HANDLE__, __FLAG__)         ((__HANDLE__)->Instance->ISR) = (~((__FLAG__) | RTC_ISR_INIT)|((__HANDLE__)->Instance->ISR & RTC_ISR_INIT))
/**
  * @}
  */

/* --------------------------TAMPER/TIMESTAMP---------------------------------*/
/** @defgroup RTCEx_Tamper_Timestamp EXTI RTC 侵入检测与时间戳 EXTI 宏
  * @{
  */

/**
  * @brief  使能 RTC 侵入检测与时间戳关联 EXTI 线（EXTI 线 21）的中断。
  * @retval None
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_ENABLE_IT()        (EXTI->IMR |= RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  禁用 RTC 侵入检测与时间戳关联 EXTI 线（EXTI 线 21）的中断。
  * @retval None
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_DISABLE_IT()       (EXTI->IMR &= ~RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  使能 RTC 侵入检测与时间戳关联 EXTI 线的事件。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_ENABLE_EVENT()     (EXTI->EMR |= RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  禁用 RTC 侵入检测与时间戳关联 EXTI 线的事件。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_DISABLE_EVENT()    (EXTI->EMR &= ~RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  使能 RTC 侵入检测与时间戳关联 EXTI 线的下降沿触发。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_ENABLE_FALLING_EDGE()   (EXTI->FTSR |= RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  禁用 RTC 侵入检测与时间戳关联 EXTI 线的下降沿触发。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_DISABLE_FALLING_EDGE()  (EXTI->FTSR &= ~RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  使能 RTC 侵入检测与时间戳关联 EXTI 线的上升沿触发。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_ENABLE_RISING_EDGE()    (EXTI->RTSR |= RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  禁用 RTC 侵入检测与时间戳关联 EXTI 线的上升沿触发。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_DISABLE_RISING_EDGE()   (EXTI->RTSR &= ~RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief  使能 RTC 侵入检测与时间戳关联 EXTI 线的双边沿触发。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_ENABLE_RISING_FALLING_EDGE() do {                                                        \
                                                                          __HAL_RTC_TAMPER_TIMESTAMP_EXTI_ENABLE_RISING_EDGE();  \
                                                                          __HAL_RTC_TAMPER_TIMESTAMP_EXTI_ENABLE_FALLING_EDGE(); \
                                                                        } while(0U)

/**
  * @brief  禁用 RTC 侵入检测与时间戳关联 EXTI 线的双边沿触发。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_DISABLE_RISING_FALLING_EDGE() do {                                                         \
                                                                           __HAL_RTC_TAMPER_TIMESTAMP_EXTI_DISABLE_RISING_EDGE();  \
                                                                           __HAL_RTC_TAMPER_TIMESTAMP_EXTI_DISABLE_FALLING_EDGE(); \
                                                                         } while(0U)

/**
  * @brief 检查 RTC 侵入检测与时间戳关联 EXTI 线的中断挂起标志是否置位。
  * @retval EXTI 线标志状态。
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_GET_FLAG()         (EXTI->PR & RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief 清除 RTC 侵入检测与时间戳关联 EXTI 线的中断挂起标志。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_CLEAR_FLAG()       (EXTI->PR = RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)

/**
  * @brief 在 RTC 侵入检测与时间戳关联 EXTI 线上产生一次软件中断。
  * @retval None.
  */
#define __HAL_RTC_TAMPER_TIMESTAMP_EXTI_GENERATE_SWIT()    (EXTI->SWIER |= RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT)
/**
  * @}
  */

/* ------------------------------CALIBRATION----------------------------------*/

/** @defgroup RTCEx_Calibration RTCEx 校准宏
  * @{
  */

/**
  * @brief  使能 RTC 粗校准（Coarse Calibration）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_COARSE_CALIB_ENABLE(__HANDLE__)                       ((__HANDLE__)->Instance->CR |= (RTC_CR_DCE))

/**
  * @brief  禁用 RTC 粗校准。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_COARSE_CALIB_DISABLE(__HANDLE__)                      ((__HANDLE__)->Instance->CR &= ~(RTC_CR_DCE))

/**
  * @brief  使能 RTC 校准时钟输出（512Hz 或 1Hz）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_CALIBRATION_OUTPUT_ENABLE(__HANDLE__)                 ((__HANDLE__)->Instance->CR |= (RTC_CR_COE))

/**
  * @brief  禁用 RTC 校准时钟输出。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_CALIBRATION_OUTPUT_DISABLE(__HANDLE__)                ((__HANDLE__)->Instance->CR &= ~(RTC_CR_COE))

/**
  * @brief  使能参考时钟检测（50Hz/60Hz 外部工频同步）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_CLOCKREF_DETECTION_ENABLE(__HANDLE__)                 ((__HANDLE__)->Instance->CR |= (RTC_CR_REFCKON))

/**
  * @brief  禁用参考时钟检测。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_CLOCKREF_DETECTION_DISABLE(__HANDLE__)                ((__HANDLE__)->Instance->CR &= ~(RTC_CR_REFCKON))

/**
  * @brief  获取 RTC 移位微调操作挂起状态标志。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待检查的标志：
  *             @arg RTC_FLAG_SHPF: 移位操作挂起标志
  * @retval 1 表示操作进行中，0 表示空闲。
  */
#define __HAL_RTC_SHIFT_GET_FLAG(__HANDLE__, __FLAG__)                (((((__HANDLE__)->Instance->ISR) & (__FLAG__)) != 0U)? 1U : 0U)
/**
  * @}
  */

/**
  * @}
  */

/* 导出函数 -------------------------------------------------------------------*/

/** @defgroup RTCEx_Exported_Functions RTCEx 导出函数
  * @{
  */

/** @addtogroup RTCEx_Exported_Functions_Group1
  * @{
  */
/* RTC 时间戳与侵入检测函数 ***************************************************/
HAL_StatusTypeDef HAL_RTCEx_SetTimeStamp(RTC_HandleTypeDef *hrtc, uint32_t RTC_TimeStampEdge, uint32_t RTC_TimeStampPin);
HAL_StatusTypeDef HAL_RTCEx_SetTimeStamp_IT(RTC_HandleTypeDef *hrtc, uint32_t RTC_TimeStampEdge, uint32_t RTC_TimeStampPin);
HAL_StatusTypeDef HAL_RTCEx_DeactivateTimeStamp(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_GetTimeStamp(RTC_HandleTypeDef *hrtc, RTC_TimeTypeDef *sTimeStamp, RTC_DateTypeDef *sTimeStampDate, uint32_t Format);

HAL_StatusTypeDef HAL_RTCEx_SetTamper(RTC_HandleTypeDef *hrtc, RTC_TamperTypeDef *sTamper);
HAL_StatusTypeDef HAL_RTCEx_SetTamper_IT(RTC_HandleTypeDef *hrtc, RTC_TamperTypeDef *sTamper);
HAL_StatusTypeDef HAL_RTCEx_DeactivateTamper(RTC_HandleTypeDef *hrtc, uint32_t Tamper);
void              HAL_RTCEx_TamperTimeStampIRQHandler(RTC_HandleTypeDef *hrtc);

void              HAL_RTCEx_Tamper1EventCallback(RTC_HandleTypeDef *hrtc);
#if defined(RTC_TAMPER2_SUPPORT)
void              HAL_RTCEx_Tamper2EventCallback(RTC_HandleTypeDef *hrtc);
#endif /* RTC_TAMPER2_SUPPORT */
void              HAL_RTCEx_TimeStampEventCallback(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_PollForTimeStampEvent(RTC_HandleTypeDef *hrtc, uint32_t Timeout);
HAL_StatusTypeDef HAL_RTCEx_PollForTamper1Event(RTC_HandleTypeDef *hrtc, uint32_t Timeout);
#if defined(RTC_TAMPER2_SUPPORT)
HAL_StatusTypeDef HAL_RTCEx_PollForTamper2Event(RTC_HandleTypeDef *hrtc, uint32_t Timeout);
#endif /* RTC_TAMPER2_SUPPORT */
/**
  * @}
  */

/** @addtogroup RTCEx_Exported_Functions_Group2
  * @{
  */
/* RTC 唤醒定时器函数 *********************************************************/
HAL_StatusTypeDef HAL_RTCEx_SetWakeUpTimer(RTC_HandleTypeDef *hrtc, uint32_t WakeUpCounter, uint32_t WakeUpClock);
HAL_StatusTypeDef HAL_RTCEx_SetWakeUpTimer_IT(RTC_HandleTypeDef *hrtc, uint32_t WakeUpCounter, uint32_t WakeUpClock);
HAL_StatusTypeDef HAL_RTCEx_DeactivateWakeUpTimer(RTC_HandleTypeDef *hrtc);
uint32_t          HAL_RTCEx_GetWakeUpTimer(RTC_HandleTypeDef *hrtc);
void              HAL_RTCEx_WakeUpTimerIRQHandler(RTC_HandleTypeDef *hrtc);
void              HAL_RTCEx_WakeUpTimerEventCallback(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_PollForWakeUpTimerEvent(RTC_HandleTypeDef *hrtc, uint32_t Timeout);
/**
  * @}
  */

/** @addtogroup RTCEx_Exported_Functions_Group3
  * @{
  */
/* 扩展控制函数（备份寄存器读写、校准、移位微调、影子寄存器旁路） ***********/
void              HAL_RTCEx_BKUPWrite(RTC_HandleTypeDef *hrtc, uint32_t BackupRegister, uint32_t Data);
uint32_t          HAL_RTCEx_BKUPRead(RTC_HandleTypeDef *hrtc, uint32_t BackupRegister);

HAL_StatusTypeDef HAL_RTCEx_SetCoarseCalib(RTC_HandleTypeDef *hrtc, uint32_t CalibSign, uint32_t Value);
HAL_StatusTypeDef HAL_RTCEx_DeactivateCoarseCalib(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_SetSmoothCalib(RTC_HandleTypeDef *hrtc, uint32_t SmoothCalibPeriod, uint32_t SmoothCalibPlusPulses, uint32_t SmoothCalibMinusPulsesValue);
HAL_StatusTypeDef HAL_RTCEx_SetSynchroShift(RTC_HandleTypeDef *hrtc, uint32_t ShiftAdd1S, uint32_t ShiftSubFS);
HAL_StatusTypeDef HAL_RTCEx_SetCalibrationOutPut(RTC_HandleTypeDef *hrtc, uint32_t CalibOutput);
HAL_StatusTypeDef HAL_RTCEx_DeactivateCalibrationOutPut(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_SetRefClock(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_DeactivateRefClock(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_EnableBypassShadow(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_DisableBypassShadow(RTC_HandleTypeDef *hrtc);
/**
  * @}
  */

/** @addtogroup RTCEx_Exported_Functions_Group4
  * @{
  */
/* RTC 扩展闹钟 B 函数 ********************************************************/
void              HAL_RTCEx_AlarmBEventCallback(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_PollForAlarmBEvent(RTC_HandleTypeDef *hrtc, uint32_t Timeout);
/**
  * @}
  */

/**
  * @}
  */

/* 私有类型 -------------------------------------------------------------------*/
/* 私有变量 -------------------------------------------------------------------*/
/* 私有常量 -------------------------------------------------------------------*/

/** @defgroup RTCEx_Private_Constants RTCEx 私有常量
  * @{
  */
/** @brief 连接到 RTC 侵入检测与时间戳事件的外部中断线 21 */
#define RTC_EXTI_LINE_TAMPER_TIMESTAMP_EVENT  EXTI_IMR_MR21
/** @brief 连接到 RTC 唤醒定时器事件的外部中断线 22 */
#define RTC_EXTI_LINE_WAKEUPTIMER_EVENT       EXTI_IMR_MR22
/**
  * @}
  */

/** @defgroup RTCEx_Private_Constants RTCEx 私有常量
  * @{
  */
/* 掩码定义 */
#if defined(RTC_TAMPER2_SUPPORT)
#define RTC_TAMPER_ENABLE_BITS_MASK         ((uint32_t) (RTC_TAMPER_1 | \
                                                         RTC_TAMPER_2))

#define RTC_TAMPER_FLAGS_MASK               ((uint32_t) (RTC_FLAG_TAMP1F | \
                                                         RTC_FLAG_TAMP2F))
#else /* RTC_TAMPER2_SUPPORT */
#define RTC_TAMPER_ENABLE_BITS_MASK                      RTC_TAMPER_1

#define RTC_TAMPER_FLAGS_MASK                            RTC_FLAG_TAMP1F
#endif /* RTC_TAMPER2_SUPPORT */
/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/

/** @defgroup RTCEx_Private_Macros RTCEx 私有宏
  * @{
  */

/** @defgroup RTCEx_IS_RTC_Definitions RTCEx 输入参数校验私有宏
  * @{
  */
#define IS_RTC_BKP(BKP)     ((BKP) < (uint32_t) RTC_BKP_NUMBER)

#define IS_TIMESTAMP_EDGE(EDGE) (((EDGE) == RTC_TIMESTAMPEDGE_RISING) || \
                                 ((EDGE) == RTC_TIMESTAMPEDGE_FALLING))

#define IS_RTC_TAMPER(TAMPER) ((((TAMPER) & ((uint32_t)~RTC_TAMPER_ENABLE_BITS_MASK)) == 0x00U) && ((TAMPER) != 0U))

#if defined(RTC_AF2_SUPPORT)
#define IS_RTC_TAMPER_PIN(PIN) (((PIN) == RTC_TAMPERPIN_DEFAULT) || \
                                ((PIN) == RTC_TAMPERPIN_POS1))
#else /* RTC_AF2_SUPPORT */
#define IS_RTC_TAMPER_PIN(PIN) ((PIN) == RTC_TAMPERPIN_DEFAULT)
#endif /* RTC_AF2_SUPPORT */

#if defined(RTC_AF2_SUPPORT)
#define IS_RTC_TIMESTAMP_PIN(PIN) (((PIN) == RTC_TIMESTAMPPIN_DEFAULT) || \
                                   ((PIN) == RTC_TIMESTAMPPIN_POS1))
#else /* RTC_AF2_SUPPORT */
#define IS_RTC_TIMESTAMP_PIN(PIN) ((PIN) == RTC_TIMESTAMPPIN_DEFAULT)
#endif /* RTC_AF2_SUPPORT */

#define IS_RTC_TAMPER_TRIGGER(TRIGGER) (((TRIGGER) == RTC_TAMPERTRIGGER_RISINGEDGE)  || \
                                        ((TRIGGER) == RTC_TAMPERTRIGGER_FALLINGEDGE) || \
                                        ((TRIGGER) == RTC_TAMPERTRIGGER_LOWLEVEL)    || \
                                        ((TRIGGER) == RTC_TAMPERTRIGGER_HIGHLEVEL))

#define IS_RTC_TAMPER_FILTER(FILTER)  (((FILTER) == RTC_TAMPERFILTER_DISABLE) || \
                                       ((FILTER) == RTC_TAMPERFILTER_2SAMPLE) || \
                                       ((FILTER) == RTC_TAMPERFILTER_4SAMPLE) || \
                                       ((FILTER) == RTC_TAMPERFILTER_8SAMPLE))

#define IS_RTC_TAMPER_FILTER_CONFIG_CORRECT(FILTER, TRIGGER)                  \
                        (  (  ((FILTER) != RTC_TAMPERFILTER_DISABLE)          \
                           && (  ((TRIGGER) == RTC_TAMPERTRIGGER_LOWLEVEL)    \
                              || ((TRIGGER) == RTC_TAMPERTRIGGER_HIGHLEVEL))) \
                        || (  ((FILTER) == RTC_TAMPERFILTER_DISABLE)          \
                           && (  ((TRIGGER) == RTC_TAMPERTRIGGER_RISINGEDGE)  \
                              || ((TRIGGER) == RTC_TAMPERTRIGGER_FALLINGEDGE))))

#define IS_RTC_TAMPER_SAMPLING_FREQ(FREQ) (((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV32768)|| \
                                           ((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV16384)|| \
                                           ((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV8192) || \
                                           ((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV4096) || \
                                           ((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV2048) || \
                                           ((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV1024) || \
                                           ((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV512)  || \
                                           ((FREQ) == RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV256))

#define IS_RTC_TAMPER_PRECHARGE_DURATION(DURATION) (((DURATION) == RTC_TAMPERPRECHARGEDURATION_1RTCCLK) || \
                                                    ((DURATION) == RTC_TAMPERPRECHARGEDURATION_2RTCCLK) || \
                                                    ((DURATION) == RTC_TAMPERPRECHARGEDURATION_4RTCCLK) || \
                                                    ((DURATION) == RTC_TAMPERPRECHARGEDURATION_8RTCCLK))

#define IS_RTC_TAMPER_PULLUP_STATE(STATE) (((STATE) == RTC_TAMPER_PULLUP_ENABLE) || \
                                           ((STATE) == RTC_TAMPER_PULLUP_DISABLE))

#define IS_RTC_TAMPER_TIMESTAMPONTAMPER_DETECTION(DETECTION) (((DETECTION) == RTC_TIMESTAMPONTAMPERDETECTION_ENABLE) || \
                                                              ((DETECTION) == RTC_TIMESTAMPONTAMPERDETECTION_DISABLE))

#define IS_RTC_WAKEUP_CLOCK(CLOCK) (((CLOCK) == RTC_WAKEUPCLOCK_RTCCLK_DIV16)   || \
                                    ((CLOCK) == RTC_WAKEUPCLOCK_RTCCLK_DIV8)    || \
                                    ((CLOCK) == RTC_WAKEUPCLOCK_RTCCLK_DIV4)    || \
                                    ((CLOCK) == RTC_WAKEUPCLOCK_RTCCLK_DIV2)    || \
                                    ((CLOCK) == RTC_WAKEUPCLOCK_CK_SPRE_16BITS) || \
                                    ((CLOCK) == RTC_WAKEUPCLOCK_CK_SPRE_17BITS))

#define IS_RTC_WAKEUP_COUNTER(COUNTER)  ((COUNTER) <= RTC_WUTR_WUT)

#define IS_RTC_CALIB_SIGN(SIGN) (((SIGN) == RTC_CALIBSIGN_POSITIVE) || \
                                 ((SIGN) == RTC_CALIBSIGN_NEGATIVE))

#define IS_RTC_CALIB_VALUE(VALUE) ((VALUE) < 0x20U)

#define IS_RTC_SMOOTH_CALIB_PERIOD(PERIOD) (((PERIOD) == RTC_SMOOTHCALIB_PERIOD_32SEC) || \
                                            ((PERIOD) == RTC_SMOOTHCALIB_PERIOD_16SEC) || \
                                            ((PERIOD) == RTC_SMOOTHCALIB_PERIOD_8SEC))

#define IS_RTC_SMOOTH_CALIB_PLUS(PLUS) (((PLUS) == RTC_SMOOTHCALIB_PLUSPULSES_SET) || \
                                        ((PLUS) == RTC_SMOOTHCALIB_PLUSPULSES_RESET))

#define  IS_RTC_SMOOTH_CALIB_MINUS(VALUE) ((VALUE) <= RTC_CALR_CALM)

#define IS_RTC_SHIFT_ADD1S(SEL) (((SEL) == RTC_SHIFTADD1S_RESET) || \
                                 ((SEL) == RTC_SHIFTADD1S_SET))

#define IS_RTC_SHIFT_SUBFS(FS) ((FS) <= RTC_SHIFTR_SUBFS)

#define IS_RTC_CALIB_OUTPUT(OUTPUT)  (((OUTPUT) == RTC_CALIBOUTPUT_512HZ) || \
                                      ((OUTPUT) == RTC_CALIBOUTPUT_1HZ))
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* STM32F4xx_HAL_RTC_EX_H */
