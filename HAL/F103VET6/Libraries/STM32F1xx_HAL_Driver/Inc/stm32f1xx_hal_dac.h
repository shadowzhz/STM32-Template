/**
  ******************************************************************************
  * @file    stm32f1xx_hal_dac.h
  * @author  MCD Application Team
  * @brief   DAC HAL 模块头文件。
  *          @note 芯片支持提示：在 STM32F103 系列中，仅大容量/超大容量/互联型
  *                器件（如 STM32F103VET6、F103ZET6、F105/F107）具备硬件 DAC 外设；
  *                中容量器件 STM32F103C8T6 无硬件 DAC（不定义 DAC 宏）。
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

/* 防止递归包含 ---------------------------------------------------------------*/
#ifndef STM32F1xx_HAL_DAC_H
#define STM32F1xx_HAL_DAC_H

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/* 包含头文件 -----------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

#if defined(DAC)

/** @addtogroup DAC
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/

/** @defgroup DAC_Exported_Types DAC 导出类型
  * @{
  */

/**
  * @brief  HAL DAC 状态枚举定义
  */
typedef enum
{
  HAL_DAC_STATE_RESET             = 0x00U,  /*!< DAC 尚未初始化或已禁用       */
  HAL_DAC_STATE_READY             = 0x01U,  /*!< DAC 已初始化并就绪           */
  HAL_DAC_STATE_BUSY              = 0x02U,  /*!< DAC 内部正在处理中           */
  HAL_DAC_STATE_TIMEOUT           = 0x03U,  /*!< DAC 超时状态                 */
  HAL_DAC_STATE_ERROR             = 0x04U   /*!< DAC 错误状态                 */

} HAL_DAC_StateTypeDef;

/**
  * @brief  DAC 句柄结构体定义
  * @note   仅在具备硬件 DAC 的器件（如 STM32F103 大容量/超大容量、互联型及 F100 系列）
  *         上有效；STM32F103C8T6（中容量）不包含硬件 DAC 外设。
  */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
typedef struct __DAC_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */
{
  DAC_TypeDef                 *Instance;     /*!< 寄存器基地址                 */

  __IO HAL_DAC_StateTypeDef   State;         /*!< DAC 通信/运行状态            */

  HAL_LockTypeDef             Lock;          /*!< DAC 互斥锁对象               */

  DMA_HandleTypeDef           *DMA_Handle1;  /*!< 通道 1 对应的 DMA 句柄指针   */

  DMA_HandleTypeDef           *DMA_Handle2;  /*!< 通道 2 对应的 DMA 句柄指针   */

  __IO uint32_t               ErrorCode;     /*!< DAC 错误码                   */

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  void (* ConvCpltCallbackCh1)(struct __DAC_HandleTypeDef *hdac);      /*!< 通道 1 DMA 传输完成回调     */
  void (* ConvHalfCpltCallbackCh1)(struct __DAC_HandleTypeDef *hdac);  /*!< 通道 1 DMA 半传输完成回调   */
  void (* ErrorCallbackCh1)(struct __DAC_HandleTypeDef *hdac);         /*!< 通道 1 错误回调             */
  void (* DMAUnderrunCallbackCh1)(struct __DAC_HandleTypeDef *hdac);   /*!< 通道 1 DMA 下溢回调         */

  void (* ConvCpltCallbackCh2)(struct __DAC_HandleTypeDef *hdac);      /*!< 通道 2 DMA 传输完成回调     */
  void (* ConvHalfCpltCallbackCh2)(struct __DAC_HandleTypeDef *hdac);  /*!< 通道 2 DMA 半传输完成回调   */
  void (* ErrorCallbackCh2)(struct __DAC_HandleTypeDef *hdac);         /*!< 通道 2 错误回调             */
  void (* DMAUnderrunCallbackCh2)(struct __DAC_HandleTypeDef *hdac);   /*!< 通道 2 DMA 下溢回调         */


  void (* MspInitCallback)(struct __DAC_HandleTypeDef *hdac);          /*!< DAC MSP 初始化回调          */
  void (* MspDeInitCallback)(struct __DAC_HandleTypeDef *hdac);        /*!< DAC MSP 反初始化回调        */
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

} DAC_HandleTypeDef;

/**
  * @brief  DAC 常规通道配置结构体定义
  * @warning 【GPIO 引脚配置避坑】
  *          DAC 输出引脚（PA4=DAC_OUT1，PA5=DAC_OUT2）必须配置为 GPIO_MODE_ANALOG
  *          模拟模式，以关闭施密特触发器及内部上下拉电阻，避免寄生漏电流与干扰。
  */
typedef struct
{
  uint32_t DAC_Trigger;                  /*!< 指定所选 DAC 通道的外部触发源。
                                              参数取值：@ref DAC_trigger_selection（实际定义位于 @ref DACEx_trigger_selection） */

  uint32_t DAC_OutputBuffer;             /*!< 指定是否使能所选 DAC 通道的输出缓冲器。
                                              参数取值：@ref DAC_output_buffer。
                                              @warning 开启输出缓冲可降低输出阻抗、增强带载能力，
                                              但输出电压无法完全贴近 0V 与 VREF+（典型有效范围约 0.2V ~ VREF+-0.2V）。 */

} DAC_ChannelConfTypeDef;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL DAC 回调 ID 枚举定义
  */
typedef enum
{
  HAL_DAC_CH1_COMPLETE_CB_ID                 = 0x00U,  /*!< DAC 通道 1 传输完成回调 ID   */
  HAL_DAC_CH1_HALF_COMPLETE_CB_ID            = 0x01U,  /*!< DAC 通道 1 半传输完成回调 ID */
  HAL_DAC_CH1_ERROR_ID                       = 0x02U,  /*!< DAC 通道 1 错误回调 ID       */
  HAL_DAC_CH1_UNDERRUN_CB_ID                 = 0x03U,  /*!< DAC 通道 1 下溢回调 ID       */

  HAL_DAC_CH2_COMPLETE_CB_ID                 = 0x04U,  /*!< DAC 通道 2 传输完成回调 ID   */
  HAL_DAC_CH2_HALF_COMPLETE_CB_ID            = 0x05U,  /*!< DAC 通道 2 半传输完成回调 ID */
  HAL_DAC_CH2_ERROR_ID                       = 0x06U,  /*!< DAC 通道 2 错误回调 ID       */
  HAL_DAC_CH2_UNDERRUN_CB_ID                 = 0x07U,  /*!< DAC 通道 2 下溢回调 ID       */

  HAL_DAC_MSPINIT_CB_ID                      = 0x08U,  /*!< DAC MspInit 回调 ID          */
  HAL_DAC_MSPDEINIT_CB_ID                    = 0x09U,  /*!< DAC MspDeInit 回调 ID        */
  HAL_DAC_ALL_CB_ID                          = 0x0AU   /*!< DAC 全部回调 ID              */
} HAL_DAC_CallbackIDTypeDef;

/**
  * @brief  HAL DAC 回调函数指针类型定义
  */
typedef void (*pDAC_CallbackTypeDef)(DAC_HandleTypeDef *hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/

/** @defgroup DAC_Exported_Constants DAC 导出常量
  * @{
  */

/** @defgroup DAC_Error_Code DAC 错误码
  * @{
  */
/** @brief 无错误 */
#define  HAL_DAC_ERROR_NONE              0x00U
/** @brief DAC 通道 1 DMA 下溢错误 */
#define  HAL_DAC_ERROR_DMAUNDERRUNCH1    0x01U
/** @brief DAC 通道 2 DMA 下溢错误 */
#define  HAL_DAC_ERROR_DMAUNDERRUNCH2    0x02U
/** @brief DMA 传输错误 */
#define  HAL_DAC_ERROR_DMA               0x04U
/** @brief 超时错误 */
#define  HAL_DAC_ERROR_TIMEOUT           0x08U
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
/** @brief 无效回调函数错误 */
#define HAL_DAC_ERROR_INVALID_CALLBACK   0x10U
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @defgroup DAC_output_buffer DAC 输出缓冲配置
  * @{
  */
/** @brief 使能输出缓冲（降低输出阻抗、增强带载能力，但输出无法完全贴近 0V/VREF+，典型约 0.2V ~ VREF+-0.2V） */
#define DAC_OUTPUTBUFFER_ENABLE            0x00000000U
/** @brief 关闭输出缓冲（输出可更接近轨到轨 0V/VREF+，但输出阻抗高，带载通常需外接运算放大器） */
#define DAC_OUTPUTBUFFER_DISABLE           (DAC_CR_BOFF1)

/**
  * @}
  */

/** @defgroup DAC_Channel_selection DAC 通道选择
  * @{
  */
/** @brief DAC 通道 1（对应输出引脚 PA4=DAC_OUT1，需配置为 GPIO_MODE_ANALOG） */
#define DAC_CHANNEL_1                      0x00000000U

/** @brief DAC 通道 2（对应输出引脚 PA5=DAC_OUT2，需配置为 GPIO_MODE_ANALOG） */
#define DAC_CHANNEL_2                      0x00000010U

/**
  * @}
  */

/** @defgroup DAC_data_alignment DAC 数据对齐方式
  * @{
  */
/** @brief 12 位右对齐（有效数据位 [11:0]，映射至 DHR12Rx） */
#define DAC_ALIGN_12B_R                    0x00000000U
/** @brief 12 位左对齐（有效数据位 [15:4]，映射至 DHR12Lx） */
#define DAC_ALIGN_12B_L                    0x00000004U
/** @brief 8 位右对齐（有效数据位 [7:0]，映射至 DHR8Rx） */
#define DAC_ALIGN_8B_R                     0x00000008U

/**
  * @}
  */

/** @defgroup DAC_flags_definition DAC 标志位定义
  * @{
  */
/** @brief DAC 通道 1 DMA 下溢标志（仅带下溢检测的型号如 STM32F100x 支持） */
#define DAC_FLAG_DMAUDR1                   (DAC_SR_DMAUDR1)

/** @brief DAC 通道 2 DMA 下溢标志（仅带下溢检测的型号如 STM32F100x 支持） */
#define DAC_FLAG_DMAUDR2                   (DAC_SR_DMAUDR2)


/**
  * @}
  */

/** @defgroup DAC_IT_definition  DAC 中断定义
  * @{
  */
/** @brief DAC 通道 1 DMA 下溢中断（仅带下溢检测的型号如 STM32F100x 支持） */
#define DAC_IT_DMAUDR1                   (DAC_SR_DMAUDR1)

/** @brief DAC 通道 2 DMA 下溢中断（仅带下溢检测的型号如 STM32F100x 支持） */
#define DAC_IT_DMAUDR2                   (DAC_SR_DMAUDR2)


/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/

/** @defgroup DAC_Exported_Macros DAC 导出宏
  * @{
  */

/** @brief 复位 DAC 句柄状态。
  * @param  __HANDLE__ 指定 DAC 句柄。
  * @retval 无
  */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
#define __HAL_DAC_RESET_HANDLE_STATE(__HANDLE__) do {                                                        \
                                                      (__HANDLE__)->State             = HAL_DAC_STATE_RESET; \
                                                      (__HANDLE__)->MspInitCallback   = NULL;                \
                                                      (__HANDLE__)->MspDeInitCallback = NULL;                \
                                                     } while(0)
#else
#define __HAL_DAC_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DAC_STATE_RESET)
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

/** @brief 使能指定的 DAC 通道。
  * @param  __HANDLE__ 指定 DAC 句柄。
  * @param  __DAC_Channel__ 指定 DAC 通道。
  * @retval 无
  */
#define __HAL_DAC_ENABLE(__HANDLE__, __DAC_Channel__) \
  ((__HANDLE__)->Instance->CR |=  (DAC_CR_EN1 << ((__DAC_Channel__) & 0x10UL)))

/** @brief 禁用指定的 DAC 通道。
  * @param  __HANDLE__ 指定 DAC 句柄。
  * @param  __DAC_Channel__ 指定 DAC 通道。
  * @retval 无
  */
#define __HAL_DAC_DISABLE(__HANDLE__, __DAC_Channel__) \
  ((__HANDLE__)->Instance->CR &=  ~(DAC_CR_EN1 << ((__DAC_Channel__) & 0x10UL)))

/** @brief 计算通道 1 数据保持寄存器 DHR12R1 按对齐方式偏移后的地址偏移量。
  * @param  __ALIGNMENT__ 指定 DAC 数据对齐方式。
  * @retval 寄存器地址偏移量
  */
#define DAC_DHR12R1_ALIGNMENT(__ALIGNMENT__) (0x00000008UL + (__ALIGNMENT__))


/** @brief 计算通道 2 数据保持寄存器 DHR12R2 按对齐方式偏移后的地址偏移量。
  * @param  __ALIGNMENT__ 指定 DAC 数据对齐方式。
  * @retval 寄存器地址偏移量
  */
#define DAC_DHR12R2_ALIGNMENT(__ALIGNMENT__) (0x00000014UL + (__ALIGNMENT__))


/** @brief 计算双通道数据保持寄存器 DHR12RD 按对齐方式偏移后的地址偏移量。
  * @param  __ALIGNMENT__ 指定 DAC 数据对齐方式。
  * @retval 寄存器地址偏移量
  */
#define DAC_DHR12RD_ALIGNMENT(__ALIGNMENT__) (0x00000020UL + (__ALIGNMENT__))

/** @brief 使能指定的 DAC 中断。
  * @param  __HANDLE__ 指定 DAC 句柄。
  * @param  __INTERRUPT__ 指定 DAC 中断源。
  *          参数取值可以是以下值的任意组合：
  *            @arg DAC_IT_DMAUDR1 DAC 通道 1 DMA 下溢中断
  *            @arg DAC_IT_DMAUDR2 DAC 通道 2 DMA 下溢中断
  * @retval 无
  */
#define __HAL_DAC_ENABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR) |= (__INTERRUPT__))

/** @brief 禁用指定的 DAC 中断。
  * @param  __HANDLE__ 指定 DAC 句柄。
  * @param  __INTERRUPT__ 指定 DAC 中断源。
  *          参数取值可以是以下值的任意组合：
  *            @arg DAC_IT_DMAUDR1 DAC 通道 1 DMA 下溢中断
  *            @arg DAC_IT_DMAUDR2 DAC 通道 2 DMA 下溢中断
  * @retval 无
  */
#define __HAL_DAC_DISABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR) &= ~(__INTERRUPT__))

/** @brief 检查指定的 DAC 中断源是否已使能。
  * @param __HANDLE__ DAC 句柄。
  * @param __INTERRUPT__ 待检查的 DAC 中断源。
  *          参数取值可以是以下值的任意组合：
  *            @arg DAC_IT_DMAUDR1 DAC 通道 1 DMA 下溢中断
  *            @arg DAC_IT_DMAUDR2 DAC 通道 2 DMA 下溢中断
  * @retval 中断使能状态（SET 或 RESET）
  */
#define __HAL_DAC_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR\
                                                             & (__INTERRUPT__)) == (__INTERRUPT__))

/** @brief 获取所选 DAC 的状态标志。
  * @param  __HANDLE__ 指定 DAC 句柄。
  * @param  __FLAG__ 指定要查询的 DAC 标志位。
  *          参数取值可以是以下值的任意组合：
  *            @arg DAC_FLAG_DMAUDR1 DAC 通道 1 DMA 下溢标志
  *            @arg DAC_FLAG_DMAUDR2 DAC 通道 2 DMA 下溢标志
  * @retval 标志状态（SET 或 RESET）
  */
#define __HAL_DAC_GET_FLAG(__HANDLE__, __FLAG__) ((((__HANDLE__)->Instance->SR) & (__FLAG__)) == (__FLAG__))

/** @brief 清除指定的 DAC 状态标志。
  * @param  __HANDLE__ 指定 DAC 句柄。
  * @param  __FLAG__ 指定要清除的 DAC 标志位。
  *          参数取值可以是以下值的任意组合：
  *            @arg DAC_FLAG_DMAUDR1 DAC 通道 1 DMA 下溢标志
  *            @arg DAC_FLAG_DMAUDR2 DAC 通道 2 DMA 下溢标志
  * @retval 无
  */
#define __HAL_DAC_CLEAR_FLAG(__HANDLE__, __FLAG__) (((__HANDLE__)->Instance->SR) = (__FLAG__))

/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/

/** @defgroup DAC_Private_Macros DAC 私有宏
  * @{
  */
#define IS_DAC_OUTPUT_BUFFER_STATE(STATE) (((STATE) == DAC_OUTPUTBUFFER_ENABLE) || \
                                           ((STATE) == DAC_OUTPUTBUFFER_DISABLE))

#define IS_DAC_CHANNEL(CHANNEL) (((CHANNEL) == DAC_CHANNEL_1) || \
                                 ((CHANNEL) == DAC_CHANNEL_2))

#define IS_DAC_ALIGN(ALIGN) (((ALIGN) == DAC_ALIGN_12B_R) || \
                             ((ALIGN) == DAC_ALIGN_12B_L) || \
                             ((ALIGN) == DAC_ALIGN_8B_R))

#define IS_DAC_DATA(DATA) ((DATA) <= 0xFFF0UL)

/**
  * @}
  */

/* 包含 DAC HAL 扩展模块头文件 */
#include "stm32f1xx_hal_dac_ex.h"

/* 导出函数 -------------------------------------------------------------------*/

/** @addtogroup DAC_Exported_Functions
  * @{
  */

/** @addtogroup DAC_Exported_Functions_Group1
  * @{
  */
/* 初始化和反初始化函数 ********************************************************/
HAL_StatusTypeDef HAL_DAC_Init(DAC_HandleTypeDef *hdac);
HAL_StatusTypeDef HAL_DAC_DeInit(DAC_HandleTypeDef *hdac);
void HAL_DAC_MspInit(DAC_HandleTypeDef *hdac);
void HAL_DAC_MspDeInit(DAC_HandleTypeDef *hdac);

/**
  * @}
  */

/** @addtogroup DAC_Exported_Functions_Group2
  * @{
  */
/* IO 操作函数 *****************************************************************/
HAL_StatusTypeDef HAL_DAC_Start(DAC_HandleTypeDef *hdac, uint32_t Channel);
HAL_StatusTypeDef HAL_DAC_Stop(DAC_HandleTypeDef *hdac, uint32_t Channel);
HAL_StatusTypeDef HAL_DAC_Start_DMA(DAC_HandleTypeDef *hdac, uint32_t Channel, const uint32_t *pData, uint32_t Length,
                                    uint32_t Alignment);
HAL_StatusTypeDef HAL_DAC_Stop_DMA(DAC_HandleTypeDef *hdac, uint32_t Channel);
void HAL_DAC_IRQHandler(DAC_HandleTypeDef *hdac);
HAL_StatusTypeDef HAL_DAC_SetValue(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Alignment, uint32_t Data);

void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac);
void HAL_DAC_ConvHalfCpltCallbackCh1(DAC_HandleTypeDef *hdac);
void HAL_DAC_ErrorCallbackCh1(DAC_HandleTypeDef *hdac);
void HAL_DAC_DMAUnderrunCallbackCh1(DAC_HandleTypeDef *hdac);

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
/* DAC 回调函数注册 / 注销 */
HAL_StatusTypeDef     HAL_DAC_RegisterCallback(DAC_HandleTypeDef *hdac, HAL_DAC_CallbackIDTypeDef CallbackID,
                                               pDAC_CallbackTypeDef pCallback);
HAL_StatusTypeDef     HAL_DAC_UnRegisterCallback(DAC_HandleTypeDef *hdac, HAL_DAC_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

/**
  * @}
  */

/** @addtogroup DAC_Exported_Functions_Group3
  * @{
  */
/* 外设控制函数 ****************************************************************/
uint32_t HAL_DAC_GetValue(const DAC_HandleTypeDef *hdac, uint32_t Channel);
HAL_StatusTypeDef HAL_DAC_ConfigChannel(DAC_HandleTypeDef *hdac,
                                        const DAC_ChannelConfTypeDef *sConfig, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup DAC_Exported_Functions_Group4
  * @{
  */
/* 外设状态和错误查询函数 ******************************************************/
HAL_DAC_StateTypeDef HAL_DAC_GetState(const DAC_HandleTypeDef *hdac);
uint32_t HAL_DAC_GetError(const DAC_HandleTypeDef *hdac);

/**
  * @}
  */

/**
  * @}
  */

/** @defgroup DAC_Private_Functions DAC 私有函数
  * @{
  */
void DAC_DMAConvCpltCh1(DMA_HandleTypeDef *hdma);
void DAC_DMAErrorCh1(DMA_HandleTypeDef *hdma);
void DAC_DMAHalfConvCpltCh1(DMA_HandleTypeDef *hdma);
/**
  * @}
  */

/**
  * @}
  */

#endif /* DAC */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif


#endif /* STM32F1xx_HAL_DAC_H */
