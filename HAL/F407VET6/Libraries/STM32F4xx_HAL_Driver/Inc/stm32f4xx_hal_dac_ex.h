/**
  ******************************************************************************
  * @file    stm32f4xx_hal_dac_ex.h
  * @author  MCD Application Team
  * @brief   DAC HAL 扩展模块头文件。
  * @note    STM32F407VET6 内置双通道 12 位电压型 DAC：
  *          - PA4 = DAC_OUT1（通道 1），PA5 = DAC_OUT2（通道 2）。
  *          - 对应 GPIO 必须配置为 GPIO_MODE_ANALOG，防止数字缓冲漏电或干扰。
  *          - 支持三角波/白噪声发生器及双通道同步转换（HAL_DACEx_Dual*）。
  *          - 开启输出缓冲（OutputBuffer）可增强带载能力，但输出摆幅约限缩至
  *            0.2V ~ VREF+ - 0.2V；若需接近轨到轨输出可关闭缓冲并外接运放跟随。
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
#ifndef STM32F4xx_HAL_DAC_EX_H
#define STM32F4xx_HAL_DAC_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

#if defined(DAC)

/** @addtogroup DACEx
  * @{
  */

/* 导出类型 ------------------------------------------------------------*/

/**
  * @brief  HAL 状态结构体定义
  */

/* 导出常量 --------------------------------------------------------*/

/** @defgroup DACEx_Exported_Constants DACEx 导出常量
  * @{
  */

/** @defgroup DACEx_lfsrunmask_triangleamplitude DACEx 噪声 LFSR 掩码与三角波幅值
  * @{
  */
/** @brief 噪声波模式：取消屏蔽 LFSR 位 0（MAMP=0） */
#define DAC_LFSRUNMASK_BIT0                0x00000000UL
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [1:0]（MAMP=1） */
#define DAC_LFSRUNMASK_BITS1_0             (                                                   DAC_CR_MAMP1_0)
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [2:0]（MAMP=2） */
#define DAC_LFSRUNMASK_BITS2_0             (                                  DAC_CR_MAMP1_1                 )
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [3:0]（MAMP=3） */
#define DAC_LFSRUNMASK_BITS3_0             (                                  DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [4:0]（MAMP=4） */
#define DAC_LFSRUNMASK_BITS4_0             (                 DAC_CR_MAMP1_2                                  )
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [5:0]（MAMP=5） */
#define DAC_LFSRUNMASK_BITS5_0             (                 DAC_CR_MAMP1_2                  | DAC_CR_MAMP1_0)
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [6:0]（MAMP=6） */
#define DAC_LFSRUNMASK_BITS6_0             (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1                 )
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [7:0]（MAMP=7） */
#define DAC_LFSRUNMASK_BITS7_0             (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [8:0]（MAMP=8） */
#define DAC_LFSRUNMASK_BITS8_0             (DAC_CR_MAMP1_3                                                   )
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [9:0]（MAMP=9） */
#define DAC_LFSRUNMASK_BITS9_0             (DAC_CR_MAMP1_3                                   | DAC_CR_MAMP1_0)
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [10:0]（MAMP=10） */
#define DAC_LFSRUNMASK_BITS10_0            (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1                 )
/** @brief 噪声波模式：取消屏蔽 LFSR 位 [11:0]（MAMP=11） */
#define DAC_LFSRUNMASK_BITS11_0            (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 三角波模式：最大幅值 1（叠加在 DHR 基础值之上） */
#define DAC_TRIANGLEAMPLITUDE_1            0x00000000UL
/** @brief 三角波模式：最大幅值 3 */
#define DAC_TRIANGLEAMPLITUDE_3            (                                                   DAC_CR_MAMP1_0)
/** @brief 三角波模式：最大幅值 7 */
#define DAC_TRIANGLEAMPLITUDE_7            (                                  DAC_CR_MAMP1_1                 )
/** @brief 三角波模式：最大幅值 15 */
#define DAC_TRIANGLEAMPLITUDE_15           (                                  DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 三角波模式：最大幅值 31 */
#define DAC_TRIANGLEAMPLITUDE_31           (                 DAC_CR_MAMP1_2                                  )
/** @brief 三角波模式：最大幅值 63 */
#define DAC_TRIANGLEAMPLITUDE_63           (                 DAC_CR_MAMP1_2                  | DAC_CR_MAMP1_0)
/** @brief 三角波模式：最大幅值 127 */
#define DAC_TRIANGLEAMPLITUDE_127          (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1                 )
/** @brief 三角波模式：最大幅值 255 */
#define DAC_TRIANGLEAMPLITUDE_255          (                 DAC_CR_MAMP1_2 | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)
/** @brief 三角波模式：最大幅值 511 */
#define DAC_TRIANGLEAMPLITUDE_511          (DAC_CR_MAMP1_3                                                   )
/** @brief 三角波模式：最大幅值 1023 */
#define DAC_TRIANGLEAMPLITUDE_1023         (DAC_CR_MAMP1_3                                   | DAC_CR_MAMP1_0)
/** @brief 三角波模式：最大幅值 2047 */
#define DAC_TRIANGLEAMPLITUDE_2047         (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1                 )
/** @brief 三角波模式：最大幅值 4095（满量程 12 位幅值） */
#define DAC_TRIANGLEAMPLITUDE_4095         (DAC_CR_MAMP1_3                  | DAC_CR_MAMP1_1 | DAC_CR_MAMP1_0)

/**
  * @}
  */


/**
  * @}
  */

/* 导出宏 ------------------------------------------------------------*/


/* 私有宏 -------------------------------------------------------------*/

/** @defgroup DACEx_Private_Macros DACEx 私有宏
  * @{
  */
#define IS_DAC_TRIGGER(TRIGGER) (((TRIGGER) == DAC_TRIGGER_NONE)    || \
                                 ((TRIGGER) == DAC_TRIGGER_T2_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T8_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T7_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T5_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T6_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_T4_TRGO) || \
                                 ((TRIGGER) == DAC_TRIGGER_EXT_IT9) || \
                                 ((TRIGGER) == DAC_TRIGGER_SOFTWARE))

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

/* 导出函数 --------------------------------------------------------*/
/* 扩展特性函数 ***********************************************/

/** @addtogroup DACEx_Exported_Functions
  * @{
  */

/** @addtogroup DACEx_Exported_Functions_Group2
  * @{
  */
/* IO 操作函数 *****************************************************/

HAL_StatusTypeDef HAL_DACEx_TriangleWaveGenerate(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Amplitude);
HAL_StatusTypeDef HAL_DACEx_NoiseWaveGenerate(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Amplitude);

#if defined(DAC_CHANNEL2_SUPPORT)
HAL_StatusTypeDef HAL_DACEx_DualStart(DAC_HandleTypeDef *hdac);
HAL_StatusTypeDef HAL_DACEx_DualStop(DAC_HandleTypeDef *hdac);
HAL_StatusTypeDef HAL_DACEx_DualSetValue(DAC_HandleTypeDef *hdac, uint32_t Alignment, uint32_t Data1, uint32_t Data2);
uint32_t HAL_DACEx_DualGetValue(const DAC_HandleTypeDef *hdac);
#endif /* DAC_CHANNEL2_SUPPORT */

#if defined(DAC_CHANNEL2_SUPPORT)
void HAL_DACEx_ConvCpltCallbackCh2(DAC_HandleTypeDef *hdac);
void HAL_DACEx_ConvHalfCpltCallbackCh2(DAC_HandleTypeDef *hdac);
void HAL_DACEx_ErrorCallbackCh2(DAC_HandleTypeDef *hdac);
void HAL_DACEx_DMAUnderrunCallbackCh2(DAC_HandleTypeDef *hdac);
#endif /* DAC_CHANNEL2_SUPPORT */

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
#if defined(DAC_CHANNEL2_SUPPORT)
/* DAC_DMAConvCpltCh2 / DAC_DMAErrorCh2 / DAC_DMAHalfConvCpltCh2 */
/* 由 HAL_DAC_Start_DMA 内部调用 */
void DAC_DMAConvCpltCh2(DMA_HandleTypeDef *hdma);
void DAC_DMAErrorCh2(DMA_HandleTypeDef *hdma);
void DAC_DMAHalfConvCpltCh2(DMA_HandleTypeDef *hdma);
#endif /* DAC_CHANNEL2_SUPPORT */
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

#endif /* STM32F4xx_HAL_DAC_EX_H */
