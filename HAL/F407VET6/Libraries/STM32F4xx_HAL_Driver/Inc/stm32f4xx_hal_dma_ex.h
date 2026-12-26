/**
  ******************************************************************************
  * @file    stm32f4xx_hal_dma_ex.h
  * @author  MCD Application Team
  * @brief   DMA HAL 扩展模块头文件（双缓冲 / Multi-Buffer 传输）。
  * @note    F407 为 DMA1/DMA2 × 8 Stream × 8 Channel 双层映射，支持硬件双缓冲模式
  *          （`HAL_DMAEx_MultiBufferStart` / `HAL_DMAEx_MultiBufferStart_IT`）与
  *          FIFO。另外仅 **DMA2** 支持存储器到存储器（M2M）搬运。
  * @warning 【CCMRAM 严禁作为双缓冲地址】
  *          DMA 控制器**无法访问** F407 的 64KB CCMRAM（`0x10000000`）。
  *          调用 `HAL_DMAEx_MultiBufferStart*` 或 `HAL_DMAEx_ChangeMemory` 时，
  *          Memory0 与 Memory1 两个缓冲区都必须位于主 SRAM（`0x20000000` 起），
  *          否则将直接触发总线错误 / 传输失败！
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* 防止递归包含 ---------------------------------------------------------------*/
#ifndef __STM32F4xx_HAL_DMA_EX_H
#define __STM32F4xx_HAL_DMA_EX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup DMAEx
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/
/** @defgroup DMAEx_Exported_Types DMAEx 导出类型
  * @brief DMAEx 导出类型定义
  * @{
  */

/**
  * @brief  HAL DMA 双缓冲存储器编号定义
  */
typedef enum
{
  MEMORY0      = 0x00U,    /*!< 存储器缓冲区 0（M0AR） */
  MEMORY1      = 0x01U     /*!< 存储器缓冲区 1（M1AR） */
}HAL_DMA_MemoryTypeDef;

/**
  * @}
  */

/* 导出函数 -------------------------------------------------------------------*/
/** @defgroup DMAEx_Exported_Functions DMAEx 导出函数
  * @brief   DMAEx 导出函数声明
  * @{
  */

/** @defgroup DMAEx_Exported_Functions_Group1 扩展特性函数
  * @brief   双缓冲传输启动与缓冲区地址动态切换函数
  * @{
  */

/* IO 操作函数 *****************************************************************/
HAL_StatusTypeDef HAL_DMAEx_MultiBufferStart(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t SecondMemAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMAEx_MultiBufferStart_IT(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t SecondMemAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMAEx_ChangeMemory(DMA_HandleTypeDef *hdma, uint32_t Address, HAL_DMA_MemoryTypeDef memory);

/**
  * @}
  */
/**
  * @}
  */

/* 私有函数 -------------------------------------------------------------------*/
/** @defgroup DMAEx_Private_Functions DMAEx 私有函数
  * @brief DMAEx 私有函数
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

#endif /*__STM32F4xx_HAL_DMA_EX_H*/
