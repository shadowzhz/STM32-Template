/**
  ******************************************************************************
  * @file    stm32f1xx_hal_rtc.h
  * @author  MCD Application Team
  * @brief   RTC HAL 模块头文件。
  * @note    【STM32F103 RTC 硬件本质与避坑要点】
  *          1. F103 的 RTC 硬件本质只是一个 32 位递增秒计数器（不像 F4 系列具备硬件日历寄存器），
  *             HAL 库通过句柄成员 DateToUpdate 在 SRAM 中用软件维护日期。
  *          2. 主电源 VDD 断电（即使 VBAT 纽扣电池持续为 RTC 供电走时）、系统复位或进入
  *             STANDBY 待机模式后，SRAM 内容会丢失；若应用未自行将日期存入备份寄存器（BKP），
  *             重启后日期将重置为 2000-01-01，仅剩秒计数器保留。
  *          3. 访问 RTC 与 BKP 寄存器前，必须先开启 PWR 与 BKP 时钟
  *             （__HAL_RCC_PWR_CLK_ENABLE()、__HAL_RCC_BKP_CLK_ENABLE()），
  *             并调用 HAL_PWR_EnableBkUpAccess() 解锁备份域写保护。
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

/* 防止头文件被重复包含 ------------------------------------------------------*/
#ifndef __STM32F1xx_HAL_RTC_H
#define __STM32F1xx_HAL_RTC_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @addtogroup RTC
  * @{
  */

/** @addtogroup RTC_Private_Macros
  * @{
  */

/** @brief 校验异步预分频系数是否合法（0x00000~0xFFFFF 或自动 1 秒模式） */
#define IS_RTC_ASYNCH_PREDIV(PREDIV)  (((PREDIV) <= 0xFFFFFU) || ((PREDIV) == RTC_AUTO_1_SECOND))
/** @brief 校验 24 小时制小时值是否合法（0~23） */
#define IS_RTC_HOUR24(HOUR)           ((HOUR) <= 23U)
/** @brief 校验分钟值是否合法（0~59） */
#define IS_RTC_MINUTES(MINUTES)       ((MINUTES) <= 59U)
/** @brief 校验秒钟值是否合法（0~59） */
#define IS_RTC_SECONDS(SECONDS)       ((SECONDS) <= 59U)
/** @brief 校验时间/日期数据格式是否合法（BIN 或 BCD） */
#define IS_RTC_FORMAT(FORMAT)         (((FORMAT) == RTC_FORMAT_BIN) || ((FORMAT) == RTC_FORMAT_BCD))
/** @brief 校验年份值是否合法（0~99，对应 2000~2099 年） */
#define IS_RTC_YEAR(YEAR)             ((YEAR) <= 99U)
/** @brief 校验月份值是否合法（1~12） */
#define IS_RTC_MONTH(MONTH)           (((MONTH) >= 1U) && ((MONTH) <= 12U))
/** @brief 校验日期值是否合法（1~31） */
#define IS_RTC_DATE(DATE)             (((DATE) >= 1U) && ((DATE) <= 31U))
/** @brief 校验闹钟编号是否合法（F103 仅支持 RTC_ALARM_A） */
#define IS_RTC_ALARM(ALARM)           ((ALARM) == RTC_ALARM_A)
/** @brief 校验 TAMPER 引脚输出信号源配置是否合法 */
#define IS_RTC_CALIB_OUTPUT(__OUTPUT__) (((__OUTPUT__) == RTC_OUTPUTSOURCE_NONE) || \
                                         ((__OUTPUT__) == RTC_OUTPUTSOURCE_CALIBCLOCK) || \
                                         ((__OUTPUT__) == RTC_OUTPUTSOURCE_ALARM) || \
                                         ((__OUTPUT__) == RTC_OUTPUTSOURCE_SECOND))


/**
  * @}
  */

/** @addtogroup RTC_Private_Constants
  * @{
  */
/** @defgroup RTC_Timeout_Value 默认超时时间
  * @{
  */
/** @brief RTC 寄存器同步及进入/退出配置模式的默认超时时间（单位：ms） */
#define RTC_TIMEOUT_VALUE           1000U
/**
  * @}
  */

/** @defgroup RTC_EXTI_Line_Event RTC 外部中断线事件
  * @{
  */
/** @brief 连接到 RTC 闹钟事件的外部中断线 17 */
#define RTC_EXTI_LINE_ALARM_EVENT   ((uint32_t)EXTI_IMR_MR17)
/**
  * @}
  */


/**
  * @}
  */

/* 导出类型定义 --------------------------------------------------------------*/
/** @defgroup RTC_Exported_Types RTC 导出类型
  * @{
  */
/**
  * @brief  RTC 时间结构体定义
  */
typedef struct
{
  uint8_t Hours;            /*!< 指定 RTC 时间的小时（仅支持 24 小时制）。
                                 取值范围：0 ~ 23 */

  uint8_t Minutes;          /*!< 指定 RTC 时间的分钟。
                                 取值范围：0 ~ 59 */

  uint8_t Seconds;          /*!< 指定 RTC 时间的秒。
                                 取值范围：0 ~ 59 */

} RTC_TimeTypeDef;

/**
  * @brief  RTC 闹钟结构体定义
  */
typedef struct
{
  RTC_TimeTypeDef AlarmTime;     /*!< 指定 RTC 闹钟时间成员。
                                      @note F103 闹钟基于 32 位秒计数器比较，仅支持单次、1 天内触发，无硬件周期重复功能 */

  uint32_t Alarm;                /*!< 指定闹钟 ID（STM32F1 仅支持 1 个闹钟，固定取 RTC_ALARM_A）。
                                      取值范围：@ref RTC_Alarms_Definitions */
} RTC_AlarmTypeDef;

/**
  * @brief  HAL RTC 运行状态枚举定义
  */
typedef enum
{
  HAL_RTC_STATE_RESET             = 0x00U,  /*!< RTC 尚未初始化或已禁用 */
  HAL_RTC_STATE_READY             = 0x01U,  /*!< RTC 已初始化并就绪 */
  HAL_RTC_STATE_BUSY              = 0x02U,  /*!< RTC 正在执行操作 */
  HAL_RTC_STATE_TIMEOUT           = 0x03U,  /*!< RTC 操作超时 */
  HAL_RTC_STATE_ERROR             = 0x04U   /*!< RTC 发生错误 */

} HAL_RTCStateTypeDef;

/**
  * @brief  RTC 初始化配置结构体定义
  */
typedef struct
{
  uint32_t AsynchPrediv;    /*!< 指定 RTC 异步预分频器重装载值。
                                 取值范围：0x00 ~ 0xFFFFF，或指定为 RTC_AUTO_1_SECOND。
                                 若选择 RTC_AUTO_1_SECOND，驱动将自动根据 RTCCLK 频率计算分频值以产生 1Hz 秒基准 */

  uint32_t OutPut;          /*!< 指定路由输出到 RTC TAMPER 引脚（PC13）的信号源。
                                 取值范围：@ref RTC_output_source_to_output_on_the_Tamper_pin
                                 @warning 若启用非 NONE 输出，HAL_RTC_Init() 会自动关闭 PC13 的侵入检测功能 */

} RTC_InitTypeDef;

/**
  * @brief  RTC 日期结构体定义
  */
typedef struct
{
  uint8_t WeekDay;  /*!< 指定 RTC 星期（调用 HAL_RTC_SetDate() 时无需手动填写，驱动会自动根据年月日计算）。
                         取值范围：@ref RTC_WeekDay_Definitions */

  uint8_t Month;    /*!< 指定 RTC 月份（注意此处常量以 BCD 格式编码，使用 RTC_FORMAT_BIN 时请传 1~12）。
                         取值范围：@ref RTC_Month_Date_Definitions */

  uint8_t Date;     /*!< 指定 RTC 日（一个月中的第几天）。
                         取值范围：1 ~ 31 */

  uint8_t Year;     /*!< 指定 RTC 年份（相对于 2000 年的偏移量，如 26 表示 2026 年）。
                         取值范围：0 ~ 99 */

} RTC_DateTypeDef;

/**
  * @brief  RTC 句柄结构体定义
  */
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
typedef struct __RTC_HandleTypeDef
#else
typedef struct
#endif /* (USE_HAL_RTC_REGISTER_CALLBACKS) */
{
  RTC_TypeDef                 *Instance;  /*!< RTC 外设寄存器基地址 */

  RTC_InitTypeDef             Init;       /*!< RTC 初始化配置参数 */

  RTC_DateTypeDef             DateToUpdate;       /*!< 由用户设置并由 HAL 在跨天读取时自动累加的软件日期（存放在 SRAM 中）。
                                                       @warning F103 无硬件日历寄存器！主电源 VDD 断电（即便 VBAT 维持走时）
                                                       或进入 STANDBY 待机模式后该成员会丢失，请务必自行备份到 BKP 寄存器 */

  HAL_LockTypeDef             Lock;       /*!< RTC 资源锁对象 */

  __IO HAL_RTCStateTypeDef    State;      /*!< RTC 通信/运行状态 */

#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
  void (* AlarmAEventCallback)(struct __RTC_HandleTypeDef *hrtc);           /*!< RTC 闹钟 A 事件回调函数指针 */

  void (* Tamper1EventCallback)(struct __RTC_HandleTypeDef *hrtc);          /*!< RTC 侵入检测 1 事件回调函数指针 */

  void (* MspInitCallback)(struct __RTC_HandleTypeDef *hrtc);               /*!< RTC MSP 初始化回调函数指针 */

  void (* MspDeInitCallback)(struct __RTC_HandleTypeDef *hrtc);             /*!< RTC MSP 反初始化回调函数指针 */

#endif /* (USE_HAL_RTC_REGISTER_CALLBACKS) */

} RTC_HandleTypeDef;

#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL RTC 回调 ID 枚举定义
  */
typedef enum
{
  HAL_RTC_ALARM_A_EVENT_CB_ID           = 0x00u,    /*!< RTC 闹钟 A 事件回调 ID */
  HAL_RTC_TAMPER1_EVENT_CB_ID           = 0x04u,    /*!< RTC 侵入检测 1 事件回调 ID */
  HAL_RTC_MSPINIT_CB_ID                 = 0x0Eu,    /*!< RTC MSP 初始化回调 ID */
  HAL_RTC_MSPDEINIT_CB_ID               = 0x0Fu     /*!< RTC MSP 反初始化回调 ID */
} HAL_RTC_CallbackIDTypeDef;

/**
  * @brief  HAL RTC 回调函数指针类型定义
  */
typedef  void (*pRTC_CallbackTypeDef)(RTC_HandleTypeDef *hrtc);  /*!< 指向 RTC 回调函数的指针类型 */
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/
/** @defgroup RTC_Exported_Constants RTC 导出常量
  * @{
  */

/** @defgroup RTC_Automatic_Prediv_1_Second 自动计算 1 秒时基预分频系数
  * @{
  */
/** @brief 自动根据当前 RTCCLK 频率计算预分频值，使 RTC 产生 1Hz（1 秒）计数时基 */
#define RTC_AUTO_1_SECOND                      0xFFFFFFFFU

/**
  * @}
  */

/** @defgroup RTC_Input_parameter_format_definitions 输入参数格式定义
  * @{
  */
/** @brief 二进制（十进制数值）格式，如 12 点表示为 12 */
#define RTC_FORMAT_BIN                         0x000000000U
/** @brief BCD 编码格式，如 12 点表示为 0x12 */
#define RTC_FORMAT_BCD                         0x000000001U

/**
  * @}
  */

/** @defgroup RTC_Month_Date_Definitions 月份定义
  * @{
  */

/* 以 BCD 格式编码 */
/** @brief 一月（BCD 编码 0x01） */
#define RTC_MONTH_JANUARY              ((uint8_t)0x01)
/** @brief 二月（BCD 编码 0x02） */
#define RTC_MONTH_FEBRUARY             ((uint8_t)0x02)
/** @brief 三月（BCD 编码 0x03） */
#define RTC_MONTH_MARCH                ((uint8_t)0x03)
/** @brief 四月（BCD 编码 0x04） */
#define RTC_MONTH_APRIL                ((uint8_t)0x04)
/** @brief 五月（BCD 编码 0x05） */
#define RTC_MONTH_MAY                  ((uint8_t)0x05)
/** @brief 六月（BCD 编码 0x06） */
#define RTC_MONTH_JUNE                 ((uint8_t)0x06)
/** @brief 七月（BCD 编码 0x07） */
#define RTC_MONTH_JULY                 ((uint8_t)0x07)
/** @brief 八月（BCD 编码 0x08） */
#define RTC_MONTH_AUGUST               ((uint8_t)0x08)
/** @brief 九月（BCD 编码 0x09） */
#define RTC_MONTH_SEPTEMBER            ((uint8_t)0x09)
/** @brief 十月（BCD 编码 0x10；注意传 BIN 格式时应使用 10 而非此宏） */
#define RTC_MONTH_OCTOBER              ((uint8_t)0x10)
/** @brief 十一月（BCD 编码 0x11；注意传 BIN 格式时应使用 11 而非此宏） */
#define RTC_MONTH_NOVEMBER             ((uint8_t)0x11)
/** @brief 十二月（BCD 编码 0x12；注意传 BIN 格式时应使用 12 而非此宏） */
#define RTC_MONTH_DECEMBER             ((uint8_t)0x12)

/**
  * @}
  */

/** @defgroup RTC_WeekDay_Definitions 星期定义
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
#define RTC_WEEKDAY_SUNDAY             ((uint8_t)0x00)

/**
  * @}
  */

/** @defgroup RTC_Alarms_Definitions 闹钟定义
  * @{
  */
/** @brief 指定闹钟 A 的 ID（主要用于兼容其他 STM32 系列 HAL 接口） */
#define RTC_ALARM_A                        0U

/**
  * @}
  */


/** @defgroup RTC_output_source_to_output_on_the_Tamper_pin 输出到 TAMPER 引脚的信号源
  * @{
  */

/** @brief TAMPER 引脚（PC13）不输出任何 RTC 信号 */
#define RTC_OUTPUTSOURCE_NONE               0x00000000U
/** @brief 在 TAMPER 引脚输出 64 分频后的 RTC 校准时钟 */
#define RTC_OUTPUTSOURCE_CALIBCLOCK         BKP_RTCCR_CCO
/** @brief 在 TAMPER 引脚输出闹钟脉冲信号 */
#define RTC_OUTPUTSOURCE_ALARM              BKP_RTCCR_ASOE
/** @brief 在 TAMPER 引脚输出秒脉冲信号 */
#define RTC_OUTPUTSOURCE_SECOND             (BKP_RTCCR_ASOS | BKP_RTCCR_ASOE)

/**
  * @}
  */

/** @defgroup RTC_Interrupts_Definitions 中断定义
  * @{
  */
/** @brief 32 位秒计数器溢出中断 */
#define RTC_IT_OW            RTC_CRH_OWIE
/** @brief 闹钟中断 */
#define RTC_IT_ALRA          RTC_CRH_ALRIE
/** @brief 秒中断 */
#define RTC_IT_SEC           RTC_CRH_SECIE
/** @brief TAMPER 引脚侵入检测中断使能 */
#define RTC_IT_TAMP1         BKP_CSR_TPIE
/**
  * @}
  */

/** @defgroup RTC_Flags_Definitions 标志位定义
  * @{
  */
/** @brief RTC 操作关闭（空闲）标志：为 1 时表示上一次寄存器写操作已完成，可发起新操作 */
#define RTC_FLAG_RTOFF       RTC_CRL_RTOFF
/** @brief 寄存器同步标志：为 1 时表示 RTC 影子寄存器已与 APB1 时钟完成同步 */
#define RTC_FLAG_RSF         RTC_CRL_RSF
/** @brief 32 位计数器溢出标志 */
#define RTC_FLAG_OW          RTC_CRL_OWF
/** @brief 闹钟标志 */
#define RTC_FLAG_ALRAF       RTC_CRL_ALRF
/** @brief 秒标志 */
#define RTC_FLAG_SEC         RTC_CRL_SECF
/** @brief 侵入检测事件标志 */
#define RTC_FLAG_TAMP1F      BKP_CSR_TEF

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/** @defgroup RTC_Exported_macros RTC 导出宏
  * @{
  */

/** @brief  将 RTC 句柄状态复位为 HAL_RTC_STATE_RESET
  * @param  __HANDLE__: RTC 句柄指针。
  * @retval 无
  */
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
#define __HAL_RTC_RESET_HANDLE_STATE(__HANDLE__) do{\
                                                      (__HANDLE__)->State = HAL_RTC_STATE_RESET;\
                                                      (__HANDLE__)->MspInitCallback = NULL;\
                                                      (__HANDLE__)->MspDeInitCallback = NULL;\
                                                     }while(0u)
#else
#define __HAL_RTC_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_RTC_STATE_RESET)
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

/**
  * @brief  关闭 RTC 寄存器写保护（置位 CNF 进入配置模式）。
  * @note   调用前必须先开启 PWR/BKP 时钟并调用 HAL_PWR_EnableBkUpAccess() 解锁备份域。
  * @param  __HANDLE__: RTC 句柄指针。
  * @retval 无
  */
#define __HAL_RTC_WRITEPROTECTION_DISABLE(__HANDLE__)         SET_BIT((__HANDLE__)->Instance->CRL, RTC_CRL_CNF)

/**
  * @brief  开启 RTC 寄存器写保护（清零 CNF 退出配置模式并触发更新写入）。
  * @param  __HANDLE__: RTC 句柄指针。
  * @retval 无
  */
#define __HAL_RTC_WRITEPROTECTION_ENABLE(__HANDLE__)          CLEAR_BIT((__HANDLE__)->Instance->CRL, RTC_CRL_CNF)

/**
  * @brief  使能指定的 RTC 闹钟中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待使能的 RTC 闹钟中断源，可取下列值的任意组合：
  *            @arg RTC_IT_ALRA: 闹钟 A 中断
  * @retval 无
  */
#define __HAL_RTC_ALARM_ENABLE_IT(__HANDLE__, __INTERRUPT__)  SET_BIT((__HANDLE__)->Instance->CRH, (__INTERRUPT__))

/**
  * @brief  禁用指定的 RTC 闹钟中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待禁用的 RTC 闹钟中断源，可取下列值的任意组合：
  *            @arg RTC_IT_ALRA: 闹钟 A 中断
  * @retval 无
  */
#define __HAL_RTC_ALARM_DISABLE_IT(__HANDLE__, __INTERRUPT__) CLEAR_BIT((__HANDLE__)->Instance->CRH, (__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 闹钟中断是否已使能。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待检查的 RTC 闹钟中断源，可取：
  *            @arg RTC_IT_ALRA: 闹钟 A 中断
  * @retval 中断使能状态（SET 或 RESET）
  */
#define __HAL_RTC_ALARM_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)     ((((((__HANDLE__)->Instance->CRH)& ((__INTERRUPT__)))) != RESET)? SET : RESET)

/**
  * @brief  获取指定的 RTC 闹钟标志位状态。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待查询的 RTC 闹钟标志位，可取：
  *            @arg RTC_FLAG_ALRAF
  * @retval 标志位状态（SET 或 RESET）
  */
#define __HAL_RTC_ALARM_GET_FLAG(__HANDLE__, __FLAG__)        (((((__HANDLE__)->Instance->CRL) & (__FLAG__)) != RESET)? SET : RESET)

/**
  * @brief  检查指定的 RTC 闹钟中断标志是否已置位。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待检查的 RTC 闹钟中断源，可取：
  *            @arg RTC_IT_ALRA: 闹钟 A 中断
  * @retval 中断标志状态（SET 或 RESET）
  */
#define __HAL_RTC_ALARM_GET_IT(__HANDLE__, __INTERRUPT__)        (((((__HANDLE__)->Instance->CRL) & (__INTERRUPT__)) != RESET)? SET : RESET)

/**
  * @brief  清除 RTC 闹钟挂起标志位。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待清除的 RTC 闹钟标志位，可取：
  *            @arg RTC_FLAG_ALRAF
  * @retval 无
  */
#define __HAL_RTC_ALARM_CLEAR_FLAG(__HANDLE__, __FLAG__)      ((__HANDLE__)->Instance->CRL) &= ~(__FLAG__)

/**
  * @brief  使能闹钟外部中断线 EXTI 17 的中断屏蔽位。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_IT()                  SET_BIT(EXTI->IMR, RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  禁用闹钟外部中断线 EXTI 17 的中断屏蔽位。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_IT()                 CLEAR_BIT(EXTI->IMR, RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  使能闹钟外部中断线 EXTI 17 的事件屏蔽位（用于唤醒低功耗模式）。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_EVENT()               SET_BIT(EXTI->EMR, RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  禁用闹钟外部中断线 EXTI 17 的事件屏蔽位。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_EVENT()              CLEAR_BIT(EXTI->EMR, RTC_EXTI_LINE_ALARM_EVENT)


/**
  * @brief  配置闹钟 EXTI 17 线为下降沿触发。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_FALLING_EDGE()        SET_BIT(EXTI->FTSR, RTC_EXTI_LINE_ALARM_EVENT)


/**
  * @brief  禁用闹钟 EXTI 17 线的下降沿触发。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_FALLING_EDGE()       CLEAR_BIT(EXTI->FTSR, RTC_EXTI_LINE_ALARM_EVENT)


/**
  * @brief  配置闹钟 EXTI 17 线为上升沿触发。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_RISING_EDGE()         SET_BIT(EXTI->RTSR, RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  禁用闹钟 EXTI 17 线的上升沿触发。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_RISING_EDGE()        CLEAR_BIT(EXTI->RTSR, RTC_EXTI_LINE_ALARM_EVENT)

/**
  * @brief  配置闹钟 EXTI 17 线为上升沿与下降沿双边沿触发。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_ENABLE_RISING_FALLING_EDGE()      \
do{                                                            \
    __HAL_RTC_ALARM_EXTI_ENABLE_RISING_EDGE();                 \
    __HAL_RTC_ALARM_EXTI_ENABLE_FALLING_EDGE();                \
  } while(0U)

/**
  * @brief  禁用闹钟 EXTI 17 线的上升沿与下降沿双边沿触发。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_DISABLE_RISING_FALLING_EDGE()      \
do{                                                             \
    __HAL_RTC_ALARM_EXTI_DISABLE_RISING_EDGE();                 \
    __HAL_RTC_ALARM_EXTI_DISABLE_FALLING_EDGE();                \
  } while(0U)

/**
  * @brief  检查闹钟 EXTI 17 线的中断挂起标志是否置位。
  * @retval EXTI 闹钟线挂起状态。
  */
#define __HAL_RTC_ALARM_EXTI_GET_FLAG()                   (EXTI->PR & (RTC_EXTI_LINE_ALARM_EVENT))

/**
  * @brief  清除闹钟 EXTI 17 线的中断挂起标志。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_CLEAR_FLAG()                 (EXTI->PR = (RTC_EXTI_LINE_ALARM_EVENT))

/**
  * @brief  在闹钟 EXTI 17 线上产生一次软件中断。
  * @retval 无。
  */
#define __HAL_RTC_ALARM_EXTI_GENERATE_SWIT()              SET_BIT(EXTI->SWIER, RTC_EXTI_LINE_ALARM_EVENT)
/**
  * @}
  */

/* 包含 RTC HAL 扩展模块头文件 */
#include "stm32f1xx_hal_rtc_ex.h"

/* 导出函数声明 --------------------------------------------------------------*/
/** @addtogroup RTC_Exported_Functions
  * @{
  */


/* 初始化与反初始化函数 ******************************************************/
/** @addtogroup RTC_Exported_Functions_Group1
  * @{
  */
HAL_StatusTypeDef HAL_RTC_Init(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTC_DeInit(RTC_HandleTypeDef *hrtc);
void              HAL_RTC_MspInit(RTC_HandleTypeDef *hrtc);
void              HAL_RTC_MspDeInit(RTC_HandleTypeDef *hrtc);

/* 回调注册与注销函数 ********************************************************/
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL_RTC_RegisterCallback(RTC_HandleTypeDef *hrtc, HAL_RTC_CallbackIDTypeDef CallbackID, pRTC_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_RTC_UnRegisterCallback(RTC_HandleTypeDef *hrtc, HAL_RTC_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */
/**
  * @}
  */

/* RTC 时间与日期操作函数 ****************************************************/
/** @addtogroup RTC_Exported_Functions_Group2
  * @{
  */
HAL_StatusTypeDef HAL_RTC_SetTime(RTC_HandleTypeDef *hrtc, RTC_TimeTypeDef *sTime, uint32_t Format);
HAL_StatusTypeDef HAL_RTC_GetTime(RTC_HandleTypeDef *hrtc, RTC_TimeTypeDef *sTime, uint32_t Format);
HAL_StatusTypeDef HAL_RTC_SetDate(RTC_HandleTypeDef *hrtc, RTC_DateTypeDef *sDate, uint32_t Format);
HAL_StatusTypeDef HAL_RTC_GetDate(RTC_HandleTypeDef *hrtc, RTC_DateTypeDef *sDate, uint32_t Format);
/**
  * @}
  */

/* RTC 闹钟操作函数 **********************************************************/
/** @addtogroup RTC_Exported_Functions_Group3
  * @{
  */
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

/* 外设状态查询函数 **********************************************************/
/** @addtogroup RTC_Exported_Functions_Group4
  * @{
  */
HAL_RTCStateTypeDef HAL_RTC_GetState(RTC_HandleTypeDef *hrtc);
/**
  * @}
  */

/* 外设控制函数 **************************************************************/
/** @addtogroup RTC_Exported_Functions_Group5
  * @{
  */
HAL_StatusTypeDef   HAL_RTC_WaitForSynchro(RTC_HandleTypeDef *hrtc);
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

#endif /* __STM32F1xx_HAL_RTC_H */
