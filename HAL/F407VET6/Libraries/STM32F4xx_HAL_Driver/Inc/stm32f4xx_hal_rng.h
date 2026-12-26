/**
  ******************************************************************************
  * @file    stm32f4xx_hal_rng.h
  * @author  MCD Application Team
  * @brief   RNG（硬件真随机数发生器）HAL 模块头文件。
  * @note    【F407 硬件时钟与错误状态避坑】
  *          - RNG 依赖 **PLL48CLK（48MHz，通常由主 PLL 的 Q=7 分频提供）**。
  *            若主 PLL 未开启或 PLL48CLK 频率异常，将无法产生随机数并置位时钟错误标志（CECS）。
  *          - 使用时务必检查/处理时钟错误（CECS / HAL_RNG_ERROR_CLOCK）与种子错误
  *            （SECS / HAL_RNG_ERROR_SEED）；发生 SECS 时应清除 SEIS 并重启 RNG 或丢弃异常数据，
  *            否则连续读取可能失败或得到不可信数据。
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
#ifndef STM32F4xx_HAL_RNG_H
#define STM32F4xx_HAL_RNG_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

#if defined (RNG)

/** @defgroup RNG RNG
  * @brief RNG HAL 模块驱动
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/

/** @defgroup RNG_Exported_Types RNG 导出类型
  * @{
  */

/** @defgroup RNG_Exported_Types_Group1 RNG 初始化结构体定义
  * @{
  */

/**
  * @}
  */

/** @defgroup RNG_Exported_Types_Group2 RNG 状态结构体定义
  * @{
  */
typedef enum
{
  HAL_RNG_STATE_RESET     = 0x00U,  /*!< RNG 尚未初始化或已关闭 */
  HAL_RNG_STATE_READY     = 0x01U,  /*!< RNG 已初始化并就绪     */
  HAL_RNG_STATE_BUSY      = 0x02U,  /*!< RNG 内部处理正在进行   */
  HAL_RNG_STATE_TIMEOUT   = 0x03U,  /*!< RNG 超时状态           */
  HAL_RNG_STATE_ERROR     = 0x04U   /*!< RNG 错误状态           */

} HAL_RNG_StateTypeDef;

/**
  * @}
  */

/** @defgroup RNG_Exported_Types_Group3 RNG 句柄结构体定义
  * @{
  */
#if (USE_HAL_RNG_REGISTER_CALLBACKS == 1)
typedef struct  __RNG_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_RNG_REGISTER_CALLBACKS */
{
  RNG_TypeDef                 *Instance;    /*!< 寄存器基地址（通常为 RNG）      */

  HAL_LockTypeDef             Lock;         /*!< RNG 互斥锁对象                  */

  __IO HAL_RNG_StateTypeDef   State;        /*!< RNG 工作状态                    */

  __IO  uint32_t              ErrorCode;    /*!< RNG 错误码（见 @ref RNG_Error_Definition） */

  uint32_t                    RandomNumber; /*!< 最近一次生成的 32 位真随机数    */

#if (USE_HAL_RNG_REGISTER_CALLBACKS == 1)
  void (* ReadyDataCallback)(struct __RNG_HandleTypeDef *hrng, uint32_t random32bit);  /*!< RNG 数据就绪回调       */
  void (* ErrorCallback)(struct __RNG_HandleTypeDef *hrng);                            /*!< RNG 错误回调           */

  void (* MspInitCallback)(struct __RNG_HandleTypeDef *hrng);                          /*!< RNG MspInit 回调       */
  void (* MspDeInitCallback)(struct __RNG_HandleTypeDef *hrng);                        /*!< RNG MspDeInit 回调     */
#endif  /* USE_HAL_RNG_REGISTER_CALLBACKS */

} RNG_HandleTypeDef;

#if (USE_HAL_RNG_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL RNG 回调 ID 枚举定义
  */
typedef enum
{
  HAL_RNG_ERROR_CB_ID                   = 0x00U,     /*!< RNG 错误回调 ID      */

  HAL_RNG_MSPINIT_CB_ID                 = 0x01U,     /*!< RNG MspInit 回调 ID  */
  HAL_RNG_MSPDEINIT_CB_ID               = 0x02U      /*!< RNG MspDeInit 回调 ID */

} HAL_RNG_CallbackIDTypeDef;

/**
  * @brief  HAL RNG 回调函数指针定义
  */
typedef  void (*pRNG_CallbackTypeDef)(RNG_HandleTypeDef *hrng);                                  /*!< 指向通用 RNG 回调函数的指针 */
typedef  void (*pRNG_ReadyDataCallbackTypeDef)(RNG_HandleTypeDef *hrng, uint32_t random32bit);   /*!< 指向 RNG 数据就绪专用回调函数的指针 */

#endif /* USE_HAL_RNG_REGISTER_CALLBACKS */

/**
  * @}
  */

/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/
/** @defgroup RNG_Exported_Constants RNG 导出常量
  * @{
  */

/** @defgroup RNG_Exported_Constants_Group1 RNG 中断定义
  * @{
  */
/** @brief 数据就绪中断标志（DRDY，读取 RNG_DR 后自动清零） */
#define RNG_IT_DRDY  RNG_SR_DRDY
/** @brief 时钟错误中断标志（CEIS，检查 PLL48CLK 是否正常提供 48MHz） */
#define RNG_IT_CEI   RNG_SR_CEIS
/** @brief 种子错误中断标志（SEIS，模拟噪声源检测异常时置位） */
#define RNG_IT_SEI   RNG_SR_SEIS
/**
  * @}
  */

/** @defgroup RNG_Exported_Constants_Group2 RNG 标志定义
  * @{
  */
/** @brief 数据就绪状态标志（置位表示 RNG_DR 中存在有效的 32 位随机数） */
#define RNG_FLAG_DRDY   RNG_SR_DRDY
/** @brief 时钟错误当前状态标志（CECS，置位表示当前 PLL48CLK 时钟过慢或缺失） */
#define RNG_FLAG_CECS   RNG_SR_CECS
/** @brief 种子错误当前状态标志（SECS，置位表示当前噪声源种子异常，需复位恢复） */
#define RNG_FLAG_SECS   RNG_SR_SECS
/**
  * @}
  */

/** @defgroup RNG_Error_Definition   RNG 错误定义
  * @{
  */
/** @brief 无错误 */
#define  HAL_RNG_ERROR_NONE             0x00000000U
#if (USE_HAL_RNG_REGISTER_CALLBACKS == 1)
/** @brief 无效回调函数错误 */
#define  HAL_RNG_ERROR_INVALID_CALLBACK 0x00000001U
#endif /* USE_HAL_RNG_REGISTER_CALLBACKS */
/** @brief 超时错误 */
#define  HAL_RNG_ERROR_TIMEOUT          0x00000002U
/** @brief 外设忙错误 */
#define  HAL_RNG_ERROR_BUSY             0x00000004U
/** @brief 种子错误（SECS/SEIS，建议清标志并重启 RNG 后丢弃当前样本重试） */
#define  HAL_RNG_ERROR_SEED             0x00000008U
/** @brief 时钟错误（CECS/CEIS，请检查 PLL48CLK / PLL Q 分频配置） */
#define  HAL_RNG_ERROR_CLOCK            0x00000010U
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/
/** @defgroup RNG_Exported_Macros RNG 导出宏
  * @{
  */

/** @brief 复位 RNG 句柄状态。
  * @param  __HANDLE__ RNG 句柄指针
  * @retval None
  */
#if (USE_HAL_RNG_REGISTER_CALLBACKS == 1)
#define __HAL_RNG_RESET_HANDLE_STATE(__HANDLE__)  do{                                                   \
                                                       (__HANDLE__)->State = HAL_RNG_STATE_RESET;       \
                                                       (__HANDLE__)->MspInitCallback = NULL;            \
                                                       (__HANDLE__)->MspDeInitCallback = NULL;          \
                                                    } while(0U)
#else
#define __HAL_RNG_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_RNG_STATE_RESET)
#endif /* USE_HAL_RNG_REGISTER_CALLBACKS */

/**
  * @brief  使能 RNG 外设。
  * @param  __HANDLE__ RNG 句柄指针
  * @retval None
  */
#define __HAL_RNG_ENABLE(__HANDLE__) ((__HANDLE__)->Instance->CR |=  RNG_CR_RNGEN)

/**
  * @brief  禁用 RNG 外设。
  * @param  __HANDLE__ RNG 句柄指针
  * @retval None
  */
#define __HAL_RNG_DISABLE(__HANDLE__) ((__HANDLE__)->Instance->CR &= ~RNG_CR_RNGEN)

/**
  * @brief  检查指定的 RNG 状态标志是否置位。
  * @param  __HANDLE__ RNG 句柄指针
  * @param  __FLAG__ RNG 标志位，取值如下：
  *            @arg RNG_FLAG_DRDY:  数据就绪
  *            @arg RNG_FLAG_CECS:  时钟错误当前状态
  *            @arg RNG_FLAG_SECS:  种子错误当前状态
  * @retval __FLAG__ 的当前状态（SET 或 RESET）。
  */
#define __HAL_RNG_GET_FLAG(__HANDLE__, __FLAG__) (((__HANDLE__)->Instance->SR & (__FLAG__)) == (__FLAG__))

/**
  * @brief  清除指定的 RNG 状态标志。
  * @param  __HANDLE__ RNG 句柄指针
  * @param  __FLAG__ 待清除的 RNG 标志位
  * @note   警告：此宏仅用于 HAL 代码接口对齐，实际为空操作；
  *         RNG_FLAG_DRDY、RNG_FLAG_CECS 和 RNG_FLAG_SECS 均为只读状态位。
  * @retval None
  */
#define __HAL_RNG_CLEAR_FLAG(__HANDLE__, __FLAG__)                      /* dummy  macro */

/**
  * @brief  使能 RNG 中断。
  * @param  __HANDLE__ RNG 句柄指针
  * @retval None
  */
#define __HAL_RNG_ENABLE_IT(__HANDLE__) ((__HANDLE__)->Instance->CR |=  RNG_CR_IE)

/**
  * @brief  禁用 RNG 中断。
  * @param  __HANDLE__ RNG 句柄指针
  * @retval None
  */
#define __HAL_RNG_DISABLE_IT(__HANDLE__) ((__HANDLE__)->Instance->CR &= ~RNG_CR_IE)

/**
  * @brief  检查指定的 RNG 中断状态标志是否置位。
  * @param  __HANDLE__ RNG 句柄指针
  * @param  __INTERRUPT__ 指定待检查的中断状态标志：
  *            @arg RNG_IT_DRDY: 数据就绪中断
  *            @arg RNG_IT_CEI: 时钟错误中断
  *            @arg RNG_IT_SEI: 种子错误中断
  * @retval __INTERRUPT__ 的当前状态（SET 或 RESET）。
  */
#define __HAL_RNG_GET_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->SR & (__INTERRUPT__)) == (__INTERRUPT__))

/**
  * @brief  清除 RNG 中断状态标志。
  * @param  __HANDLE__ RNG 句柄指针
  * @param  __INTERRUPT__ 指定待清除的中断状态标志：
  *            @arg RNG_IT_CEI: 时钟错误中断
  *            @arg RNG_IT_SEI: 种子错误中断
  * @note   RNG_IT_DRDY 为只读位，读取 RNG_DR 寄存器时硬件会自动清除 RNG_IT_DRDY。
  * @retval None
  */
#define __HAL_RNG_CLEAR_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->SR) = ~(__INTERRUPT__))

/**
  * @}
  */

/* 导出函数 -------------------------------------------------------------------*/
/** @defgroup RNG_Exported_Functions RNG 导出函数
  * @{
  */

/** @defgroup RNG_Exported_Functions_Group1 初始化与配置函数
  * @{
  */
HAL_StatusTypeDef HAL_RNG_Init(RNG_HandleTypeDef *hrng);
HAL_StatusTypeDef HAL_RNG_DeInit(RNG_HandleTypeDef *hrng);
void HAL_RNG_MspInit(RNG_HandleTypeDef *hrng);
void HAL_RNG_MspDeInit(RNG_HandleTypeDef *hrng);

/* 回调注册与注销函数 *********************************************************/
#if (USE_HAL_RNG_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL_RNG_RegisterCallback(RNG_HandleTypeDef *hrng, HAL_RNG_CallbackIDTypeDef CallbackID,
                                           pRNG_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_RNG_UnRegisterCallback(RNG_HandleTypeDef *hrng, HAL_RNG_CallbackIDTypeDef CallbackID);

HAL_StatusTypeDef HAL_RNG_RegisterReadyDataCallback(RNG_HandleTypeDef *hrng, pRNG_ReadyDataCallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_RNG_UnRegisterReadyDataCallback(RNG_HandleTypeDef *hrng);
#endif /* USE_HAL_RNG_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @defgroup RNG_Exported_Functions_Group2 外设控制函数
  * @{
  */
uint32_t HAL_RNG_GetRandomNumber(RNG_HandleTypeDef
                                 *hrng);    /* 已废弃，请改用 HAL_RNG_GenerateRandomNumber()    */
uint32_t HAL_RNG_GetRandomNumber_IT(RNG_HandleTypeDef
                                    *hrng); /* 已废弃，请改用 HAL_RNG_GenerateRandomNumber_IT() */
HAL_StatusTypeDef HAL_RNG_GenerateRandomNumber(RNG_HandleTypeDef *hrng, uint32_t *random32bit);
HAL_StatusTypeDef HAL_RNG_GenerateRandomNumber_IT(RNG_HandleTypeDef *hrng);
uint32_t HAL_RNG_ReadLastRandomNumber(const RNG_HandleTypeDef *hrng);

void HAL_RNG_IRQHandler(RNG_HandleTypeDef *hrng);
void HAL_RNG_ErrorCallback(RNG_HandleTypeDef *hrng);
void HAL_RNG_ReadyDataCallback(RNG_HandleTypeDef *hrng, uint32_t random32bit);

/**
  * @}
  */

/** @defgroup RNG_Exported_Functions_Group3 外设状态函数
  * @{
  */
HAL_RNG_StateTypeDef HAL_RNG_GetState(const RNG_HandleTypeDef *hrng);
uint32_t             HAL_RNG_GetError(const RNG_HandleTypeDef *hrng);
/**
  * @}
  */

/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/
/** @defgroup RNG_Private_Macros RNG 私有宏
  * @{
  */
#define IS_RNG_IT(IT) (((IT) == RNG_IT_CEI) || \
                       ((IT) == RNG_IT_SEI))

#define IS_RNG_FLAG(FLAG) (((FLAG) == RNG_FLAG_DRDY) || \
                           ((FLAG) == RNG_FLAG_CECS) || \
                           ((FLAG) == RNG_FLAG_SECS))

/**
  * @}
  */

/**
  * @}
  */

#endif /* RNG */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif


#endif /* STM32F4xx_HAL_RNG_H */
