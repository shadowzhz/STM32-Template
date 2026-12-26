/**
  ******************************************************************************
  * @file    stm32f4xx_hal_adc.h
  * @author  MCD Application Team
  * @brief   ADC HAL 驱动库函数原型与配置定义头文件。
  * @note    【STM32F407 硬件特性与避坑】
  *          - F407 具备 3 个独立/可协同的 12 位 ADC（支持 12/10/8/6 位分辨率），挂载在 APB2（84MHz）。
  *          - ADCCLK 时钟上限为 36MHz：在 84MHz APB2 下禁止使用 2 分频（42MHz 超频），
  *            至少需配置为 4 分频（ADC_CLOCK_SYNC_PCLK_DIV4，得 21MHz）。
  *          - 与 F1 系列不同，F407 无软件校准函数 HAL_ADCEx_Calibration_Start()。
  *          - 多通道扫描必须配合 DMA 使用（否则规则组单一 DR 寄存器会被后续通道覆盖），
  *            且 DMA 目标缓冲区严禁放置在 CCMRAM（DMA 总线无法访问 CCMRAM）。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* 防止递归包含 -------------------------------------*/
#ifndef __STM32F4xx_ADC_H
#define __STM32F4xx_ADC_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/* 包含底层 LL 驱动 */
#include "stm32f4xx_ll_adc.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup ADC
  * @{
  */

/* 导出类型 ------------------------------------------------------------*/
/** @defgroup ADC_Exported_Types ADC 导出类型
  * @{
  */

/**
  * @brief  ADC 及规则组初始化结构体定义
  * @note   结构体成员按作用范围分为两类：
  *          - 整个 ADC 级（同时影响规则组与注入组）：ClockPrescaler、Resolution、ScanConvMode、DataAlign、EOCSelection。
  *          - 规则组级：ContinuousConvMode、NbrOfConversion、DiscontinuousConvMode、NbrOfDiscConversion、
  *            ExternalTrigConvEdge、ExternalTrigConv、DMAContinuousRequests。
  * @note   调用 HAL_ADC_Init() 设置参数受 ADC 状态限制：
  *          - 所有参数：ADC 禁用时均可修改；
  *          - 除 Resolution、ScanConvMode、DiscontinuousConvMode、NbrOfDiscConversion 外：
  *            ADC 已使能但规则组无正在进行的转换时可修改；
  *          - ExternalTrigConv 与 ExternalTrigConvEdge：ADC 使能且正在转换时也可修改。
  *         若当前 ADC 状态不满足修改条件，对应参数设置会被静默跳过而不报错。
  */
typedef struct
{
  uint32_t ClockPrescaler;               /*!< 选择 ADC 时钟预分频系数（所有 ADC 共用）。
                                              参数取值：@ref ADC_ClockPrescaler。
                                              @warning F407 的 ADCCLK 上限为 36MHz；APB2 为 84MHz 时至少选
                                                       ADC_CLOCK_SYNC_PCLK_DIV4（21MHz），切勿选 DIV2（42MHz 超频）。 */
  uint32_t Resolution;                   /*!< 配置 ADC 转换分辨率（12/10/8/6 位）。
                                              参数取值：@ref ADC_Resolution */
  uint32_t DataAlign;                    /*!< 指定 ADC 数据对齐方式：
                                              - 右对齐（默认）：MSB 在 bit11，LSB 在 bit0；
                                              - 左对齐：规则组 MSB 在 bit15、LSB 在 bit4；注入组因可能带符号偏移，MSB 在 bit14、LSB 在 bit3。
                                              参数取值：@ref ADC_Data_align */
  uint32_t ScanConvMode;                 /*!< 配置规则组与注入组的序列扫描模式。
                                              - DISABLE：单通道模式（仅转换 Rank 1，忽略 NbrOfConversion）；
                                              - ENABLE：按 Rank 1 -> Rank n 顺序扫描多通道。
                                              @warning 多通道扫描必须配合 DMA 使用，否则 DR 会被后续通道覆盖；
                                                       DMA 缓冲区严禁放在 CCMRAM。
                                              参数取值：ENABLE 或 DISABLE。 */
  uint32_t EOCSelection;                 /*!< 指定轮询/中断模式下 EOC（转换结束）标志的产生时机：单通道结束或整组序列结束。
                                              参数取值：@ref ADC_EOCSelection。
                                              @note 对注入组，硬件仅在序列全部结束时产生 JEOC；因此选单通道 EOC 时，
                                                    注入组不宜用于中断模式。
                                              @note 若需检测数据溢出（Overrun），请配合中断模式（单通道 EOC）或 DMA 模式使用。 */
  FunctionalState ContinuousConvMode;    /*!< 指定规则组在触发后执行单次转换（DISABLE）还是连续转换（ENABLE）。
                                              参数取值：ENABLE 或 DISABLE。 */
  uint32_t NbrOfConversion;              /*!< 规则组序列器需要转换的通道总数（1~16）。
                                              多通道扫描需开启 ScanConvMode。 */
  FunctionalState DiscontinuousConvMode; /*!< 指定规则组是否启用间断转换模式（将主序列拆分为若干子序列分次触发）。
                                              仅在开启 ScanConvMode 且关闭 ContinuousConvMode 时有效。
                                              参数取值：ENABLE 或 DISABLE。 */
  uint32_t NbrOfDiscConversion;          /*!< 间断模式下每次触发转换的通道数（1~8）。
                                              仅当 DiscontinuousConvMode 为 ENABLE 时生效。 */
  uint32_t ExternalTrigConv;             /*!< 选择启动规则组转换的外部触发事件。
                                              设为 ADC_SOFTWARE_START 表示禁用外部触发（仅软件触发）。
                                              参数取值：@ref ADC_External_trigger_Source_Regular */
  uint32_t ExternalTrigConvEdge;         /*!< 选择规则组外部触发的有效边沿。
                                              若触发源设为 ADC_SOFTWARE_START，则忽略本参数。
                                              参数取值：@ref ADC_External_trigger_edge_Regular */
  FunctionalState DMAContinuousRequests; /*!< 指定 DMA 请求为单次模式（达到转换数量后停止）还是连续模式（持续发出 DMA 请求）。
                                              @note 设为 ENABLE 时，DMA 必须配置为循环模式（Circular），否则缓冲区写满后将触发 OVR 溢出。
                                              @note 须在规则组和注入组均无进行中的转换时修改。
                                              参数取值：ENABLE 或 DISABLE。 */
} ADC_InitTypeDef;



/**
  * @brief  ADC 规则组单通道配置结构体定义
  * @note   调用 HAL_ADC_ConfigChannel() 时，ADC 须处于禁用状态或规则组无正在进行的转换。
  */
typedef struct
{
  uint32_t Channel;                /*!< 指定待配置到规则组的 ADC 通道。
                                        参数取值：@ref ADC_channels */
  uint32_t Rank;                   /*!< 指定该通道在规则组序列中的序号（1~16）。 */
  uint32_t SamplingTime;           /*!< 所选通道的采样时间（单位：ADC 时钟周期）。
                                        总转换时间 = 采样时间 + 逐次逼近时间（12 位 12 周期，10 位 11 周期，8 位 9 周期，6 位 7 周期）。
                                        参数取值：@ref ADC_sampling_times。
                                        @warning 采样时间为通道级属性，规则组与注入组共用同一通道时以最后配置为准。
                                        @note 使用内部通道（VrefInt/Vbat/TempSensor）时须满足数据手册最小采样时间要求（约 4us~10us 以上）。 */
  uint32_t Offset;                 /*!< 保留字段，通常设为 0 */
} ADC_ChannelConfTypeDef;

/**
  * @brief  ADC 模拟看门狗配置结构体定义
  */
typedef struct
{
  uint32_t WatchdogMode;      /*!< 配置 ADC 模拟看门狗监测模式。
                                   参数取值：@ref ADC_analog_watchdog_selection */
  uint32_t HighThreshold;     /*!< 模拟看门狗上限阈值（12 位值，0x000~0xFFF）。 */
  uint32_t LowThreshold;      /*!< 模拟看门狗下限阈值（12 位值，0x000~0xFFF）。 */
  uint32_t Channel;           /*!< 配置模拟看门狗监测的 ADC 通道（仅单通道监测模式下有效）。
                                   参数取值：@ref ADC_channels */
  FunctionalState ITMode;     /*!< 指定模拟看门狗工作在中断模式（ENABLE）还是轮询模式（DISABLE）。 */
  uint32_t WatchdogNumber;    /*!< 保留字段，通常设为 0 */
} ADC_AnalogWDGConfTypeDef;

/**
  * @brief  HAL ADC 状态机：ADC 状态位域定义
  */
/* ADC 全局状态 */
/** @brief ADC 尚未初始化或已禁用 */
#define HAL_ADC_STATE_RESET             0x00000000U
/** @brief ADC 外设已就绪 */
#define HAL_ADC_STATE_READY             0x00000001U
/** @brief ADC 内部处理中（初始化等） */
#define HAL_ADC_STATE_BUSY_INTERNAL     0x00000002U
/** @brief 发生超时 */
#define HAL_ADC_STATE_TIMEOUT           0x00000004U

/* ADC 错误状态 */
/** @brief 发生内部错误 */
#define HAL_ADC_STATE_ERROR_INTERNAL    0x00000010U
/** @brief 发生配置错误 */
#define HAL_ADC_STATE_ERROR_CONFIG      0x00000020U
/** @brief 发生 DMA 传输错误 */
#define HAL_ADC_STATE_ERROR_DMA         0x00000040U

/* ADC 规则组状态 */
/** @brief 规则组转换正在进行或待触发（连续模式、外部触发或主控模式等） */
#define HAL_ADC_STATE_REG_BUSY          0x00000100U
/** @brief 规则组转换数据可用 */
#define HAL_ADC_STATE_REG_EOC           0x00000200U
/** @brief 规则组发生数据溢出（Overrun） */
#define HAL_ADC_STATE_REG_OVR           0x00000400U

/* ADC 注入组状态 */
/** @brief 注入组转换正在进行或待触发 */
#define HAL_ADC_STATE_INJ_BUSY          0x00001000U
/** @brief 注入组转换数据可用 */
#define HAL_ADC_STATE_INJ_EOC           0x00002000U

/* ADC 模拟看门狗状态 */
/** @brief 模拟看门狗 1 触发越窗事件 */
#define HAL_ADC_STATE_AWD1              0x00010000U
/** @brief 模拟看门狗 2 越窗（STM32F4 不支持） */
#define HAL_ADC_STATE_AWD2              0x00020000U
/** @brief 模拟看门狗 3 越窗（STM32F4 不支持） */
#define HAL_ADC_STATE_AWD3              0x00040000U

/* ADC 多模式状态 */
/** @brief 多 ADC 从机状态（本标志位在 STM32F4 驱动中未使用） */
#define HAL_ADC_STATE_MULTIMODE_SLAVE   0x00100000U


/**
  * @brief  ADC 句柄结构体定义
  */
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
typedef struct __ADC_HandleTypeDef
#else
typedef struct
#endif
{
  ADC_TypeDef                   *Instance;                   /*!< 寄存器基地址 */

  ADC_InitTypeDef               Init;                        /*!< ADC 初始化配置参数 */

  __IO uint32_t                 NbrOfCurrentConversionRank;  /*!< 当前正在转换的规则组序号 */

  DMA_HandleTypeDef             *DMA_Handle;                 /*!< 关联的 DMA 句柄指针（缓冲区严禁放 CCMRAM） */

  HAL_LockTypeDef               Lock;                        /*!< ADC 互斥锁对象 */

  __IO uint32_t                 State;                       /*!< ADC 状态位域 */

  __IO uint32_t                 ErrorCode;                   /*!< ADC 错误码 */
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
  void (* ConvCpltCallback)(struct __ADC_HandleTypeDef *hadc);              /*!< 规则组转换完成回调 */
  void (* ConvHalfCpltCallback)(struct __ADC_HandleTypeDef *hadc);          /*!< DMA 半传输完成回调 */
  void (* LevelOutOfWindowCallback)(struct __ADC_HandleTypeDef *hadc);      /*!< 模拟看门狗 1 越窗回调 */
  void (* ErrorCallback)(struct __ADC_HandleTypeDef *hadc);                 /*!< 错误回调 */
  void (* InjectedConvCpltCallback)(struct __ADC_HandleTypeDef *hadc);      /*!< 注入组转换完成回调 */
  void (* MspInitCallback)(struct __ADC_HandleTypeDef *hadc);               /*!< MspInit 回调 */
  void (* MspDeInitCallback)(struct __ADC_HandleTypeDef *hadc);             /*!< MspDeInit 回调 */
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
} ADC_HandleTypeDef;

#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL ADC 回调 ID 枚举定义
  */
typedef enum
{
  HAL_ADC_CONVERSION_COMPLETE_CB_ID     = 0x00U,  /*!< 规则组转换完成回调 ID */
  HAL_ADC_CONVERSION_HALF_CB_ID         = 0x01U,  /*!< DMA 半传输完成回调 ID */
  HAL_ADC_LEVEL_OUT_OF_WINDOW_1_CB_ID   = 0x02U,  /*!< 模拟看门狗 1 越窗回调 ID */
  HAL_ADC_ERROR_CB_ID                   = 0x03U,  /*!< 错误回调 ID */
  HAL_ADC_INJ_CONVERSION_COMPLETE_CB_ID = 0x04U,  /*!< 注入组转换完成回调 ID */
  HAL_ADC_MSPINIT_CB_ID                 = 0x05U,  /*!< MspInit 回调 ID */
  HAL_ADC_MSPDEINIT_CB_ID               = 0x06U   /*!< MspDeInit 回调 ID */
} HAL_ADC_CallbackIDTypeDef;

/**
  * @brief  HAL ADC 回调函数指针定义
  */
typedef  void (*pADC_CallbackTypeDef)(ADC_HandleTypeDef *hadc); /*!< 指向 ADC 回调函数的指针 */

#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */

/**
  * @}
  */

/* 导出常量 --------------------------------------------------------*/
/** @defgroup ADC_Exported_Constants ADC 导出常量
  * @{
  */

/** @defgroup ADC_Error_Code ADC 错误码
  * @{
  */
/** @brief 无错误 */
#define HAL_ADC_ERROR_NONE        0x00U
/** @brief ADC IP 内部错误（时钟、使能/禁用或异常状态问题） */
#define HAL_ADC_ERROR_INTERNAL    0x01U
/** @brief 数据溢出（Overrun）错误 */
#define HAL_ADC_ERROR_OVR         0x02U
/** @brief DMA 传输错误 */
#define HAL_ADC_ERROR_DMA         0x04U
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
/** @brief 无效回调函数错误 */
#define HAL_ADC_ERROR_INVALID_CALLBACK  (0x10U)
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
/**
  * @}
  */


/** @defgroup ADC_ClockPrescaler  ADC 时钟预分频
  * @{
  */
/** @brief APB2 2 分频（注意：APB2=84MHz 时为 42MHz，超过 F407 ADCCLK 36MHz 上限！） */
#define ADC_CLOCK_SYNC_PCLK_DIV2    0x00000000U
/** @brief APB2 4 分频（APB2=84MHz 时得 21MHz，F407 常用推荐值） */
#define ADC_CLOCK_SYNC_PCLK_DIV4    ((uint32_t)ADC_CCR_ADCPRE_0)
/** @brief APB2 6 分频（APB2=84MHz 时得 14MHz） */
#define ADC_CLOCK_SYNC_PCLK_DIV6    ((uint32_t)ADC_CCR_ADCPRE_1)
/** @brief APB2 8 分频（APB2=84MHz 时得 10.5MHz） */
#define ADC_CLOCK_SYNC_PCLK_DIV8    ((uint32_t)ADC_CCR_ADCPRE)
/**
  * @}
  */

/** @defgroup ADC_delay_between_2_sampling_phases 交替采样两相间延迟
  * @{
  */
/** @brief 两次采样相位间隔 5 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_5CYCLES    0x00000000U
/** @brief 两次采样相位间隔 6 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_6CYCLES    ((uint32_t)ADC_CCR_DELAY_0)
/** @brief 两次采样相位间隔 7 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_7CYCLES    ((uint32_t)ADC_CCR_DELAY_1)
/** @brief 两次采样相位间隔 8 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_8CYCLES    ((uint32_t)(ADC_CCR_DELAY_1 | ADC_CCR_DELAY_0))
/** @brief 两次采样相位间隔 9 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_9CYCLES    ((uint32_t)ADC_CCR_DELAY_2)
/** @brief 两次采样相位间隔 10 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_10CYCLES   ((uint32_t)(ADC_CCR_DELAY_2 | ADC_CCR_DELAY_0))
/** @brief 两次采样相位间隔 11 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_11CYCLES   ((uint32_t)(ADC_CCR_DELAY_2 | ADC_CCR_DELAY_1))
/** @brief 两次采样相位间隔 12 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_12CYCLES   ((uint32_t)(ADC_CCR_DELAY_2 | ADC_CCR_DELAY_1 | ADC_CCR_DELAY_0))
/** @brief 两次采样相位间隔 13 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_13CYCLES   ((uint32_t)ADC_CCR_DELAY_3)
/** @brief 两次采样相位间隔 14 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_14CYCLES   ((uint32_t)(ADC_CCR_DELAY_3 | ADC_CCR_DELAY_0))
/** @brief 两次采样相位间隔 15 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_15CYCLES   ((uint32_t)(ADC_CCR_DELAY_3 | ADC_CCR_DELAY_1))
/** @brief 两次采样相位间隔 16 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_16CYCLES   ((uint32_t)(ADC_CCR_DELAY_3 | ADC_CCR_DELAY_1 | ADC_CCR_DELAY_0))
/** @brief 两次采样相位间隔 17 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_17CYCLES   ((uint32_t)(ADC_CCR_DELAY_3 | ADC_CCR_DELAY_2))
/** @brief 两次采样相位间隔 18 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_18CYCLES   ((uint32_t)(ADC_CCR_DELAY_3 | ADC_CCR_DELAY_2 | ADC_CCR_DELAY_0))
/** @brief 两次采样相位间隔 19 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_19CYCLES   ((uint32_t)(ADC_CCR_DELAY_3 | ADC_CCR_DELAY_2 | ADC_CCR_DELAY_1))
/** @brief 两次采样相位间隔 20 个 ADC 时钟周期 */
#define ADC_TWOSAMPLINGDELAY_20CYCLES   ((uint32_t)ADC_CCR_DELAY)
/**
  * @}
  */

/** @defgroup ADC_Resolution ADC 分辨率
  * @{
  */
/** @brief 12 位分辨率（满量程 0~4095，至少 15 个 ADC 周期/次） */
#define ADC_RESOLUTION_12B  0x00000000U
/** @brief 10 位分辨率（满量程 0~1023，至少 14 个 ADC 周期/次） */
#define ADC_RESOLUTION_10B  ((uint32_t)ADC_CR1_RES_0)
/** @brief 8 位分辨率（满量程 0~255，至少 12 个 ADC 周期/次） */
#define ADC_RESOLUTION_8B   ((uint32_t)ADC_CR1_RES_1)
/** @brief 6 位分辨率（满量程 0~63，至少 10 个 ADC 周期/次） */
#define ADC_RESOLUTION_6B   ((uint32_t)ADC_CR1_RES)
/**
  * @}
  */

/** @defgroup ADC_External_trigger_edge_Regular ADC 规则组外部触发边沿
  * @{
  */
/** @brief 禁用规则组外部触发 */
#define ADC_EXTERNALTRIGCONVEDGE_NONE           0x00000000U
/** @brief 上升沿触发 */
#define ADC_EXTERNALTRIGCONVEDGE_RISING         ((uint32_t)ADC_CR2_EXTEN_0)
/** @brief 下降沿触发 */
#define ADC_EXTERNALTRIGCONVEDGE_FALLING        ((uint32_t)ADC_CR2_EXTEN_1)
/** @brief 双边沿（上升和下降沿）触发 */
#define ADC_EXTERNALTRIGCONVEDGE_RISINGFALLING  ((uint32_t)ADC_CR2_EXTEN)
/**
  * @}
  */

/** @defgroup ADC_External_trigger_Source_Regular ADC 规则组外部触发源
  * @{
  */
/* 注：ADC_SOFTWARE_START 为 HAL 驱动为兼容其他 STM32 系列而定义的软件标志。 */
/** @brief 规则组触发源：TIM1 CC1 事件 */
#define ADC_EXTERNALTRIGCONV_T1_CC1    0x00000000U
/** @brief 规则组触发源：TIM1 CC2 事件 */
#define ADC_EXTERNALTRIGCONV_T1_CC2    ((uint32_t)ADC_CR2_EXTSEL_0)
/** @brief 规则组触发源：TIM1 CC3 事件 */
#define ADC_EXTERNALTRIGCONV_T1_CC3    ((uint32_t)ADC_CR2_EXTSEL_1)
/** @brief 规则组触发源：TIM2 CC2 事件 */
#define ADC_EXTERNALTRIGCONV_T2_CC2    ((uint32_t)(ADC_CR2_EXTSEL_1 | ADC_CR2_EXTSEL_0))
/** @brief 规则组触发源：TIM2 CC3 事件 */
#define ADC_EXTERNALTRIGCONV_T2_CC3    ((uint32_t)ADC_CR2_EXTSEL_2)
/** @brief 规则组触发源：TIM2 CC4 事件 */
#define ADC_EXTERNALTRIGCONV_T2_CC4    ((uint32_t)(ADC_CR2_EXTSEL_2 | ADC_CR2_EXTSEL_0))
/** @brief 规则组触发源：TIM2 TRGO 事件 */
#define ADC_EXTERNALTRIGCONV_T2_TRGO   ((uint32_t)(ADC_CR2_EXTSEL_2 | ADC_CR2_EXTSEL_1))
/** @brief 规则组触发源：TIM3 CC1 事件 */
#define ADC_EXTERNALTRIGCONV_T3_CC1    ((uint32_t)(ADC_CR2_EXTSEL_2 | ADC_CR2_EXTSEL_1 | ADC_CR2_EXTSEL_0))
/** @brief 规则组触发源：TIM3 TRGO 事件 */
#define ADC_EXTERNALTRIGCONV_T3_TRGO   ((uint32_t)ADC_CR2_EXTSEL_3)
/** @brief 规则组触发源：TIM4 CC4 事件 */
#define ADC_EXTERNALTRIGCONV_T4_CC4    ((uint32_t)(ADC_CR2_EXTSEL_3 | ADC_CR2_EXTSEL_0))
/** @brief 规则组触发源：TIM5 CC1 事件 */
#define ADC_EXTERNALTRIGCONV_T5_CC1    ((uint32_t)(ADC_CR2_EXTSEL_3 | ADC_CR2_EXTSEL_1))
/** @brief 规则组触发源：TIM5 CC2 事件 */
#define ADC_EXTERNALTRIGCONV_T5_CC2    ((uint32_t)(ADC_CR2_EXTSEL_3 | ADC_CR2_EXTSEL_1 | ADC_CR2_EXTSEL_0))
/** @brief 规则组触发源：TIM5 CC3 事件 */
#define ADC_EXTERNALTRIGCONV_T5_CC3    ((uint32_t)(ADC_CR2_EXTSEL_3 | ADC_CR2_EXTSEL_2))
/** @brief 规则组触发源：TIM8 CC1 事件 */
#define ADC_EXTERNALTRIGCONV_T8_CC1    ((uint32_t)(ADC_CR2_EXTSEL_3 | ADC_CR2_EXTSEL_2 | ADC_CR2_EXTSEL_0))
/** @brief 规则组触发源：TIM8 TRGO 事件 */
#define ADC_EXTERNALTRIGCONV_T8_TRGO   ((uint32_t)(ADC_CR2_EXTSEL_3 | ADC_CR2_EXTSEL_2 | ADC_CR2_EXTSEL_1))
/** @brief 规则组触发源：外部中断线 EXTI11 */
#define ADC_EXTERNALTRIGCONV_Ext_IT11  ((uint32_t)ADC_CR2_EXTSEL)
/** @brief 规则组软件触发（HAL 软件标志，禁用外部触发） */
#define ADC_SOFTWARE_START             ((uint32_t)ADC_CR2_EXTSEL + 1U)
/**
  * @}
  */

/** @defgroup ADC_Data_align ADC 数据对齐方式
  * @{
  */
/** @brief 数据右对齐（默认推荐） */
#define ADC_DATAALIGN_RIGHT      0x00000000U
/** @brief 数据左对齐 */
#define ADC_DATAALIGN_LEFT       ((uint32_t)ADC_CR2_ALIGN)
/**
  * @}
  */

/** @defgroup ADC_channels  ADC 通用通道编号
  * @{
  */
#define ADC_CHANNEL_0           0x00000000U
#define ADC_CHANNEL_1           ((uint32_t)ADC_CR1_AWDCH_0)
#define ADC_CHANNEL_2           ((uint32_t)ADC_CR1_AWDCH_1)
#define ADC_CHANNEL_3           ((uint32_t)(ADC_CR1_AWDCH_1 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_4           ((uint32_t)ADC_CR1_AWDCH_2)
#define ADC_CHANNEL_5           ((uint32_t)(ADC_CR1_AWDCH_2 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_6           ((uint32_t)(ADC_CR1_AWDCH_2 | ADC_CR1_AWDCH_1))
#define ADC_CHANNEL_7           ((uint32_t)(ADC_CR1_AWDCH_2 | ADC_CR1_AWDCH_1 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_8           ((uint32_t)ADC_CR1_AWDCH_3)
#define ADC_CHANNEL_9           ((uint32_t)(ADC_CR1_AWDCH_3 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_10          ((uint32_t)(ADC_CR1_AWDCH_3 | ADC_CR1_AWDCH_1))
#define ADC_CHANNEL_11          ((uint32_t)(ADC_CR1_AWDCH_3 | ADC_CR1_AWDCH_1 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_12          ((uint32_t)(ADC_CR1_AWDCH_3 | ADC_CR1_AWDCH_2))
#define ADC_CHANNEL_13          ((uint32_t)(ADC_CR1_AWDCH_3 | ADC_CR1_AWDCH_2 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_14          ((uint32_t)(ADC_CR1_AWDCH_3 | ADC_CR1_AWDCH_2 | ADC_CR1_AWDCH_1))
#define ADC_CHANNEL_15          ((uint32_t)(ADC_CR1_AWDCH_3 | ADC_CR1_AWDCH_2 | ADC_CR1_AWDCH_1 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_16          ((uint32_t)ADC_CR1_AWDCH_4)
#define ADC_CHANNEL_17          ((uint32_t)(ADC_CR1_AWDCH_4 | ADC_CR1_AWDCH_0))
#define ADC_CHANNEL_18          ((uint32_t)(ADC_CR1_AWDCH_4 | ADC_CR1_AWDCH_1))

/** @brief 内部参考电压通道 VREFINT（通道 17，典型值 1.21V） */
#define ADC_CHANNEL_VREFINT     ((uint32_t)ADC_CHANNEL_17)
/** @brief 备用电池电压通道 VBAT（通道 18，内部已分压） */
#define ADC_CHANNEL_VBAT        ((uint32_t)ADC_CHANNEL_18)
/**
  * @}
  */

/** @defgroup ADC_sampling_times  ADC 采样时间
  * @{
  */
/** @brief 采样时间 3 个 ADC 时钟周期（仅适合低内阻信号源） */
#define ADC_SAMPLETIME_3CYCLES    0x00000000U
/** @brief 采样时间 15 个 ADC 时钟周期 */
#define ADC_SAMPLETIME_15CYCLES   ((uint32_t)ADC_SMPR1_SMP10_0)
/** @brief 采样时间 28 个 ADC 时钟周期 */
#define ADC_SAMPLETIME_28CYCLES   ((uint32_t)ADC_SMPR1_SMP10_1)
/** @brief 采样时间 56 个 ADC 时钟周期 */
#define ADC_SAMPLETIME_56CYCLES   ((uint32_t)(ADC_SMPR1_SMP10_1 | ADC_SMPR1_SMP10_0))
/** @brief 采样时间 84 个 ADC 时钟周期 */
#define ADC_SAMPLETIME_84CYCLES   ((uint32_t)ADC_SMPR1_SMP10_2)
/** @brief 采样时间 112 个 ADC 时钟周期 */
#define ADC_SAMPLETIME_112CYCLES  ((uint32_t)(ADC_SMPR1_SMP10_2 | ADC_SMPR1_SMP10_0))
/** @brief 采样时间 144 个 ADC 时钟周期 */
#define ADC_SAMPLETIME_144CYCLES  ((uint32_t)(ADC_SMPR1_SMP10_2 | ADC_SMPR1_SMP10_1))
/** @brief 采样时间 480 个 ADC 时钟周期（高内阻信号源及内部温度/VrefInt 推荐） */
#define ADC_SAMPLETIME_480CYCLES  ((uint32_t)ADC_SMPR1_SMP10)
/**
  * @}
  */

/** @defgroup ADC_EOCSelection ADC 转换结束标志选择
  * @{
  */
/** @brief 整组规则序列转换结束时置位 EOC */
#define ADC_EOC_SEQ_CONV              0x00000000U
/** @brief 每个单独通道转换结束时置位 EOC */
#define ADC_EOC_SINGLE_CONV           0x00000001U
/** @brief 保留宏（未来扩展用） */
#define ADC_EOC_SINGLE_SEQ_CONV       0x00000002U
/**
  * @}
  */

/** @defgroup ADC_Event_type ADC 事件类型
  * @{
  */
/** @brief 模拟看门狗越窗事件 */
#define ADC_AWD_EVENT             ((uint32_t)ADC_FLAG_AWD)
/** @brief 数据溢出（Overrun）事件 */
#define ADC_OVR_EVENT             ((uint32_t)ADC_FLAG_OVR)
/**
  * @}
  */

/** @defgroup ADC_analog_watchdog_selection ADC 模拟看门狗模式选择
  * @{
  */
/** @brief 监测单个规则通道 */
#define ADC_ANALOGWATCHDOG_SINGLE_REG         ((uint32_t)(ADC_CR1_AWDSGL | ADC_CR1_AWDEN))
/** @brief 监测单个注入通道 */
#define ADC_ANALOGWATCHDOG_SINGLE_INJEC       ((uint32_t)(ADC_CR1_AWDSGL | ADC_CR1_JAWDEN))
/** @brief 同时监测单个规则与单个注入通道 */
#define ADC_ANALOGWATCHDOG_SINGLE_REGINJEC    ((uint32_t)(ADC_CR1_AWDSGL | ADC_CR1_AWDEN | ADC_CR1_JAWDEN))
/** @brief 监测全部规则通道 */
#define ADC_ANALOGWATCHDOG_ALL_REG            ((uint32_t)ADC_CR1_AWDEN)
/** @brief 监测全部注入通道 */
#define ADC_ANALOGWATCHDOG_ALL_INJEC          ((uint32_t)ADC_CR1_JAWDEN)
/** @brief 监测全部规则与注入通道 */
#define ADC_ANALOGWATCHDOG_ALL_REGINJEC       ((uint32_t)(ADC_CR1_AWDEN | ADC_CR1_JAWDEN))
/** @brief 禁用模拟看门狗 */
#define ADC_ANALOGWATCHDOG_NONE               0x00000000U
/**
  * @}
  */

/** @defgroup ADC_interrupts_definition ADC 中断定义
  * @{
  */
/** @brief 规则组转换结束中断 */
#define ADC_IT_EOC      ((uint32_t)ADC_CR1_EOCIE)
/** @brief 模拟看门狗越窗中断 */
#define ADC_IT_AWD      ((uint32_t)ADC_CR1_AWDIE)
/** @brief 注入组转换结束中断 */
#define ADC_IT_JEOC     ((uint32_t)ADC_CR1_JEOCIE)
/** @brief 数据溢出中断 */
#define ADC_IT_OVR      ((uint32_t)ADC_CR1_OVRIE)
/**
  * @}
  */

/** @defgroup ADC_flags_definition ADC 标志位定义
  * @{
  */
/** @brief 模拟看门狗越窗标志 */
#define ADC_FLAG_AWD    ((uint32_t)ADC_SR_AWD)
/** @brief 规则组转换结束标志 */
#define ADC_FLAG_EOC    ((uint32_t)ADC_SR_EOC)
/** @brief 注入组转换结束标志 */
#define ADC_FLAG_JEOC   ((uint32_t)ADC_SR_JEOC)
/** @brief 注入组转换已启动标志 */
#define ADC_FLAG_JSTRT  ((uint32_t)ADC_SR_JSTRT)
/** @brief 规则组转换已启动标志 */
#define ADC_FLAG_STRT   ((uint32_t)ADC_SR_STRT)
/** @brief 数据溢出标志 */
#define ADC_FLAG_OVR    ((uint32_t)ADC_SR_OVR)
/**
  * @}
  */

/** @defgroup ADC_channels_type ADC 通道组类型
  * @{
  */
/** @brief 全部通道 */
#define ADC_ALL_CHANNELS      0x00000001U
/** @brief 规则组通道（保留宏，未来扩展用） */
#define ADC_REGULAR_CHANNELS  0x00000002U
/** @brief 注入组通道（保留宏，未来扩展用） */
#define ADC_INJECTED_CHANNELS 0x00000003U
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ------------------------------------------------------------*/
/** @defgroup ADC_Exported_Macros ADC 导出宏
  * @{
  */

/** @brief 复位 ADC 句柄状态
  * @param  __HANDLE__ ADC 句柄
  * @retval None
  */
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
#define __HAL_ADC_RESET_HANDLE_STATE(__HANDLE__)                               \
  do{                                                                          \
     (__HANDLE__)->State = HAL_ADC_STATE_RESET;                               \
     (__HANDLE__)->MspInitCallback = NULL;                                     \
     (__HANDLE__)->MspDeInitCallback = NULL;                                   \
    } while(0)
#else
#define __HAL_ADC_RESET_HANDLE_STATE(__HANDLE__)                               \
  ((__HANDLE__)->State = HAL_ADC_STATE_RESET)
#endif

/**
  * @brief  使能 ADC 外设。
  * @param  __HANDLE__ ADC 句柄
  * @retval None
  */
#define __HAL_ADC_ENABLE(__HANDLE__) ((__HANDLE__)->Instance->CR2 |=  ADC_CR2_ADON)

/**
  * @brief  禁用 ADC 外设。
  * @param  __HANDLE__ ADC 句柄
  * @retval None
  */
#define __HAL_ADC_DISABLE(__HANDLE__) ((__HANDLE__)->Instance->CR2 &=  ~ADC_CR2_ADON)

/**
  * @brief  使能指定的 ADC 中断。
  * @param  __HANDLE__ ADC 句柄。
  * @param  __INTERRUPT__ 待使能的 ADC 中断。
  * @retval None
  */
#define __HAL_ADC_ENABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR1) |= (__INTERRUPT__))

/**
  * @brief  禁用指定的 ADC 中断。
  * @param  __HANDLE__ ADC 句柄。
  * @param  __INTERRUPT__ 待禁用的 ADC 中断。
  * @retval None
  */
#define __HAL_ADC_DISABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR1) &= ~(__INTERRUPT__))

/** @brief  检查指定的 ADC 中断源是否已使能。
  * @param  __HANDLE__ ADC 句柄。
  * @param  __INTERRUPT__ 待检查的 ADC 中断源。
  * @retval 中断使能状态（TRUE 或 FALSE）。
  */
#define __HAL_ADC_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)  (((__HANDLE__)->Instance->CR1 & (__INTERRUPT__)) == (__INTERRUPT__))

/**
  * @brief  清除 ADC 挂起的标志位。
  * @param  __HANDLE__ ADC 句柄。
  * @param  __FLAG__ 待清除的 ADC 标志位。
  * @retval None
  */
#define __HAL_ADC_CLEAR_FLAG(__HANDLE__, __FLAG__) (((__HANDLE__)->Instance->SR) = ~(__FLAG__))

/**
  * @brief  获取指定的 ADC 标志位状态。
  * @param  __HANDLE__ ADC 句柄。
  * @param  __FLAG__ 待查询的 ADC 标志位。
  * @retval 标志位状态。
  */
#define __HAL_ADC_GET_FLAG(__HANDLE__, __FLAG__) ((((__HANDLE__)->Instance->SR) & (__FLAG__)) == (__FLAG__))

/**
  * @}
  */

/* 包含 ADC HAL 扩展模块 */
#include "stm32f4xx_hal_adc_ex.h"

/* 导出函数 --------------------------------------------------------*/
/** @addtogroup ADC_Exported_Functions
  * @{
  */

/** @addtogroup ADC_Exported_Functions_Group1
  * @{
  */
/* 初始化与反初始化函数 ***********************************/
HAL_StatusTypeDef HAL_ADC_Init(ADC_HandleTypeDef *hadc);
HAL_StatusTypeDef HAL_ADC_DeInit(ADC_HandleTypeDef *hadc);
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc);
void HAL_ADC_MspDeInit(ADC_HandleTypeDef *hadc);

#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
/* 回调注册/注销函数 ***********************************/
HAL_StatusTypeDef HAL_ADC_RegisterCallback(ADC_HandleTypeDef *hadc, HAL_ADC_CallbackIDTypeDef CallbackID, pADC_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_ADC_UnRegisterCallback(ADC_HandleTypeDef *hadc, HAL_ADC_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @addtogroup ADC_Exported_Functions_Group2
  * @{
  */
/* IO 操作函数 ******************************************************/
HAL_StatusTypeDef HAL_ADC_Start(ADC_HandleTypeDef *hadc);
HAL_StatusTypeDef HAL_ADC_Stop(ADC_HandleTypeDef *hadc);
HAL_StatusTypeDef HAL_ADC_PollForConversion(ADC_HandleTypeDef *hadc, uint32_t Timeout);

HAL_StatusTypeDef HAL_ADC_PollForEvent(ADC_HandleTypeDef *hadc, uint32_t EventType, uint32_t Timeout);

HAL_StatusTypeDef HAL_ADC_Start_IT(ADC_HandleTypeDef *hadc);
HAL_StatusTypeDef HAL_ADC_Stop_IT(ADC_HandleTypeDef *hadc);

void HAL_ADC_IRQHandler(ADC_HandleTypeDef *hadc);

HAL_StatusTypeDef HAL_ADC_Start_DMA(ADC_HandleTypeDef *hadc, uint32_t *pData, uint32_t Length);
HAL_StatusTypeDef HAL_ADC_Stop_DMA(ADC_HandleTypeDef *hadc);

uint32_t HAL_ADC_GetValue(ADC_HandleTypeDef *hadc);

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);
void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc);
void HAL_ADC_LevelOutOfWindowCallback(ADC_HandleTypeDef *hadc);
void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc);
/**
  * @}
  */

/** @addtogroup ADC_Exported_Functions_Group3
  * @{
  */
/* 外设控制函数 *************************************************/
HAL_StatusTypeDef HAL_ADC_ConfigChannel(ADC_HandleTypeDef *hadc, ADC_ChannelConfTypeDef *sConfig);
HAL_StatusTypeDef HAL_ADC_AnalogWDGConfig(ADC_HandleTypeDef *hadc, ADC_AnalogWDGConfTypeDef *AnalogWDGConfig);
/**
  * @}
  */

/** @addtogroup ADC_Exported_Functions_Group4
  * @{
  */
/* 外设状态与错误查询函数 ***************************************************/
uint32_t HAL_ADC_GetState(ADC_HandleTypeDef *hadc);
uint32_t HAL_ADC_GetError(ADC_HandleTypeDef *hadc);
/**
  * @}
  */

/**
  * @}
  */
/* 私有类型 -------------------------------------------------------------*/
/* 私有变量 ---------------------------------------------------------*/
/* 私有常量 ---------------------------------------------------------*/
/** @defgroup ADC_Private_Constants ADC 私有常量
  * @{
  */
/* ADC 上电稳定等待时间：数据手册最大值 1us（参数 tSTAB），单位 us */
#define ADC_STAB_DELAY_US               3U
/* 内部温度传感器上电稳定等待时间：数据手册最大值 10us（参数 tSTART），单位 us */
#define ADC_TEMPSENSOR_DELAY_US         10U
/**
  * @}
  */

/* 私有宏 ------------------------------------------------------------*/

/** @defgroup ADC_Private_Macros ADC 私有宏
  * @{
  */
/* 以下宏仅保留供 HAL 驱动内部使用，不建议用户应用代码直接调用 */

/**
  * @brief 检查 ADC 使能状态
  * @param __HANDLE__ ADC 句柄
  * @retval SET（已使能）或 RESET（已禁用）
  */
#define ADC_IS_ENABLE(__HANDLE__)                                              \
  ((( ((__HANDLE__)->Instance->SR & ADC_SR_ADONS) == ADC_SR_ADONS )            \
  ) ? SET : RESET)

/**
  * @brief 判断规则组触发源为软件触发还是外部触发。
  * @param __HANDLE__ ADC 句柄
  * @retval SET（软件触发）或 RESET（外部触发）
  */
#define ADC_IS_SOFTWARE_START_REGULAR(__HANDLE__)                              \
  (((__HANDLE__)->Instance->CR2 & ADC_CR2_EXTEN) == RESET)

/**
  * @brief 判断注入组触发源为软件触发还是外部触发。
  * @param __HANDLE__ ADC 句柄
  * @retval SET（软件触发）或 RESET（外部触发）
  */
#define ADC_IS_SOFTWARE_START_INJECTED(__HANDLE__)                             \
  (((__HANDLE__)->Instance->CR2 & ADC_CR2_JEXTEN) == RESET)

/**
  * @brief 同时清除并设置句柄状态寄存器中的指定位
  * @note  ADC_STATE_CLR_SET() 等价于通用宏 MODIFY_REG()
  * @retval None
  */
#define ADC_STATE_CLR_SET MODIFY_REG

/**
  * @brief 清除 ADC 错误码（复位为无错误）
  * @param __HANDLE__ ADC 句柄
  * @retval None
  */
#define ADC_CLEAR_ERRORCODE(__HANDLE__)                                        \
  ((__HANDLE__)->ErrorCode = HAL_ADC_ERROR_NONE)


#define IS_ADC_CLOCKPRESCALER(ADC_CLOCK)     (((ADC_CLOCK) == ADC_CLOCK_SYNC_PCLK_DIV2) || \
                                              ((ADC_CLOCK) == ADC_CLOCK_SYNC_PCLK_DIV4) || \
                                              ((ADC_CLOCK) == ADC_CLOCK_SYNC_PCLK_DIV6) || \
                                              ((ADC_CLOCK) == ADC_CLOCK_SYNC_PCLK_DIV8))
#define IS_ADC_SAMPLING_DELAY(DELAY) (((DELAY) == ADC_TWOSAMPLINGDELAY_5CYCLES)  || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_6CYCLES)  || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_7CYCLES)  || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_8CYCLES)  || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_9CYCLES)  || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_10CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_11CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_12CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_13CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_14CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_15CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_16CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_17CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_18CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_19CYCLES) || \
                                      ((DELAY) == ADC_TWOSAMPLINGDELAY_20CYCLES))
#define IS_ADC_RESOLUTION(RESOLUTION) (((RESOLUTION) == ADC_RESOLUTION_12B) || \
                                       ((RESOLUTION) == ADC_RESOLUTION_10B) || \
                                       ((RESOLUTION) == ADC_RESOLUTION_8B)  || \
                                       ((RESOLUTION) == ADC_RESOLUTION_6B))
#define IS_ADC_EXT_TRIG_EDGE(EDGE) (((EDGE) == ADC_EXTERNALTRIGCONVEDGE_NONE)    || \
                                    ((EDGE) == ADC_EXTERNALTRIGCONVEDGE_RISING)  || \
                                    ((EDGE) == ADC_EXTERNALTRIGCONVEDGE_FALLING) || \
                                    ((EDGE) == ADC_EXTERNALTRIGCONVEDGE_RISINGFALLING))
#define IS_ADC_EXT_TRIG(REGTRIG) (((REGTRIG) == ADC_EXTERNALTRIGCONV_T1_CC1)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T1_CC2)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T1_CC3)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T2_CC2)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T2_CC3)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T2_CC4)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T2_TRGO) || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T3_CC1)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T3_TRGO) || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T4_CC4)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T5_CC1)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T5_CC2)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T5_CC3)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T8_CC1)  || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_T8_TRGO) || \
                                  ((REGTRIG) == ADC_EXTERNALTRIGCONV_Ext_IT11)|| \
                                  ((REGTRIG) == ADC_SOFTWARE_START))
#define IS_ADC_DATA_ALIGN(ALIGN) (((ALIGN) == ADC_DATAALIGN_RIGHT) || \
                                  ((ALIGN) == ADC_DATAALIGN_LEFT))
#define IS_ADC_SAMPLE_TIME(TIME) (((TIME) == ADC_SAMPLETIME_3CYCLES)   || \
                                  ((TIME) == ADC_SAMPLETIME_15CYCLES)  || \
                                  ((TIME) == ADC_SAMPLETIME_28CYCLES)  || \
                                  ((TIME) == ADC_SAMPLETIME_56CYCLES)  || \
                                  ((TIME) == ADC_SAMPLETIME_84CYCLES)  || \
                                  ((TIME) == ADC_SAMPLETIME_112CYCLES) || \
                                  ((TIME) == ADC_SAMPLETIME_144CYCLES) || \
                                  ((TIME) == ADC_SAMPLETIME_480CYCLES))
#define IS_ADC_EOCSelection(EOCSelection) (((EOCSelection) == ADC_EOC_SINGLE_CONV)   || \
                                           ((EOCSelection) == ADC_EOC_SEQ_CONV)  || \
                                           ((EOCSelection) == ADC_EOC_SINGLE_SEQ_CONV))
#define IS_ADC_EVENT_TYPE(EVENT) (((EVENT) == ADC_AWD_EVENT) || \
                                  ((EVENT) == ADC_OVR_EVENT))
#define IS_ADC_ANALOG_WATCHDOG(WATCHDOG) (((WATCHDOG) == ADC_ANALOGWATCHDOG_SINGLE_REG)        || \
                                          ((WATCHDOG) == ADC_ANALOGWATCHDOG_SINGLE_INJEC)      || \
                                          ((WATCHDOG) == ADC_ANALOGWATCHDOG_SINGLE_REGINJEC)   || \
                                          ((WATCHDOG) == ADC_ANALOGWATCHDOG_ALL_REG)           || \
                                          ((WATCHDOG) == ADC_ANALOGWATCHDOG_ALL_INJEC)         || \
                                          ((WATCHDOG) == ADC_ANALOGWATCHDOG_ALL_REGINJEC)      || \
                                          ((WATCHDOG) == ADC_ANALOGWATCHDOG_NONE))
#define IS_ADC_CHANNELS_TYPE(CHANNEL_TYPE) (((CHANNEL_TYPE) == ADC_ALL_CHANNELS) || \
                                            ((CHANNEL_TYPE) == ADC_REGULAR_CHANNELS) || \
                                            ((CHANNEL_TYPE) == ADC_INJECTED_CHANNELS))
#define IS_ADC_THRESHOLD(THRESHOLD) ((THRESHOLD) <= 0xFFFU)

#define IS_ADC_REGULAR_LENGTH(LENGTH) (((LENGTH) >= 1U) && ((LENGTH) <= 16U))
#define IS_ADC_REGULAR_RANK(RANK) (((RANK) >= 1U) && ((RANK) <= (16U)))
#define IS_ADC_REGULAR_DISC_NUMBER(NUMBER) (((NUMBER) >= 1U) && ((NUMBER) <= 8U))
#define IS_ADC_RANGE(RESOLUTION, ADC_VALUE)                                     \
   ((((RESOLUTION) == ADC_RESOLUTION_12B) && ((ADC_VALUE) <= 0x0FFFU)) || \
    (((RESOLUTION) == ADC_RESOLUTION_10B) && ((ADC_VALUE) <= 0x03FFU)) || \
    (((RESOLUTION) == ADC_RESOLUTION_8B)  && ((ADC_VALUE) <= 0x00FFU)) || \
    (((RESOLUTION) == ADC_RESOLUTION_6B)  && ((ADC_VALUE) <= 0x003FU)))

/**
  * @brief  设置 ADC 规则组序列长度编码。
  * @param  _NbrOfConversion_ 规则组序列长度（1~16）。
  * @retval SQR1 寄存器位域值。
  */
#define ADC_SQR1(_NbrOfConversion_) (((_NbrOfConversion_) - (uint8_t)1U) << 20U)

/**
  * @brief  设置通道 10~18 的采样时间位域。
  * @param  _SAMPLETIME_ 采样时间参数。
  * @param  _CHANNELNB_ 通道编号。
  * @retval SMPR1 寄存器位域值。
  */
#define ADC_SMPR1(_SAMPLETIME_, _CHANNELNB_) ((_SAMPLETIME_) << (3U * (((uint32_t)((uint16_t)(_CHANNELNB_))) - 10U)))

/**
  * @brief  设置通道 0~9 的采样时间位域。
  * @param  _SAMPLETIME_ 采样时间参数。
  * @param  _CHANNELNB_ 通道编号。
  * @retval SMPR2 寄存器位域值。
  */
#define ADC_SMPR2(_SAMPLETIME_, _CHANNELNB_) ((_SAMPLETIME_) << (3U * ((uint32_t)((uint16_t)(_CHANNELNB_)))))

/**
  * @brief  设置规则组序号 1~6 对应的 SQR3 位域。
  * @param  _CHANNELNB_ 通道编号。
  * @param  _RANKNB_ 序号。
  * @retval SQR3 寄存器位域值。
  */
#define ADC_SQR3_RK(_CHANNELNB_, _RANKNB_) (((uint32_t)((uint16_t)(_CHANNELNB_))) << (5U * ((_RANKNB_) - 1U)))

/**
  * @brief  设置规则组序号 7~12 对应的 SQR2 位域。
  * @param  _CHANNELNB_ 通道编号。
  * @param  _RANKNB_ 序号。
  * @retval SQR2 寄存器位域值。
  */
#define ADC_SQR2_RK(_CHANNELNB_, _RANKNB_) (((uint32_t)((uint16_t)(_CHANNELNB_))) << (5U * ((_RANKNB_) - 7U)))

/**
  * @brief  设置规则组序号 13~16 对应的 SQR1 位域。
  * @param  _CHANNELNB_ 通道编号。
  * @param  _RANKNB_ 序号。
  * @retval SQR1 寄存器位域值。
  */
#define ADC_SQR1_RK(_CHANNELNB_, _RANKNB_) (((uint32_t)((uint16_t)(_CHANNELNB_))) << (5U * ((_RANKNB_) - 13U)))

/**
  * @brief  编码连续转换模式位。
  * @param  _CONTINUOUS_MODE_ 连续模式开关。
  * @retval CR2 CONT 位域值。
  */
#define ADC_CR2_CONTINUOUS(_CONTINUOUS_MODE_) ((_CONTINUOUS_MODE_) << 1U)

/**
  * @brief  编码规则组间断转换通道数。
  * @param  _NBR_DISCONTINUOUSCONV_ 间断转换个数（1~8）。
  * @retval CR1 DISCNUM 位域值。
  */
#define ADC_CR1_DISCONTINUOUS(_NBR_DISCONTINUOUSCONV_) (((_NBR_DISCONTINUOUSCONV_) - 1U) << ADC_CR1_DISCNUM_Pos)

/**
  * @brief  编码扫描模式使能位。
  * @param  _SCANCONV_MODE_ 扫描模式开关。
  * @retval CR1 SCAN 位域值。
  */
#define ADC_CR1_SCANCONV(_SCANCONV_MODE_) ((_SCANCONV_MODE_) << 8U)

/**
  * @brief  编码转换结束（EOC）选择位。
  * @param  _EOCSelection_MODE_ EOC 选择模式。
  * @retval CR2 EOCS 位域值。
  */
#define ADC_CR2_EOCSelection(_EOCSelection_MODE_) ((_EOCSelection_MODE_) << 10U)

/**
  * @brief  编码 DMA 连续请求使能位。
  * @param  _DMAContReq_MODE_ DMA 连续请求开关。
  * @retval CR2 DDS 位域值。
  */
#define ADC_CR2_DMAContReq(_DMAContReq_MODE_) ((_DMAContReq_MODE_) << 9U)

/**
  * @brief 读取 CR1 寄存器中的分辨率配置位。
  * @param __HANDLE__ ADC 句柄
  * @retval RES 位域值。
  */
#define ADC_GET_RESOLUTION(__HANDLE__) (((__HANDLE__)->Instance->CR1) & ADC_CR1_RES)

/**
  * @}
  */

/* 私有函数 ---------------------------------------------------------*/
/** @defgroup ADC_Private_Functions ADC 私有函数
  * @{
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

#endif /*__STM32F4xx_ADC_H */


