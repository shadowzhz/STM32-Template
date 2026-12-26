/**
  ******************************************************************************
  * @file    stm32f1xx_hal_crc.h
  * @author  MCD Application Team
  * @brief   CRC（循环冗余校验）HAL 模块头文件。
  * @note    【STM32F1 硬件 CRC-32 特性与常见避坑】
  *          - 固定多项式：0x04C11DB7（IEEE 802.3 生成多项式），不可编程修改。
  *          - 固定初始值：0xFFFFFFFF（每次复位 DR 后自动装载）。
  *          - 位序与输入宽度：按 32 位字（uint32_t）输入，采用 MSB-first（大端位序/高位优先）
  *            逐位计算，无硬件输入/输出位反转，也无最终结果异或（XOROUT = 0x00000000），
  *            对应标准参数模型为 **CRC-32/MPEG-2**。
  *          - 与以太网 / zlib / ZIP / PNG 等常见标准 CRC-32 的差异：
  *            后者采用 LSB-first（输入/输出位反转）且最终结果异或 0xFFFFFFFF，因此直接与
  *            PC 端 zlib.crc32() 对比结果将不一致，需软件做位反转和异或或改用 MPEG-2 模型。
  *          - 长度单位：HAL_CRC_Calculate()/HAL_CRC_Accumulate() 的 BufferLength 参数单位是
  *            **uint32_t 字个数**（而非字节数）！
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

/* 防止头文件被递归包含 -----------------------------------------------------*/
#ifndef STM32F1xx_HAL_CRC_H
#define STM32F1xx_HAL_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含头文件 ---------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @addtogroup CRC
  * @{
  */

/* 导出类型 -----------------------------------------------------------------*/
/** @defgroup CRC_Exported_Types CRC 导出类型
  * @{
  */

/**
  * @brief  CRC HAL 状态枚举定义
  */
typedef enum
{
  HAL_CRC_STATE_RESET     = 0x00U,  /*!< CRC 尚未初始化或已禁用 */
  HAL_CRC_STATE_READY     = 0x01U,  /*!< CRC 已初始化并就绪 */
  HAL_CRC_STATE_BUSY      = 0x02U,  /*!< CRC 内部计算过程正在进行 */
  HAL_CRC_STATE_TIMEOUT   = 0x03U,  /*!< CRC 超时状态 */
  HAL_CRC_STATE_ERROR     = 0x04U   /*!< CRC 错误状态 */
} HAL_CRC_StateTypeDef;


/**
  * @brief  CRC 句柄结构体定义
  */
typedef struct
{
  CRC_TypeDef                 *Instance;   /*!< 寄存器基地址指针 */

  HAL_LockTypeDef             Lock;        /*!< CRC 互斥锁对象 */

  __IO HAL_CRC_StateTypeDef   State;       /*!< CRC 当前运行状态 */

} CRC_HandleTypeDef;
/**
  * @}
  */

/* 导出常量 -----------------------------------------------------------------*/
/** @defgroup CRC_Exported_Constants CRC 导出常量
  * @{
  */

/**
  * @}
  */

/* 导出宏 -------------------------------------------------------------------*/
/** @defgroup CRC_Exported_Macros CRC 导出宏
  * @{
  */

/** @brief 复位 CRC 句柄状态为 HAL_CRC_STATE_RESET。
  * @param  __HANDLE__ CRC 句柄
  * @retval 无
  */
#define __HAL_CRC_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_CRC_STATE_RESET)

/**
  * @brief  复位 CRC 数据寄存器（DR），将其恢复为初始值 0xFFFFFFFF。
  * @param  __HANDLE__ CRC 句柄
  * @retval 无
  */
#define __HAL_CRC_DR_RESET(__HANDLE__) ((__HANDLE__)->Instance->CR |= CRC_CR_RESET)

/**
  * @brief 向独立数据寄存器（IDR）写入 8 位临时数据。
  * @param __HANDLE__ CRC 句柄
  * @param __VALUE__  待存入 IDR 寄存器的值
  * @note  IDR 为通用 8 位暂存寄存器，不受 CRC_CR_RESET 影响；允许位宽请参阅芯片参考手册。
  * @retval 无
  */
#define __HAL_CRC_SET_IDR(__HANDLE__, __VALUE__) (WRITE_REG((__HANDLE__)->Instance->IDR, (__VALUE__)))

/**
  * @brief 读取独立数据寄存器（IDR）中保存的数据。
  * @param __HANDLE__ CRC 句柄
  * @note  允许位宽请参阅芯片参考手册（STM32F1 有效位为低 8 位）。
  * @retval IDR 寄存器的值
  */
#define __HAL_CRC_GET_IDR(__HANDLE__) (((__HANDLE__)->Instance->IDR) & CRC_IDR_IDR)
/**
  * @}
  */


/* 私有宏 -------------------------------------------------------------------*/
/** @defgroup  CRC_Private_Macros CRC 私有宏
  * @{
  */

/**
  * @}
  */

/* 导出函数 -----------------------------------------------------------------*/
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

/* 外设控制函数 ***************************************************************/
/** @defgroup CRC_Exported_Functions_Group2 外设控制函数
  * @{
  */
uint32_t HAL_CRC_Accumulate(CRC_HandleTypeDef *hcrc, const uint32_t pBuffer[], uint32_t BufferLength);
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

#endif /* STM32F1xx_HAL_CRC_H */
