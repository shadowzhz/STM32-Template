/**
  ******************************************************************************
  * @file    stm32f4xx_hal_iwdg.h
  * @author  MCD Application Team
  * @brief   IWDG（独立看门狗）HAL 模块头文件。
  * @note    【F407 硬件特性与超时估算】
  *          STM32F407 的 IWDG 由内部低速 RC 振荡器 LSI 驱动，标称频率为 **32kHz**
  *          （注意：不是 F1 系列的 40kHz！）。超时时间估算公式：
  *            Tout = (4 * 2^PR * (Reload + 1)) / 32000  （单位：秒）
  *          其中 4 * 2^PR 即预分频系数（4/8/16/32/64/128/256），Reload 范围 0~0x0FFF。
  *          例如：PR=64、Reload=499 时约 1.0s；最大 PR=256、Reload=4095 时约 32.768s。
  *          由于 LSI 频率存在一定温漂与离散度，请勿将 IWDG 用作高精度定时基准。
  *          一旦通过 __HAL_IWDG_START() 或 HAL_IWDG_Init() 启动，除系统复位外无法关闭。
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
#ifndef STM32F4xx_HAL_IWDG_H
#define STM32F4xx_HAL_IWDG_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @defgroup IWDG IWDG
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Types IWDG 导出类型
  * @{
  */

/**
  * @brief  IWDG 初始化结构体定义
  */
typedef struct
{
  uint32_t Prescaler;  /*!< 选择 IWDG 预分频系数（分频对象为标称 32kHz 的 LSI 时钟）。
                            参数取值：@ref IWDG_Prescaler 中的分频值（4~256）。 */

  uint32_t Reload;     /*!< 指定 IWDG 12 位递减计数器的重装载值（RLR）。
                            参数范围：Min_Data = 0 ~ Max_Data = 0x0FFF（4095）。
                            @note 配合 F407 标称 32kHz LSI，超时时间约为：
                                  Tout = (预分频系数 * (Reload + 1)) / 32000 秒。 */

} IWDG_InitTypeDef;

/**
  * @brief  IWDG 句柄结构体定义
  */
typedef struct
{
  IWDG_TypeDef                 *Instance;  /*!< 寄存器基地址（通常为 IWDG） */

  IWDG_InitTypeDef             Init;       /*!< IWDG 初始化配置参数        */
} IWDG_HandleTypeDef;


/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Constants IWDG 导出常量
  * @{
  */

/** @defgroup IWDG_Prescaler IWDG 预分频系数
  * @brief 基于 F407 内部 LSI（标称 32kHz）的分频选择
  * @{
  */
/** @brief IWDG 4 分频（PR=0，计数频率约 8kHz，单步约 0.125ms，最大约 0.512s） */
#define IWDG_PRESCALER_4                0x00000000u
/** @brief IWDG 8 分频（PR=1，计数频率约 4kHz，单步约 0.25ms，最大约 1.024s） */
#define IWDG_PRESCALER_8                IWDG_PR_PR_0
/** @brief IWDG 16 分频（PR=2，计数频率约 2kHz，单步约 0.5ms，最大约 2.048s） */
#define IWDG_PRESCALER_16               IWDG_PR_PR_1
/** @brief IWDG 32 分频（PR=3，计数频率约 1kHz，单步约 1ms，最大约 4.096s） */
#define IWDG_PRESCALER_32               (IWDG_PR_PR_1 | IWDG_PR_PR_0)
/** @brief IWDG 64 分频（PR=4，计数频率约 500Hz，单步约 2ms，最大约 8.192s） */
#define IWDG_PRESCALER_64               IWDG_PR_PR_2
/** @brief IWDG 128 分频（PR=5，计数频率约 250Hz，单步约 4ms，最大约 16.384s） */
#define IWDG_PRESCALER_128              (IWDG_PR_PR_2 | IWDG_PR_PR_0)
/** @brief IWDG 256 分频（PR=6，计数频率约 125Hz，单步约 8ms，最大约 32.768s） */
#define IWDG_PRESCALER_256              (IWDG_PR_PR_2 | IWDG_PR_PR_1)
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Macros IWDG 导出宏
  * @{
  */

/**
  * @brief  启动 IWDG 外设（向 KR 写入 0xCCCC）。
  * @param  __HANDLE__  IWDG 句柄指针
  * @warning 一旦启动，IWDG 无法通过软件关闭，只能通过系统复位停止。
  * @retval None
  */
#define __HAL_IWDG_START(__HANDLE__)                WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_ENABLE)

/**
  * @brief  使用重装载寄存器（IWDG_RLR）的值刷新 IWDG 计数器（喂狗），
  *         并自动重新锁定对 IWDG_PR 和 IWDG_RLR 的写访问。
  * @param  __HANDLE__  IWDG 句柄指针
  * @retval None
  */
#define __HAL_IWDG_RELOAD_COUNTER(__HANDLE__)       WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_RELOAD)

/**
  * @}
  */

/* 导出函数 -------------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Functions  IWDG 导出函数
  * @{
  */

/** @defgroup IWDG_Exported_Functions_Group1 初始化与启动函数
  * @{
  */
/* 初始化与启动函数 ***********************************************************/
HAL_StatusTypeDef     HAL_IWDG_Init(IWDG_HandleTypeDef *hiwdg);
/**
  * @}
  */

/** @defgroup IWDG_Exported_Functions_Group2 I/O 操作函数
  * @{
  */
/* I/O 操作函数（喂狗） *******************************************************/
HAL_StatusTypeDef     HAL_IWDG_Refresh(IWDG_HandleTypeDef *hiwdg);
/**
  * @}
  */

/**
  * @}
  */

/* 私有常量 -------------------------------------------------------------------*/
/** @defgroup IWDG_Private_Constants IWDG 私有常量
  * @{
  */

/**
  * @brief  IWDG 键值寄存器（KR）命令字
  */
/** @brief 喂狗命令字：重载计数器并关闭 PR/RLR 写访问 */
#define IWDG_KEY_RELOAD                 0x0000AAAAu
/** @brief 启动命令字：使能 IWDG 独立看门狗 */
#define IWDG_KEY_ENABLE                 0x0000CCCCu
/** @brief 解锁命令字：允许写入 IWDG_PR 与 IWDG_RLR 寄存器 */
#define IWDG_KEY_WRITE_ACCESS_ENABLE    0x00005555u
/** @brief 上锁命令字：禁止写入 IWDG_PR 与 IWDG_RLR 寄存器 */
#define IWDG_KEY_WRITE_ACCESS_DISABLE   0x00000000u

/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/
/** @defgroup IWDG_Private_Macros IWDG 私有宏
  * @{
  */

/**
  * @brief  使能对 IWDG_PR 和 IWDG_RLR 寄存器的写访问。
  * @param  __HANDLE__  IWDG 句柄指针
  * @retval None
  */
#define IWDG_ENABLE_WRITE_ACCESS(__HANDLE__)  WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_WRITE_ACCESS_ENABLE)

/**
  * @brief  禁用对 IWDG_PR 和 IWDG_RLR 寄存器的写访问。
  * @param  __HANDLE__  IWDG 句柄指针
  * @retval None
  */
#define IWDG_DISABLE_WRITE_ACCESS(__HANDLE__) WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_WRITE_ACCESS_DISABLE)

/**
  * @brief  校验 IWDG 预分频系数是否合法。
  * @param  __PRESCALER__  IWDG 预分频值
  * @retval None
  */
#define IS_IWDG_PRESCALER(__PRESCALER__)      (((__PRESCALER__) == IWDG_PRESCALER_4)  || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_8)  || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_16) || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_32) || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_64) || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_128)|| \
                                               ((__PRESCALER__) == IWDG_PRESCALER_256))

/**
  * @brief  校验 IWDG 重装载值是否合法（12 位：0 ~ 0x0FFF）。
  * @param  __RELOAD__  IWDG 重装载值
  * @retval None
  */
#define IS_IWDG_RELOAD(__RELOAD__)            ((__RELOAD__) <= IWDG_RLR_RL)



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

#endif /* STM32F4xx_HAL_IWDG_H */
