/**
  ******************************************************************************
  * @file    stm32f4xx_hal_gpio.h
  * @author  MCD Application Team
  * @brief   GPIO HAL 模块头文件。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* 防止头文件重复包含 --------------------------------------------------------*/
#ifndef __STM32F4xx_HAL_GPIO_H
#define __STM32F4xx_HAL_GPIO_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup GPIO
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/
/** @defgroup GPIO_Exported_Types GPIO 导出类型
  * @{
  */

/**
  * @brief GPIO 初始化结构体定义
  */
typedef struct
{
  uint32_t Pin;       /*!< 指定待配置的 GPIO 引脚。
                           参数取值：@ref GPIO_pins_define 中的单个引脚或多个引脚按位或 (|)。
                           @warning 【F407 特殊引脚避坑】
                           - PC13/PC14/PC15：属于备份电源域（侵入检测/RTC），内部开关阻抗较大，
                             灌电流/拉电流约 3mA、最大翻转频率建议不超过 2MHz，切勿直接驱动大负载 LED 或蜂鸣器。
                           - PA13/PA14：上电默认作为 SWD 调试口（SWDIO/SWCLK），切勿误配为普通 GPIO，否则调试器会断开！
                           - PA15/PB3/PB4：上电默认作为 JTAG 引脚（AF0），若需用作普通 IO，在关闭 JTAG 需求后直接通过
                             HAL_GPIO_Init() 配置对应模式即可（F4 无需 F1 的 AFIO 重映射宏）。 */

  uint32_t Mode;      /*!< 指定所选引脚的工作模式。
                           参数取值：@ref GPIO_mode_define 中的枚举宏。
                           - 输入模式：浮空输入、模拟输入
                           - 输出模式：推挽输出、开漏输出（I2C/单总线等总线须使用开漏并外接上拉电阻）
                           - 复用模式：复用推挽、复用开漏（UART/SPI/TIM/CAN 等外设须配合 Alternate 使用）
                           - 外部中断/事件模式：上升沿、下降沿或双边沿触发 */

  uint32_t Pull;      /*!< 指定所选引脚的内部上拉或下拉电阻配置。
                           参数取值：@ref GPIO_pull_define（GPIO_NOPULL / GPIO_PULLUP / GPIO_PULLDOWN）。
                           @note 内部弱上拉/下拉电阻阻值约 30kΩ~50kΩ；对于高速通信（如 400kHz I2C），
                                 内部上拉不足以保证上升沿陡度，需在硬件 PCB 上外接上拉电阻。 */

  uint32_t Speed;     /*!< 指定所选引脚的输出翻转速度 / 压摆率。
                           参数取值：@ref GPIO_speed_define。
                           @note STM32F407 硬件支持 4 档输出速度（区别于 F1 仅 3 档）：
                           - GPIO_SPEED_FREQ_LOW       (约 2MHz)        : 适合按键、低速 LED，EMI 最低
                           - GPIO_SPEED_FREQ_MEDIUM    (12.5~50MHz)     : 适合中速信号
                           - GPIO_SPEED_FREQ_HIGH      (25~100MHz)      : 适合高速 SPI、PWM、USART
                           - GPIO_SPEED_FREQ_VERY_HIGH (50~200MHz)      : 适合 FSMC、SDIO、RMII/ETH、OTG HS 等高频接口
                           实际最高频率还受电源电压 VDD 和外部容性负载影响，详见芯片数据手册。 */

  uint32_t Alternate;  /*!< 指定连接到所选引脚的外设复用功能编号（AF0~AF15）。
                            参数取值：@ref GPIO_Alternate_function_selection（定义于 stm32f4xx_hal_gpio_ex.h）。
                            @note STM32F407 采用独立引脚复用矩阵（AFR 寄存器）直接选择 AF0~AF15，无 F1 的 AFIO 重映射机制。 */
}GPIO_InitTypeDef;

/**
  * @brief  GPIO 引脚电平状态枚举（SET / RESET）
  */
typedef enum
{
  GPIO_PIN_RESET = 0,
  GPIO_PIN_SET
}GPIO_PinState;
/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup GPIO_Exported_Constants GPIO 导出常量
  * @{
  */

/** @defgroup GPIO_pins_define GPIO 引脚定义
  * @{
  */
#define GPIO_PIN_0                 ((uint16_t)0x0001)  /* 引脚 0    */
#define GPIO_PIN_1                 ((uint16_t)0x0002)  /* 引脚 1    */
#define GPIO_PIN_2                 ((uint16_t)0x0004)  /* 引脚 2    */
#define GPIO_PIN_3                 ((uint16_t)0x0008)  /* 引脚 3    */
#define GPIO_PIN_4                 ((uint16_t)0x0010)  /* 引脚 4    */
#define GPIO_PIN_5                 ((uint16_t)0x0020)  /* 引脚 5    */
#define GPIO_PIN_6                 ((uint16_t)0x0040)  /* 引脚 6    */
#define GPIO_PIN_7                 ((uint16_t)0x0080)  /* 引脚 7    */
#define GPIO_PIN_8                 ((uint16_t)0x0100)  /* 引脚 8    */
#define GPIO_PIN_9                 ((uint16_t)0x0200)  /* 引脚 9    */
#define GPIO_PIN_10                ((uint16_t)0x0400)  /* 引脚 10   */
#define GPIO_PIN_11                ((uint16_t)0x0800)  /* 引脚 11   */
#define GPIO_PIN_12                ((uint16_t)0x1000)  /* 引脚 12   */
#define GPIO_PIN_13                ((uint16_t)0x2000)  /* 引脚 13   */
#define GPIO_PIN_14                ((uint16_t)0x4000)  /* 引脚 14   */
#define GPIO_PIN_15                ((uint16_t)0x8000)  /* 引脚 15   */
#define GPIO_PIN_All               ((uint16_t)0xFFFF)  /* 全部引脚 */

#define GPIO_PIN_MASK              0x0000FFFFU /* 用于参数断言校验的引脚掩码 */
/**
  * @}
  */

/** @defgroup GPIO_mode_define GPIO 模式定义
  * @brief GPIO 配置模式
  *        编码规则：0x00WX00YZ
  *           - W  : EXTI 触发边沿检测（3 位）
  *           - X  : EXTI 模式（中断或事件，2 位）
  *           - Y  : 输出类型（推挽或开漏，1 位）
  *           - Z  : GPIO 基本方向模式（输入、输出、复用或模拟，2 位）
  * @{
  */
/** @brief 浮空输入模式（输入电平由外部电路决定） */
#define  GPIO_MODE_INPUT                        MODE_INPUT
/** @brief 通用推挽输出模式（可主动输出高/低电平，适合驱动 LED、普通控制信号） */
#define  GPIO_MODE_OUTPUT_PP                    (MODE_OUTPUT | OUTPUT_PP)
/** @brief 通用开漏输出模式（仅主动拉低到 GND，高电平依赖外部上拉电阻） */
#define  GPIO_MODE_OUTPUT_OD                    (MODE_OUTPUT | OUTPUT_OD)
/** @brief 复用推挽输出模式（由片上外设控制引脚，如 USART/SPI/TIM/ETH） */
#define  GPIO_MODE_AF_PP                        (MODE_AF | OUTPUT_PP)
/** @brief 复用开漏输出模式（由片上外设开漏驱动，如 I2C，须外接上拉电阻） */
#define  GPIO_MODE_AF_OD                        (MODE_AF | OUTPUT_OD)

/** @brief 模拟模式（关闭施密特触发器和内部上下拉，用于 ADC 采样或 DAC 输出以降低漏电） */
#define  GPIO_MODE_ANALOG                       MODE_ANALOG

/** @brief 外部中断模式：上升沿触发 */
#define  GPIO_MODE_IT_RISING                    (MODE_INPUT | EXTI_IT | TRIGGER_RISING)
/** @brief 外部中断模式：下降沿触发 */
#define  GPIO_MODE_IT_FALLING                   (MODE_INPUT | EXTI_IT | TRIGGER_FALLING)
/** @brief 外部中断模式：上升/下降双边沿触发 */
#define  GPIO_MODE_IT_RISING_FALLING            (MODE_INPUT | EXTI_IT | TRIGGER_RISING | TRIGGER_FALLING)

/** @brief 外部事件模式：上升沿触发 */
#define  GPIO_MODE_EVT_RISING                   (MODE_INPUT | EXTI_EVT | TRIGGER_RISING)
/** @brief 外部事件模式：下降沿触发 */
#define  GPIO_MODE_EVT_FALLING                  (MODE_INPUT | EXTI_EVT | TRIGGER_FALLING)
/** @brief 外部事件模式：上升/下降双边沿触发 */
#define  GPIO_MODE_EVT_RISING_FALLING           (MODE_INPUT | EXTI_EVT | TRIGGER_RISING | TRIGGER_FALLING)

/**
  * @}
  */

/** @defgroup GPIO_speed_define  GPIO 速度定义
  * @brief GPIO 最大输出翻转频率（STM32F407 支持以下 4 档）
  * @{
  */
/** @brief 低速：IO 工作频率约 2 MHz，详见芯片数据手册 */
#define  GPIO_SPEED_FREQ_LOW         0x00000000U
/** @brief 中速：范围约 12.5 MHz ~ 50 MHz，详见芯片数据手册 */
#define  GPIO_SPEED_FREQ_MEDIUM      0x00000001U
/** @brief 高速：范围约 25 MHz ~ 100 MHz，详见芯片数据手册 */
#define  GPIO_SPEED_FREQ_HIGH        0x00000002U
/** @brief 超高速：范围约 50 MHz ~ 200 MHz，详见芯片数据手册（F407 特有档位，F1 无此档） */
#define  GPIO_SPEED_FREQ_VERY_HIGH   0x00000003U
/**
  * @}
  */

/** @defgroup GPIO_pull_define GPIO 上下拉定义
  * @brief GPIO 内部上拉或下拉电阻使能
  * @{
  */
/** @brief 无上拉/下拉 */
#define  GPIO_NOPULL        0x00000000U
/** @brief 使能内部上拉电阻 */
#define  GPIO_PULLUP        0x00000001U
/** @brief 使能内部下拉电阻 */
#define  GPIO_PULLDOWN      0x00000002U
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/** @defgroup GPIO_Exported_Macros GPIO 导出宏
  * @{
  */

/**
  * @brief  检查指定 EXTI 线挂起标志是否置位。
  * @param  __EXTI_LINE__ 指定待检查的 EXTI 线标志，取值可为 GPIO_PIN_x（x 为 0..15）。
  * @retval __EXTI_LINE__ 的当前状态（非 0 表示 SET，0 表示 RESET）。
  */
#define __HAL_GPIO_EXTI_GET_FLAG(__EXTI_LINE__) (EXTI->PR & (__EXTI_LINE__))

/**
  * @brief  清除指定 EXTI 线的挂起标志（写 1 清零）。
  * @param  __EXTI_LINE__ 指定待清除的 EXTI 线标志，可为 GPIO_PIN_x（x 为 0..15）的任意组合。
  * @retval None
  */
#define __HAL_GPIO_EXTI_CLEAR_FLAG(__EXTI_LINE__) (EXTI->PR = (__EXTI_LINE__))

/**
  * @brief  检查指定 EXTI 线是否产生中断挂起。
  * @param  __EXTI_LINE__ 指定待检查的 EXTI 线，取值可为 GPIO_PIN_x（x 为 0..15）。
  * @retval __EXTI_LINE__ 的当前状态（非 0 表示 SET，0 表示 RESET）。
  */
#define __HAL_GPIO_EXTI_GET_IT(__EXTI_LINE__) (EXTI->PR & (__EXTI_LINE__))

/**
  * @brief  清除指定 EXTI 线的中断挂起位（写 1 清零）。
  * @param  __EXTI_LINE__ 指定待清除的 EXTI 线，可为 GPIO_PIN_x（x 为 0..15）的任意组合。
  * @retval None
  */
#define __HAL_GPIO_EXTI_CLEAR_IT(__EXTI_LINE__) (EXTI->PR = (__EXTI_LINE__))

/**
  * @brief  在指定 EXTI 线上产生一次软件中断。
  * @param  __EXTI_LINE__ 指定目标 EXTI 线，取值可为 GPIO_PIN_x（x 为 0..15）。
  * @retval None
  */
#define __HAL_GPIO_EXTI_GENERATE_SWIT(__EXTI_LINE__) (EXTI->SWIER |= (__EXTI_LINE__))
/**
  * @}
  */

/* 包含 GPIO HAL 扩展模块 */
#include "stm32f4xx_hal_gpio_ex.h"

/* 导出函数 ------------------------------------------------------------------*/
/** @addtogroup GPIO_Exported_Functions
  * @{
  */

/** @addtogroup GPIO_Exported_Functions_Group1
  * @{
  */
/* 初始化与反初始化函数 *******************************************************/
void  HAL_GPIO_Init(GPIO_TypeDef  *GPIOx, GPIO_InitTypeDef *GPIO_Init);
void  HAL_GPIO_DeInit(GPIO_TypeDef  *GPIOx, uint32_t GPIO_Pin);
/**
  * @}
  */

/** @addtogroup GPIO_Exported_Functions_Group2
  * @{
  */
/* IO 操作函数 ****************************************************************/
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void HAL_GPIO_WritePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState);
void HAL_GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
HAL_StatusTypeDef HAL_GPIO_LockPin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void HAL_GPIO_EXTI_IRQHandler(uint16_t GPIO_Pin);
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

/**
  * @}
  */

/**
  * @}
  */
/* 私有类型 ------------------------------------------------------------------*/
/* 私有变量 ------------------------------------------------------------------*/
/* 私有常量 ------------------------------------------------------------------*/
/** @defgroup GPIO_Private_Constants GPIO 私有常量
  * @{
  */
#define GPIO_MODE_Pos                           0U
#define GPIO_MODE                               (0x3UL << GPIO_MODE_Pos)
#define MODE_INPUT                              (0x0UL << GPIO_MODE_Pos)
#define MODE_OUTPUT                             (0x1UL << GPIO_MODE_Pos)
#define MODE_AF                                 (0x2UL << GPIO_MODE_Pos)
#define MODE_ANALOG                             (0x3UL << GPIO_MODE_Pos)
#define OUTPUT_TYPE_Pos                         4U
#define OUTPUT_TYPE                             (0x1UL << OUTPUT_TYPE_Pos)
#define OUTPUT_PP                               (0x0UL << OUTPUT_TYPE_Pos)
#define OUTPUT_OD                               (0x1UL << OUTPUT_TYPE_Pos)
#define EXTI_MODE_Pos                           16U
#define EXTI_MODE                               (0x3UL << EXTI_MODE_Pos)
#define EXTI_IT                                 (0x1UL << EXTI_MODE_Pos)
#define EXTI_EVT                                (0x2UL << EXTI_MODE_Pos)
#define TRIGGER_MODE_Pos                         20U
#define TRIGGER_MODE                            (0x7UL << TRIGGER_MODE_Pos)
#define TRIGGER_RISING                          (0x1UL << TRIGGER_MODE_Pos)
#define TRIGGER_FALLING                         (0x2UL << TRIGGER_MODE_Pos)

/**
  * @}
  */

/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup GPIO_Private_Macros GPIO 私有宏
  * @{
  */
#define IS_GPIO_PIN_ACTION(ACTION) (((ACTION) == GPIO_PIN_RESET) || ((ACTION) == GPIO_PIN_SET))
#define IS_GPIO_PIN(PIN)           (((((uint32_t)PIN) & GPIO_PIN_MASK ) != 0x00U) && ((((uint32_t)PIN) & ~GPIO_PIN_MASK) == 0x00U))
#define IS_GPIO_MODE(MODE) (((MODE) == GPIO_MODE_INPUT)              ||\
                            ((MODE) == GPIO_MODE_OUTPUT_PP)          ||\
                            ((MODE) == GPIO_MODE_OUTPUT_OD)          ||\
                            ((MODE) == GPIO_MODE_AF_PP)              ||\
                            ((MODE) == GPIO_MODE_AF_OD)              ||\
                            ((MODE) == GPIO_MODE_IT_RISING)          ||\
                            ((MODE) == GPIO_MODE_IT_FALLING)         ||\
                            ((MODE) == GPIO_MODE_IT_RISING_FALLING)  ||\
                            ((MODE) == GPIO_MODE_EVT_RISING)         ||\
                            ((MODE) == GPIO_MODE_EVT_FALLING)        ||\
                            ((MODE) == GPIO_MODE_EVT_RISING_FALLING) ||\
                            ((MODE) == GPIO_MODE_ANALOG))
#define IS_GPIO_SPEED(SPEED) (((SPEED) == GPIO_SPEED_FREQ_LOW)  || ((SPEED) == GPIO_SPEED_FREQ_MEDIUM) || \
                              ((SPEED) == GPIO_SPEED_FREQ_HIGH) || ((SPEED) == GPIO_SPEED_FREQ_VERY_HIGH))
#define IS_GPIO_PULL(PULL) (((PULL) == GPIO_NOPULL) || ((PULL) == GPIO_PULLUP) || \
                            ((PULL) == GPIO_PULLDOWN))
/**
  * @}
  */

/* 私有函数 ------------------------------------------------------------------*/
/** @defgroup GPIO_Private_Functions GPIO 私有函数
  * @{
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

#endif /* __STM32F4xx_HAL_GPIO_H */

