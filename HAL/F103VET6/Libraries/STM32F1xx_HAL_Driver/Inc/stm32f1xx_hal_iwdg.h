/**
  ******************************************************************************
  * @file    stm32f1xx_hal_iwdg.h
  * @author  MCD Application Team
  * @brief   IWDG（独立看门狗）HAL 模块头文件。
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
#ifndef STM32F1xx_HAL_IWDG_H
#define STM32F1xx_HAL_IWDG_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含头文件 ---------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @defgroup IWDG IWDG
  * @{
  */

/* 导出类型 -----------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Types IWDG 导出类型
  * @{
  */

/**
  * @brief  IWDG 初始化结构体定义
  */
typedef struct
{
  uint32_t Prescaler;  /*!< 选择 IWDG 时钟预分频系数。
                            参数取值：@ref IWDG_Prescaler 中的宏定义（4 ~ 256 分频）。
                            @note 预分频器时钟源固定为内部低速 RC 振荡器 LSI（标称 40kHz，
                                  实际随温度与供电电压在约 30~60kHz 间漂移）。 */

  uint32_t Reload;     /*!< 指定 IWDG 向下计数器的重装载值。
                            参数取值：Min_Data = 0 至 Max_Data = 0x0FFF（12 位寄存器）。
                            @note 超时时间估算：Tout = (4 * 2^PR * (Reload + 1)) / f_LSI（秒）。
                                  需根据 LSI 实际偏差预留充足喂狗裕量。 */

} IWDG_InitTypeDef;

/**
  * @brief  IWDG 句柄结构体定义
  */
typedef struct
{
  IWDG_TypeDef                 *Instance;  /*!< 寄存器基地址指针 */

  IWDG_InitTypeDef             Init;       /*!< IWDG 初始化所需配置参数 */
} IWDG_HandleTypeDef;


/**
  * @}
  */

/* 导出常量 -----------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Constants IWDG 导出常量
  * @{
  */

/** @defgroup IWDG_Prescaler IWDG 预分频系数
  * @{
  */
/** @brief IWDG 预分频系数设置为 4 */
#define IWDG_PRESCALER_4                0x00000000u

/** @brief IWDG 预分频系数设置为 8 */
#define IWDG_PRESCALER_8                IWDG_PR_PR_0

/** @brief IWDG 预分频系数设置为 16 */
#define IWDG_PRESCALER_16               IWDG_PR_PR_1

/** @brief IWDG 预分频系数设置为 32 */
#define IWDG_PRESCALER_32               (IWDG_PR_PR_1 | IWDG_PR_PR_0)

/** @brief IWDG 预分频系数设置为 64 */
#define IWDG_PRESCALER_64               IWDG_PR_PR_2

/** @brief IWDG 预分频系数设置为 128 */
#define IWDG_PRESCALER_128              (IWDG_PR_PR_2 | IWDG_PR_PR_0)

/** @brief IWDG 预分频系数设置为 256 */
#define IWDG_PRESCALER_256              (IWDG_PR_PR_2 | IWDG_PR_PR_1)
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 -------------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Macros IWDG 导出宏
  * @{
  */

/**
  * @brief  使能并启动 IWDG 外设。
  * @param  __HANDLE__  IWDG 句柄
  * @note   向 KR 写入 0xCCCC 后硬件自动强制开启 LSI 并开始倒计数，不可再由软件关闭。
  * @retval 无
  */
#define __HAL_IWDG_START(__HANDLE__)                WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_ENABLE)

/**
  * @brief  使用重装载寄存器（IWDG_RLR）中的值重载 IWDG 计数器（喂狗）。
  *         同时会关闭对 IWDG_PR 和 IWDG_RLR 寄存器的写访问保护。
  * @param  __HANDLE__  IWDG 句柄
  * @retval 无
  */
#define __HAL_IWDG_RELOAD_COUNTER(__HANDLE__)       WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_RELOAD)

/**
  * @}
  */

/* 导出函数 -----------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Functions  IWDG 导出函数
  * @{
  */

/** @defgroup IWDG_Exported_Functions_Group1 初始化与启动函数
  * @{
  */
/* 初始化/启动函数 ************************************************************/

/**
  * @brief  初始化独立看门狗（IWDG）并立即启动硬件计数
  * @param  hiwdg: IWDG 句柄指针
  * @note   【超时时间估算公式】
  *         IWDG 由芯片内部专用的低速 RC 振荡器（LSI，标称 40kHz，实际约 30~60kHz）独立供电驱动：
  *         溢出超时时间：Tout = (4 * 2^PR * (Reload + 1)) / 40000 秒
  *         例如：Prescaler = IWDG_PRESCALER_64, Reload = 624 对应超时时间约为 1.0 秒。
  * @warning 【不可逆启动警告】
  *          在 STM32 硬件设计中，独立看门狗一旦被初始化启动，【在本次上电运行期间任何软件指令都无法将其关闭】！
  *          系统必须定期调用 HAL_IWDG_Refresh() 喂狗，否则看门狗计数归零将触发全片硬件复位。
  * @retval HAL 状态
  */
HAL_StatusTypeDef     HAL_IWDG_Init(IWDG_HandleTypeDef *hiwdg);
/**
  * @}
  */

/** @defgroup IWDG_Exported_Functions_Group2 IO 操作函数
  * @{
  */
/* I/O 操作函数 ***************************************************************/

/**
  * @brief  刷新/重载独立看门狗计数器（即常说的“喂狗”）
  * @param  hiwdg: IWDG 句柄指针
  * @note   向 IWDG_KR 寄存器写入键值 0xAAAA，使计数器重新装载初始设定值，防止芯片复位。
  * @warning 喂狗操作应置于主循环最外层或核心健康监控任务中，严禁在定时器中断中机械喂狗（否则主循环卡死也无法检测）。
  * @retval HAL 状态
  */
HAL_StatusTypeDef     HAL_IWDG_Refresh(IWDG_HandleTypeDef *hiwdg);
/**
  * @}
  */

/**
  * @}
  */

/* 私有常量 -----------------------------------------------------------------*/
/** @defgroup IWDG_Private_Constants IWDG 私有常量
  * @{
  */

/**
  * @brief  IWDG 键值寄存器（KR）位掩码
  */
/** @brief IWDG 计数器重装载（喂狗）键值 */
#define IWDG_KEY_RELOAD                 0x0000AAAAu

/** @brief IWDG 外设启动键值 */
#define IWDG_KEY_ENABLE                 0x0000CCCCu

/** @brief IWDG_PR 与 IWDG_RLR 写访问使能键值 */
#define IWDG_KEY_WRITE_ACCESS_ENABLE    0x00005555u

/** @brief IWDG_PR 与 IWDG_RLR 写访问禁止键值 */
#define IWDG_KEY_WRITE_ACCESS_DISABLE   0x00000000u

/**
  * @}
  */

/* 私有宏 -------------------------------------------------------------------*/
/** @defgroup IWDG_Private_Macros IWDG 私有宏
  * @{
  */

/**
  * @brief  使能对 IWDG_PR 和 IWDG_RLR 寄存器的写访问。
  * @param  __HANDLE__  IWDG 句柄
  * @retval 无
  */
#define IWDG_ENABLE_WRITE_ACCESS(__HANDLE__)  WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_WRITE_ACCESS_ENABLE)

/**
  * @brief  禁止对 IWDG_PR 和 IWDG_RLR 寄存器的写访问。
  * @param  __HANDLE__  IWDG 句柄
  * @retval 无
  */
#define IWDG_DISABLE_WRITE_ACCESS(__HANDLE__) WRITE_REG((__HANDLE__)->Instance->KR, IWDG_KEY_WRITE_ACCESS_DISABLE)

/**
  * @brief  校验 IWDG 预分频系数是否合法。
  * @param  __PRESCALER__  IWDG 预分频系数值
  * @retval 合法返回非 0，否则返回 0
  */
#define IS_IWDG_PRESCALER(__PRESCALER__)      (((__PRESCALER__) == IWDG_PRESCALER_4)  || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_8)  || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_16) || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_32) || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_64) || \
                                               ((__PRESCALER__) == IWDG_PRESCALER_128)|| \
                                               ((__PRESCALER__) == IWDG_PRESCALER_256))

/**
  * @brief  校验 IWDG 重装载值是否合法（不超过 12 位最大值 0x0FFF）。
  * @param  __RELOAD__  IWDG 重装载值
  * @retval 合法返回非 0，否则返回 0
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

#endif /* STM32F1xx_HAL_IWDG_H */
