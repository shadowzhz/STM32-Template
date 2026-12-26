/**
  ******************************************************************************
  * @file    stm32f4xx_hal_rtc.h
  * @author  MCD Application Team
  * @brief   RTC（实时时钟）HAL 模块头文件。
  * @note    【F407 硬件日历特性与核心避坑】
  *          - STM32F407 内置 **硬件日历（年/月/日/星期/时/分/秒/亚秒）**，
  *            与 STM32F1 系列的纯 32 位秒计数器完全不同。
  *          - **【必看避坑】调用 `HAL_RTC_GetTime()` 之后必须紧跟调用 `HAL_RTC_GetDate()`！**
  *            即便业务上不需要日期，也必须读一次日期寄存器；否则影子寄存器（Shadow Registers）
  *            会保持锁定状态，导致后续读取到的时间永远停留在首次读取值、不再更新！
  *          - 默认推荐配合 LSE（32.768kHz）使用：`AsynchPrediv = 127`、`SynchPrediv = 255`，
  *            可精确得到 1Hz 日历时钟：`32768 / ((127 + 1) * (255 + 1)) = 1Hz`。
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
#ifndef STM32F4xx_HAL_RTC_H
#define STM32F4xx_HAL_RTC_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/

#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup RTC
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/

/** @defgroup RTC_Exported_Types RTC 导出类型
  * @{
  */

/**
  * @brief  HAL RTC 状态枚举定义
  */
typedef enum
{
  HAL_RTC_STATE_RESET             = 0x00U,  /*!< RTC 尚未初始化或已关闭 */
  HAL_RTC_STATE_READY             = 0x01U,  /*!< RTC 已初始化并就绪     */
  HAL_RTC_STATE_BUSY              = 0x02U,  /*!< RTC 正在处理操作       */
  HAL_RTC_STATE_TIMEOUT           = 0x03U,  /*!< RTC 超时状态           */
  HAL_RTC_STATE_ERROR             = 0x04U   /*!< RTC 错误状态           */
} HAL_RTCStateTypeDef;

/**
  * @brief  RTC 初始化配置结构体定义
  */
typedef struct
{
  uint32_t HourFormat;      /*!< 指定 RTC 小时制（24 小时制 / 12 小时制）。
                                 参数取值：@ref RTC_Hour_Formats 中的值。 */

  uint32_t AsynchPrediv;    /*!< 指定 RTC 异步预分频值（PREDIV_A，降低内部功耗）。
                                 参数范围：Min_Data = 0x00 ~ Max_Data = 0x7F（127）。
                                 @note LSE 32.768kHz 时推荐设为 127（128 分频）。 */

  uint32_t SynchPrediv;     /*!< 指定 RTC 同步预分频值（PREDIV_S，决定亚秒分辨率）。
                                 参数范围：Min_Data = 0x0000 ~ Max_Data = 0x7FFF（32767）。
                                 @note LSE 32.768kHz 且 AsynchPrediv=127 时推荐设为 255（256 分频）。 */

  uint32_t OutPut;          /*!< 指定路由到 RTC_ALARM 输出引脚的信号源。
                                 参数取值：@ref RTC_Output_selection_Definitions 中的值。 */

  uint32_t OutPutPolarity;  /*!< 指定输出信号的极性（高有效 / 低有效）。
                                 参数取值：@ref RTC_Output_Polarity_Definitions 中的值。 */

  uint32_t OutPutType;      /*!< 指定 RTC 输出引脚电气类型（开漏 / 推挽）。
                                 参数取值：@ref RTC_Output_Type_ALARM_OUT 中的值。 */
} RTC_InitTypeDef;

/**
  * @brief  RTC 时间结构体定义（硬件日历时间 + 亚秒）
  */
typedef struct
{
  uint8_t Hours;            /*!< 指定小时。
                                 12 小时制下范围 0~12；24 小时制下范围 0~23。 */

  uint8_t Minutes;          /*!< 指定分钟。范围：Min_Data = 0 ~ Max_Data = 59。 */

  uint8_t Seconds;          /*!< 指定秒。范围：Min_Data = 0 ~ Max_Data = 59。 */

  uint8_t TimeFormat;       /*!< 指定 AM/PM 时段标志（12 小时制下有效）。
                                 参数取值：@ref RTC_AM_PM_Definitions 中的值。 */

  uint32_t SubSeconds;      /*!< RTC_SSR 亚秒寄存器内容（递减计数）。
                                 表示 [0, 1) 秒内的细粒度偏移，分辨率为 1 / (SecondFraction + 1) 秒。 */

  uint32_t SecondFraction;  /*!< 亚秒寄存器量程/粒度，对应同步预分频值 PREDIV_S。
                                 分辨率为 1 / (SecondFraction + 1) 秒。
                                 @note 此字段仅由 HAL_RTC_GetTime() 回填使用。 */

  uint32_t DayLightSaving;  /*!< 【已废弃】夏令时控制接口。请改用 HAL_RTC_DST_xxx 系列函数。 */

  uint32_t StoreOperation;  /*!< 【已废弃】夏令时存储操作标志接口。请改用 HAL_RTC_DST_xxx 系列函数。 */
} RTC_TimeTypeDef;

/**
  * @brief  RTC 日期结构体定义（硬件日历年/月/日/星期）
  */
typedef struct
{
  uint8_t WeekDay;  /*!< 指定星期几（1=周一 ~ 7=周日）。
                         参数取值：@ref RTC_WeekDay_Definitions 中的值。 */

  uint8_t Month;    /*!< 指定月份（@ref RTC_Month_Date_Definitions 常量为 BCD 格式，
                         若使用 RTC_FORMAT_BIN 则传 1~12）。 */

  uint8_t Date;     /*!< 指定日期（几号）。范围：Min_Data = 1 ~ Max_Data = 31。 */

  uint8_t Year;     /*!< 指定年份（通常表示 2000+Year 的后两位）。
                         范围：Min_Data = 0 ~ Max_Data = 99。 */

} RTC_DateTypeDef;

/**
  * @brief  RTC 闹钟结构体定义
  */
typedef struct
{
  RTC_TimeTypeDef AlarmTime;     /*!< 指定闹钟触发时间成员（时/分/秒/亚秒/AM-PM） */

  uint32_t AlarmMask;            /*!< 指定闹钟字段屏蔽掩码（被屏蔽字段不参与比较，如屏蔽日期即每天触发）。
                                      参数取值：@ref RTC_AlarmMask_Definitions 中的值按位或。 */

  uint32_t AlarmSubSecondMask;   /*!< 指定闹钟亚秒比较屏蔽位。
                                      参数取值：@ref RTC_Alarm_Sub_Seconds_Masks_Definitions 中的值。 */

  uint32_t AlarmDateWeekDaySel;  /*!< 指定闹钟按日期（Date）还是按星期（WeekDay）匹配。
                                      参数取值：@ref RTC_AlarmDateWeekDay_Definitions 中的值。 */

  uint8_t AlarmDateWeekDay;      /*!< 指定闹钟触发的日期或星期值。
                                      按日期匹配时范围 1~31；按星期匹配时取值 @ref RTC_WeekDay_Definitions。 */

  uint32_t Alarm;                /*!< 指定要操作的闹钟（Alarm A 或 Alarm B）。
                                      参数取值：@ref RTC_Alarms_Definitions 中的值。 */
} RTC_AlarmTypeDef;

/**
  * @brief  RTC 句柄结构体定义
  */
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
typedef struct __RTC_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */
{
  RTC_TypeDef                 *Instance;  /*!< 寄存器基地址（通常为 RTC） */

  RTC_InitTypeDef             Init;       /*!< RTC 初始化配置参数         */

  HAL_LockTypeDef             Lock;       /*!< RTC 互斥锁对象             */

  __IO HAL_RTCStateTypeDef    State;      /*!< RTC 通信/工作状态          */

#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
  void (* AlarmAEventCallback)      (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC 闹钟 A 事件回调      */

  void (* AlarmBEventCallback)      (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC 闹钟 B 事件回调      */

  void (* TimeStampEventCallback)   (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC 时间戳事件回调       */

  void (* WakeUpTimerEventCallback) (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC 唤醒定时器事件回调   */

  void (* Tamper1EventCallback)     (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC 侵入检测 1 事件回调  */

#if defined(RTC_TAMPER2_SUPPORT)
  void (* Tamper2EventCallback)     (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC 侵入检测 2 事件回调  */
#endif /* RTC_TAMPER2_SUPPORT */

  void (* MspInitCallback)          (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC MspInit 回调         */

  void (* MspDeInitCallback)        (struct __RTC_HandleTypeDef *hrtc);  /*!< RTC MspDeInit 回调       */

#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

} RTC_HandleTypeDef;

#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL RTC 回调 ID 枚举定义
  */
typedef enum
{
  HAL_RTC_ALARM_A_EVENT_CB_ID           = 0x00U,    /*!< RTC 闹钟 A 事件回调 ID     */
  HAL_RTC_ALARM_B_EVENT_CB_ID           = 0x01U,    /*!< RTC 闹钟 B 事件回调 ID     */
  HAL_RTC_TIMESTAMP_EVENT_CB_ID         = 0x02U,    /*!< RTC 时间戳事件回调 ID      */
  HAL_RTC_WAKEUPTIMER_EVENT_CB_ID       = 0x03U,    /*!< RTC 唤醒定时器事件回调 ID  */
  HAL_RTC_TAMPER1_EVENT_CB_ID           = 0x04U,    /*!< RTC 侵入检测 1 回调 ID     */
#if defined(RTC_TAMPER2_SUPPORT)
  HAL_RTC_TAMPER2_EVENT_CB_ID           = 0x05U,    /*!< RTC 侵入检测 2 回调 ID     */
#endif /* RTC_TAMPER2_SUPPORT */
  HAL_RTC_MSPINIT_CB_ID                 = 0x0EU,    /*!< RTC MspInit 回调 ID        */
  HAL_RTC_MSPDEINIT_CB_ID               = 0x0FU     /*!< RTC MspDeInit 回调 ID      */
} HAL_RTC_CallbackIDTypeDef;

/**
  * @brief  HAL RTC 回调函数指针定义
  */
typedef  void (*pRTC_CallbackTypeDef)(RTC_HandleTypeDef *hrtc);  /*!< 指向 RTC 回调函数的指针 */
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/

/** @defgroup RTC_Exported_Constants RTC 导出常量
  * @{
  */

/** @defgroup RTC_Hour_Formats RTC 小时制定义
  * @{
  */
/** @brief 24 小时制 */
#define RTC_HOURFORMAT_24              0x00000000U
/** @brief 12 小时制（AM/PM） */
#define RTC_HOURFORMAT_12              RTC_CR_FMT
/**
  * @}
  */

/** @defgroup RTC_Output_selection_Definitions RTC 输出信号选择定义
  * @{
  */
/** @brief 禁用 RTC_ALARM 输出 */
#define RTC_OUTPUT_DISABLE             0x00000000U
/** @brief 将闹钟 A 事件路由至 RTC 输出引脚 */
#define RTC_OUTPUT_ALARMA              RTC_CR_OSEL_0
/** @brief 将闹钟 B 事件路由至 RTC 输出引脚 */
#define RTC_OUTPUT_ALARMB              RTC_CR_OSEL_1
/** @brief 将唤醒定时器事件路由至 RTC 输出引脚 */
#define RTC_OUTPUT_WAKEUP              RTC_CR_OSEL
/**
  * @}
  */

/** @defgroup RTC_Output_Polarity_Definitions RTC 输出极性定义
  * @{
  */
/** @brief 高电平有效 */
#define RTC_OUTPUT_POLARITY_HIGH       0x00000000U
/** @brief 低电平有效 */
#define RTC_OUTPUT_POLARITY_LOW        RTC_CR_POL
/**
  * @}
  */

/** @defgroup RTC_Output_Type_ALARM_OUT RTC 闹钟输出引脚类型定义
  * @{
  */
/** @brief 开漏输出（需外部上拉电阻） */
#define RTC_OUTPUT_TYPE_OPENDRAIN      0x00000000U
/** @brief 推挽输出 */
#define RTC_OUTPUT_TYPE_PUSHPULL       RTC_TAFCR_ALARMOUTTYPE
/**
  * @}
  */

/** @defgroup RTC_AM_PM_Definitions RTC 上午/下午定义
  * @{
  */
/** @brief 上午（AM，或 24 小时制默认取值） */
#define RTC_HOURFORMAT12_AM            ((uint8_t)0x00)
/** @brief 下午（PM，仅 12 小时制有效） */
#define RTC_HOURFORMAT12_PM            ((uint8_t)0x01)
/**
  * @}
  */

/** @defgroup RTC_DayLightSaving_Definitions RTC 夏令时调整定义
  * @{
  */
/** @brief 减去 1 小时（退出夏令时） */
#define RTC_DAYLIGHTSAVING_SUB1H       RTC_CR_SUB1H
/** @brief 增加 1 小时（进入夏令时） */
#define RTC_DAYLIGHTSAVING_ADD1H       RTC_CR_ADD1H
/** @brief 不做夏令时调整 */
#define RTC_DAYLIGHTSAVING_NONE        0x00000000U
/**
  * @}
  */

/** @defgroup RTC_StoreOperation_Definitions RTC 夏令时存储标志定义
  * @{
  */
/** @brief 清除备份位 BKP（未执行夏令时加 1 小时） */
#define RTC_STOREOPERATION_RESET        0x00000000U
/** @brief 置位备份位 BKP（记录已执行夏令时加 1 小时） */
#define RTC_STOREOPERATION_SET          RTC_CR_BKP
/**
  * @}
  */

/** @defgroup RTC_Input_parameter_format_definitions RTC 输入/输出数据格式定义
  * @{
  */
/** @brief 二进制格式（如 12 月为 12，23 时为 23） */
#define RTC_FORMAT_BIN                  0x00000000U
/** @brief BCD 格式（如 12 月为 0x12，23 时为 0x23） */
#define RTC_FORMAT_BCD                  0x00000001U
/**
  * @}
  */

/** @defgroup RTC_Month_Date_Definitions RTC 月份定义（BCD 格式）
  * @{
  */
/** @brief 1 月（BCD） */
#define RTC_MONTH_JANUARY              ((uint8_t)0x01)
/** @brief 2 月（BCD） */
#define RTC_MONTH_FEBRUARY             ((uint8_t)0x02)
/** @brief 3 月（BCD） */
#define RTC_MONTH_MARCH                ((uint8_t)0x03)
/** @brief 4 月（BCD） */
#define RTC_MONTH_APRIL                ((uint8_t)0x04)
/** @brief 5 月（BCD） */
#define RTC_MONTH_MAY                  ((uint8_t)0x05)
/** @brief 6 月（BCD） */
#define RTC_MONTH_JUNE                 ((uint8_t)0x06)
/** @brief 7 月（BCD） */
#define RTC_MONTH_JULY                 ((uint8_t)0x07)
/** @brief 8 月（BCD） */
#define RTC_MONTH_AUGUST               ((uint8_t)0x08)
/** @brief 9 月（BCD） */
#define RTC_MONTH_SEPTEMBER            ((uint8_t)0x09)
/** @brief 10 月（BCD） */
#define RTC_MONTH_OCTOBER              ((uint8_t)0x10)
/** @brief 11 月（BCD） */
#define RTC_MONTH_NOVEMBER             ((uint8_t)0x11)
/** @brief 12 月（BCD） */
#define RTC_MONTH_DECEMBER             ((uint8_t)0x12)
/**
  * @}
  */

/** @defgroup RTC_WeekDay_Definitions RTC 星期定义
  * @{
  */
/** @brief 星期一 */
#define RTC_WEEKDAY_MONDAY             ((uint8_t)0x01)
/** @brief 星期二 */
#define RTC_WEEKDAY_TUESDAY            ((uint8_t)0x02)
/** @brief 星期三 */
#define RTC_WEEKDAY_WEDNESDAY          ((uint8_t)0x03)
/** @brief 星期四 */
#define RTC_WEEKDAY_THURSDAY           ((uint8_t)0x04)
/** @brief 星期五 */
#define RTC_WEEKDAY_FRIDAY             ((uint8_t)0x05)
/** @brief 星期六 */
#define RTC_WEEKDAY_SATURDAY           ((uint8_t)0x06)
/** @brief 星期日 */
#define RTC_WEEKDAY_SUNDAY             ((uint8_t)0x07)
/**
  * @}
  */

/** @defgroup RTC_AlarmDateWeekDay_Definitions RTC 闹钟日期/星期选择定义
  * @{
  */
/** @brief 按日期（1~31 号）匹配闹钟 */
#define RTC_ALARMDATEWEEKDAYSEL_DATE      0x00000000U
/** @brief 按星期（周一~周日）匹配闹钟 */
#define RTC_ALARMDATEWEEKDAYSEL_WEEKDAY   RTC_ALRMAR_WDSEL
/**
  * @}
  */

/** @defgroup RTC_AlarmMask_Definitions RTC 闹钟屏蔽掩码定义
  * @{
  */
/** @brief 不屏蔽任何字段（日期/星期、时、分、秒全部匹配） */
#define RTC_ALARMMASK_NONE                0x00000000U
/** @brief 屏蔽日期/星期字段（每天匹配时/分/秒） */
#define RTC_ALARMMASK_DATEWEEKDAY         RTC_ALRMAR_MSK4
/** @brief 屏蔽小时字段 */
#define RTC_ALARMMASK_HOURS               RTC_ALRMAR_MSK3
/** @brief 屏蔽分钟字段 */
#define RTC_ALARMMASK_MINUTES             RTC_ALRMAR_MSK2
/** @brief 屏蔽秒字段 */
#define RTC_ALARMMASK_SECONDS             RTC_ALRMAR_MSK1
/** @brief 屏蔽全部字段（每秒触发一次） */
#define RTC_ALARMMASK_ALL                 (RTC_ALARMMASK_DATEWEEKDAY | \
                                           RTC_ALARMMASK_HOURS       | \
                                           RTC_ALARMMASK_MINUTES     | \
                                           RTC_ALARMMASK_SECONDS)
/**
  * @}
  */

/** @defgroup RTC_Alarms_Definitions RTC 闹钟选择定义
  * @{
  */
/** @brief 闹钟 A */
#define RTC_ALARM_A                       RTC_CR_ALRAE
/** @brief 闹钟 B */
#define RTC_ALARM_B                       RTC_CR_ALRBE
/**
  * @}
  */

/** @defgroup RTC_Alarm_Sub_Seconds_Masks_Definitions RTC 闹钟亚秒屏蔽掩码定义
  * @{
  */
/** @brief 屏蔽全部亚秒位（闹钟不比较亚秒） */
#define RTC_ALARMSUBSECONDMASK_ALL         0x00000000U
/** @brief 忽略 SS[14:1]，仅比较 SS[0] */
#define RTC_ALARMSUBSECONDMASK_SS14_1      RTC_ALRMASSR_MASKSS_0
/** @brief 忽略 SS[14:2]，仅比较 SS[1:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_2      RTC_ALRMASSR_MASKSS_1
/** @brief 忽略 SS[14:3]，仅比较 SS[2:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_3      (RTC_ALRMASSR_MASKSS_0 | RTC_ALRMASSR_MASKSS_1)
/** @brief 忽略 SS[14:4]，仅比较 SS[3:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_4      RTC_ALRMASSR_MASKSS_2
/** @brief 忽略 SS[14:5]，仅比较 SS[4:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_5      (RTC_ALRMASSR_MASKSS_0 | RTC_ALRMASSR_MASKSS_2)
/** @brief 忽略 SS[14:6]，仅比较 SS[5:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_6      (RTC_ALRMASSR_MASKSS_1 | RTC_ALRMASSR_MASKSS_2)
/** @brief 忽略 SS[14:7]，仅比较 SS[6:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_7      (RTC_ALRMASSR_MASKSS_0 | RTC_ALRMASSR_MASKSS_1 | RTC_ALRMASSR_MASKSS_2)
/** @brief 忽略 SS[14:8]，仅比较 SS[7:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_8      RTC_ALRMASSR_MASKSS_3
/** @brief 忽略 SS[14:9]，仅比较 SS[8:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_9      (RTC_ALRMASSR_MASKSS_0 | RTC_ALRMASSR_MASKSS_3)
/** @brief 忽略 SS[14:10]，仅比较 SS[9:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_10     (RTC_ALRMASSR_MASKSS_1 | RTC_ALRMASSR_MASKSS_3)
/** @brief 忽略 SS[14:11]，仅比较 SS[10:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_11     (RTC_ALRMASSR_MASKSS_0 | RTC_ALRMASSR_MASKSS_1 | RTC_ALRMASSR_MASKSS_3)
/** @brief 忽略 SS[14:12]，仅比较 SS[11:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_12     (RTC_ALRMASSR_MASKSS_2 | RTC_ALRMASSR_MASKSS_3)
/** @brief 忽略 SS[14:13]，仅比较 SS[12:0] */
#define RTC_ALARMSUBSECONDMASK_SS14_13     (RTC_ALRMASSR_MASKSS_0 | RTC_ALRMASSR_MASKSS_2 | RTC_ALRMASSR_MASKSS_3)
/** @brief 忽略 SS[14]，仅比较 SS[13:0] */
#define RTC_ALARMSUBSECONDMASK_SS14        (RTC_ALRMASSR_MASKSS_1 | RTC_ALRMASSR_MASKSS_2 | RTC_ALRMASSR_MASKSS_3)
/** @brief 不屏蔽任何亚秒位，SS[14:0] 必须完全匹配才会触发闹钟 */
#define RTC_ALARMSUBSECONDMASK_NONE        RTC_ALRMASSR_MASKSS
/**
  * @}
  */

/** @defgroup RTC_Interrupts_Definitions RTC 中断定义
  * @{
  */
/** @brief 使能时间戳中断 */
#define RTC_IT_TS                         RTC_CR_TSIE
/** @brief 使能唤醒定时器中断 */
#define RTC_IT_WUT                        RTC_CR_WUTIE
/** @brief 使能闹钟 B 中断 */
#define RTC_IT_ALRB                       RTC_CR_ALRBIE
/** @brief 使能闹钟 A 中断 */
#define RTC_IT_ALRA                       RTC_CR_ALRAIE
/**
  * @}
  */

/** @defgroup RTC_Flags_Definitions RTC 状态标志定义
  * @{
  */
/** @brief 重校准挂起标志 */
#define RTC_FLAG_RECALPF                  RTC_ISR_RECALPF
#if defined(RTC_TAMPER2_SUPPORT)
/** @brief 侵入检测 2 事件标志（STM32F407 支持） */
#define RTC_FLAG_TAMP2F                   RTC_ISR_TAMP2F
#endif /* RTC_TAMPER2_SUPPORT */
/** @brief 侵入检测 1 事件标志 */
#define RTC_FLAG_TAMP1F                   RTC_ISR_TAMP1F
/** @brief 时间戳溢出标志 */
#define RTC_FLAG_TSOVF                    RTC_ISR_TSOVF
/** @brief 时间戳事件标志 */
#define RTC_FLAG_TSF                      RTC_ISR_TSF
/** @brief 唤醒定时器事件标志 */
#define RTC_FLAG_WUTF                     RTC_ISR_WUTF
/** @brief 闹钟 B 事件标志 */
#define RTC_FLAG_ALRBF                    RTC_ISR_ALRBF
/** @brief 闹钟 A 事件标志 */
#define RTC_FLAG_ALRAF                    RTC_ISR_ALRAF
/** @brief RTC 初始化模式就绪标志 */
#define RTC_FLAG_INITF                    RTC_ISR_INITF
/** @brief 影子寄存器同步标志 */
#define RTC_FLAG_RSF                      RTC_ISR_RSF
/** @brief RTC 日历已初始化状态标志（年份字段非 0） */
#define RTC_FLAG_INITS                    RTC_ISR_INITS
/** @brief 移位微调操作挂起标志 */
#define RTC_FLAG_SHPF                     RTC_ISR_SHPF
/** @brief 唤醒重装载寄存器 WUTR 允许写入标志 */
#define RTC_FLAG_WUTWF                    RTC_ISR_WUTWF
/** @brief 闹钟 B 寄存器 ALRMBR 允许写入标志 */
#define RTC_FLAG_ALRBWF                   RTC_ISR_ALRBWF
/** @brief 闹钟 A 寄存器 ALRMAR 允许写入标志 */
#define RTC_FLAG_ALRAWF                   RTC_ISR_ALRAWF
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/

/** @defgroup RTC_Exported_Macros RTC 导出宏
  * @{
  */

/** @brief 复位 RTC 句柄状态。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
#define __HAL_RTC_RESET_HANDLE_STATE(__HANDLE__) do {                                            \
                                                      (__HANDLE__)->State = HAL_RTC_STATE_RESET; \
                                                      (__HANDLE__)->MspInitCallback = NULL;      \
                                                      (__HANDLE__)->MspDeInitCallback = NULL;    \
                                                    } while(0U)
#else
#define __HAL_RTC_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_RTC_STATE_RESET)
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

/**
  * @brief  关闭 RTC 寄存器写保护（依次向 WPR 写入密钥 0xCA、0x53）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_WRITEPROTECTION_DISABLE(__HANDLE__) do {                                       \
                                                           (__HANDLE__)->Instance->WPR = 0xCAU;  \
                                                           (__HANDLE__)->Instance->WPR = 0x53U;  \
                                                         } while(0U)

/**
  * @brief  开启 RTC 寄存器写保护（向 WPR 写入任意非密钥值 0xFF）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_WRITEPROTECTION_ENABLE(__HANDLE__) do {                                       \
                                                          (__HANDLE__)->Instance->WPR = 0xFFU;  \
                                                        } while(0U)

/**
  * @brief  检查 RTC 硬件日历是否已经初始化（读取 ISR 的 INITS 位）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval 1 表示已初始化，0 表示尚未初始化。
  */
#define __HAL_RTC_IS_CALENDAR_INITIALIZED(__HANDLE__)                 (((((__HANDLE__)->Instance->ISR) & (RTC_FLAG_INITS)) == RTC_FLAG_INITS) ? 1U : 0U)

/**
  * @brief  使能 RTC 闹钟 A。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_ALARMA_ENABLE(__HANDLE__)                           ((__HANDLE__)->Instance->CR |= (RTC_CR_ALRAE))

/**
  * @brief  禁用 RTC 闹钟 A。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_ALARMA_DISABLE(__HANDLE__)                          ((__HANDLE__)->Instance->CR &= ~(RTC_CR_ALRAE))

/**
  * @brief  使能 RTC 闹钟 B。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_ALARMB_ENABLE(__HANDLE__)                           ((__HANDLE__)->Instance->CR |= (RTC_CR_ALRBE))

/**
  * @brief  禁用 RTC 闹钟 B。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @retval None
  */
#define __HAL_RTC_ALARMB_DISABLE(__HANDLE__)                          ((__HANDLE__)->Instance->CR &= ~(RTC_CR_ALRBE))

/**
  * @brief  使能 RTC 闹钟中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定要使能的闹钟中断源（可按位或组合）：
  *             @arg RTC_IT_ALRA: 闹钟 A 中断
  *             @arg RTC_IT_ALRB: 闹钟 B 中断
  * @retval None
  */
#define __HAL_RTC_ALARM_ENABLE_IT(__HANDLE__, __INTERRUPT__)          ((__HANDLE__)->Instance->CR |= (__INTERRUPT__))

/**
  * @brief  禁用 RTC 闹钟中断。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定要禁用的闹钟中断源（可按位或组合）：
  *             @arg RTC_IT_ALRA: 闹钟 A 中断
  *             @arg RTC_IT_ALRB: 闹钟 B 中断
  * @retval None
  */
#define __HAL_RTC_ALARM_DISABLE_IT(__HANDLE__, __INTERRUPT__)         ((__HANDLE__)->Instance->CR &= ~(__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 闹钟中断是否发生。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待检查的闹钟中断：
  *            @arg RTC_IT_ALRA: 闹钟 A 中断
  *            @arg RTC_IT_ALRB: 闹钟 B 中断
  * @retval 1 表示已发生，0 表示未发生。
  */
#define __HAL_RTC_ALARM_GET_IT(__HANDLE__, __INTERRUPT__)           (((((__HANDLE__)->Instance->ISR) & ((__INTERRUPT__) >> 4U)) != 0U) ? 1U : 0U)

/**
  * @brief  获取指定的 RTC 闹钟状态标志。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待检查的闹钟标志：
  *            @arg RTC_FLAG_ALRAF:  闹钟 A 中断标志
  *            @arg RTC_FLAG_ALRAWF: 闹钟 A 允许写入标志
  *            @arg RTC_FLAG_ALRBF:  闹钟 B 中断标志
  *            @arg RTC_FLAG_ALRBWF: 闹钟 B 允许写入标志
  * @retval 1 表示置位，0 表示清零。
  */
#define __HAL_RTC_ALARM_GET_FLAG(__HANDLE__, __FLAG__)                (((((__HANDLE__)->Instance->ISR) & (__FLAG__)) != 0U) ? 1U : 0U)

/**
  * @brief  清除 RTC 闹钟挂起标志（注意保留 ISR 的 INIT 位状态）。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __FLAG__ 指定待清除的闹钟标志：
  *             @arg RTC_FLAG_ALRAF
  *             @arg RTC_FLAG_ALRBF
  * @retval None
  */
#define __HAL_RTC_ALARM_CLEAR_FLAG(__HANDLE__, __FLAG__)                  ((__HANDLE__)->Instance->ISR) = (~((__FLAG__) | RTC_ISR_INIT)|((__HANDLE__)->Instance->ISR & RTC_ISR_INIT))

/**
  * @brief  检查指定的 RTC 闹钟中断源是否已使能。
  * @param  __HANDLE__ 指定 RTC 句柄指针。
  * @param  __INTERRUPT__ 指定待检查的闹钟中断源：
  *            @arg RTC_IT_ALRA: 闹钟 A 中断
  *            @arg RTC_IT_ALRB: 闹钟 B 中断
  * @retval 1 表示已使能，0 表示未使能。
  */
#define __HAL_RTC_ALARM_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)     (((((__HANDLE__)->Instance->CR) & (__INTERRUPT__)) != 0U) ? 1U : 0U)

/**
  * @brief  使能 RTC 闹钟关联的 EXTI 中断线（EXTI 线 17）。
  * @retval None
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_IT()            (EXTI->IMR |= RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  禁用 RTC 闹钟关联的 EXTI 中断线（EXTI 线 17）。
  * @retval None
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_IT()           (EXTI->IMR &= ~RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  使能 RTC 闹钟关联的 EXTI 事件线。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_EVENT()          (EXTI->EMR |= RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  禁用 RTC 闹钟关联的 EXTI 事件线。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_EVENT()         (EXTI->EMR &= ~RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  使能 RTC 闹钟关联 EXTI 线的下降沿触发。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_FALLING_EDGE()   (EXTI->FTSR |= RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  禁用 RTC 闹钟关联 EXTI 线的下降沿触发。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_FALLING_EDGE()  (EXTI->FTSR &= ~RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  使能 RTC 闹钟关联 EXTI 线的上升沿触发。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_RISING_EDGE()    (EXTI->RTSR |= RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  禁用 RTC 闹钟关联 EXTI 线的上升沿触发。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_RISING_EDGE()   (EXTI->RTSR &= ~RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  使能 RTC 闹钟关联 EXTI 线的双边沿触发。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_RISING_FALLING_EDGE() do {                                             \
                                                               __HAL_RTC_ALARM_EXTI_ENABLE_RISING_EDGE();  \
                                                               __HAL_RTC_ALARM_EXTI_ENABLE_FALLING_EDGE(); \
                                                             } while(0U)

/**
  * @brief  禁用 RTC 闹钟关联 EXTI 线的双边沿触发。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_RISING_FALLING_EDGE() do {                                              \
                                                                __HAL_RTC_ALARM_EXTI_DISABLE_RISING_EDGE();  \
                                                                __HAL_RTC_ALARM_EXTI_DISABLE_FALLING_EDGE(); \
                                                              } while(0U)

/**
  * @brief 检查 RTC 闹钟关联 EXTI 线的中断挂起标志是否置位。
  * @retval EXTI 线标志状态。
  */
#define __HAL_RTC_ALARM_EXTI_GET_FLAG()              (EXTI->PR & RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief 清除 RTC 闹钟关联 EXTI 线的中断挂起标志。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_CLEAR_FLAG()            (EXTI->PR = RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief 在 RTC 闹钟关联 EXTI 线上产生一次软件中断。
  * @retval None.
  */
#define __HAL_RTC_ALARM_EXTI_GENERATE_SWIT()         (EXTI->SWIER |= RTC_EXTI_LINE_ALARM_EVENT)
/**
  * @}
  */

/* 包含 RTC HAL 扩展模块头文件 */
#include "stm32f4xx_hal_rtc_ex.h"

/* 导出函数 -------------------------------------------------------------------*/

/** @addtogroup RTC_Exported_Functions
  * @{
  */

/** @addtogroup RTC_Exported_Functions_Group1
  * @{
  */
/* 初始化与反初始化函数 *******************************************************/
HAL_StatusTypeDef HAL_RTC_Init(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTC_DeInit(RTC_HandleTypeDef *hrtc);
void              HAL_RTC_MspInit(RTC_HandleTypeDef *hrtc);
void              HAL_RTC_MspDeInit(RTC_HandleTypeDef *hrtc);

/* 回调注册与注销函数 *********************************************************/
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL_RTC_RegisterCallback(RTC_HandleTypeDef *hrtc, HAL_RTC_CallbackIDTypeDef CallbackID, pRTC_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_RTC_UnRegisterCallback(RTC_HandleTypeDef *hrtc, HAL_RTC_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @addtogroup RTC_Exported_Functions_Group2
  * @{
  */
/* RTC 时间与日期读写函数 *****************************************************/
HAL_StatusTypeDef HAL_RTC_SetTime(RTC_HandleTypeDef *hrtc, RTC_TimeTypeDef *sTime, uint32_t Format);
/** @brief 读取 RTC 时间。@warning 调用后**必须紧跟调用 HAL_RTC_GetDate()**（即使不需要日期），否则影子寄存器保持锁定，后续时间将不再更新！ */
HAL_StatusTypeDef HAL_RTC_GetTime(RTC_HandleTypeDef *hrtc, RTC_TimeTypeDef *sTime, uint32_t Format);
HAL_StatusTypeDef HAL_RTC_SetDate(RTC_HandleTypeDef *hrtc, RTC_DateTypeDef *sDate, uint32_t Format);
/** @brief 读取 RTC 日期，并解锁影子寄存器以便下一次读取最新的时间与日期 */
HAL_StatusTypeDef HAL_RTC_GetDate(RTC_HandleTypeDef *hrtc, RTC_DateTypeDef *sDate, uint32_t Format);
/**
  * @}
  */

/** @addtogroup RTC_Exported_Functions_Group3
  * @{
  */
/* RTC 闹钟操作函数 ***********************************************************/
HAL_StatusTypeDef HAL_RTC_SetAlarm(RTC_HandleTypeDef *hrtc, RTC_AlarmTypeDef *sAlarm, uint32_t Format);
HAL_StatusTypeDef HAL_RTC_SetAlarm_IT(RTC_HandleTypeDef *hrtc, RTC_AlarmTypeDef *sAlarm, uint32_t Format);
HAL_StatusTypeDef HAL_RTC_DeactivateAlarm(RTC_HandleTypeDef *hrtc, uint32_t Alarm);
HAL_StatusTypeDef HAL_RTC_GetAlarm(RTC_HandleTypeDef *hrtc, RTC_AlarmTypeDef *sAlarm, uint32_t Alarm, uint32_t Format);
void              HAL_RTC_AlarmIRQHandler(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTC_PollForAlarmAEvent(RTC_HandleTypeDef *hrtc, uint32_t Timeout);
void              HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc);
/**
  * @}
  */

/** @addtogroup RTC_Exported_Functions_Group4
  * @{
  */
/* 外设控制函数 ***************************************************************/
HAL_StatusTypeDef   HAL_RTC_WaitForSynchro(RTC_HandleTypeDef *hrtc);

/* RTC 夏令时（DST）控制函数 **************************************************/
void              HAL_RTC_DST_Add1Hour(RTC_HandleTypeDef *hrtc);
void              HAL_RTC_DST_Sub1Hour(RTC_HandleTypeDef *hrtc);
void              HAL_RTC_DST_SetStoreOperation(RTC_HandleTypeDef *hrtc);
void              HAL_RTC_DST_ClearStoreOperation(RTC_HandleTypeDef *hrtc);
uint32_t          HAL_RTC_DST_ReadStoreOperation(RTC_HandleTypeDef *hrtc);
/**
  * @}
  */

/** @addtogroup RTC_Exported_Functions_Group5
  * @{
  */
/* 外设状态函数 ***************************************************************/
HAL_RTCStateTypeDef HAL_RTC_GetState(RTC_HandleTypeDef *hrtc);
/**
  * @}
  */

/**
  * @}
  */

/* 私有类型 -------------------------------------------------------------------*/
/* 私有变量 -------------------------------------------------------------------*/
/* 私有常量 -------------------------------------------------------------------*/

/** @defgroup RTC_Private_Constants RTC 私有常量
  * @{
  */
/* 掩码定义 */
#define RTC_TR_RESERVED_MASK    ((uint32_t)(RTC_TR_HT  | RTC_TR_HU  | \
                                            RTC_TR_MNT | RTC_TR_MNU | \
                                            RTC_TR_ST  | RTC_TR_SU  | \
                                            RTC_TR_PM))
#define RTC_DR_RESERVED_MASK    ((uint32_t)(RTC_DR_YT | RTC_DR_YU | \
                                            RTC_DR_MT | RTC_DR_MU | \
                                            RTC_DR_DT | RTC_DR_DU | \
                                            RTC_DR_WDU))
#define RTC_ISR_RESERVED_MASK   ((uint32_t)(RTC_FLAGS_MASK | RTC_ISR_INIT))
#define RTC_INIT_MASK           0xFFFFFFFFU
#define RTC_RSF_MASK            ((uint32_t)~(RTC_ISR_INIT | RTC_ISR_RSF))
#define RTC_FLAGS_MASK          ((uint32_t)(RTC_FLAG_INITF   | RTC_FLAG_INITS  | \
                                            RTC_FLAG_ALRAF   | RTC_FLAG_ALRAWF | \
                                            RTC_FLAG_ALRBF   | RTC_FLAG_ALRBWF | \
                                            RTC_FLAG_WUTF    | RTC_FLAG_WUTWF  | \
                                            RTC_FLAG_RECALPF | RTC_FLAG_SHPF   | \
                                            RTC_FLAG_TSF     | RTC_FLAG_TSOVF  | \
                                            RTC_FLAG_RSF     | RTC_TAMPER_FLAGS_MASK))

#define RTC_TIMEOUT_VALUE       1000U

/** @brief 连接到 RTC 闹钟事件的外部中断线 17 */
#define RTC_EXTI_LINE_ALARM_EVENT  EXTI_IMR_MR17
/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/

/** @defgroup RTC_Private_Macros RTC 私有宏
  * @{
  */

/** @defgroup RTC_IS_RTC_Definitions RTC 参数校验私有宏
  * @{
  */
#define IS_RTC_HOUR_FORMAT(FORMAT)     (((FORMAT) == RTC_HOURFORMAT_12) || \
                                        ((FORMAT) == RTC_HOURFORMAT_24))

#define IS_RTC_OUTPUT(OUTPUT) (((OUTPUT) == RTC_OUTPUT_DISABLE) || \
                               ((OUTPUT) == RTC_OUTPUT_ALARMA)  || \
                               ((OUTPUT) == RTC_OUTPUT_ALARMB)  || \
                               ((OUTPUT) == RTC_OUTPUT_WAKEUP))

#define IS_RTC_OUTPUT_POL(POL) (((POL) == RTC_OUTPUT_POLARITY_HIGH) || \
                                ((POL) == RTC_OUTPUT_POLARITY_LOW))

#define IS_RTC_OUTPUT_TYPE(TYPE) (((TYPE) == RTC_OUTPUT_TYPE_OPENDRAIN) || \
                                  ((TYPE) == RTC_OUTPUT_TYPE_PUSHPULL))

#define IS_RTC_ASYNCH_PREDIV(PREDIV)   ((PREDIV) <= 0x7FU)
#define IS_RTC_SYNCH_PREDIV(PREDIV)    ((PREDIV) <= 0x7FFFU)

#define IS_RTC_HOUR12(HOUR)            (((HOUR) > 0U) && ((HOUR) <= 12U))
#define IS_RTC_HOUR24(HOUR)            ((HOUR) <= 23U)
#define IS_RTC_MINUTES(MINUTES)        ((MINUTES) <= 59U)
#define IS_RTC_SECONDS(SECONDS)        ((SECONDS) <= 59U)

#define IS_RTC_HOURFORMAT12(PM)  (((PM) == RTC_HOURFORMAT12_AM) || \
                                  ((PM) == RTC_HOURFORMAT12_PM))

#define IS_RTC_DAYLIGHT_SAVING(SAVE) (((SAVE) == RTC_DAYLIGHTSAVING_SUB1H) || \
                                      ((SAVE) == RTC_DAYLIGHTSAVING_ADD1H) || \
                                      ((SAVE) == RTC_DAYLIGHTSAVING_NONE))

#define IS_RTC_STORE_OPERATION(OPERATION) (((OPERATION) == RTC_STOREOPERATION_RESET) || \
                                           ((OPERATION) == RTC_STOREOPERATION_SET))

#define IS_RTC_FORMAT(FORMAT) (((FORMAT) == RTC_FORMAT_BIN) || ((FORMAT) == RTC_FORMAT_BCD))

#define IS_RTC_YEAR(YEAR)              ((YEAR) <= 99U)
#define IS_RTC_MONTH(MONTH)            (((MONTH) >= 1U) && ((MONTH) <= 12U))
#define IS_RTC_DATE(DATE)              (((DATE) >= 1U) && ((DATE) <= 31U))

#define IS_RTC_WEEKDAY(WEEKDAY) (((WEEKDAY) == RTC_WEEKDAY_MONDAY)    || \
                                 ((WEEKDAY) == RTC_WEEKDAY_TUESDAY)   || \
                                 ((WEEKDAY) == RTC_WEEKDAY_WEDNESDAY) || \
                                 ((WEEKDAY) == RTC_WEEKDAY_THURSDAY)  || \
                                 ((WEEKDAY) == RTC_WEEKDAY_FRIDAY)    || \
                                 ((WEEKDAY) == RTC_WEEKDAY_SATURDAY)  || \
                                 ((WEEKDAY) == RTC_WEEKDAY_SUNDAY))

#define IS_RTC_ALARM_DATE_WEEKDAY_DATE(DATE) (((DATE) > 0U) && ((DATE) <= 31U))

#define IS_RTC_ALARM_DATE_WEEKDAY_WEEKDAY(WEEKDAY) (((WEEKDAY) == RTC_WEEKDAY_MONDAY)    || \
                                                    ((WEEKDAY) == RTC_WEEKDAY_TUESDAY)   || \
                                                    ((WEEKDAY) == RTC_WEEKDAY_WEDNESDAY) || \
                                                    ((WEEKDAY) == RTC_WEEKDAY_THURSDAY)  || \
                                                    ((WEEKDAY) == RTC_WEEKDAY_FRIDAY)    || \
                                                    ((WEEKDAY) == RTC_WEEKDAY_SATURDAY)  || \
                                                    ((WEEKDAY) == RTC_WEEKDAY_SUNDAY))

#define IS_RTC_ALARM_DATE_WEEKDAY_SEL(SEL) (((SEL) == RTC_ALARMDATEWEEKDAYSEL_DATE) || \
                                            ((SEL) == RTC_ALARMDATEWEEKDAYSEL_WEEKDAY))

#define IS_RTC_ALARM_MASK(MASK)  (((MASK) & ((uint32_t)~RTC_ALARMMASK_ALL)) == 0U)

#define IS_RTC_ALARM(ALARM)      (((ALARM) == RTC_ALARM_A) || ((ALARM) == RTC_ALARM_B))

#define IS_RTC_ALARM_SUB_SECOND_VALUE(VALUE) ((VALUE) <= RTC_ALRMASSR_SS)

#define IS_RTC_ALARM_SUB_SECOND_MASK(MASK)   (((MASK) == RTC_ALARMSUBSECONDMASK_ALL)     || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_1)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_2)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_3)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_4)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_5)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_6)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_7)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_8)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_9)  || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_10) || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_11) || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_12) || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14_13) || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_SS14)    || \
                                              ((MASK) == RTC_ALARMSUBSECONDMASK_NONE))
/**
  * @}
  */

/**
  * @}
  */

/* 私有函数 -------------------------------------------------------------------*/

/** @defgroup RTC_Private_Functions RTC 私有函数
  * @{
  */
HAL_StatusTypeDef  RTC_EnterInitMode(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef  RTC_ExitInitMode(RTC_HandleTypeDef *hrtc);
uint8_t            RTC_ByteToBcd2(uint8_t number);
uint8_t            RTC_Bcd2ToByte(uint8_t number);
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

#endif /* STM32F4xx_HAL_RTC_H */
