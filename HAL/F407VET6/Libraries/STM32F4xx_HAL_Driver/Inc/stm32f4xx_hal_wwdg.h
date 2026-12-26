/**
  ******************************************************************************
  * @file    stm32f4xx_hal_wwdg.h
  * @author  MCD Application Team
  * @brief   WWDG（窗口看门狗）HAL 模块头文件。
  * @note    【F407 硬件特性与喂狗窗口避坑】
  *          - WWDG 挂在 APB1 总线上，计数时钟直接依赖 PCLK1（F407 在 168MHz 主频下 APB1 为 **42MHz**）。
  *          - 计数频率：Fwwdg = (PCLK1 / 4096) / 预分频系数（1/2/4/8）。
  *          - 7 位递减计数器仅在 `[0x40, Window]` 区间内允许喂狗（调用 HAL_WWDG_Refresh()）：
  *            * **过早喂狗**（计数值 > Window）会立即触发系统复位！
  *            * **过晚喂狗**（计数值从 0x40 递减到 0x3F，即 < 0x40）同样会触发系统复位！
  *          - 启用 EWI（提前唤醒中断）后，计数值到达 0x40 时触发中断，可作为最后的抢救/日志保存时机。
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
#ifndef STM32F4xx_HAL_WWDG_H
#define STM32F4xx_HAL_WWDG_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup WWDG
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Types WWDG 导出类型
  * @{
  */

/**
  * @brief  WWDG 初始化结构体定义
  */
typedef struct
{
  uint32_t Prescaler;     /*!< 指定 WWDG 预分频系数（基于 APB1 时钟 PCLK1，F407 通常为 42MHz）。
                               参数取值：@ref WWDG_Prescaler 中的值。 */

  uint32_t Window;        /*!< 指定窗口上限值，用于与递减计数器实时比较。
                               参数范围：Min_Data = 0x40 ~ Max_Data = 0x7F。
                               @warning 当计数值 > Window 时喂狗（过早）将立即触发复位！ */

  uint32_t Counter;       /*!< 指定 WWDG 7 位自由运行递减计数器的初始/重装载值。
                               参数范围：Min_Data = 0x40 ~ Max_Data = 0x7F。
                               @warning 当计数值从 0x40 减到 0x3F（< 0x40，过晚）时将触发复位。 */

  uint32_t EWIMode ;      /*!< 指定是否使能 WWDG 提前唤醒中断（EWI，计数器到达 0x40 时触发）。
                               参数取值：@ref WWDG_EWI_Mode 中的值。
                               @note EWI 一旦使能，除系统复位外无法关闭。 */

} WWDG_InitTypeDef;

/**
  * @brief  WWDG 句柄结构体定义
  */
#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
typedef struct __WWDG_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */
{
  WWDG_TypeDef      *Instance;  /*!< 寄存器基地址（通常为 WWDG） */

  WWDG_InitTypeDef  Init;       /*!< WWDG 初始化配置参数        */

#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
  void (* EwiCallback)(struct __WWDG_HandleTypeDef *hwwdg);                  /*!< WWDG 提前唤醒中断（EWI）回调 */

  void (* MspInitCallback)(struct __WWDG_HandleTypeDef *hwwdg);              /*!< WWDG MspInit 回调            */
#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */
} WWDG_HandleTypeDef;

#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL WWDG 通用回调 ID 枚举定义
  */
typedef enum
{
  HAL_WWDG_EWI_CB_ID          = 0x00U,    /*!< WWDG EWI 提前唤醒回调 ID */
  HAL_WWDG_MSPINIT_CB_ID      = 0x01U,    /*!< WWDG MspInit 回调 ID     */
} HAL_WWDG_CallbackIDTypeDef;

/**
  * @brief  HAL WWDG 回调函数指针定义
  */
typedef void (*pWWDG_CallbackTypeDef)(WWDG_HandleTypeDef *hppp);  /*!< 指向 WWDG 通用回调函数的指针 */

#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */
/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Constants WWDG 导出常量
  * @{
  */

/** @defgroup WWDG_Interrupt_definition WWDG 中断定义
  * @{
  */
/** @brief 提前唤醒中断（Early Wakeup Interrupt，计数器到达 0x40 时触发） */
#define WWDG_IT_EWI                         WWDG_CFR_EWI
/**
  * @}
  */

/** @defgroup WWDG_Flag_definition WWDG 标志定义
  * @brief WWDG 状态标志位定义
  * @{
  */
/** @brief 提前唤醒中断标志（Early Wakeup Interrupt Flag） */
#define WWDG_FLAG_EWIF                      WWDG_SR_EWIF
/**
  * @}
  */

/** @defgroup WWDG_Prescaler WWDG 预分频系数
  * @brief F407 典型 PCLK1 = 42MHz（APB1）时的计数器时钟分频
  * @{
  */
/** @brief WWDG 计数时钟 = (PCLK1 / 4096) / 1（PCLK1=42MHz 时约 10.25kHz，单步约 97.5us） */
#define WWDG_PRESCALER_1                    0x00000000u
/** @brief WWDG 计数时钟 = (PCLK1 / 4096) / 2（PCLK1=42MHz 时约 5.13kHz，单步约 195us） */
#define WWDG_PRESCALER_2                    WWDG_CFR_WDGTB_0
/** @brief WWDG 计数时钟 = (PCLK1 / 4096) / 4（PCLK1=42MHz 时约 2.56kHz，单步约 390us） */
#define WWDG_PRESCALER_4                    WWDG_CFR_WDGTB_1
/** @brief WWDG 计数时钟 = (PCLK1 / 4096) / 8（PCLK1=42MHz 时约 1.28kHz，单步约 780us） */
#define WWDG_PRESCALER_8                    (WWDG_CFR_WDGTB_1 | WWDG_CFR_WDGTB_0)
/**
  * @}
  */

/** @defgroup WWDG_EWI_Mode WWDG 提前唤醒中断模式
  * @{
  */
/** @brief 禁用提前唤醒中断（EWI） */
#define WWDG_EWI_DISABLE                    0x00000000u
/** @brief 使能提前唤醒中断（EWI，一旦使能需系统复位才能关闭） */
#define WWDG_EWI_ENABLE                     WWDG_CFR_EWI
/**
  * @}
  */

/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/

/** @defgroup WWDG_Private_Macros WWDG 私有宏
  * @{
  */
#define IS_WWDG_PRESCALER(__PRESCALER__)    (((__PRESCALER__) == WWDG_PRESCALER_1)  || \
                                             ((__PRESCALER__) == WWDG_PRESCALER_2)  || \
                                             ((__PRESCALER__) == WWDG_PRESCALER_4)  || \
                                             ((__PRESCALER__) == WWDG_PRESCALER_8))

#define IS_WWDG_WINDOW(__WINDOW__)          (((__WINDOW__) >= WWDG_CFR_W_6) && ((__WINDOW__) <= WWDG_CFR_W))

#define IS_WWDG_COUNTER(__COUNTER__)        (((__COUNTER__) >= WWDG_CR_T_6) && ((__COUNTER__) <= WWDG_CR_T))

#define IS_WWDG_EWI_MODE(__MODE__)          (((__MODE__) == WWDG_EWI_ENABLE) || \
                                             ((__MODE__) == WWDG_EWI_DISABLE))
/**
  * @}
  */


/* 导出宏 ---------------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Macros WWDG 导出宏
  * @{
  */

/**
  * @brief  使能 WWDG 外设（置位 CR 寄存器中的 WDGA 位）。
  * @param  __HANDLE__  WWDG 句柄指针
  * @retval None
  */
#define __HAL_WWDG_ENABLE(__HANDLE__)                         SET_BIT((__HANDLE__)->Instance->CR, WWDG_CR_WDGA)

/**
  * @brief  使能 WWDG 提前唤醒中断。
  * @param  __HANDLE__  WWDG 句柄指针
  * @param  __INTERRUPT__  指定待使能的中断，取值如下：
  *            @arg WWDG_IT_EWI: 提前唤醒中断
  * @note   该中断一旦使能，除系统复位外无法通过软件禁用。
  * @retval None
  */
#define __HAL_WWDG_ENABLE_IT(__HANDLE__, __INTERRUPT__)       SET_BIT((__HANDLE__)->Instance->CFR, (__INTERRUPT__))

/**
  * @brief  检查指定的 WWDG 中断标志是否置位。
  * @param  __HANDLE__  WWDG 句柄指针
  * @param  __INTERRUPT__  指定待检查的中断标志：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  * @retval WWDG_FLAG 的当前状态（SET 或 RESET）。
  */
#define __HAL_WWDG_GET_IT(__HANDLE__, __INTERRUPT__)        __HAL_WWDG_GET_FLAG((__HANDLE__),(__INTERRUPT__))

/** @brief  清除 WWDG 中断挂起标志位。
  * @param  __HANDLE__  WWDG 句柄指针
  * @param  __INTERRUPT__  指定待清除的中断挂起标志：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  */
#define __HAL_WWDG_CLEAR_IT(__HANDLE__, __INTERRUPT__)      __HAL_WWDG_CLEAR_FLAG((__HANDLE__), (__INTERRUPT__))

/**
  * @brief  检查指定的 WWDG 状态标志是否置位。
  * @param  __HANDLE__  WWDG 句柄指针
  * @param  __FLAG__  指定待检查的标志：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  * @retval WWDG_FLAG 的当前状态（SET 或 RESET）。
  */
#define __HAL_WWDG_GET_FLAG(__HANDLE__, __FLAG__)           (((__HANDLE__)->Instance->SR & (__FLAG__)) == (__FLAG__))

/**
  * @brief  清除 WWDG 挂起标志位（SR 寄存器写 0 清零）。
  * @param  __HANDLE__  WWDG 句柄指针
  * @param  __FLAG__  指定待清除的标志：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  * @retval None
  */
#define __HAL_WWDG_CLEAR_FLAG(__HANDLE__, __FLAG__)         ((__HANDLE__)->Instance->SR = ~(__FLAG__))

/** @brief  检查指定的 WWDG 中断源是否已使能。
  * @param  __HANDLE__  WWDG 句柄指针
  * @param  __INTERRUPT__  指定待检查的中断源：
  *            @arg WWDG_IT_EWI: 提前唤醒中断
  * @retval __INTERRUPT__ 的使能状态（TRUE 或 FALSE）。
  */
#define __HAL_WWDG_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CFR\
                                                              & (__INTERRUPT__)) == (__INTERRUPT__))

/**
  * @}
  */

/* 导出函数 -------------------------------------------------------------------*/

/** @addtogroup WWDG_Exported_Functions
  * @{
  */

/** @addtogroup WWDG_Exported_Functions_Group1
  * @{
  */
/* 初始化与反初始化函数 *******************************************************/
HAL_StatusTypeDef     HAL_WWDG_Init(WWDG_HandleTypeDef *hwwdg);
void                  HAL_WWDG_MspInit(WWDG_HandleTypeDef *hwwdg);
/* 回调注册与注销函数 *********************************************************/
#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef     HAL_WWDG_RegisterCallback(WWDG_HandleTypeDef *hwwdg, HAL_WWDG_CallbackIDTypeDef CallbackID,
                                                pWWDG_CallbackTypeDef pCallback);
HAL_StatusTypeDef     HAL_WWDG_UnRegisterCallback(WWDG_HandleTypeDef *hwwdg, HAL_WWDG_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @addtogroup WWDG_Exported_Functions_Group2
  * @{
  */
/* I/O 操作函数（必须在 [0x40, Window] 窗口内喂狗） **************************/
HAL_StatusTypeDef     HAL_WWDG_Refresh(WWDG_HandleTypeDef *hwwdg);
void                  HAL_WWDG_IRQHandler(WWDG_HandleTypeDef *hwwdg);
void                  HAL_WWDG_EarlyWakeupCallback(WWDG_HandleTypeDef *hwwdg);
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

#endif /* STM32F4xx_HAL_WWDG_H */
