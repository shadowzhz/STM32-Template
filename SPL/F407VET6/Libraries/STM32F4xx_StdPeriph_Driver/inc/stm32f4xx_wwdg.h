/**
  ******************************************************************************
  * @file    stm32f4xx_wwdg.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含窗口看门狗（WWDG）固件库的所有函数原型与常量定义。
  *          WWDG 依赖 APB1 时钟（F407 典型值 42MHz），计数频率为 PCLK1 / 4096 / 2^WDGTB；
  *          必须在计数器值处于 (0x3F, WindowValue] 窗口内喂狗，过早或过晚喂狗均会触发复位。
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2016 STMicroelectronics</center></h2>
  *
  * 本文件受 MCD-ST Liberty SW License Agreement V2（“许可协议”）约束；
  * 除非符合许可协议条款，否则不得使用本文件。
  * 许可协议获取地址：
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * 除非适用法律要求或书面同意，本软件按“原样”分发，
  * 不附带任何明示或暗示的担保或条件。
  * 请参阅许可协议以了解具体的权限与限制条款。
  *
  ******************************************************************************
  */

/* 定义以下宏，以防止本头文件被递归包含 -------------------------------------*/
#ifndef __STM32F4xx_WWDG_H
#define __STM32F4xx_WWDG_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup WWDG WWDG 窗口看门狗
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/
/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup WWDG_Exported_Constants WWDG 导出常量
  * @{
  */

/** @defgroup WWDG_Prescaler WWDG 时基预分频系数（基于 PCLK1 / 4096）
  * @{
  */
/** @brief (PCLK1 / 4096) / 1，F407(42MHz) 下单步约 97.5us */
#define WWDG_Prescaler_1    ((uint32_t)0x00000000)
/** @brief (PCLK1 / 4096) / 2，F407(42MHz) 下单步约 195.0us */
#define WWDG_Prescaler_2    ((uint32_t)0x00000080)
/** @brief (PCLK1 / 4096) / 4，F407(42MHz) 下单步约 390.1us */
#define WWDG_Prescaler_4    ((uint32_t)0x00000100)
/** @brief (PCLK1 / 4096) / 8，F407(42MHz) 下单步约 780.2us */
#define WWDG_Prescaler_8    ((uint32_t)0x00000180)
/** @brief 校验 WWDG 预分频系数参数是否合法 */
#define IS_WWDG_PRESCALER(PRESCALER) (((PRESCALER) == WWDG_Prescaler_1) || \
                                      ((PRESCALER) == WWDG_Prescaler_2) || \
                                      ((PRESCALER) == WWDG_Prescaler_4) || \
                                      ((PRESCALER) == WWDG_Prescaler_8))
/** @brief 校验 WWDG 窗口上限值是否合法（0x00 ~ 0x7F，实际有效下限通常 > 0x3F） */
#define IS_WWDG_WINDOW_VALUE(VALUE) ((VALUE) <= 0x7F)
/** @brief 校验 WWDG 7 位递减计数器初值是否合法（0x40 ~ 0x7F，低于 0x40 会立即复位） */
#define IS_WWDG_COUNTER(COUNTER) (((COUNTER) >= 0x40) && ((COUNTER) <= 0x7F))

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/* 复位 WWDG 外设为默认状态 ***************************************************/
/**
  * @brief  将 WWDG 外设寄存器复位至默认初始值（通过 RCC_APB1PeriphResetCmd）
  * @retval None
  */
void WWDG_DeInit(void);

/* 预分频器、窗口值与计数器配置函数 *******************************************/
/**
  * @brief  设置 WWDG 时基预分频系数
  * @param  WWDG_Prescaler: 取值见 @ref WWDG_Prescaler
  * @retval None
  */
void WWDG_SetPrescaler(uint32_t WWDG_Prescaler);

/**
  * @brief  设置 WWDG 上窗口值
  * @param  WindowValue: 窗口上限，必须小于等于 0x7F；当计数器值大于该值时喂狗会立即触发复位
  * @retval None
  */
void WWDG_SetWindowValue(uint8_t WindowValue);

/**
  * @brief  使能 WWDG 提前唤醒中断（EWI）
  * @note   当计数器递减至 0x40 时触发 EWI 中断，可在中断中执行最后的安全保存或喂狗。
  * @retval None
  */
void WWDG_EnableIT(void);

/**
  * @brief  重载 WWDG 计数器（喂狗操作）
  * @param  Counter: 新计数值，范围 0x40 ~ 0x7F
  * @warning 必须在当前计数值 <= WindowValue 且 >= 0x40 时调用，过早或过晚均会导致系统复位。
  * @retval None
  */
void WWDG_SetCounter(uint8_t Counter);

/* WWDG 使能函数 **************************************************************/
/**
  * @brief  使能 WWDG 并加载初始计数值
  * @param  Counter: 初始计数值，范围 0x40 ~ 0x7F（bit6 置 1）
  * @note   启动后需先通过 RCC 使能 APB1 上 WWDG 时钟；一旦使能无法通过软件关闭。
  * @retval None
  */
void WWDG_Enable(uint8_t Counter);

/* 中断与标志位管理函数 *******************************************************/
/**
  * @brief  查询 WWDG 提前唤醒中断（EWI）标志位状态
  * @retval FlagStatus: SET 或 RESET
  */
FlagStatus WWDG_GetFlagStatus(void);

/**
  * @brief  清除 WWDG 提前唤醒中断（EWI）标志位
  * @retval None
  */
void WWDG_ClearFlag(void);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_WWDG_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
