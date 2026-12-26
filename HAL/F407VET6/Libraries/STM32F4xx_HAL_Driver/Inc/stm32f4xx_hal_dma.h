/**
  ******************************************************************************
  * @file    stm32f4xx_hal_dma.h
  * @author  MCD Application Team
  * @brief   DMA HAL 驱动模块头文件。
  * @note    【STM32F407 DMA 架构差异与实战避坑】
  *          1. 双层映射架构：F407 提供 **DMA1 / DMA2** 两个控制器，每个控制器含
  *             **8 个数据流（Stream 0~7）× 8 个通道（Channel 0~7）**，并非 F1 系列的单层
  *             Channel 映射；此外支持 4 字（16 字节）硬件 FIFO、突发传输（Burst）与双缓冲模式
  *             （详见 @ref HAL_DMAEx_MultiBufferStart）。
  *          2. 仅 DMA2 支持存储器到存储器（Memory-to-Memory, M2M）搬运，DMA1 不支持 M2M。
  * @warning 【CCMRAM 严禁作为 DMA 缓冲区】
  *          DMA1/DMA2 控制器**无法访问** F407 的 64KB CCMRAM（起始地址 `0x10000000`）。
  *          若将源或目的缓冲区放入 CCMRAM，将直接触发总线错误（TE）/ 传输失败！
  *          所有 DMA 缓冲区必须位于主 SRAM（`0x20000000` 起）。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* 防止递归包含 ---------------------------------------------------------------*/
#ifndef __STM32F4xx_HAL_DMA_H
#define __STM32F4xx_HAL_DMA_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup DMA
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/

/** @defgroup DMA_Exported_Types DMA 导出类型
  * @brief    DMA 导出类型定义
  * @{
  */

/**
  * @brief  DMA 初始化配置结构体定义
  */
typedef struct
{
  uint32_t Channel;              /*!< 指定当前数据流（Stream）选用的通道。
                                      F407 为双层映射（DMA1/DMA2 × 8 Stream × 8 Channel），
                                      需按数据手册 DMA 请求映射表匹配具体外设。
                                      参数取值：@ref DMA_Channel_selection（F407 仅支持 Channel 0~7）。 */

  uint32_t Direction;            /*!< 指定数据传输方向：外设到存储器、存储器到外设，或存储器到存储器。
                                      参数取值：@ref DMA_Data_transfer_direction。
                                      @warning 仅 DMA2 支持存储器到存储器（M2M）搬运；
                                               且任何方向的内存缓冲区均严禁位于 CCMRAM（0x10000000）。 */

  uint32_t PeriphInc;            /*!< 指定外设地址寄存器在每次传输后是否自增。
                                      参数取值：@ref DMA_Peripheral_incremented_mode。 */

  uint32_t MemInc;               /*!< 指定存储器地址寄存器在每次传输后是否自增。
                                      参数取值：@ref DMA_Memory_incremented_mode。 */

  uint32_t PeriphDataAlignment;  /*!< 指定外设侧数据位宽（字节/半字/字）。
                                      参数取值：@ref DMA_Peripheral_data_size。 */

  uint32_t MemDataAlignment;     /*!< 指定存储器侧数据位宽（字节/半字/字）。
                                      参数取值：@ref DMA_Memory_data_size。 */

  uint32_t Mode;                 /*!< 指定 DMAy Streamx 的工作模式（正常/循环/外设流控）。
                                      参数取值：@ref DMA_mode。
                                      @note 当所选数据流配置为存储器到存储器（M2M）传输时，
                                            不能使用循环模式（DMA_CIRCULAR）。 */

  uint32_t Priority;             /*!< 指定 DMAy Streamx 的软件仲裁优先级。
                                      参数取值：@ref DMA_Priority_level。 */

  uint32_t FIFOMode;             /*!< 指定当前数据流使用 FIFO 模式还是直接（Direct）模式。
                                      参数取值：@ref DMA_FIFO_direct_mode。
                                      @note 当配置为存储器到存储器（M2M）传输时，
                                            禁止使用直接模式（必须使能 FIFO）。
                                      @note 若外设与存储器数据位宽不同或启用 Burst 突发传输，同样需开启 FIFO。 */

  uint32_t FIFOThreshold;        /*!< 指定 FIFO 触发搬运的阈值水位（1/4、1/2、3/4 或满）。
                                      参数取值：@ref DMA_FIFO_threshold_level。 */

  uint32_t MemBurst;             /*!< 指定存储器侧的突发传输（Burst）配置，即单次不可打断事务的数据拍数。
                                      参数取值：@ref DMA_Memory_burst。
                                      @note 突发模式仅在对应侧地址自增（DMA_MINC_ENABLE）且 FIFO 使能时生效，
                                            且需满足 FIFO 阈值与数据位宽的整倍关系。 */

  uint32_t PeriphBurst;          /*!< 指定外设侧的突发传输（Burst）配置，即单次不可打断事务的数据拍数。
                                      参数取值：@ref DMA_Peripheral_burst。
                                      @note 突发模式仅在对应侧地址自增（DMA_PINC_ENABLE）且 FIFO 使能时生效。 */
}DMA_InitTypeDef;


/**
  * @brief  HAL DMA 状态枚举定义
  */
typedef enum
{
  HAL_DMA_STATE_RESET             = 0x00U,  /*!< DMA 尚未初始化或已禁用 */
  HAL_DMA_STATE_READY             = 0x01U,  /*!< DMA 已初始化并就绪     */
  HAL_DMA_STATE_BUSY              = 0x02U,  /*!< DMA 传输正在进行中     */
  HAL_DMA_STATE_TIMEOUT           = 0x03U,  /*!< DMA 传输超时状态       */
  HAL_DMA_STATE_ERROR             = 0x04U,  /*!< DMA 错误状态           */
  HAL_DMA_STATE_ABORT             = 0x05U,  /*!< DMA 中止（Abort）状态  */
}HAL_DMA_StateTypeDef;

/**
  * @brief  HAL DMA 传输完成级别枚举定义
  */
typedef enum
{
  HAL_DMA_FULL_TRANSFER           = 0x00U,  /*!< 全传输完成   */
  HAL_DMA_HALF_TRANSFER           = 0x01U   /*!< 半传输完成   */
}HAL_DMA_LevelCompleteTypeDef;

/**
  * @brief  HAL DMA 回调函数 ID 枚举定义
  */
typedef enum
{
  HAL_DMA_XFER_CPLT_CB_ID         = 0x00U,  /*!< 全传输完成回调           */
  HAL_DMA_XFER_HALFCPLT_CB_ID     = 0x01U,  /*!< 半传输完成回调           */
  HAL_DMA_XFER_M1CPLT_CB_ID       = 0x02U,  /*!< 双缓冲 M1 全传输完成回调 */
  HAL_DMA_XFER_M1HALFCPLT_CB_ID   = 0x03U,  /*!< 双缓冲 M1 半传输完成回调 */
  HAL_DMA_XFER_ERROR_CB_ID        = 0x04U,  /*!< 传输错误回调             */
  HAL_DMA_XFER_ABORT_CB_ID        = 0x05U,  /*!< 传输中止回调             */
  HAL_DMA_XFER_ALL_CB_ID          = 0x06U   /*!< 全部回调                 */
}HAL_DMA_CallbackIDTypeDef;

/**
  * @brief  DMA 句柄结构体定义
  */
typedef struct __DMA_HandleTypeDef
{
  DMA_Stream_TypeDef         *Instance;                                                        /*!< DMA 数据流寄存器基地址          */

  DMA_InitTypeDef            Init;                                                             /*!< DMA 通信配置参数                */

  HAL_LockTypeDef            Lock;                                                             /*!< DMA 互斥锁对象                  */

  __IO HAL_DMA_StateTypeDef  State;                                                            /*!< DMA 当前传输状态                */

  void                       *Parent;                                                          /*!< 关联的父外设句柄指针            */

  void                       (* XferCpltCallback)( struct __DMA_HandleTypeDef * hdma);         /*!< DMA 全传输完成回调函数          */

  void                       (* XferHalfCpltCallback)( struct __DMA_HandleTypeDef * hdma);     /*!< DMA 半传输完成回调函数          */

  void                       (* XferM1CpltCallback)( struct __DMA_HandleTypeDef * hdma);       /*!< DMA 双缓冲 Memory1 全传输完成回调 */

  void                       (* XferM1HalfCpltCallback)( struct __DMA_HandleTypeDef * hdma);   /*!< DMA 双缓冲 Memory1 半传输完成回调 */

  void                       (* XferErrorCallback)( struct __DMA_HandleTypeDef * hdma);        /*!< DMA 传输错误回调函数            */

  void                       (* XferAbortCallback)( struct __DMA_HandleTypeDef * hdma);        /*!< DMA 传输中止回调函数            */

  __IO uint32_t              ErrorCode;                                                        /*!< DMA 错误码（@ref DMA_Error_Code） */

  uint32_t                   StreamBaseAddress;                                                /*!< DMA 数据流状态寄存器基地址      */

  uint32_t                   StreamIndex;                                                      /*!< DMA 数据流标志位偏移索引        */

}DMA_HandleTypeDef;

/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/

/** @defgroup DMA_Exported_Constants DMA 导出常量
  * @brief    DMA 导出常量定义
  * @{
  */

/** @defgroup DMA_Error_Code DMA 错误码
  * @brief    DMA 错误码定义
  * @{
  */
/** @brief 无错误 */
#define HAL_DMA_ERROR_NONE            0x00000000U
/** @brief 传输错误（TE）：如访问非法地址、将缓冲区放入 CCMRAM（0x10000000）等 */
#define HAL_DMA_ERROR_TE              0x00000001U
/** @brief FIFO 错误（FE）：FIFO 上溢/下溢或突发传输配置不匹配 */
#define HAL_DMA_ERROR_FE              0x00000002U
/** @brief 直接模式错误（DME） */
#define HAL_DMA_ERROR_DME             0x00000004U
/** @brief 超时错误 */
#define HAL_DMA_ERROR_TIMEOUT         0x00000020U
/** @brief 参数错误 */
#define HAL_DMA_ERROR_PARAM           0x00000040U
/** @brief 中止请求时当前无正在进行的传输 */
#define HAL_DMA_ERROR_NO_XFER         0x00000080U
/** @brief 不支持的工作模式 */
#define HAL_DMA_ERROR_NOT_SUPPORTED   0x00000100U
/**
  * @}
  */

/** @defgroup DMA_Channel_selection DMA 通道选择
  * @brief    DMA 数据流通道选择（F407 每个 Stream 支持 Channel 0~7）
  * @{
  */
/** @brief DMA 通道 0 */
#define DMA_CHANNEL_0                 0x00000000U
/** @brief DMA 通道 1 */
#define DMA_CHANNEL_1                 0x02000000U
/** @brief DMA 通道 2 */
#define DMA_CHANNEL_2                 0x04000000U
/** @brief DMA 通道 3 */
#define DMA_CHANNEL_3                 0x06000000U
/** @brief DMA 通道 4 */
#define DMA_CHANNEL_4                 0x08000000U
/** @brief DMA 通道 5 */
#define DMA_CHANNEL_5                 0x0A000000U
/** @brief DMA 通道 6 */
#define DMA_CHANNEL_6                 0x0C000000U
/** @brief DMA 通道 7 */
#define DMA_CHANNEL_7                 0x0E000000U
#if defined (DMA_SxCR_CHSEL_3)
#define DMA_CHANNEL_8                 0x10000000U    /*!< DMA Channel 8 */
#define DMA_CHANNEL_9                 0x12000000U    /*!< DMA Channel 9 */
#define DMA_CHANNEL_10                0x14000000U    /*!< DMA Channel 10 */
#define DMA_CHANNEL_11                0x16000000U    /*!< DMA Channel 11 */
#define DMA_CHANNEL_12                0x18000000U    /*!< DMA Channel 12 */
#define DMA_CHANNEL_13                0x1A000000U    /*!< DMA Channel 13 */
#define DMA_CHANNEL_14                0x1C000000U    /*!< DMA Channel 14 */
#define DMA_CHANNEL_15                0x1E000000U    /*!< DMA Channel 15 */
#endif /* DMA_SxCR_CHSEL_3 */
/**
  * @}
  */

/** @defgroup DMA_Data_transfer_direction DMA 数据传输方向
  * @brief    DMA 数据传输方向定义
  * @{
  */
/** @brief 外设到存储器方向（严禁目的缓冲区位于 CCMRAM） */
#define DMA_PERIPH_TO_MEMORY          0x00000000U
/** @brief 存储器到外设方向（严禁源缓冲区位于 CCMRAM） */
#define DMA_MEMORY_TO_PERIPH          ((uint32_t)DMA_SxCR_DIR_0)
/** @brief 存储器到存储器方向（仅 DMA2 支持；须开启 FIFO，禁用循环模式，且两端严禁位于 CCMRAM） */
#define DMA_MEMORY_TO_MEMORY          ((uint32_t)DMA_SxCR_DIR_1)
/**
  * @}
  */

/** @defgroup DMA_Peripheral_incremented_mode DMA 外设地址递增模式
  * @brief    DMA 外设地址递增模式定义
  * @{
  */
/** @brief 使能外设地址递增 */
#define DMA_PINC_ENABLE               ((uint32_t)DMA_SxCR_PINC)
/** @brief 禁用外设地址递增（常规外设寄存器如 USART->DR 应禁用） */
#define DMA_PINC_DISABLE              0x00000000U
/**
  * @}
  */

/** @defgroup DMA_Memory_incremented_mode DMA 存储器地址递增模式
  * @brief    DMA 存储器地址递增模式定义
  * @{
  */
/** @brief 使能存储器地址递增 */
#define DMA_MINC_ENABLE               ((uint32_t)DMA_SxCR_MINC)
/** @brief 禁用存储器地址递增 */
#define DMA_MINC_DISABLE              0x00000000U
/**
  * @}
  */

/** @defgroup DMA_Peripheral_data_size DMA 外设数据宽度
  * @brief    DMA 外设数据对齐/宽度定义
  * @{
  */
/** @brief 外设数据宽度：字节（8 位） */
#define DMA_PDATAALIGN_BYTE           0x00000000U
/** @brief 外设数据宽度：半字（16 位） */
#define DMA_PDATAALIGN_HALFWORD       ((uint32_t)DMA_SxCR_PSIZE_0)
/** @brief 外设数据宽度：字（32 位） */
#define DMA_PDATAALIGN_WORD           ((uint32_t)DMA_SxCR_PSIZE_1)
/**
  * @}
  */

/** @defgroup DMA_Memory_data_size DMA 存储器数据宽度
  * @brief    DMA 存储器数据对齐/宽度定义
  * @{
  */
/** @brief 存储器数据宽度：字节（8 位） */
#define DMA_MDATAALIGN_BYTE           0x00000000U
/** @brief 存储器数据宽度：半字（16 位） */
#define DMA_MDATAALIGN_HALFWORD       ((uint32_t)DMA_SxCR_MSIZE_0)
/** @brief 存储器数据宽度：字（32 位） */
#define DMA_MDATAALIGN_WORD           ((uint32_t)DMA_SxCR_MSIZE_1)
/**
  * @}
  */

/** @defgroup DMA_mode DMA 工作模式
  * @brief    DMA 工作模式定义
  * @{
  */
/** @brief 正常模式（单次传输，计数归零后停止） */
#define DMA_NORMAL                    0x00000000U
/** @brief 循环模式（传输结束后自动重载 NDTR 并重新开始；M2M 模式下不可用） */
#define DMA_CIRCULAR                  ((uint32_t)DMA_SxCR_CIRC)
/** @brief 外设流控模式（由外设决定传输结束，如 SDIO） */
#define DMA_PFCTRL                    ((uint32_t)DMA_SxCR_PFCTRL)
/**
  * @}
  */

/** @defgroup DMA_Priority_level DMA 优先级
  * @brief    DMA 软件仲裁优先级定义
  * @{
  */
/** @brief 优先级：低 */
#define DMA_PRIORITY_LOW              0x00000000U
/** @brief 优先级：中 */
#define DMA_PRIORITY_MEDIUM           ((uint32_t)DMA_SxCR_PL_0)
/** @brief 优先级：高 */
#define DMA_PRIORITY_HIGH             ((uint32_t)DMA_SxCR_PL_1)
/** @brief 优先级：非常高 */
#define DMA_PRIORITY_VERY_HIGH        ((uint32_t)DMA_SxCR_PL)
/**
  * @}
  */

/** @defgroup DMA_FIFO_direct_mode DMA FIFO 与直接模式
  * @brief    DMA FIFO / 直接模式开关定义
  * @{
  */
/** @brief 禁用 FIFO（即直接模式 Direct Mode；M2M 传输或突发传输时不可禁用） */
#define DMA_FIFOMODE_DISABLE          0x00000000U
/** @brief 使能 FIFO（支持数据位宽自动转换、突发传输与 M2M） */
#define DMA_FIFOMODE_ENABLE           ((uint32_t)DMA_SxFCR_DMDIS)
/**
  * @}
  */

/** @defgroup DMA_FIFO_threshold_level DMA FIFO 阈值水位
  * @brief    DMA 硬件 FIFO（共 4 字 = 16 字节）触发阈值定义
  * @{
  */
/** @brief FIFO 阈值：1/4 满（4 字节） */
#define DMA_FIFO_THRESHOLD_1QUARTERFULL       0x00000000U
/** @brief FIFO 阈值：1/2 满（8 字节） */
#define DMA_FIFO_THRESHOLD_HALFFULL           ((uint32_t)DMA_SxFCR_FTH_0)
/** @brief FIFO 阈值：3/4 满（12 字节） */
#define DMA_FIFO_THRESHOLD_3QUARTERSFULL      ((uint32_t)DMA_SxFCR_FTH_1)
/** @brief FIFO 阈值：全满（16 字节） */
#define DMA_FIFO_THRESHOLD_FULL               ((uint32_t)DMA_SxFCR_FTH)
/**
  * @}
  */

/** @defgroup DMA_Memory_burst DMA 存储器突发传输
  * @brief    DMA 存储器侧 Burst 拍数定义（仅地址递增且 FIFO 使能时有效）
  * @{
  */
/** @brief 单次传输（无突发） */
#define DMA_MBURST_SINGLE             0x00000000U
/** @brief 4 拍递增突发 */
#define DMA_MBURST_INC4               ((uint32_t)DMA_SxCR_MBURST_0)
/** @brief 8 拍递增突发 */
#define DMA_MBURST_INC8               ((uint32_t)DMA_SxCR_MBURST_1)
/** @brief 16 拍递增突发 */
#define DMA_MBURST_INC16              ((uint32_t)DMA_SxCR_MBURST)
/**
  * @}
  */

/** @defgroup DMA_Peripheral_burst DMA 外设突发传输
  * @brief    DMA 外设侧 Burst 拍数定义（仅地址递增且 FIFO 使能时有效）
  * @{
  */
/** @brief 单次传输（无突发） */
#define DMA_PBURST_SINGLE             0x00000000U
/** @brief 4 拍递增突发 */
#define DMA_PBURST_INC4               ((uint32_t)DMA_SxCR_PBURST_0)
/** @brief 8 拍递增突发 */
#define DMA_PBURST_INC8               ((uint32_t)DMA_SxCR_PBURST_1)
/** @brief 16 拍递增突发 */
#define DMA_PBURST_INC16              ((uint32_t)DMA_SxCR_PBURST)
/**
  * @}
  */

/** @defgroup DMA_interrupt_enable_definitions DMA 中断使能定义
  * @brief    DMA 中断掩码定义
  * @{
  */
/** @brief 全传输完成中断 */
#define DMA_IT_TC                     ((uint32_t)DMA_SxCR_TCIE)
/** @brief 半传输完成中断 */
#define DMA_IT_HT                     ((uint32_t)DMA_SxCR_HTIE)
/** @brief 传输错误中断 */
#define DMA_IT_TE                     ((uint32_t)DMA_SxCR_TEIE)
/** @brief 直接模式错误中断 */
#define DMA_IT_DME                    ((uint32_t)DMA_SxCR_DMEIE)
/** @brief FIFO 错误中断（位于 FCR 寄存器） */
#define DMA_IT_FE                     0x00000080U
/**
  * @}
  */

/** @defgroup DMA_flag_definitions DMA 状态标志位定义
  * @brief    DMA 数据流状态标志位掩码（LISR/HISR 中 Stream0~3 与 Stream4~7 共用位偏移）
  * @{
  */
#define DMA_FLAG_FEIF0_4              0x00000001U
#define DMA_FLAG_DMEIF0_4             0x00000004U
#define DMA_FLAG_TEIF0_4              0x00000008U
#define DMA_FLAG_HTIF0_4              0x00000010U
#define DMA_FLAG_TCIF0_4              0x00000020U
#define DMA_FLAG_FEIF1_5              0x00000040U
#define DMA_FLAG_DMEIF1_5             0x00000100U
#define DMA_FLAG_TEIF1_5              0x00000200U
#define DMA_FLAG_HTIF1_5              0x00000400U
#define DMA_FLAG_TCIF1_5              0x00000800U
#define DMA_FLAG_FEIF2_6              0x00010000U
#define DMA_FLAG_DMEIF2_6             0x00040000U
#define DMA_FLAG_TEIF2_6              0x00080000U
#define DMA_FLAG_HTIF2_6              0x00100000U
#define DMA_FLAG_TCIF2_6              0x00200000U
#define DMA_FLAG_FEIF3_7              0x00400000U
#define DMA_FLAG_DMEIF3_7             0x01000000U
#define DMA_FLAG_TEIF3_7              0x02000000U
#define DMA_FLAG_HTIF3_7              0x04000000U
#define DMA_FLAG_TCIF3_7              0x08000000U
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/

/** @brief 复位 DMA 句柄状态为 HAL_DMA_STATE_RESET。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 无
  */
#define __HAL_DMA_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_DMA_STATE_RESET)

/**
  * @brief  获取当前 DMA 数据流 FIFO 的填充水位状态。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval FIFO 填充状态：
  *           - DMA_FIFOStatus_Less1QuarterFull：非空且低于 1/4 满
  *           - DMA_FIFOStatus_1QuarterFull：1/4 满及以上
  *           - DMA_FIFOStatus_HalfFull：1/2 满及以上
  *           - DMA_FIFOStatus_3QuartersFull：3/4 满及以上
  *           - DMA_FIFOStatus_Empty：FIFO 为空
  *           - DMA_FIFOStatus_Full：FIFO 已满
  */
#define __HAL_DMA_GET_FS(__HANDLE__)      (((__HANDLE__)->Instance->FCR & (DMA_SxFCR_FS)))

/**
  * @brief  使能指定的 DMA 数据流。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 无
  */
#define __HAL_DMA_ENABLE(__HANDLE__)      ((__HANDLE__)->Instance->CR |=  DMA_SxCR_EN)

/**
  * @brief  禁用指定的 DMA 数据流。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 无
  */
#define __HAL_DMA_DISABLE(__HANDLE__)     ((__HANDLE__)->Instance->CR &=  ~DMA_SxCR_EN)

/* 中断与标志位管理 */

/**
  * @brief  返回当前 DMA 数据流对应的全传输完成标志位掩码。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 对应的 TC 标志位掩码。
  */
#define __HAL_DMA_GET_TC_FLAG_INDEX(__HANDLE__) \
(((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream0))? DMA_FLAG_TCIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream0))? DMA_FLAG_TCIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream4))? DMA_FLAG_TCIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream4))? DMA_FLAG_TCIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream1))? DMA_FLAG_TCIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream1))? DMA_FLAG_TCIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream5))? DMA_FLAG_TCIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream5))? DMA_FLAG_TCIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream2))? DMA_FLAG_TCIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream2))? DMA_FLAG_TCIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream6))? DMA_FLAG_TCIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream6))? DMA_FLAG_TCIF2_6 :\
   DMA_FLAG_TCIF3_7)

/**
  * @brief  返回当前 DMA 数据流对应的半传输完成标志位掩码。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 对应的 HT 标志位掩码。
  */
#define __HAL_DMA_GET_HT_FLAG_INDEX(__HANDLE__)\
(((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream0))? DMA_FLAG_HTIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream0))? DMA_FLAG_HTIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream4))? DMA_FLAG_HTIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream4))? DMA_FLAG_HTIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream1))? DMA_FLAG_HTIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream1))? DMA_FLAG_HTIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream5))? DMA_FLAG_HTIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream5))? DMA_FLAG_HTIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream2))? DMA_FLAG_HTIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream2))? DMA_FLAG_HTIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream6))? DMA_FLAG_HTIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream6))? DMA_FLAG_HTIF2_6 :\
   DMA_FLAG_HTIF3_7)

/**
  * @brief  返回当前 DMA 数据流对应的传输错误标志位掩码。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 对应的 TE 标志位掩码。
  */
#define __HAL_DMA_GET_TE_FLAG_INDEX(__HANDLE__)\
(((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream0))? DMA_FLAG_TEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream0))? DMA_FLAG_TEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream4))? DMA_FLAG_TEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream4))? DMA_FLAG_TEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream1))? DMA_FLAG_TEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream1))? DMA_FLAG_TEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream5))? DMA_FLAG_TEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream5))? DMA_FLAG_TEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream2))? DMA_FLAG_TEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream2))? DMA_FLAG_TEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream6))? DMA_FLAG_TEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream6))? DMA_FLAG_TEIF2_6 :\
   DMA_FLAG_TEIF3_7)

/**
  * @brief  返回当前 DMA 数据流对应的 FIFO 错误标志位掩码。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 对应的 FE 标志位掩码。
  */
#define __HAL_DMA_GET_FE_FLAG_INDEX(__HANDLE__)\
(((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream0))? DMA_FLAG_FEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream0))? DMA_FLAG_FEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream4))? DMA_FLAG_FEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream4))? DMA_FLAG_FEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream1))? DMA_FLAG_FEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream1))? DMA_FLAG_FEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream5))? DMA_FLAG_FEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream5))? DMA_FLAG_FEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream2))? DMA_FLAG_FEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream2))? DMA_FLAG_FEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream6))? DMA_FLAG_FEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream6))? DMA_FLAG_FEIF2_6 :\
   DMA_FLAG_FEIF3_7)

/**
  * @brief  返回当前 DMA 数据流对应的直接模式错误标志位掩码。
  * @param  __HANDLE__ DMA 句柄指针。
  * @retval 对应的 DME 标志位掩码。
  */
#define __HAL_DMA_GET_DME_FLAG_INDEX(__HANDLE__)\
(((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream0))? DMA_FLAG_DMEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream0))? DMA_FLAG_DMEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream4))? DMA_FLAG_DMEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream4))? DMA_FLAG_DMEIF0_4 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream1))? DMA_FLAG_DMEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream1))? DMA_FLAG_DMEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream5))? DMA_FLAG_DMEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream5))? DMA_FLAG_DMEIF1_5 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream2))? DMA_FLAG_DMEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream2))? DMA_FLAG_DMEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA1_Stream6))? DMA_FLAG_DMEIF2_6 :\
 ((uint32_t)((__HANDLE__)->Instance) == ((uint32_t)DMA2_Stream6))? DMA_FLAG_DMEIF2_6 :\
   DMA_FLAG_DMEIF3_7)

/**
  * @brief  读取指定的 DMA 数据流挂起标志位。
  * @param  __HANDLE__ DMA 句柄指针。
  * @param  __FLAG__   待查询的标志位，可为以下值的组合：
  *            @arg DMA_FLAG_TCIFx：全传输完成标志
  *            @arg DMA_FLAG_HTIFx：半传输完成标志
  *            @arg DMA_FLAG_TEIFx：传输错误标志
  *            @arg DMA_FLAG_DMEIFx：直接模式错误标志
  *            @arg DMA_FLAG_FEIFx：FIFO 错误标志
  *         其中 x 为 0_4、1_5、2_6 或 3_7。
  * @retval 标志位状态（SET / 非零 或 RESET / 0）。
  */
#define __HAL_DMA_GET_FLAG(__HANDLE__, __FLAG__)\
(((uint32_t)((__HANDLE__)->Instance) > (uint32_t)DMA2_Stream3)? (DMA2->HISR & (__FLAG__)) :\
 ((uint32_t)((__HANDLE__)->Instance) > (uint32_t)DMA1_Stream7)? (DMA2->LISR & (__FLAG__)) :\
 ((uint32_t)((__HANDLE__)->Instance) > (uint32_t)DMA1_Stream3)? (DMA1->HISR & (__FLAG__)) : (DMA1->LISR & (__FLAG__)))

/**
  * @brief  清除指定的 DMA 数据流挂起标志位。
  * @param  __HANDLE__ DMA 句柄指针。
  * @param  __FLAG__   待清除的标志位，可为以下值的组合：
  *            @arg DMA_FLAG_TCIFx：全传输完成标志
  *            @arg DMA_FLAG_HTIFx：半传输完成标志
  *            @arg DMA_FLAG_TEIFx：传输错误标志
  *            @arg DMA_FLAG_DMEIFx：直接模式错误标志
  *            @arg DMA_FLAG_FEIFx：FIFO 错误标志
  *         其中 x 为 0_4、1_5、2_6 或 3_7。
  * @retval 无
  */
#define __HAL_DMA_CLEAR_FLAG(__HANDLE__, __FLAG__) \
(((uint32_t)((__HANDLE__)->Instance) > (uint32_t)DMA2_Stream3)? (DMA2->HIFCR = (__FLAG__)) :\
 ((uint32_t)((__HANDLE__)->Instance) > (uint32_t)DMA1_Stream7)? (DMA2->LIFCR = (__FLAG__)) :\
 ((uint32_t)((__HANDLE__)->Instance) > (uint32_t)DMA1_Stream3)? (DMA1->HIFCR = (__FLAG__)) : (DMA1->LIFCR = (__FLAG__)))

/**
  * @brief  使能指定的 DMA 数据流中断。
  * @param  __HANDLE__    DMA 句柄指针。
  * @param  __INTERRUPT__ 中断源掩码：
  *           @arg DMA_IT_TC：全传输完成中断
  *           @arg DMA_IT_HT：半传输完成中断
  *           @arg DMA_IT_TE：传输错误中断
  *           @arg DMA_IT_FE：FIFO 错误中断
  *           @arg DMA_IT_DME：直接模式错误中断
  * @retval 无
  */
#define __HAL_DMA_ENABLE_IT(__HANDLE__, __INTERRUPT__)   (((__INTERRUPT__) != DMA_IT_FE)? \
((__HANDLE__)->Instance->CR |= (__INTERRUPT__)) : ((__HANDLE__)->Instance->FCR |= (__INTERRUPT__)))

/**
  * @brief  禁用指定的 DMA 数据流中断。
  * @param  __HANDLE__    DMA 句柄指针。
  * @param  __INTERRUPT__ 中断源掩码：
  *            @arg DMA_IT_TC：全传输完成中断
  *            @arg DMA_IT_HT：半传输完成中断
  *            @arg DMA_IT_TE：传输错误中断
  *            @arg DMA_IT_FE：FIFO 错误中断
  *            @arg DMA_IT_DME：直接模式错误中断
  * @retval 无
  */
#define __HAL_DMA_DISABLE_IT(__HANDLE__, __INTERRUPT__)  (((__INTERRUPT__) != DMA_IT_FE)? \
((__HANDLE__)->Instance->CR &= ~(__INTERRUPT__)) : ((__HANDLE__)->Instance->FCR &= ~(__INTERRUPT__)))

/**
  * @brief  检查指定的 DMA 数据流中断是否已使能。
  * @param  __HANDLE__    DMA 句柄指针。
  * @param  __INTERRUPT__ 待检查的单个中断源：
  *            @arg DMA_IT_TC：全传输完成中断
  *            @arg DMA_IT_HT：半传输完成中断
  *            @arg DMA_IT_TE：传输错误中断
  *            @arg DMA_IT_FE：FIFO 错误中断
  *            @arg DMA_IT_DME：直接模式错误中断
  * @retval 对应中断使能位状态（非零表示已使能，0 表示已禁用）。
  */
#define __HAL_DMA_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)  (((__INTERRUPT__) != DMA_IT_FE)? \
                                                        ((__HANDLE__)->Instance->CR & (__INTERRUPT__)) : \
                                                        ((__HANDLE__)->Instance->FCR & (__INTERRUPT__)))

/**
  * @brief  设置 DMA 数据流本次待传输的数据项计数（NDTR）。
  * @param  __HANDLE__  DMA 句柄指针。
  * @param  __COUNTER__ 待传输的数据项个数（取值范围 0~65535）。
  *          数据项单位仅取决于外设侧的数据宽度。
  *
  * @note   若外设数据宽度为字节（Byte）：计数等于总字节数。
  *
  * @note   若外设数据宽度为半字（Half-Word）：计数等于总字节数 / 2。
  *
  * @note   若外设数据宽度为字（Word）：计数等于总字节数 / 4。
  *
  * @retval 写入后的 NDTR 值。
  */
#define __HAL_DMA_SET_COUNTER(__HANDLE__, __COUNTER__) ((__HANDLE__)->Instance->NDTR = (uint16_t)(__COUNTER__))

/**
  * @brief  读取当前 DMAy Streamx 传输中剩余待搬运的数据项个数（NDTR）。
  * @param  __HANDLE__ DMA 句柄指针。
  *
  * @retval 当前剩余的数据项个数。
  */
#define __HAL_DMA_GET_COUNTER(__HANDLE__) ((__HANDLE__)->Instance->NDTR)


/* 包含 DMA HAL 扩展模块（双缓冲等特性） */
#include "stm32f4xx_hal_dma_ex.h"

/* 导出函数 -------------------------------------------------------------------*/

/** @defgroup DMA_Exported_Functions DMA 导出函数
  * @brief    DMA 导出函数声明
  * @{
  */

/** @defgroup DMA_Exported_Functions_Group1 初始化与反初始化函数
  * @brief   初始化与反初始化函数
  * @{
  */
HAL_StatusTypeDef HAL_DMA_Init(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_DeInit(DMA_HandleTypeDef *hdma);
/**
  * @}
  */

/** @defgroup DMA_Exported_Functions_Group2 I/O 操作函数
  * @brief   DMA 传输启动、中止、轮询、中断处理与回调注册函数
  * @{
  */
HAL_StatusTypeDef HAL_DMA_Start (DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMA_Start_IT(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMA_Abort(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_Abort_IT(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_PollForTransfer(DMA_HandleTypeDef *hdma, HAL_DMA_LevelCompleteTypeDef CompleteLevel, uint32_t Timeout);
void              HAL_DMA_IRQHandler(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_CleanCallbacks(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_RegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID, void (* pCallback)(DMA_HandleTypeDef *_hdma));
HAL_StatusTypeDef HAL_DMA_UnRegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID);

/**
  * @}
  */

/** @defgroup DMA_Exported_Functions_Group3 外设状态函数
  * @brief    查询 DMA 状态与错误码
  * @{
  */
HAL_DMA_StateTypeDef HAL_DMA_GetState(DMA_HandleTypeDef *hdma);
uint32_t             HAL_DMA_GetError(DMA_HandleTypeDef *hdma);
/**
  * @}
  */
/**
  * @}
  */
/* 私有常量 -------------------------------------------------------------------*/
/** @defgroup DMA_Private_Constants DMA 私有常量
  * @brief    DMA 私有定义与常量
  * @{
  */
/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/
/** @defgroup DMA_Private_Macros DMA 私有宏
  * @brief    DMA 参数断言检查私有宏
  * @{
  */
#if defined (DMA_SxCR_CHSEL_3)
#define IS_DMA_CHANNEL(CHANNEL) (((CHANNEL) == DMA_CHANNEL_0) || \
                                 ((CHANNEL) == DMA_CHANNEL_1) || \
                                 ((CHANNEL) == DMA_CHANNEL_2) || \
                                 ((CHANNEL) == DMA_CHANNEL_3) || \
                                 ((CHANNEL) == DMA_CHANNEL_4) || \
                                 ((CHANNEL) == DMA_CHANNEL_5) || \
                                 ((CHANNEL) == DMA_CHANNEL_6) || \
                                 ((CHANNEL) == DMA_CHANNEL_7) || \
                                 ((CHANNEL) == DMA_CHANNEL_8) || \
                                 ((CHANNEL) == DMA_CHANNEL_9) || \
                                 ((CHANNEL) == DMA_CHANNEL_10)|| \
                                 ((CHANNEL) == DMA_CHANNEL_11)|| \
                                 ((CHANNEL) == DMA_CHANNEL_12)|| \
                                 ((CHANNEL) == DMA_CHANNEL_13)|| \
                                 ((CHANNEL) == DMA_CHANNEL_14)|| \
                                 ((CHANNEL) == DMA_CHANNEL_15))
#else
#define IS_DMA_CHANNEL(CHANNEL) (((CHANNEL) == DMA_CHANNEL_0) || \
                                 ((CHANNEL) == DMA_CHANNEL_1) || \
                                 ((CHANNEL) == DMA_CHANNEL_2) || \
                                 ((CHANNEL) == DMA_CHANNEL_3) || \
                                 ((CHANNEL) == DMA_CHANNEL_4) || \
                                 ((CHANNEL) == DMA_CHANNEL_5) || \
                                 ((CHANNEL) == DMA_CHANNEL_6) || \
                                 ((CHANNEL) == DMA_CHANNEL_7))
#endif /* DMA_SxCR_CHSEL_3 */

#define IS_DMA_DIRECTION(DIRECTION) (((DIRECTION) == DMA_PERIPH_TO_MEMORY ) || \
                                     ((DIRECTION) == DMA_MEMORY_TO_PERIPH)  || \
                                     ((DIRECTION) == DMA_MEMORY_TO_MEMORY))

#define IS_DMA_BUFFER_SIZE(SIZE) (((SIZE) >= 0x01U) && ((SIZE) < 0x10000U))

#define IS_DMA_PERIPHERAL_INC_STATE(STATE) (((STATE) == DMA_PINC_ENABLE) || \
                                            ((STATE) == DMA_PINC_DISABLE))

#define IS_DMA_MEMORY_INC_STATE(STATE) (((STATE) == DMA_MINC_ENABLE)  || \
                                        ((STATE) == DMA_MINC_DISABLE))

#define IS_DMA_PERIPHERAL_DATA_SIZE(SIZE) (((SIZE) == DMA_PDATAALIGN_BYTE)     || \
                                           ((SIZE) == DMA_PDATAALIGN_HALFWORD) || \
                                           ((SIZE) == DMA_PDATAALIGN_WORD))

#define IS_DMA_MEMORY_DATA_SIZE(SIZE) (((SIZE) == DMA_MDATAALIGN_BYTE)     || \
                                       ((SIZE) == DMA_MDATAALIGN_HALFWORD) || \
                                       ((SIZE) == DMA_MDATAALIGN_WORD ))

#define IS_DMA_MODE(MODE) (((MODE) == DMA_NORMAL )  || \
                           ((MODE) == DMA_CIRCULAR) || \
                           ((MODE) == DMA_PFCTRL))

#define IS_DMA_PRIORITY(PRIORITY) (((PRIORITY) == DMA_PRIORITY_LOW )   || \
                                   ((PRIORITY) == DMA_PRIORITY_MEDIUM) || \
                                   ((PRIORITY) == DMA_PRIORITY_HIGH)   || \
                                   ((PRIORITY) == DMA_PRIORITY_VERY_HIGH))

#define IS_DMA_FIFO_MODE_STATE(STATE) (((STATE) == DMA_FIFOMODE_DISABLE ) || \
                                       ((STATE) == DMA_FIFOMODE_ENABLE))

#define IS_DMA_FIFO_THRESHOLD(THRESHOLD) (((THRESHOLD) == DMA_FIFO_THRESHOLD_1QUARTERFULL ) || \
                                          ((THRESHOLD) == DMA_FIFO_THRESHOLD_HALFFULL)      || \
                                          ((THRESHOLD) == DMA_FIFO_THRESHOLD_3QUARTERSFULL) || \
                                          ((THRESHOLD) == DMA_FIFO_THRESHOLD_FULL))

#define IS_DMA_MEMORY_BURST(BURST) (((BURST) == DMA_MBURST_SINGLE) || \
                                    ((BURST) == DMA_MBURST_INC4)   || \
                                    ((BURST) == DMA_MBURST_INC8)   || \
                                    ((BURST) == DMA_MBURST_INC16))

#define IS_DMA_PERIPHERAL_BURST(BURST) (((BURST) == DMA_PBURST_SINGLE) || \
                                        ((BURST) == DMA_PBURST_INC4)   || \
                                        ((BURST) == DMA_PBURST_INC8)   || \
                                        ((BURST) == DMA_PBURST_INC16))
/**
  * @}
  */

/* 私有函数 -------------------------------------------------------------------*/
/** @defgroup DMA_Private_Functions DMA 私有函数
  * @brief    DMA 私有函数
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

#endif /* __STM32F4xx_HAL_DMA_H */
