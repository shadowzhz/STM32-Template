/**
  ******************************************************************************
  * @file    stm32f1xx_hal_crc.c
  * @author  MCD Application Team
  * @brief   CRC（循环冗余校验）HAL 模块驱动。
  *          本文件提供固件函数以管理循环冗余校验（CRC）外设的以下功能：
  *           + 初始化与反初始化函数
  *           + 外设控制函数
  *           + 外设状态函数
  *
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
  @verbatim
 ===============================================================================
                     ##### 如何使用本驱动 #####
 ===============================================================================
    [..]
         (+) 调用 __HAL_RCC_CRC_CLK_ENABLE() 使能 CRC 的 AHB 时钟。
         (+) 调用 HAL_CRC_Init() 初始化 CRC 外设句柄。
             注意：STM32F1 系列硬件 CRC 单元固定使用多项式 0x04C11DB7、初始值
             0xFFFFFFFF、32 位字（MSB-first 大端位序）输入，无硬件可编程多项式、
             初始值或位反转寄存器（与标准以太网/zlib LSB-first CRC-32 不同）。
         (+) 调用 HAL_CRC_Accumulate()，以上一次计算留存在 DR 中的 CRC 结果作为初值，
             继续对新数据缓冲区进行累加 CRC 计算（适合分块流式校验）。
         (+) 调用 HAL_CRC_Calculate()，先复位 DR 为初始值 0xFFFFFFFF，再独立计算
             输入数据缓冲区的 CRC-32 校验值。

  @endverbatim
  ******************************************************************************
  */

/* 包含头文件 ---------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @defgroup CRC CRC
  * @brief CRC HAL 模块驱动。
  * @{
  */

#ifdef HAL_CRC_MODULE_ENABLED

/* 私有类型 -----------------------------------------------------------------*/
/* 私有宏定义 ---------------------------------------------------------------*/
/* 私有宏 -------------------------------------------------------------------*/
/* 私有变量 -----------------------------------------------------------------*/
/* 私有函数原型 -------------------------------------------------------------*/

/* 导出函数 -----------------------------------------------------------------*/

/** @defgroup CRC_Exported_Functions CRC 导出函数
  * @{
  */

/** @defgroup CRC_Exported_Functions_Group1 初始化与反初始化函数
  *  @brief    初始化与配置函数。
  *
@verbatim
 ===============================================================================
            ##### 初始化与反初始化函数 #####
 ===============================================================================
    [..]  本节提供以下函数：
      (+) 初始化 CRC 外设并关联句柄。
      (+) 反初始化 CRC 外设。
      (+) 初始化 CRC MSP（MCU 特定底层硬件配置）。
      (+) 反初始化 CRC MSP。

@endverbatim
  * @{
  */

/**
  * @brief  初始化 CRC 外设并完成句柄初始化。
  * @param  hcrc CRC 句柄
  * @note   STM32F1 无多项式/初值配置寄存器，仅需使能 AHB 时钟即可使用固定 CRC-32/MPEG-2 引擎。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_CRC_Init(CRC_HandleTypeDef *hcrc)
{
  /* 检查 CRC 句柄是否有效 */
  if (hcrc == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_CRC_ALL_INSTANCE(hcrc->Instance));

  if (hcrc->State == HAL_CRC_STATE_RESET)
  {
    /* 分配锁资源并初始化为未锁定状态 */
    hcrc->Lock = HAL_UNLOCKED;
    /* 初始化底层硬件 */
    HAL_CRC_MspInit(hcrc);
  }

  /* 更新 CRC 外设状态为就绪 */
  hcrc->State = HAL_CRC_STATE_READY;

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  反初始化 CRC 外设。
  * @param  hcrc CRC 句柄
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_CRC_DeInit(CRC_HandleTypeDef *hcrc)
{
  /* 检查 CRC 句柄是否有效 */
  if (hcrc == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_CRC_ALL_INSTANCE(hcrc->Instance));

  /* 检查 CRC 外设是否正忙 */
  if (hcrc->State == HAL_CRC_STATE_BUSY)
  {
    return HAL_BUSY;
  }

  /* 更新 CRC 外设状态为忙 */
  hcrc->State = HAL_CRC_STATE_BUSY;

  /* 复位 CRC 计算单元（DR 恢复为 0xFFFFFFFF） */
  __HAL_CRC_DR_RESET(hcrc);

  /* 清零独立数据寄存器（IDR）内容 */
  __HAL_CRC_SET_IDR(hcrc, 0);

  /* 反初始化底层硬件 */
  HAL_CRC_MspDeInit(hcrc);

  /* 更新 CRC 外设状态为复位态 */
  hcrc->State = HAL_CRC_STATE_RESET;

  /* 解锁外设 */
  __HAL_UNLOCK(hcrc);

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  初始化 CRC MSP（底层硬件相关配置）。
  * @param  hcrc CRC 句柄
  * @retval 无
  */
__weak void HAL_CRC_MspInit(CRC_HandleTypeDef *hcrc)
{
  /* 防止未使用参数的编译警告 */
  UNUSED(hcrc);

  /* 注意：请勿直接修改本函数；如需回调处理，可在用户文件中自行实现 HAL_CRC_MspInit */
}

/**
  * @brief  反初始化 CRC MSP（底层硬件相关配置）。
  * @param  hcrc CRC 句柄
  * @retval 无
  */
__weak void HAL_CRC_MspDeInit(CRC_HandleTypeDef *hcrc)
{
  /* 防止未使用参数的编译警告 */
  UNUSED(hcrc);

  /* 注意：请勿直接修改本函数；如需回调处理，可在用户文件中自行实现 HAL_CRC_MspDeInit */
}

/**
  * @}
  */

/** @defgroup CRC_Exported_Functions_Group2 外设控制函数
  *  @brief    CRC 计算管理函数。
  *
@verbatim
 ===============================================================================
                      ##### 外设控制函数 #####
 ===============================================================================
    [..]  本节提供以下函数：
      (+) 基于上一次 CRC 结果继续累加计算 32 位数据缓冲区的 32 位 CRC 值。

       [..]  或

      (+) 独立于上一次 CRC 结果，从初始值 0xFFFFFFFF 重新计算 32 位数据缓冲区的 32 位 CRC 值。

@endverbatim
  * @{
  */

/**
  * @brief  以上一次计算得到的 CRC 结果作为初值，继续计算 32 位数据缓冲区的 32 位 CRC 值。
  * @param  hcrc CRC 句柄
  * @param  pBuffer 指向 32 位输入数据缓冲区的指针。
  * @param  BufferLength 输入数据缓冲区长度（单位：**uint32_t 字个数**，非字节数！）。
  * @warning STM32F1 硬件 CRC 按 32 位字、MSB-first 大端位序处理输入；若源数据为字节流，
  *          请自行按约定字节序打包为 uint32_t，并在末字不足 4 字节时做好填充策略。
  * @retval uint32_t 计算得到的 32 位 CRC 结果
  */
uint32_t HAL_CRC_Accumulate(CRC_HandleTypeDef *hcrc, const uint32_t pBuffer[], uint32_t BufferLength)
{
  uint32_t index;      /* CRC 输入数据缓冲区下标 */
  uint32_t temp = 0U;  /* CRC 输出结果（读自 hcrc->Instance->DR 寄存器） */

  /* 更新 CRC 外设状态为忙 */
  hcrc->State = HAL_CRC_STATE_BUSY;

  /* 逐字写入 CRC 数据寄存器进行累加计算 */
  for (index = 0U; index < BufferLength; index++)
  {
    hcrc->Instance->DR = pBuffer[index];
  }
  temp = hcrc->Instance->DR;

  /* 更新 CRC 外设状态为就绪 */
  hcrc->State = HAL_CRC_STATE_READY;

  /* 返回 CRC 计算结果 */
  return temp;
}

/**
  * @brief  先复位 CRC 数据寄存器（恢复初始值 0xFFFFFFFF），再计算 32 位数据缓冲区的 32 位 CRC 值。
  * @param  hcrc CRC 句柄
  * @param  pBuffer 指向 32 位输入数据缓冲区的指针。
  * @param  BufferLength 输入数据缓冲区长度（单位：**uint32_t 字个数**，非字节数！）。
  * @warning 采用固定多项式 0x04C11DB7、无输入/输出位反转且无最终异或（CRC-32/MPEG-2 模型）；
  *          与常见以太网/zlib LSB-first CRC-32 结果不同，跨端校验时务必统一算法参数与字节序。
  * @retval uint32_t 计算得到的 32 位 CRC 结果
  */
uint32_t HAL_CRC_Calculate(CRC_HandleTypeDef *hcrc, const uint32_t pBuffer[], uint32_t BufferLength)
{
  uint32_t index;      /* CRC 输入数据缓冲区下标 */
  uint32_t temp = 0U;  /* CRC 输出结果（读自 hcrc->Instance->DR 寄存器） */

  /* 更新 CRC 外设状态为忙 */
  hcrc->State = HAL_CRC_STATE_BUSY;

  /* 复位 CRC 计算单元（DR 恢复为硬件固定初值 0xFFFFFFFF） */
  __HAL_CRC_DR_RESET(hcrc);

  /* 逐字将 32 位输入数据送入 CRC 计算单元 */
  for (index = 0U; index < BufferLength; index++)
  {
    hcrc->Instance->DR = pBuffer[index];
  }
  temp = hcrc->Instance->DR;

  /* 更新 CRC 外设状态为就绪 */
  hcrc->State = HAL_CRC_STATE_READY;

  /* 返回 CRC 计算结果 */
  return temp;
}

/**
  * @}
  */

/** @defgroup CRC_Exported_Functions_Group3 外设状态函数
  *  @brief    外设状态函数。
  *
@verbatim
 ===============================================================================
                      ##### 外设状态函数 #####
 ===============================================================================
    [..]
    本小节允许在运行期获取 CRC 外设句柄状态。

@endverbatim
  * @{
  */

/**
  * @brief  返回 CRC 句柄当前状态。
  * @param  hcrc CRC 句柄
  * @retval HAL 状态
  */
HAL_CRC_StateTypeDef HAL_CRC_GetState(const CRC_HandleTypeDef *hcrc)
{
  /* 返回 CRC 句柄状态 */
  return hcrc->State;
}

/**
  * @}
  */

/**
  * @}
  */


#endif /* HAL_CRC_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */
