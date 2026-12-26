/**
  ******************************************************************************
  * @file    stm32f4xx_hal_exti.h
  * @author  MCD Application Team
  * @brief   EXTI HAL 模块头文件（外部中断/事件线控制）。
  * @note    STM32F407 通过 **SYSCFG**（而非 F1 系列的 AFIO）将 GPIO 引脚映射到 EXTI0~15；
  *          在配置外部中断引脚映射前，必须先调用 `__HAL_RCC_SYSCFG_CLK_ENABLE()` 开启 SYSCFG 时钟。
  ******************************************************************************
  * @attention
  *
  * 版权所有 (c) 2018 STMicroelectronics。
  * 保留所有权利。
  *
  * 本软件根据可在该软件组件根目录的 LICENSE 文件中找到的条款进行许可。
  * 若未随附 LICENSE 文件，则按原样提供。
  *
  ******************************************************************************
  */

/* 防止递归包含 -------------------------------------------------------------*/
#ifndef STM32f4xx_HAL_EXTI_H
#define STM32f4xx_HAL_EXTI_H

#ifdef __cplusplus
extern "C" {
#endif

/* 头文件 --------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @defgroup EXTI EXTI
  * @brief EXTI HAL 模块驱动（STM32F407 依赖 SYSCFG 完成引脚映射）
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

/** @defgroup EXTI_Exported_Types EXTI 导出类型
  * @{
  */
typedef enum
{
  HAL_EXTI_COMMON_CB_ID          = 0x00U /*!< EXTI 通用回调 ID */
} EXTI_CallbackIDTypeDef;

/**
  * @brief  EXTI 句柄结构体定义
  */
typedef struct
{
  uint32_t Line;                    /*!< EXTI 中断/事件线编号 */
  void (* PendingCallback)(void);   /*!< EXTI 挂起中断回调函数指针 */
} EXTI_HandleTypeDef;

/**
  * @brief  EXTI 配置结构体定义
  */
typedef struct
{
  uint32_t Line;      /*!< 待配置的 EXTI 线。
                           取值范围：@ref EXTI_Line */
  uint32_t Mode;      /*!< 待配置的 EXTI 工作模式（中断/事件/组合）。
                           取值范围：@ref EXTI_Mode */
  uint32_t Trigger;   /*!< 待配置的 EXTI 边沿触发方式。
                           取值范围：@ref EXTI_Trigger */
  uint32_t GPIOSel;   /*!< 待配置的 EXTI GPIO 多路复用选择（通过 SYSCFG 映射，而非 F1 的 AFIO）。
                           仅对 EXTI 线 0~15 有效，使用前须先开启 SYSCFG 时钟。
                           取值范围：@ref EXTI_GPIOSel */
} EXTI_ConfigTypeDef;

/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/
/** @defgroup EXTI_Exported_Constants EXTI 导出常量
  * @{
  */

/** @defgroup EXTI_Line  EXTI 线定义
  * @{
  */
/** @brief 外部中断线 0（GPIO 引脚 x.0，经 SYSCFG 映射） */
#define EXTI_LINE_0                        (EXTI_GPIO       | 0x00u)
/** @brief 外部中断线 1（GPIO 引脚 x.1，经 SYSCFG 映射） */
#define EXTI_LINE_1                        (EXTI_GPIO       | 0x01u)
/** @brief 外部中断线 2（GPIO 引脚 x.2，经 SYSCFG 映射） */
#define EXTI_LINE_2                        (EXTI_GPIO       | 0x02u)
/** @brief 外部中断线 3（GPIO 引脚 x.3，经 SYSCFG 映射） */
#define EXTI_LINE_3                        (EXTI_GPIO       | 0x03u)
/** @brief 外部中断线 4（GPIO 引脚 x.4，经 SYSCFG 映射） */
#define EXTI_LINE_4                        (EXTI_GPIO       | 0x04u)
/** @brief 外部中断线 5（GPIO 引脚 x.5，经 SYSCFG 映射） */
#define EXTI_LINE_5                        (EXTI_GPIO       | 0x05u)
/** @brief 外部中断线 6（GPIO 引脚 x.6，经 SYSCFG 映射） */
#define EXTI_LINE_6                        (EXTI_GPIO       | 0x06u)
/** @brief 外部中断线 7（GPIO 引脚 x.7，经 SYSCFG 映射） */
#define EXTI_LINE_7                        (EXTI_GPIO       | 0x07u)
/** @brief 外部中断线 8（GPIO 引脚 x.8，经 SYSCFG 映射） */
#define EXTI_LINE_8                        (EXTI_GPIO       | 0x08u)
/** @brief 外部中断线 9（GPIO 引脚 x.9，经 SYSCFG 映射） */
#define EXTI_LINE_9                        (EXTI_GPIO       | 0x09u)
/** @brief 外部中断线 10（GPIO 引脚 x.10，经 SYSCFG 映射） */
#define EXTI_LINE_10                       (EXTI_GPIO       | 0x0Au)
/** @brief 外部中断线 11（GPIO 引脚 x.11，经 SYSCFG 映射） */
#define EXTI_LINE_11                       (EXTI_GPIO       | 0x0Bu)
/** @brief 外部中断线 12（GPIO 引脚 x.12，经 SYSCFG 映射） */
#define EXTI_LINE_12                       (EXTI_GPIO       | 0x0Cu)
/** @brief 外部中断线 13（GPIO 引脚 x.13，经 SYSCFG 映射） */
#define EXTI_LINE_13                       (EXTI_GPIO       | 0x0Du)
/** @brief 外部中断线 14（GPIO 引脚 x.14，经 SYSCFG 映射） */
#define EXTI_LINE_14                       (EXTI_GPIO       | 0x0Eu)
/** @brief 外部中断线 15（GPIO 引脚 x.15，经 SYSCFG 映射） */
#define EXTI_LINE_15                       (EXTI_GPIO       | 0x0Fu)
/** @brief 外部中断线 16：连接到 PVD 输出 */
#define EXTI_LINE_16                       (EXTI_CONFIG     | 0x10u)
/** @brief 外部中断线 17：连接到 RTC 闹钟事件 */
#define EXTI_LINE_17                       (EXTI_CONFIG     | 0x11u)
#if defined(EXTI_IMR_IM18)
/** @brief 外部中断线 18：连接到 USB OTG FS 从挂起唤醒事件 */
#define EXTI_LINE_18                       (EXTI_CONFIG     | 0x12u)
#else
/** @brief 外部中断线 18：当前型号不支持中断 */
#define EXTI_LINE_18                       (EXTI_RESERVED   | 0x12u)
#endif /* EXTI_IMR_IM18 */
#if defined(EXTI_IMR_IM19)
/** @brief 外部中断线 19：连接到以太网（Ethernet）唤醒事件 */
#define EXTI_LINE_19                       (EXTI_CONFIG     | 0x13u)
#else
/** @brief 外部中断线 19：当前型号不支持中断 */
#define EXTI_LINE_19                       (EXTI_RESERVED   | 0x13u)
#endif /* EXTI_IMR_IM19 */
#if defined(EXTI_IMR_IM20)
/** @brief 外部中断线 20：连接到 USB OTG HS（配置为 FS 时）唤醒事件 */
#define EXTI_LINE_20                       (EXTI_CONFIG     | 0x14u)
#else
/** @brief 外部中断线 20：当前型号不支持中断 */
#define EXTI_LINE_20                       (EXTI_RESERVED   | 0x14u)
#endif /* EXTI_IMR_IM20 */
/** @brief 外部中断线 21：连接到 RTC 侵入检测与时间戳事件 */
#define EXTI_LINE_21                       (EXTI_CONFIG     | 0x15u)
/** @brief 外部中断线 22：连接到 RTC 唤醒事件 */
#define EXTI_LINE_22                       (EXTI_CONFIG     | 0x16u)
#if defined(EXTI_IMR_IM23)
/** @brief 外部中断线 23：连接到 LPTIM1 异步事件 */
#define EXTI_LINE_23                       (EXTI_CONFIG     | 0x17u)
#endif /* EXTI_IMR_IM23 */

/**
  * @}
  */

/** @defgroup EXTI_Mode  EXTI 模式
  * @{
  */
#define EXTI_MODE_NONE                      0x00000000u
#define EXTI_MODE_INTERRUPT                 0x00000001u
#define EXTI_MODE_EVENT                     0x00000002u
/**
  * @}
  */

/** @defgroup EXTI_Trigger  EXTI 触发方式
  * @{
  */

#define EXTI_TRIGGER_NONE                   0x00000000u
#define EXTI_TRIGGER_RISING                 0x00000001u
#define EXTI_TRIGGER_FALLING                0x00000002u
#define EXTI_TRIGGER_RISING_FALLING         (EXTI_TRIGGER_RISING | EXTI_TRIGGER_FALLING)
/**
  * @}
  */

/** @defgroup EXTI_GPIOSel  EXTI GPIO 端口选择
  * @brief  通过 SYSCFG EXTICR 寄存器将 GPIOA~GPIOI/K 映射到 EXTI0~15（使用前需开启 SYSCFG 时钟）
  * @{
  */
#define EXTI_GPIOA                          0x00000000u
#define EXTI_GPIOB                          0x00000001u
#define EXTI_GPIOC                          0x00000002u
#if defined (GPIOD)
#define EXTI_GPIOD                          0x00000003u
#endif /* GPIOD */
#if defined (GPIOE)
#define EXTI_GPIOE                          0x00000004u
#endif /* GPIOE */
#if defined (GPIOF)
#define EXTI_GPIOF                          0x00000005u
#endif /* GPIOF */
#if defined (GPIOG)
#define EXTI_GPIOG                          0x00000006u
#endif /* GPIOG */
#if defined (GPIOH)
#define EXTI_GPIOH                          0x00000007u
#endif /* GPIOH */
#if defined (GPIOI)
#define EXTI_GPIOI                          0x00000008u
#endif /* GPIOI */
#if defined (GPIOJ)
#define EXTI_GPIOJ                          0x00000009u
#endif /* GPIOJ */
#if defined (GPIOK)
#define EXTI_GPIOK                          0x0000000Au
#endif /* GPIOK */

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/** @defgroup EXTI_Exported_Macros EXTI 导出宏
  * @{
  */

/**
  * @}
  */

/* 私有常量 ------------------------------------------------------------------*/
/** @defgroup EXTI_Private_Constants EXTI 私有常量
  * @{
  */
/**
  * @brief  EXTI 线属性定义
  */
#define EXTI_PROPERTY_SHIFT                  24u
#define EXTI_CONFIG                         (0x02uL << EXTI_PROPERTY_SHIFT)
#define EXTI_GPIO                           ((0x04uL << EXTI_PROPERTY_SHIFT) | EXTI_CONFIG)
#define EXTI_RESERVED                       (0x08uL << EXTI_PROPERTY_SHIFT)
#define EXTI_PROPERTY_MASK                  (EXTI_CONFIG | EXTI_GPIO)

/**
  * @brief  EXTI 位域掩码
  */
#define EXTI_PIN_MASK                       0x0000001Fu

/**
  * @brief  EXTI 中断与事件模式掩码
  */
#define EXTI_MODE_MASK                      (EXTI_MODE_EVENT | EXTI_MODE_INTERRUPT)

/**
  * @brief  EXTI 触发方式掩码
  */
#define EXTI_TRIGGER_MASK                   (EXTI_TRIGGER_RISING | EXTI_TRIGGER_FALLING)

/**
  * @brief  EXTI 线总数
  */
#if defined(EXTI_IMR_IM23)
#define EXTI_LINE_NB                        24UL
#else
#define EXTI_LINE_NB                        23UL
#endif /* EXTI_IMR_IM23 */

/**
  * @}
  */

/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup EXTI_Private_Macros EXTI 私有宏
  * @{
  */
#define IS_EXTI_LINE(__EXTI_LINE__)          ((((__EXTI_LINE__) & ~(EXTI_PROPERTY_MASK | EXTI_PIN_MASK)) == 0x00u) && \
                                             ((((__EXTI_LINE__) & EXTI_PROPERTY_MASK) == EXTI_CONFIG)              || \
                                              (((__EXTI_LINE__) & EXTI_PROPERTY_MASK) == EXTI_GPIO))               && \
                                              (((__EXTI_LINE__) & EXTI_PIN_MASK) < EXTI_LINE_NB))

#define IS_EXTI_MODE(__EXTI_LINE__)          ((((__EXTI_LINE__) & EXTI_MODE_MASK) != 0x00u) && \
                                              (((__EXTI_LINE__) & ~EXTI_MODE_MASK) == 0x00u))

#define IS_EXTI_TRIGGER(__EXTI_LINE__)       (((__EXTI_LINE__)  & ~EXTI_TRIGGER_MASK) == 0x00u)

#define IS_EXTI_PENDING_EDGE(__EXTI_LINE__)  ((__EXTI_LINE__) == EXTI_TRIGGER_RISING_FALLING)

#define IS_EXTI_CONFIG_LINE(__EXTI_LINE__)   (((__EXTI_LINE__) & EXTI_CONFIG) != 0x00u)

#if !defined (GPIOD)
#define IS_EXTI_GPIO_PORT(__PORT__)     (((__PORT__) == EXTI_GPIOA) || \
                                         ((__PORT__) == EXTI_GPIOB) || \
                                         ((__PORT__) == EXTI_GPIOC) || \
                                         ((__PORT__) == EXTI_GPIOH))
#elif !defined (GPIOE)
#define IS_EXTI_GPIO_PORT(__PORT__)     (((__PORT__) == EXTI_GPIOA) || \
                                         ((__PORT__) == EXTI_GPIOB) || \
                                         ((__PORT__) == EXTI_GPIOC) || \
                                         ((__PORT__) == EXTI_GPIOD) || \
                                         ((__PORT__) == EXTI_GPIOH))
#elif !defined (GPIOF)
#define IS_EXTI_GPIO_PORT(__PORT__)     (((__PORT__) == EXTI_GPIOA) || \
                                         ((__PORT__) == EXTI_GPIOB) || \
                                         ((__PORT__) == EXTI_GPIOC) || \
                                         ((__PORT__) == EXTI_GPIOD) || \
                                         ((__PORT__) == EXTI_GPIOE) || \
                                         ((__PORT__) == EXTI_GPIOH))
#elif !defined (GPIOI)
#define IS_EXTI_GPIO_PORT(__PORT__)     (((__PORT__) == EXTI_GPIOA) || \
                                         ((__PORT__) == EXTI_GPIOB) || \
                                         ((__PORT__) == EXTI_GPIOC) || \
                                         ((__PORT__) == EXTI_GPIOD) || \
                                         ((__PORT__) == EXTI_GPIOE) || \
                                         ((__PORT__) == EXTI_GPIOF) || \
                                         ((__PORT__) == EXTI_GPIOG) || \
                                         ((__PORT__) == EXTI_GPIOH))
#elif !defined (GPIOJ)
#define IS_EXTI_GPIO_PORT(__PORT__)     (((__PORT__) == EXTI_GPIOA) || \
                                         ((__PORT__) == EXTI_GPIOB) || \
                                         ((__PORT__) == EXTI_GPIOC) || \
                                         ((__PORT__) == EXTI_GPIOD) || \
                                         ((__PORT__) == EXTI_GPIOE) || \
                                         ((__PORT__) == EXTI_GPIOF) || \
                                         ((__PORT__) == EXTI_GPIOG) || \
                                         ((__PORT__) == EXTI_GPIOH) || \
                                         ((__PORT__) == EXTI_GPIOI))
#else
#define IS_EXTI_GPIO_PORT(__PORT__)     (((__PORT__) == EXTI_GPIOA) || \
                                         ((__PORT__) == EXTI_GPIOB) || \
                                         ((__PORT__) == EXTI_GPIOC) || \
                                         ((__PORT__) == EXTI_GPIOD) || \
                                         ((__PORT__) == EXTI_GPIOE) || \
                                         ((__PORT__) == EXTI_GPIOF) || \
                                         ((__PORT__) == EXTI_GPIOG) || \
                                         ((__PORT__) == EXTI_GPIOH) || \
                                         ((__PORT__) == EXTI_GPIOI) || \
                                         ((__PORT__) == EXTI_GPIOJ) || \
                                         ((__PORT__) == EXTI_GPIOK))
#endif /* GPIOD */

#define IS_EXTI_GPIO_PIN(__PIN__)       ((__PIN__) < 16U)
/**
  * @}
  */

/* 导出函数 ------------------------------------------------------------------*/
/** @defgroup EXTI_Exported_Functions EXTI 导出函数
  * @brief    EXTI 导出函数
  * @{
  */

/** @defgroup EXTI_Exported_Functions_Group1 配置函数
  * @brief    配置函数
  * @{
  */
/* 配置函数 *******************************************************************/
HAL_StatusTypeDef HAL_EXTI_SetConfigLine(EXTI_HandleTypeDef *hexti, EXTI_ConfigTypeDef *pExtiConfig);
HAL_StatusTypeDef HAL_EXTI_GetConfigLine(EXTI_HandleTypeDef *hexti, EXTI_ConfigTypeDef *pExtiConfig);
HAL_StatusTypeDef HAL_EXTI_ClearConfigLine(EXTI_HandleTypeDef *hexti);
HAL_StatusTypeDef HAL_EXTI_RegisterCallback(EXTI_HandleTypeDef *hexti, EXTI_CallbackIDTypeDef CallbackID, void (*pPendingCbfn)(void));
HAL_StatusTypeDef HAL_EXTI_GetHandle(EXTI_HandleTypeDef *hexti, uint32_t ExtiLine);
/**
  * @}
  */

/** @defgroup EXTI_Exported_Functions_Group2 IO 操作函数
  * @brief    IO 操作函数
  * @{
  */
/* IO 操作函数 ****************************************************************/
void HAL_EXTI_IRQHandler(EXTI_HandleTypeDef *hexti);
uint32_t HAL_EXTI_GetPending(EXTI_HandleTypeDef *hexti, uint32_t Edge);
void HAL_EXTI_ClearPending(EXTI_HandleTypeDef *hexti, uint32_t Edge);
void HAL_EXTI_GenerateSWI(EXTI_HandleTypeDef *hexti);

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

#endif /* STM32f4xx_HAL_EXTI_H */

