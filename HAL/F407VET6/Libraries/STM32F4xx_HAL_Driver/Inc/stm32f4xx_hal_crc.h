/**
  ******************************************************************************
  * @file    stm32f4xx_hal_crc.h
  * @author  MCD Application Team
  * @brief   CRC（循环冗余校验）HAL 模块头文件。
  * @note    【F407 硬件 CRC-32 算法差异避坑】
  *          STM32F407 硬件 CRC 计算单元参数固定且不可配置：
  *          - 生成多项式：固定为 `0x04C11DB7`（CRC-32/MPEG-2）
  *          - 初始值：固定为 `0xFFFFFFFF`
  *          - 输入位宽：仅支持 **32 位字（uint32_t）** 输入
  *          - 位序与输出：大端 **MSB-first**，结果无输入/输出反转，且**不与 0xFFFFFFFF 异或**
  *          与常见的以太网 / zlib / PKZip / IEEE 802.3 CRC-32（LSB-first、输出取反）存在明显差异，
  *          与 PC 端软件校验联调时请确认算法一致（匹配标准 CRC-32/MPEG-2），避免校验结果对不上。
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
#ifndef STM32F4xx_HAL_CRC_H
#define STM32F4xx_HAL_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup CRC
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/
/** @defgroup CRC_Exported_Types CRC 导出类型
  * @{
  */

/**
  * @brief  CRC HAL 状态枚举定义
  */
typedef enum
{
  HAL_CRC_STATE_RESET     = 0x00U,  /*!< CRC 尚未初始化或已关闭 */
  HAL_CRC_STATE_READY     = 0x01U,  /*!< CRC 已初始化并就绪     */
  HAL_CRC_STATE_BUSY      = 0x02U,  /*!< CRC 内部计算正在进行   */
  HAL_CRC_STATE_TIMEOUT   = 0x03U,  /*!< CRC 超时状态           */
  HAL_CRC_STATE_ERROR     = 0x04U   /*!< CRC 错误状态           */
} HAL_CRC_StateTypeDef;


/**
  * @brief  CRC 句柄结构体定义
  */
typedef struct
{
  CRC_TypeDef                 *Instance;   /*!< 寄存器基地址（通常为 CRC） */

  HAL_LockTypeDef             Lock;        /*!< CRC 互斥锁对象             */

  __IO HAL_CRC_StateTypeDef   State;       /*!< CRC 通信/运算状态          */

} CRC_HandleTypeDef;
/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/
/** @defgroup CRC_Exported_Constants CRC 导出常量
  * @{
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/
/** @defgroup CRC_Exported_Macros CRC 导出宏
  * @{
  */

/** @brief 复位 CRC 句柄状态为 HAL_CRC_STATE_RESET。
  * @param  __HANDLE__ CRC 句柄指针。
  * @retval None
  */
#define __HAL_CRC_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_CRC_STATE_RESET)

/**
  * @brief  复位 CRC 数据寄存器（DR 恢复为初始值 0xFFFFFFFF）。
  * @param  __HANDLE__ CRC 句柄指针
  * @retval None
  */
#define __HAL_CRC_DR_RESET(__HANDLE__) ((__HANDLE__)->Instance->CR |= CRC_CR_RESET)

/**
  * @brief 向独立数据寄存器（IDR）写入 8 位通用暂存数据（不受 CRC 复位影响）。
  * @param __HANDLE__ CRC 句柄指针
  * @param __VALUE__  待存入 IDR 寄存器的值
  * @note  允许的 __VALUE__ 位宽请参考芯片参考手册（F407 为低 8 位）
  * @retval None
  */
#define __HAL_CRC_SET_IDR(__HANDLE__, __VALUE__) (WRITE_REG((__HANDLE__)->Instance->IDR, (__VALUE__)))

/**
  * @brief 读取独立数据寄存器（IDR）中保存的数据。
  * @param __HANDLE__ CRC 句柄指针
  * @note  允许的位宽请参考芯片参考手册（F407 为低 8 位）
  * @retval IDR 寄存器当前值
  */
#define __HAL_CRC_GET_IDR(__HANDLE__) (((__HANDLE__)->Instance->IDR) & CRC_IDR_IDR)
/**
  * @}
  */


/* 私有宏 ---------------------------------------------------------------------*/
/** @defgroup  CRC_Private_Macros CRC 私有宏
  * @{
  */

/**
  * @}
  */

/* 导出函数 -------------------------------------------------------------------*/
/** @defgroup CRC_Exported_Functions CRC 导出函数
  * @{
  */

/* 初始化与反初始化函数 *******************************************************/
/** @defgroup CRC_Exported_Functions_Group1 初始化与反初始化函数
  * @{
  */
HAL_StatusTypeDef HAL_CRC_Init(CRC_HandleTypeDef *hcrc);
HAL_StatusTypeDef HAL_CRC_DeInit(CRC_HandleTypeDef *hcrc);
void HAL_CRC_MspInit(CRC_HandleTypeDef *hcrc);
void HAL_CRC_MspDeInit(CRC_HandleTypeDef *hcrc);
/**
  * @}
  */

/* 外设控制与校验计算函数 *****************************************************/
/** @defgroup CRC_Exported_Functions_Group2 外设控制函数
  * @{
  */
/** @brief 在上一次计算结果基础上继续累加校验（不复位 DR）；BufferLength 单位为 32 位字数 */
uint32_t HAL_CRC_Accumulate(CRC_HandleTypeDef *hcrc, const uint32_t pBuffer[], uint32_t BufferLength);
/** @brief 复位 DR 后重新计算 CRC-32/MPEG-2（多项式 0x04C11DB7，MSB-first）；BufferLength 单位为 32 位字数 */
uint32_t HAL_CRC_Calculate(CRC_HandleTypeDef *hcrc, const uint32_t pBuffer[], uint32_t BufferLength);
/**
  * @}
  */

/* 外设状态与错误函数 *********************************************************/
/** @defgroup CRC_Exported_Functions_Group3 外设状态函数
  * @{
  */
HAL_CRC_StateTypeDef HAL_CRC_GetState(const CRC_HandleTypeDef *hcrc);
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

#endif /* STM32F4xx_HAL_CRC_H */
