/**
  ******************************************************************************
  * @file    stm32f4xx_hal_dac.h
  * @author  MCD Application Team
  * @brief   DAC HAL 模块头文件。
  * @note    【STM32F407VET6 硬件特性与避坑】
  *          - F407VET6 内置双通道 12 位电压型 DAC：PA4 = DAC_OUT1，PA5 = DAC_OUT2。
  *          - 对应引脚必须配置为 GPIO_MODE_ANALOG（关闭数字输入输出及上下拉）。
  *          - 开启 OutputBuffer 可增强带载驱动能力，但输出电压范围约收缩至 0.2V ~ VREF+ - 0.2V；
  *            若需接近 0V 或 VREF+ 的输出摆幅，请关闭 OutputBuffer 并外接运放电压跟随器。
  *          - 使用 DMA 输出波形时，波形缓冲区禁止放置在 CCMRAM（DMA 无法访问）。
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

/* 防止递归包含 -------------------------------------*/
#ifndef STM32F4xx_HAL_DAC_H
#define STM32F4xx_HAL_DAC_H

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

#if defined(DAC)

/** @addtogroup DAC
  * @{
  */

/* 导出类型 ------------------------------------------------------------*/

/** @defgroup DAC_Exported_Types DAC 导出类型
  * @{
  */

/**
  * @brief  HAL DAC 状态枚举定义
  */
typedef enum
{
  HAL_DAC_STATE_RESET             = 0x00U,  /*!< DAC 尚未初始化或已禁用 */
  HAL_DAC_STATE_READY             = 0x01U,  /*!< DAC 已初始化并准备就绪 */
  HAL_DAC_STATE_BUSY              = 0x02U,  /*!< DAC 内部正在处理中     */
  HAL_DAC_STATE_TIMEOUT           = 0x03U,  /*!< DAC 超时状态           */
  HAL_DAC_STATE_ERROR             = 0x04U   /*!< DAC 错误状态           */

} HAL_DAC_StateTypeDef;

/**
  * @brief  DAC 句柄结构体定义
  */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
typedef struct __DAC_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */
{
  DAC_TypeDef                 *Instance;     /*!< 寄存器基地址               */

  __IO HAL_DAC_StateTypeDef   State;         /*!< DAC 通信/工作状态          */

  HAL_LockTypeDef             Lock;          /*!< DAC 互斥锁对象             */

  DMA_HandleTypeDef           *DMA_Handle1;  /*!< 通道 1（PA4）DMA 句柄指针  */

  DMA_HandleTypeDef           *DMA_Handle2;  /*!< 通道 2（PA5）DMA 句柄指针  */

  __IO uint32_t               ErrorCode;     /*!< DAC 错误码                 */

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  void (* ConvCpltCallbackCh1)(struct __DAC_HandleTypeDef *hdac);
  void (* ConvHalfCpltCallbackCh1)(struct __DAC_HandleTypeDef *hdac);
  void (* ErrorCallbackCh1)(struct __DAC_HandleTypeDef *hdac);
  void (* DMAUnderrunCallbackCh1)(struct __DAC_HandleTypeDef *hdac);
#if defined(DAC_CHANNEL2_SUPPORT)
  void (* ConvCpltCallbackCh2)(struct __DAC_HandleTypeDef *hdac);
  void (* ConvHalfCpltCallbackCh2)(struct __DAC_HandleTypeDef *hdac);
  void (* ErrorCallbackCh2)(struct __DAC_HandleTypeDef *hdac);
  void (* DMAUnderrunCallbackCh2)(struct __DAC_HandleTypeDef *hdac);
#endif /* DAC_CHANNEL2_SUPPORT */

  void (* MspInitCallback)(struct __DAC_HandleTypeDef *hdac);
  void (* MspDeInitCallback)(struct __DAC_HandleTypeDef *hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

} DAC_HandleTypeDef;

/**
  * @brief   DAC 通道配置结构体定义
  */
typedef struct
{
  uint32_t DAC_Trigger;                  /*!< 指定所选 DAC 通道的触发源。
                                              参数取值：@ref DAC_trigger_selection 中的值。
                                              @note 设为 DAC_TRIGGER_NONE 时写入 DHR 后自动更新输出；
                                                    输出波形时常用 TIM6/TIM7 等基础定时器的 TRGO 触发。 */

  uint32_t DAC_OutputBuffer;             /*!< 指定是否开启 DAC 通道内部输出缓冲器。
                                              参数取值：@ref DAC_output_buffer（DAC_OUTPUTBUFFER_ENABLE / DISABLE）。
                                              @warning 开启缓冲可增强带载能力，但输出范围约限缩为 0.2V ~ VREF+ - 0.2V。 */

} DAC_ChannelConfTypeDef;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
/**
  * @brief  HAL DAC 回调 ID 枚举定义
  */
typedef enum
{
  HAL_DAC_CH1_COMPLETE_CB_ID                 = 0x00U,  /*!< DAC 通道 1 转换完成回调 ID     */
  HAL_DAC_CH1_HALF_COMPLETE_CB_ID            = 0x01U,  /*!< DAC 通道 1 半转换完成回调 ID   */
  HAL_DAC_CH1_ERROR_ID                       = 0x02U,  /*!< DAC 通道 1 错误回调 ID         */
  HAL_DAC_CH1_UNDERRUN_CB_ID                 = 0x03U,  /*!< DAC 通道 1 DMA 下溢回调 ID     */
#if defined(DAC_CHANNEL2_SUPPORT)
  HAL_DAC_CH2_COMPLETE_CB_ID                 = 0x04U,  /*!< DAC 通道 2 转换完成回调 ID     */
  HAL_DAC_CH2_HALF_COMPLETE_CB_ID            = 0x05U,  /*!< DAC 通道 2 半转换完成回调 ID   */
  HAL_DAC_CH2_ERROR_ID                       = 0x06U,  /*!< DAC 通道 2 错误回调 ID         */
  HAL_DAC_CH2_UNDERRUN_CB_ID                 = 0x07U,  /*!< DAC 通道 2 DMA 下溢回调 ID     */
#endif /* DAC_CHANNEL2_SUPPORT */
  HAL_DAC_MSPINIT_CB_ID                      = 0x08U,  /*!< DAC MspInit 回调 ID            */
  HAL_DAC_MSPDEINIT_CB_ID                    = 0x09U,  /*!< DAC MspDeInit 回调 ID          */
  HAL_DAC_ALL_CB_ID                          = 0x0AU   /*!< DAC 全部回调 ID                */
} HAL_DAC_CallbackIDTypeDef;

/**
  * @brief  HAL DAC 回调函数指针定义
  */
typedef void (*pDAC_CallbackTypeDef)(DAC_HandleTypeDef *hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

/**
  * @}
  */

/* 导出常量 --------------------------------------------------------*/

/** @defgroup DAC_Exported_Constants DAC 导出常量
  * @{
  */

/** @defgroup DAC_Error_Code DAC 错误码
  * @{
  */
/** @brief 无错误 */
#define  HAL_DAC_ERROR_NONE              0x00U
/** @brief DAC 通道 1 DMA 下溢错误（DMA 未及时提供数据） */
#define  HAL_DAC_ERROR_DMAUNDERRUNCH1    0x01U
#if defined(DAC_CHANNEL2_SUPPORT)
/** @brief DAC 通道 2 DMA 下溢错误（DMA 未及时提供数据） */
#define  HAL_DAC_ERROR_DMAUNDERRUNCH2    0x02U
#endif /* DAC_CHANNEL2_SUPPORT */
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

/** @defgroup DAC_trigger_selection DAC 触发源选择
  * @{
  */
/** @brief 无外部触发：写入 DAC_DHRxxxx 后自动完成转换 */
#define DAC_TRIGGER_NONE                0x00000000UL
/** @brief 选择 TIM2 TRGO 作为 DAC 外部触发源 */
#define DAC_TRIGGER_T2_TRGO             (DAC_CR_TSEL1_2                                   | DAC_CR_TEN1)
/** @brief 选择 TIM4 TRGO 作为 DAC 外部触发源 */
#define DAC_TRIGGER_T4_TRGO             (DAC_CR_TSEL1_2                  | DAC_CR_TSEL1_0 | DAC_CR_TEN1)
/** @brief 选择 TIM5 TRGO 作为 DAC 外部触发源 */
#define DAC_TRIGGER_T5_TRGO             (                 DAC_CR_TSEL1_1 | DAC_CR_TSEL1_0 | DAC_CR_TEN1)
/** @brief 选择 TIM6 TRGO 作为 DAC 外部触发源 */
#define DAC_TRIGGER_T6_TRGO             (                                                   DAC_CR_TEN1)
/** @brief 选择 TIM7 TRGO 作为 DAC 外部触发源 */
#define DAC_TRIGGER_T7_TRGO             (                 DAC_CR_TSEL1_1                  | DAC_CR_TEN1)
/** @brief 选择 TIM8 TRGO 作为 DAC 外部触发源 */
#define DAC_TRIGGER_T8_TRGO             (                                  DAC_CR_TSEL1_0 | DAC_CR_TEN1)
/** @brief 选择 EXTI 线 9 事件作为 DAC 外部触发源 */
#define DAC_TRIGGER_EXT_IT9             (DAC_CR_TSEL1_2 | DAC_CR_TSEL1_1                  | DAC_CR_TEN1)
/** @brief 选择软件触发启动 DAC 转换 */
#define DAC_TRIGGER_SOFTWARE            (DAC_CR_TSEL1                                     | DAC_CR_TEN1)

/**
  * @}
  */

/** @defgroup DAC_output_buffer DAC 输出缓冲器
  * @{
  */
/** @brief 使能输出缓冲器（增强带载能力，输出范围约 0.2V ~ VREF+ - 0.2V） */
#define DAC_OUTPUTBUFFER_ENABLE            0x00000000U
/** @brief 关闭输出缓冲器（输出阻抗较高，但可接近轨到轨，建议外接运放跟随） */
#define DAC_OUTPUTBUFFER_DISABLE           (DAC_CR_BOFF1)

/**
  * @}
  */

/** @defgroup DAC_Channel_selection DAC 通道选择
  * @{
  */
/** @brief DAC 通道 1（F407VET6 对应 PA4） */
#define DAC_CHANNEL_1                      0x00000000U
#if defined(DAC_CHANNEL2_SUPPORT)
/** @brief DAC 通道 2（F407VET6 对应 PA5） */
#define DAC_CHANNEL_2                      0x00000010U
#endif /* DAC_CHANNEL2_SUPPORT */
/**
  * @}
  */

/** @defgroup DAC_data_alignment DAC 数据对齐方式
  * @{
  */
/** @brief 12 位右对齐（有效数据位 [11:0]） */
#define DAC_ALIGN_12B_R                    0x00000000U
/** @brief 12 位左对齐（有效数据位 [15:4]） */
#define DAC_ALIGN_12B_L                    0x00000004U
/** @brief 8 位右对齐（有效数据位 [7:0]） */
#define DAC_ALIGN_8B_R                     0x00000008U

/**
  * @}
  */

/** @defgroup DAC_flags_definition DAC 标志位定义
  * @{
  */
/** @brief DAC 通道 1 DMA 下溢标志 */
#define DAC_FLAG_DMAUDR1                   (DAC_SR_DMAUDR1)
#if defined(DAC_CHANNEL2_SUPPORT)
/** @brief DAC 通道 2 DMA 下溢标志 */
#define DAC_FLAG_DMAUDR2                   (DAC_SR_DMAUDR2)
#endif /* DAC_CHANNEL2_SUPPORT */

/**
  * @}
  */

/** @defgroup DAC_IT_definition  DAC 中断定义
  * @{
  */
/** @brief DAC 通道 1 DMA 下溢中断 */
#define DAC_IT_DMAUDR1                   (DAC_SR_DMAUDR1)
#if defined(DAC_CHANNEL2_SUPPORT)
/** @brief DAC 通道 2 DMA 下溢中断 */
#define DAC_IT_DMAUDR2                   (DAC_SR_DMAUDR2)
#endif /* DAC_CHANNEL2_SUPPORT */

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ------------------------------------------------------------*/

/** @defgroup DAC_Exported_Macros DAC 导出宏
  * @{
  */

/** @brief 复位 DAC 句柄状态。
  * @param  __HANDLE__ DAC 句柄。
  * @retval None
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

/** @brief 使能 DAC 通道。
  * @param  __HANDLE__ DAC 句柄。
  * @param  __DAC_Channel__ DAC 通道（DAC_CHANNEL_1 / DAC_CHANNEL_2）。
  * @retval None
  */
#define __HAL_DAC_ENABLE(__HANDLE__, __DAC_Channel__) \
  ((__HANDLE__)->Instance->CR |=  (DAC_CR_EN1 << ((__DAC_Channel__) & 0x10UL)))

/** @brief 禁用 DAC 通道。
  * @param  __HANDLE__ DAC 句柄。
  * @param  __DAC_Channel__ DAC 通道（DAC_CHANNEL_1 / DAC_CHANNEL_2）。
  * @retval None
  */
#define __HAL_DAC_DISABLE(__HANDLE__, __DAC_Channel__) \
  ((__HANDLE__)->Instance->CR &=  ~(DAC_CR_EN1 << ((__DAC_Channel__) & 0x10UL)))

/** @brief 计算 DHR12R1 数据寄存器对齐地址偏移。
  * @param  __ALIGNMENT__ DAC 对齐方式。
  * @retval 地址偏移值。
  */
#define DAC_DHR12R1_ALIGNMENT(__ALIGNMENT__) (0x00000008UL + (__ALIGNMENT__))

#if defined(DAC_CHANNEL2_SUPPORT)
/** @brief 计算 DHR12R2 数据寄存器对齐地址偏移。
  * @param  __ALIGNMENT__ DAC 对齐方式。
  * @retval 地址偏移值。
  */
#define DAC_DHR12R2_ALIGNMENT(__ALIGNMENT__) (0x00000014UL + (__ALIGNMENT__))
#endif /* DAC_CHANNEL2_SUPPORT */

/** @brief 计算双通道 DHR12RD 数据寄存器对齐地址偏移。
  * @param  __ALIGNMENT__ DAC 对齐方式。
  * @retval 地址偏移值。
  */
#define DAC_DHR12RD_ALIGNMENT(__ALIGNMENT__) (0x00000020UL + (__ALIGNMENT__))

/** @brief 使能 DAC 中断。
  * @param  __HANDLE__ DAC 句柄。
  * @param  __INTERRUPT__ 待使能的 DAC 中断，可取以下值的组合：
  *            @arg DAC_IT_DMAUDR1 DAC 通道 1 DMA 下溢中断
  *            @arg DAC_IT_DMAUDR2 DAC 通道 2 DMA 下溢中断
  * @retval None
  */
#define __HAL_DAC_ENABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR) |= (__INTERRUPT__))

/** @brief 禁用 DAC 中断。
  * @param  __HANDLE__ DAC 句柄。
  * @param  __INTERRUPT__ 待禁用的 DAC 中断，可取以下值的组合：
  *            @arg DAC_IT_DMAUDR1 DAC 通道 1 DMA 下溢中断
  *            @arg DAC_IT_DMAUDR2 DAC 通道 2 DMA 下溢中断
  * @retval None
  */
#define __HAL_DAC_DISABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR) &= ~(__INTERRUPT__))

/** @brief 检查指定的 DAC 中断源是否已使能。
  * @param  __HANDLE__ DAC 句柄。
  * @param  __INTERRUPT__ 待检查的 DAC 中断源，可取以下值的组合：
  *            @arg DAC_IT_DMAUDR1 DAC 通道 1 DMA 下溢中断
  *            @arg DAC_IT_DMAUDR2 DAC 通道 2 DMA 下溢中断
  * @retval 中断使能状态（SET 或 RESET）。
  */
#define __HAL_DAC_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR\
                                                             & (__INTERRUPT__)) == (__INTERRUPT__))

/** @brief 获取指定的 DAC 标志位状态。
  * @param  __HANDLE__ DAC 句柄。
  * @param  __FLAG__ 待查询的 DAC 标志位，可取以下值的组合：
  *            @arg DAC_FLAG_DMAUDR1 DAC 通道 1 DMA 下溢标志
  *            @arg DAC_FLAG_DMAUDR2 DAC 通道 2 DMA 下溢标志
  * @retval 标志位状态。
  */
#define __HAL_DAC_GET_FLAG(__HANDLE__, __FLAG__) ((((__HANDLE__)->Instance->SR) & (__FLAG__)) == (__FLAG__))

/** @brief 清除指定的 DAC 标志位。
  * @param  __HANDLE__ DAC 句柄。
  * @param  __FLAG__ 待清除的 DAC 标志位，可取以下值的组合：
  *            @arg DAC_FLAG_DMAUDR1 DAC 通道 1 DMA 下溢标志
  *            @arg DAC_FLAG_DMAUDR2 DAC 通道 2 DMA 下溢标志
  * @retval None
  */
#define __HAL_DAC_CLEAR_FLAG(__HANDLE__, __FLAG__) (((__HANDLE__)->Instance->SR) = (__FLAG__))

/**
  * @}
  */

/* 私有宏 -------------------------------------------------------------*/

/** @defgroup DAC_Private_Macros DAC 私有宏
  * @{
  */
#define IS_DAC_OUTPUT_BUFFER_STATE(STATE) (((STATE) == DAC_OUTPUTBUFFER_ENABLE) || \
                                           ((STATE) == DAC_OUTPUTBUFFER_DISABLE))

#if defined(DAC_CHANNEL2_SUPPORT)
#define IS_DAC_CHANNEL(CHANNEL) (((CHANNEL) == DAC_CHANNEL_1) || \
                                 ((CHANNEL) == DAC_CHANNEL_2))
#else
#define IS_DAC_CHANNEL(CHANNEL)  ((CHANNEL) == DAC_CHANNEL_1)
#endif /* DAC_CHANNEL2_SUPPORT */

#define IS_DAC_ALIGN(ALIGN) (((ALIGN) == DAC_ALIGN_12B_R) || \
                             ((ALIGN) == DAC_ALIGN_12B_L) || \
                             ((ALIGN) == DAC_ALIGN_8B_R))

#define IS_DAC_DATA(DATA) ((DATA) <= 0xFFF0UL)

/**
  * @}
  */

/* 包含 DAC HAL 扩展模块 */
#include "stm32f4xx_hal_dac_ex.h"

/* 导出函数 --------------------------------------------------------*/

/** @addtogroup DAC_Exported_Functions
  * @{
  */

/** @addtogroup DAC_Exported_Functions_Group1
  * @{
  */
/* 初始化与反初始化函数 *****************************/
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
/* IO 操作函数 *****************************************************/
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
/* DAC 回调注册/注销函数 */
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
/* 外设控制函数 ***********************************************/
uint32_t HAL_DAC_GetValue(const DAC_HandleTypeDef *hdac, uint32_t Channel);
HAL_StatusTypeDef HAL_DAC_ConfigChannel(DAC_HandleTypeDef *hdac,
                                        const DAC_ChannelConfTypeDef *sConfig, uint32_t Channel);
/**
  * @}
  */

/** @addtogroup DAC_Exported_Functions_Group4
  * @{
  */
/* 外设状态与错误查询函数 ***************************************/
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


#endif /* STM32F4xx_HAL_DAC_H */
