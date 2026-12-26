/**
  ******************************************************************************
  * @file    stm32f1xx_hal_dac_ex.h
  * @author  MCD Application Team
  * @brief   DAC HAL 扩展模块头文件。
  *          @note 仅大容量/超大容量/互联型（如 STM32F103VET6）及 F100 系列具备
  *                硬件 DAC 外设；STM32F103C8T6（中容量）无硬件 DAC。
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

/* 防止递归包含 ---------------------------------------------------------------*/
#ifndef STM32F1xx_HAL_DAC_EX_H
#define STM32F1xx_HAL_DAC_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/* 包含头文件 -----------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

#if defined(DAC)

/** @addtogroup DACEx
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/

/**
  * @brief  HAL 状态结构体定义
  */

/* 导出常量 -------------------------------------------------------------------*/

/** @defgroup DACEx_Exported_Constants DACEx 导出常量
  * @{
  */

/** @defgroup DACEx_lfsrunmask_triangleamplitude DACEx LFSR 掩码与三角波幅值
  * @{
  */
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的第 0 位（bit0） */
#define DAC_LFSRUNMASK_BIT0                0x00000000UL
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [1:0] */
#define DAC_LFSRUNMASK_BITS1_0             (                                                   DAC_CR_MAMP1_0)
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [2:0] */
#define DAC_LFSRUNMASK_BITS2_0             (                                  DAC_CR_MAMP1_1                 )
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [3:0] */
#define DAC_LFSRUNMASK_BITS3_0             (                                  DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [4:0] */
#define DAC_LFSRUNMASK_BITS4_0             (                 DAC_CR_MAMP1_2                                  )
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [5:0] */
#define DAC_LFSRUNMASK_BITS5_0             (                 DAC_CR_MAMP1_2                  | DAC_CR_MAMP1_0)
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [6:0] */
#define DAC_LFSRUNMASK_BITS6_0             (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1                 )
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [7:0] */
#define DAC_LFSRUNMASK_BITS7_0             (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [8:0] */
#define DAC_LFSRUNMASK_BITS8_0             (DAC_CR_MAMP1_3                                                   )
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [9:0] */
#define DAC_LFSRUNMASK_BITS9_0             (DAC_CR_MAMP1_3                                   | DAC_CR_MAMP1_0)
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [10:0] */
#define DAC_LFSRUNMASK_BITS10_0            (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1                 )
/** @brief 噪声波生成：取消屏蔽 DAC 通道 LFSR 的位 [11:0] */
#define DAC_LFSRUNMASK_BITS11_0            (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 三角波生成：选择最大幅值为 1 */
#define DAC_TRIANGLEAMPLITUDE_1            0x00000000UL
/** @brief 三角波生成：选择最大幅值为 3 */
#define DAC_TRIANGLEAMPLITUDE_3            (                                                   DAC_CR_MAMP1_0)
/** @brief 三角波生成：选择最大幅值为 7 */
#define DAC_TRIANGLEAMPLITUDE_7            (                                  DAC_CR_MAMP1_1                 )
/** @brief 三角波生成：选择最大幅值为 15 */
#define DAC_TRIANGLEAMPLITUDE_15           (                                  DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 三角波生成：选择最大幅值为 31 */
#define DAC_TRIANGLEAMPLITUDE_31           (                 DAC_CR_MAMP1_2                                  )
/** @brief 三角波生成：选择最大幅值为 63 */
#define DAC_TRIANGLEAMPLITUDE_63           (                 DAC_CR_MAMP1_2                  | DAC_CR_MAMP1_0)
/** @brief 三角波生成：选择最大幅值为 127 */
#define DAC_TRIANGLEAMPLITUDE_127          (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1                 )
/** @brief 三角波生成：选择最大幅值为 255 */
#define DAC_TRIANGLEAMPLITUDE_255          (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 三角波生成：选择最大幅值为 511 */
#define DAC_TRIANGLEAMPLITUDE_511          (DAC_CR_MAMP1_3                                                   )
/** @brief 三角波生成：选择最大幅值为 1023 */
#define DAC_TRIANGLEAMPLITUDE_1023         (DAC_CR_MAMP1_3                                   | DAC_CR_MAMP1_0)
/** @brief 三角波生成：选择最大幅值为 2047 */
#define DAC_TRIANGLEAMPLITUDE_2047         (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1                 )
/** @brief 三角波生成：选择最大幅值为 4095 */
#define DAC_TRIANGLEAMPLITUDE_4095         (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)

/**
  * @}
  */

/** @defgroup DACEx_trigger_selection DAC 触发源选择
  * @{
  */
/** @brief 无外部触发：写入 DAC1_DHRxxxx 寄存器后自动开始转换 */
#define DAC_TRIGGER_NONE                   0x00000000U
/** @brief 选择 TIM6 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T6_TRGO                ((uint32_t)                                                    DAC_CR_TEN1)
/** @brief 选择 TIM7 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T7_TRGO                ((uint32_t)(                 DAC_CR_TSEL1_1                  | DAC_CR_TEN1))
/** @brief 选择 TIM2 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T2_TRGO                ((uint32_t)(DAC_CR_TSEL1_2                                   | DAC_CR_TEN1))
/** @brief 选择 TIM4 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T4_TRGO                ((uint32_t)(DAC_CR_TSEL1_2                  | DAC_CR_TSEL1_0 | DAC_CR_TEN1))
/** @brief 选择 EXTI9 事件作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_EXT_IT9                ((uint32_t)(DAC_CR_TSEL1_2 | DAC_CR_TSEL1_1                  | DAC_CR_TEN1))
/** @brief 选择软件触发作为 DAC 通道的转换触发源 */
#define DAC_TRIGGER_SOFTWARE               ((uint32_t)(DAC_CR_TSEL1                                     | DAC_CR_TEN1))

#if defined (STM32F101xE) || defined (STM32F101xG) || defined (STM32F103xE) || defined (STM32F103xG)
/* 适用于 STM32F10x 大容量和超大容量器件：TIM8 */
/** @brief 选择 TIM8 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T8_TRGO                ((uint32_t)                                   DAC_CR_TSEL1_0 | DAC_CR_TEN1)
#endif /* STM32F101xE || STM32F101xG || STM32F103xE || STM32F103xG */

#if defined (STM32F100xB) || defined (STM32F100xE) || defined (STM32F105xC) || defined (STM32F107xC)
/* 适用于 STM32F10x 互联型器件和 STM32F100x 器件：TIM3 */
/** @brief 选择 TIM3 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T3_TRGO                ((uint32_t)                                   DAC_CR_TSEL1_0 | DAC_CR_TEN1)
#endif /* STM32F100xB || STM32F100xE || STM32F105xC || STM32F107xC */

/* TIM5 与 TIM15 触发源的可用性说明：                                            */
/*  - STM32F10x 超值型器件 STM32F100xB：                                       */
/*    支持 TIM15 触发，无 TIM5 触发。                                           */
/*  - STM32F10x 超值型器件 STM32F100xE：                                       */
/*    同时支持 TIM15 和 TIM5 触发，具体取决于重映射配置（默认为 TIM5）。        */
/*  - 其他 STM32F1 器件：                                                      */
/*    支持 TIM5 触发，无 TIM15 触发。                                           */
#if defined (STM32F100xB)
/** @brief 选择 TIM15 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T15_TRGO               ((uint32_t)(                 DAC_CR_TSEL1_1 | DAC_CR_TSEL1_0 | DAC_CR_TEN1))
#else

/** @brief 选择 TIM5 TRGO 作为 DAC 通道的外部转换触发源 */
#define DAC_TRIGGER_T5_TRGO                ((uint32_t)(                 DAC_CR_TSEL1_1 | DAC_CR_TSEL1_0 | DAC_CR_TEN1))

#if defined (STM32F100xE)
/** @brief DAC 触发源可用性取决于 STM32F1 器件型号：
  *        对于 STM32F100x 大容量超值型器件，若置位 AFIO_MAPR2 寄存器中的 MISC_REMAP 位，
  *        则可选用 TIM15 TRGO 事件替代 TIM5 TRGO。
  *        参见宏 "__HAL_AFIO_REMAP_MISC_ENABLE() / __HAL_AFIO_REMAP_MISC_DISABLE()"。
  *        否则使用 TIM5 TRGO，不使用 TIM15 TRGO（默认情况）。
  *        更多详情请参阅 AFIO 相关章节。
  */
#define DAC_TRIGGER_T15_TRGO    DAC_TRIGGER_T5_TRGO
#endif /* STM32F100xE */

#endif /* STM32F100xB */
/**
  * @}
  */


/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/


/* 私有宏 ---------------------------------------------------------------------*/

/** @defgroup DACEx_Private_Macros DACEx 私有宏
  * @{
  */
#if defined (STM32F101xE) || defined (STM32F101xG) || defined (STM32F103xE) || defined (STM32F103xG)
#define IS_DAC_TRIGGER(TRIGGER) (((TRIGGER) == DAC_TRIGGER_NONE)    || \
                                 ((TRIGGER) == DAC_TRIGGER_T6_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T8_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T7_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T5_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T2_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T4_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_EXT_IT9) || \
                                 ((TRIGGER) == DAC_TRIGGER_SOFTWARE))
#endif /* STM32F101xE || STM32F101xG || STM32F103xE || STM32F103xG */
#if defined (STM32F100xE) || defined (STM32F105xC) || defined (STM32F107xC)
#define IS_DAC_TRIGGER(TRIGGER) (((TRIGGER) == DAC_TRIGGER_NONE)    || \
                                 ((TRIGGER) == DAC_TRIGGER_T6_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T3_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T7_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T5_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T2_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T4_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_EXT_IT9) || \
                                 ((TRIGGER) == DAC_TRIGGER_SOFTWARE))
#endif /* STM32F100xE || STM32F105xC || STM32F107xC */
#if defined (STM32F100xB)
#define IS_DAC_TRIGGER(TRIGGER) (((TRIGGER) == DAC_TRIGGER_NONE)     || \
                                 ((TRIGGER) == DAC_TRIGGER_T6_TRGO)  || \
                                 ((TRIGGER) == DAC_TRIGGER_T3_TRGO)  || \
                                 ((TRIGGER) == DAC_TRIGGER_T7_TRGO)  || \
                                 ((TRIGGER) == DAC_TRIGGER_T15_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T2_TRGO)  || \
                                 ((TRIGGER) == DAC_TRIGGER_T4_TRGO)  || \
                                 ((TRIGGER) == DAC_TRIGGER_EXT_IT9)  || \
                                 ((TRIGGER) == DAC_TRIGGER_SOFTWARE))
#endif /* STM32F100xB */

#define IS_DAC_LFSR_UNMASK_TRIANGLE_AMPLITUDE(VALUE) (((VALUE) == DAC_LFSRUNMASK_BIT0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS1_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS2_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS3_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS4_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS5_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS6_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS7_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS8_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS9_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS10_0) || \
                                                      ((VALUE) == DAC_LFSRUNMASK_BITS11_0) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_1) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_3) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_7) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_15) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_31) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_63) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_127) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_255) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_511) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_1023) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_2047) || \
                                                      ((VALUE) == DAC_TRIANGLEAMPLITUDE_4095))
/**
  * @}
  */

/* 导出函数 -------------------------------------------------------------------*/
/* 扩展功能函数 ****************************************************************/

/** @addtogroup DACEx_Exported_Functions
  * @{
  */

/** @addtogroup DACEx_Exported_Functions_Group2
  * @{
  */
/* IO 操作函数 *****************************************************************/

HAL_StatusTypeDef HAL_DACEx_TriangleWaveGenerate(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Amplitude);
HAL_StatusTypeDef HAL_DACEx_NoiseWaveGenerate(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Amplitude);

HAL_StatusTypeDef HAL_DACEx_DualStart(DAC_HandleTypeDef *hdac);
HAL_StatusTypeDef HAL_DACEx_DualStop(DAC_HandleTypeDef *hdac);
HAL_StatusTypeDef HAL_DACEx_DualSetValue(DAC_HandleTypeDef *hdac, uint32_t Alignment, uint32_t Data1, uint32_t Data2);
uint32_t HAL_DACEx_DualGetValue(const DAC_HandleTypeDef *hdac);

void HAL_DACEx_ConvCpltCallbackCh2(DAC_HandleTypeDef *hdac);
void HAL_DACEx_ConvHalfCpltCallbackCh2(DAC_HandleTypeDef *hdac);
void HAL_DACEx_ErrorCallbackCh2(DAC_HandleTypeDef *hdac);
void HAL_DACEx_DMAUnderrunCallbackCh2(DAC_HandleTypeDef *hdac);


/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup DACEx_Private_Functions
  * @{
  */

/* DAC_DMAConvCpltCh2 / DAC_DMAErrorCh2 / DAC_DMAHalfConvCpltCh2 */
/* 由 HAL_DAC_Start_DMA 绑定并回调 */
void DAC_DMAConvCpltCh2(DMA_HandleTypeDef *hdma);
void DAC_DMAErrorCh2(DMA_HandleTypeDef *hdma);
void DAC_DMAHalfConvCpltCh2(DMA_HandleTypeDef *hdma);

/**
  * @}
  */

/**
  * @}
  */

#endif /* DAC */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* STM32F1xx_HAL_DAC_EX_H */
