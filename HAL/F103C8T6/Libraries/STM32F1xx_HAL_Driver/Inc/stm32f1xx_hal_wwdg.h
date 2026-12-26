/**
  ******************************************************************************
  * @file    stm32f1xx_hal_wwdg.h
  * @author  MCD Application Team
  * @brief   WWDG（窗口看门狗）HAL 模块头文件。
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
#ifndef STM32F1xx_HAL_WWDG_H
#define STM32F1xx_HAL_WWDG_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含头文件 ---------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @addtogroup WWDG
  * @{
  */

/* 导出类型 -----------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Types WWDG 导出类型
  * @{
  */

/**
  * @brief  WWDG 初始化结构体定义
  * @warning 【窗口喂狗时机与时钟依赖避坑】
  *          - WWDG 挂接在 APB1 总线，时钟源为 PCLK1（经固定 4096 分频后再按 Prescaler 分频），
  *            主时钟或 PCLK1 预分频变动会直接改变喂狗窗口时间！
  *          - 过早喂狗会复位：必须在向下计数器值 **低于 Window**（且 ≥ 0x40）时调用 HAL_WWDG_Refresh()，
  *            在计数器高于 Window 时写 CR 寄存器会立刻触发系统复位！
  *          - 过晚喂狗也会复位：计数器从 0x40 递减至 0x3F（T6 位清零）时会立即触发系统复位。
  *          - 不可逆启动：WWDG 一旦使能（WDGA=1），在下次系统复位前无法通过软件关闭；
  *            提前唤醒中断（EWI）使能后同样只能靠系统复位关闭。
  */
typedef struct
{
  uint32_t Prescaler;     /*!< 指定 WWDG 预分频系数。
                               参数取值：@ref WWDG_Prescaler 中的值。
                               计数器时钟频率 = (PCLK1 / 4096) / Prescaler。 */

  uint32_t Window;        /*!< 指定与向下计数器比较的 WWDG 窗口上限值。
                               参数取值：Min_Data = 0x40 至 Max_Data = 0x7F。
                               @warning 仅当计数器递减至 <= Window 且 >= 0x40（严格意义上低于 Window）
                                        时才允许喂狗，否则将触发窗口过早喂狗复位。 */

  uint32_t Counter;       /*!< 指定 WWDG 自由运行向下计数器的重载初值。
                               参数取值：Min_Data = 0x40 至 Max_Data = 0x7F。
                               @warning 必须设置大于 0x40（通常满足 Counter >= Window），
                                        否则启动后可能立即触发复位。 */

  uint32_t EWIMode ;      /*!< 指定是否使能 WWDG 提前唤醒中断（EWI）。
                               参数取值：@ref WWDG_EWI_Mode。
                               @note 当计数器到达 0x40 时产生中断，可用于复位前紧急保存关键日志或进入安全状态；
                                     一旦使能，仅系统复位可清除。 */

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
  WWDG_TypeDef      *Instance;  /*!< 寄存器基地址指针 */

  WWDG_InitTypeDef  Init;       /*!< WWDG 初始化所需配置参数 */

#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
  void (* EwiCallback)(struct __WWDG_HandleTypeDef *hwwdg);                  /*!< WWDG 提前唤醒中断回调函数 */

  void (* MspInitCallback)(struct __WWDG_HandleTypeDef *hwwdg);              /*!< WWDG MspInit 底层初始化回调函数 */
#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */
} WWDG_HandleTypeDef;

#if (USE_HAL_WWDG_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL WWDG 通用回调 ID 枚举定义
  */
typedef enum
{
  HAL_WWDG_EWI_CB_ID          = 0x00U,    /*!< WWDG 提前唤醒中断（EWI）回调 ID */
  HAL_WWDG_MSPINIT_CB_ID      = 0x01U,    /*!< WWDG MspInit 回调 ID */
} HAL_WWDG_CallbackIDTypeDef;

/**
  * @brief  HAL WWDG 回调函数指针定义
  */
typedef void (*pWWDG_CallbackTypeDef)(WWDG_HandleTypeDef *hppp);  /*!< 指向 WWDG 通用回调函数的指针 */

#endif /* USE_HAL_WWDG_REGISTER_CALLBACKS */
/**
  * @}
  */

/* 导出常量 -----------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Constants WWDG 导出常量
  * @{
  */

/** @defgroup WWDG_Interrupt_definition WWDG 中断定义
  * @{
  */
/** @brief 提前唤醒中断（EWI），计数器到达 0x40 时触发 */
#define WWDG_IT_EWI                         WWDG_CFR_EWI
/**
  * @}
  */

/** @defgroup WWDG_Flag_definition WWDG 标志位定义
  * @brief WWDG 状态标志位定义
  * @{
  */
/** @brief 提前唤醒中断标志位（EWIF） */
#define WWDG_FLAG_EWIF                      WWDG_SR_EWIF
/**
  * @}
  */

/** @defgroup WWDG_Prescaler WWDG 预分频系数
  * @note  计数器时钟频率依赖于 APB1 外设时钟 PCLK1：f_WWDG = (PCLK1 / 4096) / 预分频系数。
  *        以 STM32F103 最大 PCLK1 = 36MHz、预分频为 8 为例，最大超时时间仅约 58.25ms。
  * @{
  */
/** @brief WWDG 计数器时钟 = (PCLK1 / 4096) / 1 */
#define WWDG_PRESCALER_1                    0x00000000u

/** @brief WWDG 计数器时钟 = (PCLK1 / 4096) / 2 */
#define WWDG_PRESCALER_2                    WWDG_CFR_WDGTB_0

/** @brief WWDG 计数器时钟 = (PCLK1 / 4096) / 4 */
#define WWDG_PRESCALER_4                    WWDG_CFR_WDGTB_1

/** @brief WWDG 计数器时钟 = (PCLK1 / 4096) / 8 */
#define WWDG_PRESCALER_8                    (WWDG_CFR_WDGTB_1 | WWDG_CFR_WDGTB_0)
/**
  * @}
  */

/** @defgroup WWDG_EWI_Mode WWDG 提前唤醒中断模式
  * @{
  */
/** @brief 禁止提前唤醒中断（EWI） */
#define WWDG_EWI_DISABLE                    0x00000000u

/** @brief 使能提前唤醒中断（EWI）；一旦使能，仅系统复位可关闭 */
#define WWDG_EWI_ENABLE                     WWDG_CFR_EWI
/**
  * @}
  */

/**
  * @}
  */

/* 私有宏 -------------------------------------------------------------------*/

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


/* 导出宏 -------------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Macros WWDG 导出宏
  * @{
  */

/**
  * @brief  使能并启动 WWDG 外设。
  * @param  __HANDLE__  WWDG 句柄
  * @note   使能后仅可通过系统复位关闭。
  * @retval 无
  */
#define __HAL_WWDG_ENABLE(__HANDLE__)                         SET_BIT((__HANDLE__)->Instance->CR, WWDG_CR_WDGA)

/**
  * @brief  使能 WWDG 提前唤醒中断（EWI）。
  * @param  __HANDLE__: WWDG 句柄
  * @param  __INTERRUPT__  指定要使能的中断源，可取以下值：
  *            @arg WWDG_IT_EWI: 提前唤醒中断
  * @note   该中断一旦使能，除系统复位外无法通过软件关闭。
  * @retval 无
  */
#define __HAL_WWDG_ENABLE_IT(__HANDLE__, __INTERRUPT__)       SET_BIT((__HANDLE__)->Instance->CFR, (__INTERRUPT__))

/**
  * @brief  检查指定的 WWDG 中断是否已经发生。
  * @param  __HANDLE__  WWDG 句柄
  * @param  __INTERRUPT__  指定要检查的中断标志，可取以下值：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  * @retval WWDG_FLAG 的当前状态（SET 或 RESET）。
  */
#define __HAL_WWDG_GET_IT(__HANDLE__, __INTERRUPT__)        __HAL_WWDG_GET_FLAG((__HANDLE__),(__INTERRUPT__))

/** @brief  清除 WWDG 中断挂起标志位。
  * @param  __HANDLE__  WWDG 句柄
  * @param  __INTERRUPT__  指定要清除的中断挂起标志位，可取以下值：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  */
#define __HAL_WWDG_CLEAR_IT(__HANDLE__, __INTERRUPT__)      __HAL_WWDG_CLEAR_FLAG((__HANDLE__), (__INTERRUPT__))

/**
  * @brief  检查指定的 WWDG 标志位是否置位。
  * @param  __HANDLE__  WWDG 句柄
  * @param  __FLAG__  指定要检查的标志位，可取以下值：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  * @retval WWDG_FLAG 的当前状态（SET 或 RESET）。
  */
#define __HAL_WWDG_GET_FLAG(__HANDLE__, __FLAG__)           (((__HANDLE__)->Instance->SR & (__FLAG__)) == (__FLAG__))

/**
  * @brief  清除 WWDG 的挂起标志位。
  * @param  __HANDLE__  WWDG 句柄
  * @param  __FLAG__  指定要清除的标志位，可取以下值：
  *            @arg WWDG_FLAG_EWIF: 提前唤醒中断标志
  * @retval 无
  */
#define __HAL_WWDG_CLEAR_FLAG(__HANDLE__, __FLAG__)         ((__HANDLE__)->Instance->SR = ~(__FLAG__))

/** @brief  检查指定的 WWDG 中断源是否已使能。
  * @param  __HANDLE__  WWDG 句柄
  * @param  __INTERRUPT__  指定要检查的 WWDG 中断源，可取以下值：
  *            @arg WWDG_IT_EWI: 提前唤醒中断
  * @retval __INTERRUPT__ 的使能状态（TRUE 或 FALSE）。
  */
#define __HAL_WWDG_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CFR\
                                                              & (__INTERRUPT__)) == (__INTERRUPT__))

/**
  * @}
  */

/* 导出函数 -----------------------------------------------------------------*/

/** @addtogroup WWDG_Exported_Functions
  * @{
  */

/** @addtogroup WWDG_Exported_Functions_Group1
  * @{
  */
/* 初始化/反初始化函数 ********************************************************/
HAL_StatusTypeDef     HAL_WWDG_Init(WWDG_HandleTypeDef *hwwdg);
void                  HAL_WWDG_MspInit(WWDG_HandleTypeDef *hwwdg);
/* 回调注册/注销函数 **********************************************************/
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
/* I/O 操作函数 ***************************************************************/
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

#endif /* STM32F1xx_HAL_WWDG_H */
