/**
  ******************************************************************************
  * @file    stm32f4xx_gpio.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 GPIO 通用输入/输出固件库的所有函数原型。
  * @note    STM32F407 与 F1 不同：GPIO 支持 4 档输出速度（2/25/50/100MHz），
  *          无 AFIO 外设，外设引脚复用通过 GPIO_PinAFConfig() 配置 AF0~AF15 实现。
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2016 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an "AS IS" BASIS,
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */

/* 定义以下宏，以防止本头文件被递归包含 -------------------------------------*/
#ifndef __STM32F4xx_GPIO_H
#define __STM32F4xx_GPIO_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup GPIO   GPIO 通用输入/输出驱动
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

#define IS_GPIO_ALL_PERIPH(PERIPH) (((PERIPH) == GPIOA) || \
                                    ((PERIPH) == GPIOB) || \
                                    ((PERIPH) == GPIOC) || \
                                    ((PERIPH) == GPIOD) || \
                                    ((PERIPH) == GPIOE) || \
                                    ((PERIPH) == GPIOF) || \
                                    ((PERIPH) == GPIOG) || \
                                    ((PERIPH) == GPIOH) || \
                                    ((PERIPH) == GPIOI) || \
                                    ((PERIPH) == GPIOJ) || \
                                    ((PERIPH) == GPIOK))

/**
  * @brief  GPIO 工作模式枚举
  */
typedef enum
{
  GPIO_Mode_IN   = 0x00, /*!< 输入模式（浮空/上拉/下拉由 GPIO_PuPd 独立配置） */
  GPIO_Mode_OUT  = 0x01, /*!< 通用输出模式（推挽/开漏由 GPIO_OType 独立配置） */
  GPIO_Mode_AF   = 0x02, /*!< 复用功能模式（需配合 GPIO_PinAFConfig 选择 AF0~AF15） */
  GPIO_Mode_AN   = 0x03  /*!< 模拟模式（用于 ADC/DAC，关闭数字输入施密特触发器） */
}GPIOMode_TypeDef;
#define IS_GPIO_MODE(MODE) (((MODE) == GPIO_Mode_IN)  || ((MODE) == GPIO_Mode_OUT) || \
                            ((MODE) == GPIO_Mode_AF)|| ((MODE) == GPIO_Mode_AN))

/**
  * @brief  GPIO 输出类型枚举
  */
typedef enum
{
  GPIO_OType_PP = 0x00, /*!< 推挽输出（可主动输出高/低电平，常用于 LED、SPI、USART TX 等） */
  GPIO_OType_OD = 0x01  /*!< 开漏输出（仅主动拉低，高电平需上拉，常用于 I2C 或电平转换） */
}GPIOOType_TypeDef;
#define IS_GPIO_OTYPE(OTYPE) (((OTYPE) == GPIO_OType_PP) || ((OTYPE) == GPIO_OType_OD))


/**
  * @brief  GPIO 输出速度等级枚举（4 档）
  */
typedef enum
{
  GPIO_Low_Speed     = 0x00, /*!< 低速（约 2MHz，功耗与 EMI 最低，适合按键/指示灯） */
  GPIO_Medium_Speed  = 0x01, /*!< 中速（约 25MHz，适合一般低速通信与控制） */
  GPIO_Fast_Speed    = 0x02, /*!< 快速（约 50MHz，适合 PWM、USART、中速 SPI） */
  GPIO_High_Speed    = 0x03  /*!< 高速（约 100MHz，适合 FSMC、SDIO、高速 SPI/ETH） */
}GPIOSpeed_TypeDef;

/* 兼容旧版速度命名别名 */
#define  GPIO_Speed_2MHz    GPIO_Low_Speed
#define  GPIO_Speed_25MHz   GPIO_Medium_Speed
#define  GPIO_Speed_50MHz   GPIO_Fast_Speed
#define  GPIO_Speed_100MHz  GPIO_High_Speed

#define IS_GPIO_SPEED(SPEED) (((SPEED) == GPIO_Low_Speed) || ((SPEED) == GPIO_Medium_Speed) || \
                              ((SPEED) == GPIO_Fast_Speed)||  ((SPEED) == GPIO_High_Speed))

/**
  * @brief  GPIO 内部上拉/下拉配置枚举
  */
typedef enum
{
  GPIO_PuPd_NOPULL = 0x00, /*!< 无内部上下拉（浮空） */
  GPIO_PuPd_UP     = 0x01, /*!< 内部弱上拉至 VDD */
  GPIO_PuPd_DOWN   = 0x02  /*!< 内部弱下拉至 GND */
}GPIOPuPd_TypeDef;
#define IS_GPIO_PUPD(PUPD) (((PUPD) == GPIO_PuPd_NOPULL) || ((PUPD) == GPIO_PuPd_UP) || \
                            ((PUPD) == GPIO_PuPd_DOWN))

/**
  * @brief  GPIO 位操作电平枚举（Bit_RESET / Bit_SET）
  */
typedef enum
{
  Bit_RESET = 0,
  Bit_SET
}BitAction;
#define IS_GPIO_BIT_ACTION(ACTION) (((ACTION) == Bit_RESET) || ((ACTION) == Bit_SET))


/**
  * @brief   GPIO 初始化结构体定义
  */
typedef struct
{
  uint32_t GPIO_Pin;              /*!< 指定要配置的 GPIO 引脚。
                                       可取 @ref GPIO_pins_define 中的单引脚或多引脚按位或组合。
                                       @warning PA13/PA14 默认为 SWD 调试引脚，切勿误配为普通 IO。 */

  GPIOMode_TypeDef GPIO_Mode;     /*!< 指定所选引脚的工作模式（输入/输出/复用/模拟）。
                                       可取 @ref GPIOMode_TypeDef 的值。 */

  GPIOSpeed_TypeDef GPIO_Speed;   /*!< 指定所选引脚的输出翻转速度（4 档：2/25/50/100MHz）。
                                       可取 @ref GPIOSpeed_TypeDef 的值。 */

  GPIOOType_TypeDef GPIO_OType;   /*!< 指定所选引脚的输出类型（推挽/开漏）。
                                       可取 @ref GPIOOType_TypeDef 的值。 */

  GPIOPuPd_TypeDef GPIO_PuPd;     /*!< 指定所选引脚的内部上拉/下拉配置。
                                       可取 @ref GPIOPuPd_TypeDef 的值。 */
}GPIO_InitTypeDef;

/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup GPIO_Exported_Constants   GPIO 导出常量
  * @{
  */

/** @defgroup GPIO_pins_define   GPIO 引脚掩码定义
  * @{
  */
#define GPIO_Pin_0                 ((uint16_t)0x0001)  /*!< 选中引脚 0 */
#define GPIO_Pin_1                 ((uint16_t)0x0002)  /*!< 选中引脚 1 */
#define GPIO_Pin_2                 ((uint16_t)0x0004)  /*!< 选中引脚 2 */
#define GPIO_Pin_3                 ((uint16_t)0x0008)  /*!< 选中引脚 3 */
#define GPIO_Pin_4                 ((uint16_t)0x0010)  /*!< 选中引脚 4 */
#define GPIO_Pin_5                 ((uint16_t)0x0020)  /*!< 选中引脚 5 */
#define GPIO_Pin_6                 ((uint16_t)0x0040)  /*!< 选中引脚 6 */
#define GPIO_Pin_7                 ((uint16_t)0x0080)  /*!< 选中引脚 7 */
#define GPIO_Pin_8                 ((uint16_t)0x0100)  /*!< 选中引脚 8 */
#define GPIO_Pin_9                 ((uint16_t)0x0200)  /*!< 选中引脚 9 */
#define GPIO_Pin_10                ((uint16_t)0x0400)  /*!< 选中引脚 10 */
#define GPIO_Pin_11                ((uint16_t)0x0800)  /*!< 选中引脚 11 */
#define GPIO_Pin_12                ((uint16_t)0x1000)  /*!< 选中引脚 12 */
#define GPIO_Pin_13                ((uint16_t)0x2000)  /*!< 选中引脚 13 */
#define GPIO_Pin_14                ((uint16_t)0x4000)  /*!< 选中引脚 14 */
#define GPIO_Pin_15                ((uint16_t)0x8000)  /*!< 选中引脚 15 */
#define GPIO_Pin_All               ((uint16_t)0xFFFF)  /*!< 选中全部引脚（Pin0~Pin15） */

#define GPIO_PIN_MASK              ((uint32_t)0x0000FFFF) /*!< 引脚掩码（用于参数断言校验） */
#define IS_GPIO_PIN(PIN)           (((PIN) & GPIO_PIN_MASK ) != (uint32_t)0x00)
#define IS_GET_GPIO_PIN(PIN) (((PIN) == GPIO_Pin_0) || \
                              ((PIN) == GPIO_Pin_1) || \
                              ((PIN) == GPIO_Pin_2) || \
                              ((PIN) == GPIO_Pin_3) || \
                              ((PIN) == GPIO_Pin_4) || \
                              ((PIN) == GPIO_Pin_5) || \
                              ((PIN) == GPIO_Pin_6) || \
                              ((PIN) == GPIO_Pin_7) || \
                              ((PIN) == GPIO_Pin_8) || \
                              ((PIN) == GPIO_Pin_9) || \
                              ((PIN) == GPIO_Pin_10) || \
                              ((PIN) == GPIO_Pin_11) || \
                              ((PIN) == GPIO_Pin_12) || \
                              ((PIN) == GPIO_Pin_13) || \
                              ((PIN) == GPIO_Pin_14) || \
                              ((PIN) == GPIO_Pin_15))
/**
  * @}
  */


/** @defgroup GPIO_Pin_sources   GPIO 引脚编号（供 GPIO_PinAFConfig 使用）
  * @{
  */
#define GPIO_PinSource0            ((uint8_t)0x00)
#define GPIO_PinSource1            ((uint8_t)0x01)
#define GPIO_PinSource2            ((uint8_t)0x02)
#define GPIO_PinSource3            ((uint8_t)0x03)
#define GPIO_PinSource4            ((uint8_t)0x04)
#define GPIO_PinSource5            ((uint8_t)0x05)
#define GPIO_PinSource6            ((uint8_t)0x06)
#define GPIO_PinSource7            ((uint8_t)0x07)
#define GPIO_PinSource8            ((uint8_t)0x08)
#define GPIO_PinSource9            ((uint8_t)0x09)
#define GPIO_PinSource10           ((uint8_t)0x0A)
#define GPIO_PinSource11           ((uint8_t)0x0B)
#define GPIO_PinSource12           ((uint8_t)0x0C)
#define GPIO_PinSource13           ((uint8_t)0x0D)
#define GPIO_PinSource14           ((uint8_t)0x0E)
#define GPIO_PinSource15           ((uint8_t)0x0F)

#define IS_GPIO_PIN_SOURCE(PINSOURCE) (((PINSOURCE) == GPIO_PinSource0) || \
                                       ((PINSOURCE) == GPIO_PinSource1) || \
                                       ((PINSOURCE) == GPIO_PinSource2) || \
                                       ((PINSOURCE) == GPIO_PinSource3) || \
                                       ((PINSOURCE) == GPIO_PinSource4) || \
                                       ((PINSOURCE) == GPIO_PinSource5) || \
                                       ((PINSOURCE) == GPIO_PinSource6) || \
                                       ((PINSOURCE) == GPIO_PinSource7) || \
                                       ((PINSOURCE) == GPIO_PinSource8) || \
                                       ((PINSOURCE) == GPIO_PinSource9) || \
                                       ((PINSOURCE) == GPIO_PinSource10) || \
                                       ((PINSOURCE) == GPIO_PinSource11) || \
                                       ((PINSOURCE) == GPIO_PinSource12) || \
                                       ((PINSOURCE) == GPIO_PinSource13) || \
                                       ((PINSOURCE) == GPIO_PinSource14) || \
                                       ((PINSOURCE) == GPIO_PinSource15))
/**
  * @}
  */

/** @defgroup GPIO_Alternat_function_selection_define   GPIO 复用功能选择定义（AF0~AF15）
  * @{
  */
/**
  * @brief   AF0 复用功能选择
  */
#define GPIO_AF_RTC_50Hz      ((uint8_t)0x00)  /* RTC_50Hz 复用功能映射 */
#define GPIO_AF_MCO           ((uint8_t)0x00)  /* MCO（MCO1 与 MCO2）复用功能映射 */
#define GPIO_AF_TAMPER        ((uint8_t)0x00)  /* TAMPER（防篡改 1/2）复用功能映射 */
#define GPIO_AF_SWJ           ((uint8_t)0x00)  /* SWJ（SWD 与 JTAG 调试口）复用功能映射 */
#define GPIO_AF_TRACE         ((uint8_t)0x00)  /* TRACE 跟踪调试复用功能映射 */
#if defined(STM32F446xx)
#define GPIO_AF0_TIM2         ((uint8_t)0x00)  /* TIM2 复用功能映射 */
#endif /* STM32F446xx */

/**
  * @brief   AF1 复用功能选择
  */
#define GPIO_AF_TIM1          ((uint8_t)0x01)  /* TIM1 复用功能映射 */
#define GPIO_AF_TIM2          ((uint8_t)0x01)  /* TIM2 复用功能映射 */
#if defined(STM32F410xx) || defined(STM32F413_423xx)
#define GPIO_AF_LPTIM         ((uint8_t)0x01)  /* LPTIM Alternate Function mapping */
#endif /* STM32F410xx || STM32F413_423xx */
/**
  * @brief   AF2 复用功能选择
  */
#define GPIO_AF_TIM3          ((uint8_t)0x02)  /* TIM3 复用功能映射 */
#define GPIO_AF_TIM4          ((uint8_t)0x02)  /* TIM4 复用功能映射 */
#define GPIO_AF_TIM5          ((uint8_t)0x02)  /* TIM5 复用功能映射 */

/**
  * @brief   AF3 复用功能选择
  */
#define GPIO_AF_TIM8          ((uint8_t)0x03)  /* TIM8 复用功能映射 */
#define GPIO_AF_TIM9          ((uint8_t)0x03)  /* TIM9 复用功能映射 */
#define GPIO_AF_TIM10         ((uint8_t)0x03)  /* TIM10 复用功能映射 */
#define GPIO_AF_TIM11         ((uint8_t)0x03)  /* TIM11 复用功能映射 */
#if defined(STM32F446xx)
#define GPIO_AF3_CEC          ((uint8_t)0x03)  /* CEC Alternate Function mapping */
#endif /* STM32F446xx */
#if defined(STM32F413_423xx)
#define GPIO_AF3_DFSDM2       ((uint8_t)0x03)  /* DFSDM2 Alternate Function mapping */
#endif /* STM32F413_423xx */
/**
  * @brief   AF4 复用功能选择
  */
#define GPIO_AF_I2C1          ((uint8_t)0x04)  /* I2C1 复用功能映射 */
#define GPIO_AF_I2C2          ((uint8_t)0x04)  /* I2C2 复用功能映射 */
#define GPIO_AF_I2C3          ((uint8_t)0x04)  /* I2C3 复用功能映射 */
#if defined(STM32F446xx)
#define GPIO_AF4_CEC          ((uint8_t)0x04)  /* CEC Alternate Function mapping */
#endif /* STM32F446xx */
#if defined(STM32F410xx) || defined(STM32F412xG) || defined(STM32F413_423xx) || defined(STM32F446xx)
#define GPIO_AF_FMPI2C        ((uint8_t)0x04)  /* FMPI2C Alternate Function mapping */
#endif /* STM32F410xx || STM32F446xx */

/**
  * @brief   AF5 复用功能选择
  */
#define GPIO_AF_SPI1          ((uint8_t)0x05)  /* SPI1/I2S1 复用功能映射 */
#define GPIO_AF_SPI2          ((uint8_t)0x05)  /* SPI2/I2S2 复用功能映射 */
#define GPIO_AF5_SPI3         ((uint8_t)0x05)  /* SPI3/I2S3 Alternate Function mapping (Only for STM32F411xE and STM32F413_423xx Devices) */
#define GPIO_AF_SPI4          ((uint8_t)0x05)  /* SPI4/I2S4 Alternate Function mapping */
#define GPIO_AF_SPI5          ((uint8_t)0x05)  /* SPI5 Alternate Function mapping      */
#define GPIO_AF_SPI6          ((uint8_t)0x05)  /* SPI6 Alternate Function mapping      */

/**
  * @brief   AF6 复用功能选择
  */
#define GPIO_AF_SPI3          ((uint8_t)0x06)  /* SPI3/I2S3 复用功能映射 */
#define GPIO_AF6_SPI1         ((uint8_t)0x06)  /* SPI1 Alternate Function mapping (Only for STM32F410xx Devices) */
#define GPIO_AF6_SPI2         ((uint8_t)0x06)  /* SPI2 Alternate Function mapping (Only for STM32F410xx/STM32F411xE Devices) */
#define GPIO_AF6_SPI4         ((uint8_t)0x06)  /* SPI4 Alternate Function mapping (Only for STM32F411xE Devices) */
#define GPIO_AF6_SPI5         ((uint8_t)0x06)  /* SPI5 Alternate Function mapping (Only for STM32F410xx/STM32F411xE Devices) */
#define GPIO_AF_SAI1          ((uint8_t)0x06)  /* SAI1 Alternate Function mapping      */
#define GPIO_AF_I2S2ext       ((uint8_t)0x06)  /* I2S2ext_SD Alternate Function mapping (only for STM32F412xG and STM32F413_423xx Devices) */
#if defined(STM32F412xG) || defined(STM32F413_423xx)
#define GPIO_AF6_DFSDM1       ((uint8_t)0x06)  /* DFSDM1 Alternate Function mapping */
#endif /* STM32F412xG || STM32F413_423xx */
#if defined(STM32F413_423xx)
#define GPIO_AF6_DFSDM2       ((uint8_t)0x06)  /* DFSDM2 Alternate Function mapping */
#endif /* STM32F413_423xx */

/**
  * @brief   AF7 复用功能选择
  */
#define GPIO_AF_USART1         ((uint8_t)0x07)  /* USART1 复用功能映射 */
#define GPIO_AF_USART2         ((uint8_t)0x07)  /* USART2 复用功能映射 */
#define GPIO_AF_USART3         ((uint8_t)0x07)  /* USART3 复用功能映射 */
#define GPIO_AF7_SPI3          ((uint8_t)0x07)  /* SPI3/I2S3ext 复用功能映射 */
#if defined(STM32F413_423xx)
#define GPIO_AF7_DFSDM2        ((uint8_t)0x07)  /* DFSDM2 Alternate Function mapping     */
#define GPIO_AF7_SAI1          ((uint8_t)0x07)  /* SAI1 Alternate Function mapping       */
#endif /* STM32F413_423xx */

/**
  * @brief   AF7 复用功能旧版别名
  */
#define GPIO_AF_I2S3ext   GPIO_AF7_SPI3

/**
  * @brief   AF8 复用功能选择
  */
#define GPIO_AF_UART4         ((uint8_t)0x08)  /* UART4 复用功能映射 */
#define GPIO_AF_UART5         ((uint8_t)0x08)  /* UART5 复用功能映射 */
#define GPIO_AF_USART6        ((uint8_t)0x08)  /* USART6 复用功能映射 */
#define GPIO_AF_UART7         ((uint8_t)0x08)  /* UART7 Alternate Function mapping  */
#define GPIO_AF_UART8         ((uint8_t)0x08)  /* UART8 Alternate Function mapping  */
#if defined(STM32F412xG) || defined(STM32F413_423xx)
#define GPIO_AF8_USART3        ((uint8_t)0x08)  /* USART3 Alternate Function mapping */
#define GPIO_AF8_DFSDM1        ((uint8_t)0x08)  /* DFSDM Alternate Function mapping  */
#define GPIO_AF8_CAN1          ((uint8_t)0x08)  /* CAN1 Alternate Function mapping   */
#endif /* STM32F412xG || STM32F413_423xx */
#if defined(STM32F446xx)
#define GPIO_AF8_SAI2          ((uint8_t)0x08)  /* SAI2 Alternate Function mapping */
#define GPIO_AF_SPDIF         ((uint8_t)0x08)   /* SPDIF Alternate Function mapping */
#endif /* STM32F446xx */

/**
  * @brief   AF9 复用功能选择
  */
#define GPIO_AF_CAN1          ((uint8_t)0x09)  /* CAN1 复用功能映射 */
#define GPIO_AF_CAN2          ((uint8_t)0x09)  /* CAN2 复用功能映射 */
#define GPIO_AF_TIM12         ((uint8_t)0x09)  /* TIM12 复用功能映射 */
#define GPIO_AF_TIM13         ((uint8_t)0x09)  /* TIM13 复用功能映射 */
#define GPIO_AF_TIM14         ((uint8_t)0x09)  /* TIM14 复用功能映射 */
#define GPIO_AF9_I2C2         ((uint8_t)0x09)  /* I2C2 Alternate Function mapping (Only for STM32F401xx/STM32F410xx/STM32F411xE/STM32F412xG/STM32F413_423xx Devices) */
#define GPIO_AF9_I2C3         ((uint8_t)0x09)  /* I2C3 Alternate Function mapping (Only for STM32F401xx/STM32F411xE/STM32F412xG and STM32F413_423xx Devices) */
#if defined(STM32F446xx)
#define GPIO_AF9_SAI2         ((uint8_t)0x09)  /* SAI2 Alternate Function mapping */
#endif /* STM32F446xx */
#define GPIO_AF9_LTDC         ((uint8_t)0x09)  /* LTDC Alternate Function mapping */
#if defined(STM32F412xG) || defined(STM32F413_423xx) || defined(STM32F446xx) || defined(STM32F469_479xx)
#define GPIO_AF9_QUADSPI      ((uint8_t)0x09)  /* QuadSPI Alternate Function mapping */
#endif /* STM32F412xG || STM32F413_423xx || STM32F446xx || STM32F469_479xx */
#if defined(STM32F410xx) || defined(STM32F412xG) || defined(STM32F413_423xx)
#define GPIO_AF9_FMPI2C       ((uint8_t)0x09)  /* FMPI2C Alternate Function mapping (Only for STM32F410xx Devices) */
#endif /* STM32F410xx || STM32F412xG || STM32F413_423xx */

/**
  * @brief   AF10 复用功能选择
  */
#define GPIO_AF_OTG_FS         ((uint8_t)0xA)  /* USB OTG_FS 复用功能映射 */
#define GPIO_AF_OTG_HS         ((uint8_t)0xA)  /* USB OTG_HS 复用功能映射 */
#if defined(STM32F446xx)
#define GPIO_AF10_SAI2         ((uint8_t)0x0A)  /* SAI2 Alternate Function mapping */
#endif /* STM32F446xx */
#if defined(STM32F412xG) || defined(STM32F413_423xx) || defined(STM32F446xx) || defined(STM32F469_479xx)
#define GPIO_AF10_QUADSPI      ((uint8_t)0x0A)  /* QuadSPI Alternate Function mapping */
#endif /* STM32F412xG || STM32F413_423xx || STM32F446xx || STM32F469_479xx */
#if defined(STM32F412xG) || defined(STM32F413_423xx)
#define GPIO_AF10_FMC           ((uint8_t)0xA)  /* FMC Alternate Function mapping    */
#define GPIO_AF10_DFSDM1         ((uint8_t)0xA) /* DFSDM Alternate Function mapping  */
#endif /* STM32F412xG || STM32F413_423xx */
#if defined(STM32F413_423xx)
#define GPIO_AF10_DFSDM2        ((uint8_t)0x0A)  /* DFSDM2 Alternate Function mapping */
#define GPIO_AF10_SAI1          ((uint8_t)0x0A)  /* SAI1 Alternate Function mapping   */
#endif /* STM32F413_423xx */
/**
  * @brief   AF11 复用功能选择
  */
#define GPIO_AF_ETH             ((uint8_t)0x0B)  /* 以太网 ETHERNET 复用功能映射 */
#if defined(STM32F413_423xx)
#define GPIO_AF11_UART4         ((uint8_t)0x0B)  /* UART4 复用功能映射 */
#define GPIO_AF11_UART5         ((uint8_t)0x0B)  /* UART5 复用功能映射 */
#define GPIO_AF11_UART9         ((uint8_t)0x0B)  /* UART9 Alternate Function mapping  */
#define GPIO_AF11_UART10        ((uint8_t)0x0B)  /* UART10 Alternate Function mapping */
#define GPIO_AF11_CAN3          ((uint8_t)0x0B)  /* CAN3 Alternate Function mapping   */
#endif /* STM32F413_423xx */

/**
  * @brief   AF12 复用功能选择
  */
#if defined(STM32F40_41xxx) || defined(STM32F412xG) || defined(STM32F413_423xx)
#define GPIO_AF_FSMC             ((uint8_t)0xC)  /* FSMC 复用功能映射 */
#endif /* STM32F40_41xxx || STM32F412xG || STM32F413_423xx */

#if defined(STM32F427_437xx) || defined(STM32F429_439xx) || defined(STM32F446xx) || defined(STM32F469_479xx)
#define GPIO_AF_FMC              ((uint8_t)0xC)  /* FMC Alternate Function mapping                      */
#endif /* STM32F427_437xx || STM32F429_439xx || STM32F446xx || STM32F469_479xx */

#define GPIO_AF_OTG_HS_FS        ((uint8_t)0xC)  /* OTG_HS 配置为 FS 模式复用功能映射 */
#define GPIO_AF_SDIO             ((uint8_t)0xC)  /* SDIO 复用功能映射 */

/**
  * @brief   AF13 复用功能选择
  */
#define GPIO_AF_DCMI          ((uint8_t)0x0D)  /* DCMI 摄像头接口复用功能映射 */
#if defined(STM32F469_479xx)
#define GPIO_AF_DSI           ((uint8_t)0x0D)  /* DSI Alternate Function mapping */
#endif /* STM32F469_479xx */
/**
  * @brief   AF14 复用功能选择
  */
#define GPIO_AF_LTDC          ((uint8_t)0x0E)  /* LCD-TFT Alternate Function mapping */
#if defined(STM32F413_423xx)
#define GPIO_AF14_RNG         ((uint8_t)0x0E)  /* RNG Alternate Function mapping  */
#endif /* STM32F413_423xx */

/**
  * @brief   AF15 复用功能选择
  */
#define GPIO_AF_EVENTOUT      ((uint8_t)0x0F)  /* EVENTOUT 事件输出复用功能映射 */

#if defined(STM32F40_41xxx)
#define IS_GPIO_AF(AF)   (((AF) == GPIO_AF_RTC_50Hz)  || ((AF) == GPIO_AF_TIM14)     || \
                          ((AF) == GPIO_AF_MCO)       || ((AF) == GPIO_AF_TAMPER)    || \
                          ((AF) == GPIO_AF_SWJ)       || ((AF) == GPIO_AF_TRACE)     || \
                          ((AF) == GPIO_AF_TIM1)      || ((AF) == GPIO_AF_TIM2)      || \
                          ((AF) == GPIO_AF_TIM3)      || ((AF) == GPIO_AF_TIM4)      || \
                          ((AF) == GPIO_AF_TIM5)      || ((AF) == GPIO_AF_TIM8)      || \
                          ((AF) == GPIO_AF_I2C1)      || ((AF) == GPIO_AF_I2C2)      || \
                          ((AF) == GPIO_AF_I2C3)      || ((AF) == GPIO_AF_SPI1)      || \
                          ((AF) == GPIO_AF_SPI2)      || ((AF) == GPIO_AF_TIM13)     || \
                          ((AF) == GPIO_AF_SPI3)      || ((AF) == GPIO_AF_TIM14)     || \
                          ((AF) == GPIO_AF_USART1)    || ((AF) == GPIO_AF_USART2)    || \
                          ((AF) == GPIO_AF_USART3)    || ((AF) == GPIO_AF_UART4)     || \
                          ((AF) == GPIO_AF_UART5)     || ((AF) == GPIO_AF_USART6)    || \
                          ((AF) == GPIO_AF_CAN1)      || ((AF) == GPIO_AF_CAN2)      || \
                          ((AF) == GPIO_AF_OTG_FS)    || ((AF) == GPIO_AF_OTG_HS)    || \
                          ((AF) == GPIO_AF_ETH)       || ((AF) == GPIO_AF_OTG_HS_FS) || \
                          ((AF) == GPIO_AF_SDIO)      || ((AF) == GPIO_AF_DCMI)      || \
                          ((AF) == GPIO_AF_EVENTOUT)  || ((AF) == GPIO_AF_FSMC))
#endif /* STM32F40_41xxx */

#if defined(STM32F401xx)
#define IS_GPIO_AF(AF)   (((AF) == GPIO_AF_RTC_50Hz)  || ((AF) == GPIO_AF_TIM14)     || \
                          ((AF) == GPIO_AF_MCO)       || ((AF) == GPIO_AF_TAMPER)    || \
                          ((AF) == GPIO_AF_SWJ)       || ((AF) == GPIO_AF_TRACE)     || \
                          ((AF) == GPIO_AF_TIM1)      || ((AF) == GPIO_AF_TIM2)      || \
                          ((AF) == GPIO_AF_TIM3)      || ((AF) == GPIO_AF_TIM4)      || \
                          ((AF) == GPIO_AF_TIM5)      || ((AF) == GPIO_AF_TIM8)      || \
                          ((AF) == GPIO_AF_I2C1)      || ((AF) == GPIO_AF_I2C2)      || \
                          ((AF) == GPIO_AF_I2C3)      || ((AF) == GPIO_AF_SPI1)      || \
                          ((AF) == GPIO_AF_SPI2)      || ((AF) == GPIO_AF_TIM13)     || \
                          ((AF) == GPIO_AF_SPI3)      || ((AF) == GPIO_AF_TIM14)     || \
                          ((AF) == GPIO_AF_USART1)    || ((AF) == GPIO_AF_USART2)    || \
                          ((AF) == GPIO_AF_SDIO)      || ((AF) == GPIO_AF_USART6)    || \
                          ((AF) == GPIO_AF_OTG_FS)    || ((AF) == GPIO_AF_OTG_HS)    || \
                          ((AF) == GPIO_AF_EVENTOUT)  || ((AF) == GPIO_AF_SPI4))
#endif /* STM32F401xx */

#if defined(STM32F411xE)
#define IS_GPIO_AF(AF)   (((AF) < 16) && ((AF) != 11) && ((AF) != 13) && ((AF) != 14))
#endif /* STM32F411xE */

#if defined(STM32F410xx)
#define IS_GPIO_AF(AF)   (((AF) < 10) || ((AF) == 15))
#endif /* STM32F410xx */

#if defined(STM32F427_437xx) || defined(STM32F429_439xx)
#define IS_GPIO_AF(AF)   (((AF) == GPIO_AF_RTC_50Hz)  || ((AF) == GPIO_AF_TIM14)     || \
                          ((AF) == GPIO_AF_MCO)       || ((AF) == GPIO_AF_TAMPER)    || \
                          ((AF) == GPIO_AF_SWJ)       || ((AF) == GPIO_AF_TRACE)     || \
                          ((AF) == GPIO_AF_TIM1)      || ((AF) == GPIO_AF_TIM2)      || \
                          ((AF) == GPIO_AF_TIM3)      || ((AF) == GPIO_AF_TIM4)      || \
                          ((AF) == GPIO_AF_TIM5)      || ((AF) == GPIO_AF_TIM8)      || \
                          ((AF) == GPIO_AF_I2C1)      || ((AF) == GPIO_AF_I2C2)      || \
                          ((AF) == GPIO_AF_I2C3)      || ((AF) == GPIO_AF_SPI1)      || \
                          ((AF) == GPIO_AF_SPI2)      || ((AF) == GPIO_AF_TIM13)     || \
                          ((AF) == GPIO_AF_SPI3)      || ((AF) == GPIO_AF_TIM14)     || \
                          ((AF) == GPIO_AF_USART1)    || ((AF) == GPIO_AF_USART2)    || \
                          ((AF) == GPIO_AF_USART3)    || ((AF) == GPIO_AF_UART4)     || \
                          ((AF) == GPIO_AF_UART5)     || ((AF) == GPIO_AF_USART6)    || \
                          ((AF) == GPIO_AF_CAN1)      || ((AF) == GPIO_AF_CAN2)      || \
                          ((AF) == GPIO_AF_OTG_FS)    || ((AF) == GPIO_AF_OTG_HS)    || \
                          ((AF) == GPIO_AF_ETH)       || ((AF) == GPIO_AF_OTG_HS_FS) || \
                          ((AF) == GPIO_AF_SDIO)      || ((AF) == GPIO_AF_DCMI)      || \
                          ((AF) == GPIO_AF_EVENTOUT)  || ((AF) == GPIO_AF_SPI4)      || \
                          ((AF) == GPIO_AF_SPI5)      || ((AF) == GPIO_AF_SPI6)      || \
                          ((AF) == GPIO_AF_UART7)     || ((AF) == GPIO_AF_UART8)     || \
                          ((AF) == GPIO_AF_FMC)       ||  ((AF) == GPIO_AF_SAI1)     || \
                          ((AF) == GPIO_AF_LTDC))
#endif /* STM32F427_437xx ||  STM32F429_439xx */

#if defined(STM32F412xG)
#define IS_GPIO_AF(AF)   (((AF) < 16) && ((AF) != 11) && ((AF) != 14))
#endif /* STM32F412xG */

#if defined(STM32F413_423xx)
#define IS_GPIO_AF(AF)   (((AF) < 16) && ((AF) != 13))
#endif /* STM32F413_423xx */

#if defined(STM32F446xx)
#define IS_GPIO_AF(AF)   (((AF) < 16) && ((AF) != 11) && ((AF) != 14))
#endif /* STM32F446xx */

#if defined(STM32F469_479xx)
#define IS_GPIO_AF(AF)   ((AF) < 16)
#endif /* STM32F469_479xx */

/**
  * @}
  */

/** @defgroup GPIO_Legacy   GPIO 兼容旧版宏别名
  * @{
  */

#define GPIO_Mode_AIN           GPIO_Mode_AN

#define GPIO_AF_OTG1_FS         GPIO_AF_OTG_FS
#define GPIO_AF_OTG2_HS         GPIO_AF_OTG_HS
#define GPIO_AF_OTG2_FS         GPIO_AF_OTG_HS_FS

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/* 用于将 GPIO 配置复位为默认状态的函数 **************************************/
void GPIO_DeInit(GPIO_TypeDef* GPIOx);

/* 初始化与配置函数 **********************************************************/
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);
void GPIO_StructInit(GPIO_InitTypeDef* GPIO_InitStruct);
void GPIO_PinLockConfig(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

/* GPIO 读写与翻转函数 *******************************************************/
uint8_t GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
uint16_t GPIO_ReadInputData(GPIO_TypeDef* GPIOx);
uint8_t GPIO_ReadOutputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
uint16_t GPIO_ReadOutputData(GPIO_TypeDef* GPIOx);
void GPIO_SetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void GPIO_ResetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void GPIO_WriteBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, BitAction BitVal);
void GPIO_Write(GPIO_TypeDef* GPIOx, uint16_t PortVal);
void GPIO_ToggleBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

/* GPIO 复用功能配置函数（AF0~AF15，无 F1 AFIO） *****************************/
void GPIO_PinAFConfig(GPIO_TypeDef* GPIOx, uint16_t GPIO_PinSource, uint8_t GPIO_AF);

#ifdef __cplusplus
}
#endif

#endif /*__STM32F4xx_GPIO_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
