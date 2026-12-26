/**
  ******************************************************************************
  * @file    stm32f1xx_hal_wwdg.c
  * @author  MCD Application Team
  * @brief   WWDG（窗口看门狗）HAL 模块驱动。
  *          本文件提供固件函数以管理窗口看门狗（WWDG）外设的以下功能：
  *           + 初始化与配置函数
  *           + IO 操作函数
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
                      ##### WWDG 专属特性 #####
  ==============================================================================
  [..]
    一旦使能 WWDG，若程序未在预设时间窗口内将向下计数器（T[6:0]）刷新，
    则当计数器从 0x40 递减到 0x3F 时触发系统复位。

    (+) 若在计数器尚未递减至刷新窗口值（Window）之前就执行喂狗操作，
        同样会触发 MCU 复位。这意味着喂狗操作必须落在严格受限的时间窗口内。
    (+) WWDG 一旦使能，除系统复位外无法通过软件关闭。
    (+) 如应用需要，可使能提前唤醒中断（EWI），在真正产生复位之前获得预警，
        以便执行安全操作或记录故障日志。当向下计数器到达 0x40 时触发该中断；
        此机制要求在 NVIC 中使能 WWDG 中断线。EWI 一旦使能，除系统复位外无法关闭。
    (+) 可通过 RCC_CSR 寄存器中的 WWDGRST 标志位判断是否由 WWDG 引发复位。
    (+) WWDG 计数器输入时钟来源于 APB1 时钟（PCLK1）经固定 4096 分频及可编程预分频。
    (+) WWDG 时钟 (Hz) = PCLK1 / (4096 * Prescaler)
    (+) WWDG 超时时间 (ms) = 1000 * (T[5:0] + 1) / WWDG 时钟 (Hz)
        其中 T[5:0] 为 Counter 的低 6 位。
    (+) 允许执行 WWDG 喂狗的时间窗口范围如下：
        (++) 最短允许时间 (ms) = 1000 * (Counter - Window) / WWDG 时钟（早于此时间喂狗会复位）
        (++) 最长允许时间 (ms) = 1000 * (Counter - 0x40) / WWDG 时钟（晚于此时间跌破 0x40 会复位）
    (+) 典型参考值（PCLK1 = 36MHz）：
        (++) 最小计数 (T[5:0] = 0x00)、1 分频：复位前最大超时约 910us
        (++) 最大计数 (T[5:0] = 0x3F)、8 分频：复位前最大超时约 58.25ms

                     ##### 如何使用本驱动 #####
  ==============================================================================

    *** 通用驱动使用流程 ***
    ===========================

  [..]
    (+) 调用 __HAL_RCC_WWDG_CLK_ENABLE() 使能 WWDG 的 APB1 时钟。
    (+) 调用 HAL_WWDG_Init() 配置预分频系数、刷新窗口值、计数器初值及提前唤醒中断状态。
        该函数会自动使能 WWDG 并启动向下计数，退出函数时刻即可作为计时基准。
        务必保证 Counter 大于 0x40，以免启动后立即触发复位。
    (+) 若使能了提前唤醒中断（EWI），当计数器到达 0x40 时产生中断。
        在中断服务函数中调用 HAL_WWDG_IRQHandler() 后，标志位会被自动清除并执行
        用户回调 HAL_WWDG_EarlyWakeupCallback()。用户可通过重定义该回调函数添加自定义处理。
    (+) 随后应用程序必须在正常运行期间调用 HAL_WWDG_Refresh() 定期喂狗以防止复位，
        且喂狗动作必须发生在计数器小于所配置窗口值（Window）之后、跌破 0x40 之前。

    *** 回调注册机制 ***
    =============================

  [..]
    当编译宏 USE_HAL_WWDG_REGISTER_CALLBACKS 定义为 1 时，支持在运行期动态注册驱动回调。
    使用 HAL_WWDG_RegisterCallback() 注册用户回调函数。

    (+) HAL_WWDG_RegisterCallback() 支持注册以下回调：
        (++) EwiCallback : 提前唤醒中断回调。
        (++) MspInitCallback : WWDG MspInit 回调。
    该函数接收 HAL 外设句柄、回调 ID 和用户回调函数指针作为参数。

    (+) 使用 HAL_WWDG_UnRegisterCallback() 将回调重置为默认的弱定义（weak）函数，
    接收 HAL 外设句柄和回调 ID 作为参数，支持重置以下回调：
        (++) EwiCallback : 提前唤醒中断回调。
        (++) MspInitCallback : WWDG MspInit 回调。

    [..]
    调用 HAL_WWDG_Init() 时，仅当回调此前未被注册过，才会将其重置为对应的
    默认弱定义函数 HAL_WWDG_EarlyWakeupCallback() 和 HAL_WWDG_MspInit()。

    [..]
    当 USE_HAL_WWDG_REGISTER_CALLBACKS 定义为 0 或未定义时，回调注册功能不可用，
    系统直接使用弱定义（weak）回调。

    *** WWDG HAL 驱动宏列表 ***
    ===================================
    [..]
      以下为 WWDG HAL 驱动提供的常用宏：
      (+) __HAL_WWDG_ENABLE: 使能 WWDG 外设
      (+) __HAL_WWDG_GET_FLAG: 获取指定的 WWDG 标志位状态
      (+) __HAL_WWDG_CLEAR_FLAG: 清除 WWDG 挂起标志位
      (+) __HAL_WWDG_ENABLE_IT: 使能 WWDG 提前唤醒中断

  @endverbatim
  */

/* 包含头文件 ---------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

#ifdef HAL_WWDG_MODULE_ENABLED
/** @defgroup WWDG WWDG
  * @brief WWDG HAL 模块驱动。
  * @{
  */

/* 私有类型 -----------------------------------------------------------------*/
/* 私有宏定义 ---------------------------------------------------------------*/
/* 私有宏 -------------------------------------------------------------------*/
/* 私有变量 -----------------------------------------------------------------*/
/* 私有函数原型 -------------------------------------------------------------*/
/* 导出函数 -----------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Functions WWDG 导出函数
  * @{
  */

/** @defgroup WWDG_Exported_Functions_Group1 初始化与配置函数
  *  @brief    初始化与配置函数。
  *
@verbatim
  ==============================================================================
          ##### 初始化与配置函数 #####
  ==============================================================================
  [..]
    本节提供以下函数：
      (+) 根据关联句柄中 WWDG_InitTypeDef 的指定参数初始化并启动 WWDG。
      (+) 初始化 WWDG MSP（底层硬件相关配置）。

@endverbatim
  * @{
  */

/**
  * @brief  根据关联句柄中 WWDG_InitTypeDef 的参数初始化并启动 WWDG。
  * @param  hwwdg  指向包含指定 WWDG 模块配置信息的 WWDG_HandleTypeDef 结构体指针。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_WWDG_Init(WWDG_HandleTypeDef *hwwdg)
{
  /* 检查 WWDG 句柄是否有效 */
  if (hwwdg == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_WWDG_ALL_INSTANCE(hwwdg->Instance));
  assert_param(IS_WWDG_PRESCALER(hwwdg->Init.Prescaler));
  assert_param(IS_WWDG_WINDOW(hwwdg->Init.Window));
  assert_param(IS_WWDG_COUNTER(hwwdg->Init.Counter));
  assert_param(IS_WWDG_EWI_MODE(hwwdg->Init.EWIMode));

#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
  /* 初始化未注册的回调函数指针 */
  if (hwwdg->EwiCallback == NULL)
  {
    hwwdg->EwiCallback = HAL_WWDG_EarlyWakeupCallback;
  }

  if (hwwdg->MspInitCallback == NULL)
  {
    hwwdg->MspInitCallback = HAL_WWDG_MspInit;
  }

  /* 初始化底层硬件 */
  hwwdg->MspInitCallback(hwwdg);
#else
  /* 初始化底层硬件 */
  HAL_WWDG_MspInit(hwwdg);
#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */

  /* 设置 WWDG 计数器初值并置位 WDGA 使能看门狗 */
  WRITE_REG(hwwdg->Instance->CR, (WWDG_CR_WDGA | hwwdg->Init.Counter));

  /* 设置 WWDG 预分频系数、窗口值及提前唤醒中断使能位 */
  WRITE_REG(hwwdg->Instance->CFR, (hwwdg->Init.EWIMode | hwwdg->Init.Prescaler | hwwdg->Init.Window));

  /* 返回函数执行状态 */
  return HAL_OK;
}


/**
  * @brief  初始化 WWDG MSP（底层硬件相关配置）。
  * @param  hwwdg  指向包含指定 WWDG 模块配置信息的 WWDG_HandleTypeDef 结构体指针。
  * @note   在用户文件中重写本函数时，可加入状态判断机制以避免重复调用 HAL_WWDG_Init()
  *         修改参数时重复执行底层初始化。
  * @retval 无
  */
__weak void HAL_WWDG_MspInit(WWDG_HandleTypeDef *hwwdg)
{
  /* 防止未使用参数的编译警告 */
  UNUSED(hwwdg);

  /* 注意：请勿直接修改本函数；如需回调处理，可在用户文件中自行实现 HAL_WWDG_MspInit */
}


#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
/**
  * @brief  注册用户自定义 WWDG 回调函数（替代默认弱定义回调）。
  * @param  hwwdg WWDG 句柄
  * @param  CallbackID 待注册的回调 ID，可取以下值：
  *           @arg @ref HAL_WWDG_EWI_CB_ID 提前唤醒中断回调 ID
  *           @arg @ref HAL_WWDG_MSPINIT_CB_ID MspInit 回调 ID
  * @param  pCallback 用户回调函数指针
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_WWDG_RegisterCallback(WWDG_HandleTypeDef *hwwdg, HAL_WWDG_CallbackIDTypeDef CallbackID,
                                            pWWDG_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (pCallback == NULL)
  {
    status = HAL_ERROR;
  }
  else
  {
    switch (CallbackID)
    {
      case HAL_WWDG_EWI_CB_ID:
        hwwdg->EwiCallback = pCallback;
        break;

      case HAL_WWDG_MSPINIT_CB_ID:
        hwwdg->MspInitCallback = pCallback;
        break;

      default:
        status = HAL_ERROR;
        break;
    }
  }

  return status;
}


/**
  * @brief  注销 WWDG 回调函数（恢复为默认弱定义回调）。
  * @param  hwwdg WWDG 句柄
  * @param  CallbackID 待注销的回调 ID，可取以下值：
  *           @arg @ref HAL_WWDG_EWI_CB_ID 提前唤醒中断回调 ID
  *           @arg @ref HAL_WWDG_MSPINIT_CB_ID MspInit 回调 ID
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_WWDG_UnRegisterCallback(WWDG_HandleTypeDef *hwwdg, HAL_WWDG_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  switch (CallbackID)
  {
    case HAL_WWDG_EWI_CB_ID:
      hwwdg->EwiCallback = HAL_WWDG_EarlyWakeupCallback;
      break;

    case HAL_WWDG_MSPINIT_CB_ID:
      hwwdg->MspInitCallback = HAL_WWDG_MspInit;
      break;

    default:
      status = HAL_ERROR;
      break;
  }

  return status;
}
#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @defgroup WWDG_Exported_Functions_Group2 IO 操作函数
  *  @brief    IO 操作函数
  *
@verbatim
  ==============================================================================
                      ##### IO 操作函数 #####
  ==============================================================================
  [..]
    本节提供以下函数：
    (+) 刷新（喂狗）WWDG 计数器。
    (+) 处理 WWDG 中断请求及关联回调。

@endverbatim
  * @{
  */

/**
  * @brief  刷新 WWDG 计数器（喂狗）。
  * @param  hwwdg  指向包含指定 WWDG 模块配置信息的 WWDG_HandleTypeDef 结构体指针。
  * @warning 必须在计数器递减至窗口值（Window）以下且不低于 0x40 时调用，
  *          过早喂狗会立即触发系统复位！
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_WWDG_Refresh(WWDG_HandleTypeDef *hwwdg)
{
  /* 将配置的 Counter 初值写入 WWDG CR 寄存器以完成喂狗 */
  WRITE_REG(hwwdg->Instance->CR, (hwwdg->Init.Counter));

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  处理 WWDG 中断请求。
  * @note   提前唤醒中断（EWI）用于在真正产生系统复位前执行安全处理或记录日志。
  *         在 HAL_WWDG_Init() 中将 EWIMode 设为 WWDG_EWI_ENABLE 即可使能。
  *         当向下计数器到达 0x40 时触发 EWI 中断，可在对应中断服务函数中
  *         执行紧急通信或数据保存操作，随后若未喂狗则会发生复位。
  * @param  hwwdg  指向包含指定 WWDG 模块配置信息的 WWDG_HandleTypeDef 结构体指针。
  * @retval 无
  */
void HAL_WWDG_IRQHandler(WWDG_HandleTypeDef *hwwdg)
{
  /* 检查提前唤醒中断（EWI）是否已使能 */
  if (__HAL_WWDG_GET_IT_SOURCE(hwwdg, WWDG_IT_EWI) != RESET)
  {
    /* 检查是否发生了 WWDG 提前唤醒中断 */
    if (__HAL_WWDG_GET_FLAG(hwwdg, WWDG_FLAG_EWIF) != RESET)
    {
      /* 清除 WWDG 提前唤醒中断标志位 */
      __HAL_WWDG_CLEAR_FLAG(hwwdg, WWDG_FLAG_EWIF);

#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
      /* 调用已注册的提前唤醒回调 */
      hwwdg->EwiCallback(hwwdg);
#else
      /* 调用默认提前唤醒回调 */
      HAL_WWDG_EarlyWakeupCallback(hwwdg);
#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */
    }
  }
}


/**
  * @brief  WWDG 提前唤醒回调函数。
  * @param  hwwdg  指向包含指定 WWDG 模块配置信息的 WWDG_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_WWDG_EarlyWakeupCallback(WWDG_HandleTypeDef *hwwdg)
{
  /* 防止未使用参数的编译警告 */
  UNUSED(hwwdg);

  /* 注意：请勿直接修改本函数；如需回调处理，可在用户文件中自行实现 HAL_WWDG_EarlyWakeupCallback */
}

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_WWDG_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */
