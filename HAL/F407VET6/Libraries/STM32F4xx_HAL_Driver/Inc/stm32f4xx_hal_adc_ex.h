/**
  ******************************************************************************
  * @file    stm32f4xx_hal_adc_ex.h
  * @author  MCD Application Team
  * @brief   ADC HAL 扩展模块头文件（注入组、多 ADC 协同模式与芯片专用通道）。
  * @note    【STM32F407 硬件特性与避坑】
  *          - F407 具备 3 个 12 位 ADC（支持 12/10/8/6 位分辨率），挂载于 APB2（84MHz）；
  *            ADCCLK 最高 36MHz，84MHz 下至少需 4 分频（得 21MHz）。
  *          - 与 F1 系列不同，F407 无软件自校准函数 HAL_ADCEx_Calibration_Start()。
  *          - 多通道扫描或双/三重 ADC 交替模式必须配合 DMA 使用，且 DMA 缓冲区严禁放在 CCMRAM。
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
#ifndef __STM32F4xx_ADC_EX_H
#define __STM32F4xx_ADC_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup ADCEx
  * @{
  */

/* 导出类型 ------------------------------------------------------------*/
/** @defgroup ADCEx_Exported_Types ADC 扩展导出类型
  * @{
  */

/**
  * @brief  ADC 注入组通道配置结构体定义
  * @note   结构体成员按作用范围分为两类：
  *          - 单通道级：InjectedChannel、InjectedRank、InjectedSamplingTime、InjectedOffset
  *          - 整个注入组级（影响注入组全部通道）：InjectedNbrOfConversion、InjectedDiscontinuousConvMode、
  *            AutoInjectedConv、ExternalTrigInjecConvEdge、ExternalTrigInjecConv
  * @note   调用 HAL_ADCEx_InjectedConfigChannel() 设置这些参数受 ADC 当前状态限制：
  *          - 所有参数：ADC 处于禁用状态时均可修改；
  *          - 除 InjectedDiscontinuousConvMode 和 AutoInjectedConv 外：ADC 已使能但注入组无正在进行的转换时可修改；
  *          - ExternalTrigInjecConv 与 ExternalTrigInjecConvEdge：ADC 使能且注入组正在转换时也可修改。
  */
typedef struct
{
  uint32_t InjectedChannel;                      /*!< 指定待配置的 ADC 注入通道。
                                                      参数取值：@ref ADC_channels 中的值。
                                                      @note 实际可用通道取决于芯片封装引脚，请查阅数据手册。 */
  uint32_t InjectedRank;                         /*!< 指定在注入组序列器中的转换序号（Rank 1~4）。
                                                      参数取值：@ref ADCEx_injected_rank。
                                                      @note 如需禁用某通道或调整顺序，可覆盖原 Rank 配置或调整转换总数。 */
  uint32_t InjectedSamplingTime;                 /*!< 所选通道的采样时间（单位：ADC 时钟周期）。
                                                      总转换时间 = 采样时间 + 逐次逼近时间（12 位 12 周期，10 位 11 周期，8 位 9 周期，6 位 7 周期）。
                                                      参数取值：@ref ADC_sampling_times。
                                                      @warning 采样时间是通道级属性，规则组与注入组共用同一通道时会以最后一次配置为准。
                                                      @note 使用内部通道（VrefInt/Vbat/TempSensor）时须满足手册最小采样时间要求（约 4us~10us 以上）。 */
  uint32_t InjectedOffset;                       /*!< 从原始转换结果中减去的偏移量（仅对注入组通道生效，须为非负值）。
                                                      根据分辨率（12/10/8/6 位），范围分别为 0x000~0xFFF / 0x3FF / 0xFF / 0x3F。 */
  uint32_t InjectedNbrOfConversion;              /*!< 注入组序列中需要转换的通道总数（1~4）。
                                                      多通道扫描需开启 ScanConvMode。
                                                      @warning 此参数作用于整个注入组，配置单个通道时可能影响此前已配置的通道。 */
  FunctionalState InjectedDiscontinuousConvMode; /*!< 是否开启注入组间断转换模式（把序列拆分为逐个触发的子转换）。
                                                      仅在开启 ScanConvMode 且关闭连续模式时生效；注入组固定每次触发转换 1 个通道。
                                                      参数取值：ENABLE 或 DISABLE。
                                                      @warning 此参数作用于整个注入组。 */
  FunctionalState AutoInjectedConv;              /*!< 是否在规则组转换完成后自动触发注入组转换。
                                                      参数取值：ENABLE 或 DISABLE。
                                                      @note 开启自动注入时须关闭规则组和注入组的间断模式，且注入组触发源必须设为软件触发（关闭外部触发）。
                                                      @note 若规则组使用 DMA 单次模式（Normal），DMA 完成时 JAUTO 会停止；如需持续生效请将 DMA 设为循环模式（Circular）。
                                                      @warning 此参数作用于整个注入组。 */
  uint32_t ExternalTrigInjecConv;                /*!< 选择启动注入组转换的外部触发事件。
                                                      设为 ADC_INJECTED_SOFTWARE_START 表示关闭外部触发（仅软件触发）。
                                                      参数取值：@ref ADCEx_External_trigger_Source_Injected。
                                                      @note 应在 ADC 禁用状态下修改；若在 ADC 使能时调用会被静默忽略且不报错。
                                                      @warning 此参数作用于整个注入组。 */
  uint32_t ExternalTrigInjecConvEdge;            /*!< 选择注入组外部触发的有效边沿。
                                                      参数取值：@ref ADCEx_External_trigger_edge_Injected。
                                                      若触发源为 ADC_INJECTED_SOFTWARE_START，则忽略本参数。
                                                      @warning 此参数作用于整个注入组。 */
} ADC_InjectionConfTypeDef;

/**
  * @brief  ADC 多模式（双/三重 ADC）配置结构体定义
  */
typedef struct
{
  uint32_t Mode;              /*!< 配置 ADC 工作在独立模式或多 ADC 协同模式。
                                   参数取值：@ref ADCEx_Common_mode */
  uint32_t DMAAccessMode;     /*!< 配置多 ADC 模式下的 DMA 访问模式。
                                   参数取值：@ref ADCEx_Direct_memory_access_mode_for_multi_mode */
  uint32_t TwoSamplingDelay;  /*!< 配置交替采样模式下两次采样相位之间的延迟。
                                   参数取值：@ref ADC_delay_between_2_sampling_phases */
} ADC_MultiModeTypeDef;

/**
  * @}
  */

/* 导出常量 --------------------------------------------------------*/
/** @defgroup ADCEx_Exported_Constants ADC 扩展导出常量
  * @{
  */

/** @defgroup ADCEx_Common_mode ADC 通用/多 ADC 工作模式
  * @{
  */
/** @brief 独立模式（各 ADC 互不关联） */
#define ADC_MODE_INDEPENDENT                  0x00000000U
/** @brief 双重 ADC：规则同步 + 注入同步模式 */
#define ADC_DUALMODE_REGSIMULT_INJECSIMULT    ((uint32_t)ADC_CCR_MULTI_0)
/** @brief 双重 ADC：规则同步 + 交替触发模式 */
#define ADC_DUALMODE_REGSIMULT_ALTERTRIG      ((uint32_t)ADC_CCR_MULTI_1)
/** @brief 双重 ADC：仅注入同步模式 */
#define ADC_DUALMODE_INJECSIMULT              ((uint32_t)(ADC_CCR_MULTI_2 | ADC_CCR_MULTI_0))
/** @brief 双重 ADC：仅规则同步模式 */
#define ADC_DUALMODE_REGSIMULT                ((uint32_t)(ADC_CCR_MULTI_2 | ADC_CCR_MULTI_1))
/** @brief 双重 ADC：交替（交错）模式 */
#define ADC_DUALMODE_INTERL                   ((uint32_t)(ADC_CCR_MULTI_2 | ADC_CCR_MULTI_1 | ADC_CCR_MULTI_0))
/** @brief 双重 ADC：仅交替触发模式 */
#define ADC_DUALMODE_ALTERTRIG                ((uint32_t)(ADC_CCR_MULTI_3 | ADC_CCR_MULTI_0))
/** @brief 三重 ADC：规则同步 + 注入同步模式 */
#define ADC_TRIPLEMODE_REGSIMULT_INJECSIMULT  ((uint32_t)(ADC_CCR_MULTI_4 | ADC_CCR_MULTI_0))
/** @brief 三重 ADC：规则同步 + 交替触发模式 */
#define ADC_TRIPLEMODE_REGSIMULT_AlterTrig    ((uint32_t)(ADC_CCR_MULTI_4 | ADC_CCR_MULTI_1))
/** @brief 三重 ADC：仅注入同步模式 */
#define ADC_TRIPLEMODE_INJECSIMULT            ((uint32_t)(ADC_CCR_MULTI_4 | ADC_CCR_MULTI_2 | ADC_CCR_MULTI_0))
/** @brief 三重 ADC：仅规则同步模式 */
#define ADC_TRIPLEMODE_REGSIMULT              ((uint32_t)(ADC_CCR_MULTI_4 | ADC_CCR_MULTI_2 | ADC_CCR_MULTI_1))
/** @brief 三重 ADC：交替（交错）模式 */
#define ADC_TRIPLEMODE_INTERL                 ((uint32_t)(ADC_CCR_MULTI_4 | ADC_CCR_MULTI_2 | ADC_CCR_MULTI_1 | ADC_CCR_MULTI_0))
/** @brief 三重 ADC：仅交替触发模式 */
#define ADC_TRIPLEMODE_ALTERTRIG              ((uint32_t)(ADC_CCR_MULTI_4 | ADC_CCR_MULTI_3 | ADC_CCR_MULTI_0))
/**
  * @}
  */

/** @defgroup ADCEx_Direct_memory_access_mode_for_multi_mode 多 ADC 模式 DMA 访问方式
  * @{
  */
/** @brief 禁用多 ADC DMA 模式 */
#define ADC_DMAACCESSMODE_DISABLED  0x00000000U
/** @brief 多 ADC DMA 模式 1（按半字逐个搬运：ADC1 -> ADC2 -> ADC3） */
#define ADC_DMAACCESSMODE_1         ((uint32_t)ADC_CCR_DMA_0)
/** @brief 多 ADC DMA 模式 2（按半字成对搬运：2&1 -> 1&3 -> 3&2） */
#define ADC_DMAACCESSMODE_2         ((uint32_t)ADC_CCR_DMA_1)
/** @brief 多 ADC DMA 模式 3（按字节成对搬运，适用于 8/6 位分辨率：2&1 -> 1&3 -> 3&2） */
#define ADC_DMAACCESSMODE_3         ((uint32_t)ADC_CCR_DMA)
/**
  * @}
  */

/** @defgroup ADCEx_External_trigger_edge_Injected ADC 注入组外部触发边沿
  * @{
  */
/** @brief 禁用注入组外部触发 */
#define ADC_EXTERNALTRIGINJECCONVEDGE_NONE           0x00000000U
/** @brief 上升沿触发注入组转换 */
#define ADC_EXTERNALTRIGINJECCONVEDGE_RISING         ((uint32_t)ADC_CR2_JEXTEN_0)
/** @brief 下降沿触发注入组转换 */
#define ADC_EXTERNALTRIGINJECCONVEDGE_FALLING        ((uint32_t)ADC_CR2_JEXTEN_1)
/** @brief 双边沿（上升和下降沿）触发注入组转换 */
#define ADC_EXTERNALTRIGINJECCONVEDGE_RISINGFALLING  ((uint32_t)ADC_CR2_JEXTEN)
/**
  * @}
  */

/** @defgroup ADCEx_External_trigger_Source_Injected ADC 注入组外部触发源
  * @{
  */
/** @brief 注入组触发源：TIM1 CC4 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T1_CC4           0x00000000U
/** @brief 注入组触发源：TIM1 TRGO 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T1_TRGO          ((uint32_t)ADC_CR2_JEXTSEL_0)
/** @brief 注入组触发源：TIM2 CC1 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T2_CC1           ((uint32_t)ADC_CR2_JEXTSEL_1)
/** @brief 注入组触发源：TIM2 TRGO 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T2_TRGO          ((uint32_t)(ADC_CR2_JEXTSEL_1 | ADC_CR2_JEXTSEL_0))
/** @brief 注入组触发源：TIM3 CC2 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T3_CC2           ((uint32_t)ADC_CR2_JEXTSEL_2)
/** @brief 注入组触发源：TIM3 CC4 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T3_CC4           ((uint32_t)(ADC_CR2_JEXTSEL_2 | ADC_CR2_JEXTSEL_0))
/** @brief 注入组触发源：TIM4 CC1 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T4_CC1           ((uint32_t)(ADC_CR2_JEXTSEL_2 | ADC_CR2_JEXTSEL_1))
/** @brief 注入组触发源：TIM4 CC2 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T4_CC2           ((uint32_t)(ADC_CR2_JEXTSEL_2 | ADC_CR2_JEXTSEL_1 | ADC_CR2_JEXTSEL_0))
/** @brief 注入组触发源：TIM4 CC3 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T4_CC3           ((uint32_t)ADC_CR2_JEXTSEL_3)
/** @brief 注入组触发源：TIM4 TRGO 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T4_TRGO          ((uint32_t)(ADC_CR2_JEXTSEL_3 | ADC_CR2_JEXTSEL_0))
/** @brief 注入组触发源：TIM5 CC4 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T5_CC4           ((uint32_t)(ADC_CR2_JEXTSEL_3 | ADC_CR2_JEXTSEL_1))
/** @brief 注入组触发源：TIM5 TRGO 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T5_TRGO          ((uint32_t)(ADC_CR2_JEXTSEL_3 | ADC_CR2_JEXTSEL_1 | ADC_CR2_JEXTSEL_0))
/** @brief 注入组触发源：TIM8 CC2 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T8_CC2           ((uint32_t)(ADC_CR2_JEXTSEL_3 | ADC_CR2_JEXTSEL_2))
/** @brief 注入组触发源：TIM8 CC3 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T8_CC3           ((uint32_t)(ADC_CR2_JEXTSEL_3 | ADC_CR2_JEXTSEL_2 | ADC_CR2_JEXTSEL_0))
/** @brief 注入组触发源：TIM8 CC4 事件 */
#define ADC_EXTERNALTRIGINJECCONV_T8_CC4           ((uint32_t)(ADC_CR2_JEXTSEL_3 | ADC_CR2_JEXTSEL_2 | ADC_CR2_JEXTSEL_1))
/** @brief 注入组触发源：外部中断线 EXTI15 */
#define ADC_EXTERNALTRIGINJECCONV_EXT_IT15         ((uint32_t)ADC_CR2_JEXTSEL)
/** @brief 注入组软件触发（HAL 兼容性软件标志，禁用外部触发） */
#define ADC_INJECTED_SOFTWARE_START                ((uint32_t)ADC_CR2_JEXTSEL + 1U)
/**
  * @}
  */

/** @defgroup ADCEx_injected_rank ADC 注入组序号
  * @{
  */
/** @brief 注入组序号 1 */
#define ADC_INJECTED_RANK_1    0x00000001U
/** @brief 注入组序号 2 */
#define ADC_INJECTED_RANK_2    0x00000002U
/** @brief 注入组序号 3 */
#define ADC_INJECTED_RANK_3    0x00000003U
/** @brief 注入组序号 4 */
#define ADC_INJECTED_RANK_4    0x00000004U
/**
  * @}
  */

/** @defgroup ADCEx_channels  ADC 芯片专用内部通道
  * @{
  */
#if defined(STM32F405xx) || defined(STM32F415xx) || defined(STM32F407xx) || defined(STM32F417xx) || \
    defined(STM32F401xC) || defined(STM32F401xE) || defined(STM32F410Tx) || defined(STM32F410Cx) || \
    defined(STM32F410Rx) || defined(STM32F412Zx) || defined(STM32F412Vx) || defined(STM32F412Rx) || \
    defined(STM32F412Cx)
/** @brief 内部温度传感器通道（F407 位于 ADC1 通道 16，采样时间需 ≥ 10us） */
#define ADC_CHANNEL_TEMPSENSOR  ((uint32_t)ADC_CHANNEL_16)
#endif /* STM32F405xx || STM32F415xx || STM32F407xx || STM32F417xx || STM32F401xC || STM32F401xE || STM32F410xx || STM32F412Zx ||
          STM32F412Vx || STM32F412Rx || STM32F412Cx */

#if defined(STM32F411xE) || defined(STM32F413xx) || defined(STM32F423xx) || defined(STM32F427xx) || defined(STM32F437xx) ||\
    defined(STM32F429xx) || defined(STM32F439xx) || defined(STM32F446xx) || defined(STM32F469xx) || defined(STM32F479xx)
/** @brief 驱动内部区分温度传感器与 VBAT 通道的虚拟标志位（不写入 CR1/SQRx 寄存器） */
#define ADC_CHANNEL_DIFFERENCIATION_TEMPSENSOR_VBAT 0x10000000U
/** @brief 内部温度传感器通道（部分 F4 型号位于通道 18） */
#define ADC_CHANNEL_TEMPSENSOR  ((uint32_t)ADC_CHANNEL_18 | ADC_CHANNEL_DIFFERENCIATION_TEMPSENSOR_VBAT)
#endif /* STM32F411xE || STM32F413xx || STM32F423xx || STM32F427xx || STM32F437xx || STM32F429xx || STM32F439xx || STM32F446xx || STM32F469xx || STM32F479xx */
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
#if defined(STM32F427xx) || defined(STM32F437xx) || defined(STM32F429xx)|| defined(STM32F439xx)
/**
  * @brief 禁用内部 VBAT 测量通道路径
  * @note  在 STM32F42x/F43x 上，VBAT 与 VrefInt 共用同一内部路径，只能二选一；
  *        启动 VrefInt 转换前需调用本宏关闭 VBAT 通道。
  * @retval None
  */
#define __HAL_ADC_PATH_INTERNAL_VBAT_DISABLE() (ADC->CCR &= ~(ADC_CCR_VBATE))
#endif /* STM32F427xx || STM32F437xx || STM32F429xx || STM32F439xx */
/**
  * @}
  */

/* 导出函数 --------------------------------------------------------*/
/** @addtogroup ADCEx_Exported_Functions
  * @{
  */

/** @addtogroup ADCEx_Exported_Functions_Group1
  * @{
  */

/* IO 操作函数 ******************************************************/
HAL_StatusTypeDef HAL_ADCEx_InjectedStart(ADC_HandleTypeDef *hadc);
HAL_StatusTypeDef HAL_ADCEx_InjectedStop(ADC_HandleTypeDef *hadc);
HAL_StatusTypeDef HAL_ADCEx_InjectedPollForConversion(ADC_HandleTypeDef *hadc, uint32_t Timeout);
HAL_StatusTypeDef HAL_ADCEx_InjectedStart_IT(ADC_HandleTypeDef *hadc);
HAL_StatusTypeDef HAL_ADCEx_InjectedStop_IT(ADC_HandleTypeDef *hadc);
uint32_t HAL_ADCEx_InjectedGetValue(ADC_HandleTypeDef *hadc, uint32_t InjectedRank);
HAL_StatusTypeDef HAL_ADCEx_MultiModeStart_DMA(ADC_HandleTypeDef *hadc, uint32_t *pData, uint32_t Length);
HAL_StatusTypeDef HAL_ADCEx_MultiModeStop_DMA(ADC_HandleTypeDef *hadc);
uint32_t HAL_ADCEx_MultiModeGetValue(ADC_HandleTypeDef *hadc);
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef *hadc);

/* 外设控制函数 *************************************************/
HAL_StatusTypeDef HAL_ADCEx_InjectedConfigChannel(ADC_HandleTypeDef *hadc, ADC_InjectionConfTypeDef *sConfigInjected);
HAL_StatusTypeDef HAL_ADCEx_MultiModeConfigChannel(ADC_HandleTypeDef *hadc, ADC_MultiModeTypeDef *multimode);

/**
  * @}
  */

/**
  * @}
  */
/* 私有类型 -------------------------------------------------------------*/
/* 私有变量 ---------------------------------------------------------*/
/* 私有常量 ---------------------------------------------------------*/
/** @defgroup ADCEx_Private_Constants ADC 扩展私有常量
  * @{
  */

/**
  * @}
  */

/* 私有宏 ------------------------------------------------------------*/
/** @defgroup ADCEx_Private_Macros ADC 扩展私有宏
  * @{
  */
#if defined(STM32F405xx) || defined(STM32F415xx) || defined(STM32F407xx) || defined(STM32F417xx) || \
    defined(STM32F401xC) || defined(STM32F401xE) || defined(STM32F410Tx) || defined(STM32F410Cx) || \
    defined(STM32F410Rx) || defined(STM32F412Zx) || defined(STM32F412Vx) || defined(STM32F412Rx) || \
    defined(STM32F412Cx)
#define IS_ADC_CHANNEL(CHANNEL) ((CHANNEL) <= ADC_CHANNEL_18)
#endif /* STM32F405xx || STM32F415xx || STM32F407xx || STM32F417xx || STM32F401xC || STM32F401xE ||
          STM32F410xx || STM32F412Zx || STM32F412Vx || STM32F412Rx || STM32F412Cx */

#if defined(STM32F411xE) || defined(STM32F413xx) || defined(STM32F423xx) || defined(STM32F427xx) || \
    defined(STM32F437xx) || defined(STM32F429xx) || defined(STM32F439xx) || defined(STM32F446xx) || \
    defined(STM32F469xx) || defined(STM32F479xx)
#define IS_ADC_CHANNEL(CHANNEL) (((CHANNEL) <= ADC_CHANNEL_18)  || \
                                 ((CHANNEL) == ADC_CHANNEL_TEMPSENSOR))
#endif /* STM32F411xE || STM32F413xx || STM32F423xx || STM32F427xx || STM32F437xx || STM32F429xx || STM32F439xx || STM32F446xx || STM32F469xx || STM32F479xx */

#define IS_ADC_MODE(MODE) (((MODE) == ADC_MODE_INDEPENDENT)                 || \
                           ((MODE) == ADC_DUALMODE_REGSIMULT_INJECSIMULT)   || \
                           ((MODE) == ADC_DUALMODE_REGSIMULT_ALTERTRIG)     || \
                           ((MODE) == ADC_DUALMODE_INJECSIMULT)             || \
                           ((MODE) == ADC_DUALMODE_REGSIMULT)               || \
                           ((MODE) == ADC_DUALMODE_INTERL)                  || \
                           ((MODE) == ADC_DUALMODE_ALTERTRIG)               || \
                           ((MODE) == ADC_TRIPLEMODE_REGSIMULT_INJECSIMULT) || \
                           ((MODE) == ADC_TRIPLEMODE_REGSIMULT_AlterTrig)   || \
                           ((MODE) == ADC_TRIPLEMODE_INJECSIMULT)           || \
                           ((MODE) == ADC_TRIPLEMODE_REGSIMULT)             || \
                           ((MODE) == ADC_TRIPLEMODE_INTERL)                || \
                           ((MODE) == ADC_TRIPLEMODE_ALTERTRIG))
#define IS_ADC_DMA_ACCESS_MODE(MODE) (((MODE) == ADC_DMAACCESSMODE_DISABLED) || \
                                      ((MODE) == ADC_DMAACCESSMODE_1)        || \
                                      ((MODE) == ADC_DMAACCESSMODE_2)        || \
                                      ((MODE) == ADC_DMAACCESSMODE_3))
#define IS_ADC_EXT_INJEC_TRIG_EDGE(EDGE) (((EDGE) == ADC_EXTERNALTRIGINJECCONVEDGE_NONE)    || \
                                          ((EDGE) == ADC_EXTERNALTRIGINJECCONVEDGE_RISING)  || \
                                          ((EDGE) == ADC_EXTERNALTRIGINJECCONVEDGE_FALLING) || \
                                          ((EDGE) == ADC_EXTERNALTRIGINJECCONVEDGE_RISINGFALLING))
#define IS_ADC_EXT_INJEC_TRIG(INJTRIG) (((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T1_CC4)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T1_TRGO) || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T2_CC1)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T2_TRGO) || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T3_CC2)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T3_CC4)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T4_CC1)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T4_CC2)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T4_CC3)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T4_TRGO) || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T5_CC4)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T5_TRGO) || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T8_CC2)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T8_CC3)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_T8_CC4)  || \
                                        ((INJTRIG) == ADC_EXTERNALTRIGINJECCONV_EXT_IT15)|| \
                                        ((INJTRIG) == ADC_INJECTED_SOFTWARE_START))
#define IS_ADC_INJECTED_LENGTH(LENGTH) (((LENGTH) >= 1U) && ((LENGTH) <= 4U))
#define IS_ADC_INJECTED_RANK(RANK) (((RANK) >= 1U) && ((RANK) <= 4U))

/**
  * @brief  设置所选注入通道在序列中的位置编码。
  * @param  _CHANNELNB_ 通道编号。
  * @param  _RANKNB_ 序号（1~4）。
  * @param  _JSQR_JL_ 注入序列总长度（1~4）。
  * @retval JSQR 寄存器位域值。
  */
#define   ADC_JSQR(_CHANNELNB_, _RANKNB_, _JSQR_JL_)  (((uint32_t)((uint16_t)(_CHANNELNB_))) << (5U * (uint8_t)(((_RANKNB_) + 3U) - (_JSQR_JL_))))

/**
  * @brief 返回所选 ADC 对应的公共控制寄存器（ADC123_COMMON 或 ADC1_COMMON）
  * @param __HANDLE__ ADC 句柄
  * @retval 公共寄存器基址（F407 固定为 ADC123_COMMON）
  */
#if defined(STM32F405xx) || defined(STM32F407xx) || defined(STM32F415xx) || defined(STM32F417xx) || defined(STM32F427xx) || defined(STM32F429xx) || defined(STM32F437xx) || defined(STM32F439xx) || defined(STM32F446xx) || defined(STM32F469xx) || defined(STM32F479xx)
#define ADC_COMMON_REGISTER(__HANDLE__)                ADC123_COMMON
#else
#define ADC_COMMON_REGISTER(__HANDLE__)                ADC1_COMMON
#endif /* STM32F405xx || STM32F407xx || STM32F415xx || STM32F417xx || STM32F427xx || STM32F429xx || STM32F437xx || STM32F439xx || STM32F446xx || STM32F469xx || STM32F479xx */
/**
  * @}
  */

/* 私有函数 ---------------------------------------------------------*/
/** @defgroup ADCEx_Private_Functions ADC 扩展私有函数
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

#endif /*__STM32F4xx_ADC_EX_H */


