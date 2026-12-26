/**
  ******************************************************************************
  * @file    stm32f1xx_hal_iwdg.c
  * @author  MCD Application Team
  * @brief   IWDG（独立看门狗）HAL 模块驱动。
  *          本文件提供固件函数以管理独立看门狗（IWDG）外设的以下功能：
  *           + 初始化与启动函数
  *           + IO 操作函数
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
                    ##### IWDG 通用特性 #####
  ==============================================================================
  [..]
    (+) IWDG 可通过软件或硬件方式启动（硬件启动通过选项字节配置）。

    (+) IWDG 由内部低速时钟（LSI）驱动，因此即使主时钟发生故障也能保持工作。

    (+) 一旦启动 IWDG，LSI 将被强制开启，且两者均无法再通过软件关闭。
        计数器从复位值（0xFFF）开始向下计数，当计数到达 0x000 时触发系统复位
        （IWDG 复位）。

    (+) 每当向 IWDG_KR 寄存器写入键值 0x0000 AAAA 时，IWDG_RLR 中的值会被
        重新装载到计数器中，从而防止看门狗复位。

    (+) IWDG 位于 VDD 电源域内，在 STOP（停机）和 STANDBY（待机）模式下仍保持
        工作（IWDG 复位可将 CPU 从 STANDBY 模式唤醒）。可通过 RCC_CSR 寄存器
        中的 IWDGRST 标志位判断系统是否因 IWDG 触发复位。

    (+) 调试模式：当微控制器进入调试模式（内核暂停）时，IWDG 计数器是继续正常
        工作还是暂停，取决于 DBG 模块中的 DBG_IWDG_STOP 配置位，可通过
        __HAL_DBGMCU_FREEZE_IWDG() 和 __HAL_DBGMCU_UNFREEZE_IWDG() 宏进行配置。

    [..] @32KHz (LSI) 时的最小-最大超时时间：约 125us / 约 32.7s
         由于 LSI 时钟频率存在个体和温漂偏差，实际 IWDG 超时时间可能有所浮动。
         STM32F1xx 器件支持测量 LSI 时钟频率（LSI 内部连接到 TIM5 CH4 输入捕获，
         具体视芯片型号/容量而定），可使用实测值来获得较高精度的 IWDG 超时配置。

    [..] 默认超时时间（用于等待 IWDG_SR 状态寄存器更新完成）：
         常量 LSI_VALUE 基于 LSI 的标称频率定义。由于上述频率存在偏差，
         默认的等待超时值（由下方宏 HAL_IWDG_DEFAULT_TIMEOUT 定义）可能偏短或偏长。
         在此情况下，可在用户应用层重新定义 LSI_VALUE（例如使用实测 LSI 频率）
         来微调该默认超时时间。

                     ##### 如何使用本驱动 #####
  ==============================================================================
  [..]
    (#) 调用 HAL_IWDG_Init() 函数配置并使用 IWDG：
      (++) 向 IWDG_KEY（KR）寄存器写入启动键值使能实例，LSI 被强制开启且
           IWDG 计数器开始向下计数。
      (++) 使能对配置寄存器 IWDG_PR 和 IWDG_RLR 的写访问。
      (++) 配置 IWDG 预分频系数和计数器重装载值。每次喂狗时该重装载值都会
           加载到 IWDG 计数器中，随后计数器从该值继续向下计数。
      (++) 等待状态寄存器标志位清零（硬件同步完成）。

    (#) 随后应用程序必须在正常运行期间定期调用 HAL_IWDG_Refresh() 函数
        刷新 IWDG 计数器，以防止 MCU 发生复位。

     *** IWDG HAL 驱动常用宏列表 ***
     ====================================
     [..]
       以下为 IWDG HAL 驱动中最常用的宏：
      (+) __HAL_IWDG_START: 使能并启动 IWDG 外设
      (+) __HAL_IWDG_RELOAD_COUNTER: 使用重装载寄存器的值重载 IWDG 计数器

  @endverbatim
  */

/* 包含头文件 ---------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

#ifdef HAL_IWDG_MODULE_ENABLED
/** @addtogroup IWDG
  * @brief IWDG HAL 模块驱动。
  * @{
  */

/* 私有类型 -----------------------------------------------------------------*/
/* 私有宏定义 ---------------------------------------------------------------*/
/** @defgroup IWDG_Private_Defines IWDG 私有定义
  * @{
  */
/* 状态寄存器最多需要经过 5 个经预分频后的 LSI 时钟周期才能完成更新。
   此处将 LSI 时钟周期数向上取整为 6 用于超时计算。
   超时计算采用最大预分频系数（256）以及 LSI_VALUE 常量；用户可根据
   实际 LSI 时钟周期偏差修改 LSI_VALUE。
   结果乘以 1000 转换为毫秒，并额外加上 LSI 启动时间 LSI_STARTUP_TIME
   （同样换算为毫秒）。 */
#define HAL_IWDG_DEFAULT_TIMEOUT        (((6UL * 256UL * 1000UL) / (LSI_VALUE / 128U)) + \
                                         ((LSI_STARTUP_TIME / 1000UL) + 1UL))
#define IWDG_KERNEL_UPDATE_FLAGS        (IWDG_SR_RVU | IWDG_SR_PVU)
/**
  * @}
  */

/* 私有宏 -------------------------------------------------------------------*/
/* 私有变量 -----------------------------------------------------------------*/
/* 私有函数原型 -------------------------------------------------------------*/
/* 导出函数 -----------------------------------------------------------------*/

/** @addtogroup IWDG_Exported_Functions
  * @{
  */

/** @addtogroup IWDG_Exported_Functions_Group1
  *  @brief    初始化与启动函数。
  *
@verbatim
 ===============================================================================
          ##### 初始化与启动函数 #####
 ===============================================================================
 [..]  本节提供以下函数：
      (+) 根据关联句柄中 IWDG_InitTypeDef 的参数初始化 IWDG。
      (+) HAL_IWDG_Init 完成初始化后立即重载看门狗，确保退出函数时具有正确的起始时基。

@endverbatim
  * @{
  */

/**
  * @brief  根据 IWDG_InitTypeDef 中的指定参数初始化并启动独立看门狗。
  *         在退出函数前会自动喂狗一次，以确保计数器从正确的时间基准开始倒计数。
  * @param  hiwdg  指向包含指定 IWDG 模块配置信息的 IWDG_HandleTypeDef 结构体指针。
  * @note   初始化等待 IWDG_SR 更新期间会调用 HAL_GetTick() 判超时，
  *         因此在中断上下文（如 SysTick 无法递增）中调用可能导致超时死循环风险。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_IWDG_Init(IWDG_HandleTypeDef *hiwdg)
{
  uint32_t tickstart;

  /* 检查 IWDG 句柄是否有效 */
  if (hiwdg == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));
  assert_param(IS_IWDG_PRESCALER(hiwdg->Init.Prescaler));
  assert_param(IS_IWDG_RELOAD(hiwdg->Init.Reload));

  /* 使能 IWDG，硬件将自动开启 LSI 振荡器 */
  __HAL_IWDG_START(hiwdg);

  /* 向 KR 写入 0x5555，使能对 IWDG_PR 和 IWDG_RLR 寄存器的写访问 */
  IWDG_ENABLE_WRITE_ACCESS(hiwdg);

  /* 写入目标预分频系数和重装载值 */
  hiwdg->Instance->PR = hiwdg->Init.Prescaler;
  hiwdg->Instance->RLR = hiwdg->Init.Reload;

  /* 记录当前滴答计数，用于判断状态寄存器更新是否超时 */
  tickstart = HAL_GetTick();

  /* 等待 PR 与 RLR 寄存器更新标志位清零 */
  while ((hiwdg->Instance->SR & IWDG_KERNEL_UPDATE_FLAGS) != 0x00u)
  {
    if ((HAL_GetTick() - tickstart) > HAL_IWDG_DEFAULT_TIMEOUT)
    {
      if ((hiwdg->Instance->SR & IWDG_KERNEL_UPDATE_FLAGS) != 0x00u)
      {
        return HAL_TIMEOUT;
      }
    }
  }

  /* 使用重装载寄存器中的值重载 IWDG 计数器 */
  __HAL_IWDG_RELOAD_COUNTER(hiwdg);

  /* 返回函数执行状态 */
  return HAL_OK;
}


/**
  * @}
  */


/** @addtogroup IWDG_Exported_Functions_Group2
  *  @brief   IO 操作函数
  *
@verbatim
 ===============================================================================
                      ##### IO 操作函数 #####
 ===============================================================================
 [..]  本节提供以下函数：
      (+) 刷新（喂狗）IWDG 计数器。

@endverbatim
  * @{
  */

/**
  * @brief  刷新 IWDG 计数器（喂狗）。
  * @param  hiwdg  指向包含指定 IWDG 模块配置信息的 IWDG_HandleTypeDef 结构体指针。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_IWDG_Refresh(IWDG_HandleTypeDef *hiwdg)
{
  /* 使用重装载寄存器中的值重载 IWDG 计数器 */
  __HAL_IWDG_RELOAD_COUNTER(hiwdg);

  /* 返回函数执行状态 */
  return HAL_OK;
}


/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_IWDG_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */
