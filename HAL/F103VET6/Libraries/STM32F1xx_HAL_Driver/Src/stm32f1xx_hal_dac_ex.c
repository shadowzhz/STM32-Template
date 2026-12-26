/**
  ******************************************************************************
  * @file    stm32f1xx_hal_dac_ex.c
  * @author  MCD Application Team
  * @brief   DAC HAL 扩展模块驱动程序。
  *          本文件提供用于管理 DAC 外设扩展功能（双通道同步操作、三角波与噪声波生成）的固件函数。
  *          @note 仅大容量/超大容量/互联型（如 STM32F103VET6）及 F100 系列具备
  *                硬件 DAC 外设；STM32F103C8T6（中容量）无硬件 DAC。
  *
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
  ==============================================================================
                      ##### 驱动使用方法 #####
  ==============================================================================
    [..]
     *** 波形信号生成操作 ***
     ========================
     [..]
      (+) 使用 HAL_DACEx_TriangleWaveGenerate() 生成三角波信号。
      (+) 使用 HAL_DACEx_NoiseWaveGenerate() 生成噪声波信号。
     [..]
     (@) 启用波形生成前，请确保输出引脚（PA4=DAC_OUT1，PA5=DAC_OUT2）已配置为
         GPIO_MODE_ANALOG，并注意开启 OutputBuffer 时输出无法完全贴近 0V/VREF+
         （典型范围约 0.2V ~ VREF+ - 0.2V）。

 @endverbatim
  ******************************************************************************
  */


/* 包含头文件 -----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

#ifdef HAL_DAC_MODULE_ENABLED

#if defined(DAC)

/** @defgroup DACEx DACEx
  * @brief DAC 扩展 HAL 模块驱动
  * @{
  */

/* 私有类型 -------------------------------------------------------------------*/
/* 私有宏定义 -----------------------------------------------------------------*/

/* 私有宏 ---------------------------------------------------------------------*/
/* 私有变量 -------------------------------------------------------------------*/
/* 私有函数原型 ---------------------------------------------------------------*/
/* 导出函数 -------------------------------------------------------------------*/

/** @defgroup DACEx_Exported_Functions DACEx 导出函数
  * @{
  */

/** @defgroup DACEx_Exported_Functions_Group2 IO 操作函数
  *  @brief    扩展 IO 操作函数
  *
@verbatim
  ==============================================================================
                 ##### 扩展功能函数 #####
  ==============================================================================
    [..]  本节提供用于以下操作的函数：
      (+) 双通道同步启动转换。
      (+) 双通道同步停止转换。
      (+) 使能三角波/噪声波生成。
      (+) 设置双通道数据保持寄存器值。
      (+) 读取双通道输出寄存器值。

@endverbatim
  * @{
  */


/**
  * @brief  使能 DAC 并同时启动两个通道的转换。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DACEx_DualStart(DAC_HandleTypeDef *hdac)
{
  uint32_t tmp_swtrig = 0UL;

  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }


  /* 加锁 */
  __HAL_LOCK(hdac);

  /* 更新 DAC 状态为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

  /* 同时使能两个通道 */
  __HAL_DAC_ENABLE(hdac, DAC_CHANNEL_1);
  __HAL_DAC_ENABLE(hdac, DAC_CHANNEL_2);

  /* 检查各通道是否启用了软件触发 */
  if ((hdac->Instance->CR & (DAC_CR_TEN1 | DAC_CR_TSEL1)) == DAC_TRIGGER_SOFTWARE)
  {
    tmp_swtrig |= DAC_SWTRIGR_SWTRIG1;
  }
  if ((hdac->Instance->CR & (DAC_CR_TEN2 | DAC_CR_TSEL2)) == (DAC_TRIGGER_SOFTWARE << (DAC_CHANNEL_2 & 0x10UL)))
  {
    tmp_swtrig |= DAC_SWTRIGR_SWTRIG2;
  }
  /* 启动所选 DAC 通道的软件触发转换 */
  SET_BIT(hdac->Instance->SWTRIGR, tmp_swtrig);

  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 解锁 */
  __HAL_UNLOCK(hdac);

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  禁用 DAC 并同时停止两个通道的转换。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DACEx_DualStop(DAC_HandleTypeDef *hdac)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }


  /* 同时禁用两个通道 */
  __HAL_DAC_DISABLE(hdac, DAC_CHANNEL_1);
  __HAL_DAC_DISABLE(hdac, DAC_CHANNEL_2);

  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 返回函数执行状态 */
  return HAL_OK;
}


/**
  * @brief  使能所选 DAC 通道的三角波生成功能并设置最大幅值。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2
  * @param  Amplitude 选择三角波最大幅值。
  *          参数取值可以是以下值之一：
  *            @arg DAC_TRIANGLEAMPLITUDE_1: 最大幅值 1
  *            @arg DAC_TRIANGLEAMPLITUDE_3: 最大幅值 3
  *            @arg DAC_TRIANGLEAMPLITUDE_7: 最大幅值 7
  *            @arg DAC_TRIANGLEAMPLITUDE_15: 最大幅值 15
  *            @arg DAC_TRIANGLEAMPLITUDE_31: 最大幅值 31
  *            @arg DAC_TRIANGLEAMPLITUDE_63: 最大幅值 63
  *            @arg DAC_TRIANGLEAMPLITUDE_127: 最大幅值 127
  *            @arg DAC_TRIANGLEAMPLITUDE_255: 最大幅值 255
  *            @arg DAC_TRIANGLEAMPLITUDE_511: 最大幅值 511
  *            @arg DAC_TRIANGLEAMPLITUDE_1023: 最大幅值 1023
  *            @arg DAC_TRIANGLEAMPLITUDE_2047: 最大幅值 2047
  *            @arg DAC_TRIANGLEAMPLITUDE_4095: 最大幅值 4095
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DACEx_TriangleWaveGenerate(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Amplitude)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));
  assert_param(IS_DAC_LFSR_UNMASK_TRIANGLE_AMPLITUDE(Amplitude));

  /* 加锁 */
  __HAL_LOCK(hdac);

  /* 更新 DAC 状态为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

  /* 为所选 DAC 通道使能三角波生成 */
  MODIFY_REG(hdac->Instance->CR, ((DAC_CR_WAVE1) | (DAC_CR_MAMP1)) << (Channel & 0x10UL),
             (DAC_CR_WAVE1_1 | Amplitude) << (Channel & 0x10UL));

  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 解锁 */
  __HAL_UNLOCK(hdac);

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  使能所选 DAC 通道的噪声波生成功能并设置 LFSR 取消屏蔽位宽。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2
  * @param  Amplitude 选择用于噪声波生成的 LFSR 取消屏蔽位。
  *          参数取值可以是以下值之一：
  *            @arg DAC_LFSRUNMASK_BIT0: 取消屏蔽 LFSR 位 0
  *            @arg DAC_LFSRUNMASK_BITS1_0: 取消屏蔽 LFSR 位 [1:0]
  *            @arg DAC_LFSRUNMASK_BITS2_0: 取消屏蔽 LFSR 位 [2:0]
  *            @arg DAC_LFSRUNMASK_BITS3_0: 取消屏蔽 LFSR 位 [3:0]
  *            @arg DAC_LFSRUNMASK_BITS4_0: 取消屏蔽 LFSR 位 [4:0]
  *            @arg DAC_LFSRUNMASK_BITS5_0: 取消屏蔽 LFSR 位 [5:0]
  *            @arg DAC_LFSRUNMASK_BITS6_0: 取消屏蔽 LFSR 位 [6:0]
  *            @arg DAC_LFSRUNMASK_BITS7_0: 取消屏蔽 LFSR 位 [7:0]
  *            @arg DAC_LFSRUNMASK_BITS8_0: 取消屏蔽 LFSR 位 [8:0]
  *            @arg DAC_LFSRUNMASK_BITS9_0: 取消屏蔽 LFSR 位 [9:0]
  *            @arg DAC_LFSRUNMASK_BITS10_0: 取消屏蔽 LFSR 位 [10:0]
  *            @arg DAC_LFSRUNMASK_BITS11_0: 取消屏蔽 LFSR 位 [11:0]
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DACEx_NoiseWaveGenerate(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Amplitude)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));
  assert_param(IS_DAC_LFSR_UNMASK_TRIANGLE_AMPLITUDE(Amplitude));

  /* 加锁 */
  __HAL_LOCK(hdac);

  /* 更新 DAC 状态为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

  /* 为所选 DAC 通道使能噪声波生成 */
  MODIFY_REG(hdac->Instance->CR, ((DAC_CR_WAVE1) | (DAC_CR_MAMP1)) << (Channel & 0x10UL),
             (DAC_CR_WAVE1_0 | Amplitude) << (Channel & 0x10UL));

  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 解锁 */
  __HAL_UNLOCK(hdac);

  /* 返回函数执行状态 */
  return HAL_OK;
}


/**
  * @brief  设置双 DAC 通道的数据保持寄存器值。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Alignment 指定双通道 DAC 的数据对齐方式。
  *          参数取值可以是以下值之一：
  *            DAC_ALIGN_8B_R: 8 位右对齐
  *            DAC_ALIGN_12B_L: 12 位左对齐
  *            DAC_ALIGN_12B_R: 12 位右对齐
  * @param  Data1 要加载到通道 1 数据保持寄存器的数值。
  * @param  Data2 要加载到通道 2 数据保持寄存器的数值。
  * @note   双通道模式下，仅需一次寄存器写入即可同时更新两个 DAC 通道的数据。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DACEx_DualSetValue(DAC_HandleTypeDef *hdac, uint32_t Alignment, uint32_t Data1, uint32_t Data2)
{
  uint32_t data;
  uint32_t tmp;

  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_ALIGN(Alignment));
  assert_param(IS_DAC_DATA(Data1));
  assert_param(IS_DAC_DATA(Data2));

  /* 拼接并计算双通道数据保持寄存器值 */
  if (Alignment == DAC_ALIGN_8B_R)
  {
    data = ((uint32_t)Data2 << 8U) | Data1;
  }
  else
  {
    data = ((uint32_t)Data2 << 16U) | Data1;
  }

  tmp = (uint32_t)hdac->Instance;
  tmp += DAC_DHR12RD_ALIGNMENT(Alignment);

  /* 写入双通道数据保持寄存器 */
  *(__IO uint32_t *)tmp = data;

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  通道 2 非阻塞模式（DMA）传输完成回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DACEx_ConvCpltCallbackCh2(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DACEx_ConvCpltCallbackCh2。
   */
}

/**
  * @brief  通道 2 非阻塞模式（DMA）半传输完成回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DACEx_ConvHalfCpltCallbackCh2(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DACEx_ConvHalfCpltCallbackCh2。
   */
}

/**
  * @brief  通道 2 DAC 错误回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DACEx_ErrorCallbackCh2(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DACEx_ErrorCallbackCh2。
   */
}

/**
  * @brief  通道 2 DAC DMA 下溢回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DACEx_DMAUnderrunCallbackCh2(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DACEx_DMAUnderrunCallbackCh2。
   */
}


/**
  * @}
  */

/** @defgroup DACEx_Exported_Functions_Group3 外设控制函数
  *  @brief    扩展外设控制函数
  *
@verbatim
  ==============================================================================
             ##### 外设控制函数 #####
  ==============================================================================
    [..]  本节提供用于以下操作的函数：
      (+) 获取双通道 DAC 最近一次的数据输出值。

@endverbatim
  * @{
  */


/**
  * @brief  返回双通道 DAC 最近一次的数据输出值。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 双通道 DAC 数据输出值（低 16 位为通道 1 的 DOR1，高 16 位为通道 2 的 DOR2）。
  */
uint32_t HAL_DACEx_DualGetValue(const DAC_HandleTypeDef *hdac)
{
  uint32_t tmp = 0UL;

  tmp |= hdac->Instance->DOR1;

  tmp |= hdac->Instance->DOR2 << 16UL;

  /* 返回拼接后的双通道数据输出寄存器值 */
  return tmp;
}


/**
  * @}
  */
/**
  * @}
  */

/* 私有函数 -------------------------------------------------------------------*/
/** @defgroup DACEx_Private_Functions DACEx 私有函数
  *  @brief    扩展私有函数
  * @{
  */


/**
  * @brief  通道 2 DMA 传输完成内部回调。
  * @param  hdma 指向包含指定 DMA 模块配置信息的 DMA_HandleTypeDef 结构体指针。
  * @retval 无
  */
void DAC_DMAConvCpltCh2(DMA_HandleTypeDef *hdma)
{
  DAC_HandleTypeDef *hdac = (DAC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  hdac->ConvCpltCallbackCh2(hdac);
#else
  HAL_DACEx_ConvCpltCallbackCh2(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

  hdac->State = HAL_DAC_STATE_READY;
}

/**
  * @brief  通道 2 DMA 半传输完成内部回调。
  * @param  hdma 指向包含指定 DMA 模块配置信息的 DMA_HandleTypeDef 结构体指针。
  * @retval 无
  */
void DAC_DMAHalfConvCpltCh2(DMA_HandleTypeDef *hdma)
{
  DAC_HandleTypeDef *hdac = (DAC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;
  /* 调用半传输完成回调 */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  hdac->ConvHalfCpltCallbackCh2(hdac);
#else
  HAL_DACEx_ConvHalfCpltCallbackCh2(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */
}

/**
  * @brief  通道 2 DMA 传输错误内部回调。
  * @param  hdma 指向包含指定 DMA 模块配置信息的 DMA_HandleTypeDef 结构体指针。
  * @retval 无
  */
void DAC_DMAErrorCh2(DMA_HandleTypeDef *hdma)
{
  DAC_HandleTypeDef *hdac = (DAC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

  /* 设置 DAC 错误码为 DMA 错误 */
  hdac->ErrorCode |= HAL_DAC_ERROR_DMA;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  hdac->ErrorCallbackCh2(hdac);
#else
  HAL_DACEx_ErrorCallbackCh2(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

  hdac->State = HAL_DAC_STATE_READY;
}


/**
  * @}
  */

/**
  * @}
  */

#endif /* DAC */

#endif /* HAL_DAC_MODULE_ENABLED */

/**
  * @}
  */
