/**
  ******************************************************************************
  * @file    stm32f4xx_hal_spi.h
  * @author  MCD Application Team
  * @brief   SPI HAL 模块头文件。
  * @note    【STM32F407 时钟域与实战避坑】
  *          - SPI1 挂载于 APB2 总线（最高 84MHz），2 分频时 SCK 最高 42MHz；
  *          - SPI2 / SPI3 挂载于 APB1 总线（最高 42MHz），2 分频时 SCK 最高 21MHz；
  *          - 全双工主机模式下 SCK 时钟由发送数据驱动（只接收时仍须发送哑字节产生时钟）；
  *          - 推荐将片选 NSS 设为软件管理（SPI_NSS_SOFT）并用普通 GPIO 控制，避免多字节
  *            事务中硬件 NSS 自动拉高或误触发 MODF（模式错误）。
  *          - 使用 DMA 时，F407 的 DMA 控制器无法访问 CCMRAM，缓冲区必须位于主 SRAM。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * 保留所有权利。
  *
  * 本软件根据可在该软件组件根目录下的 LICENSE 文件中找到的条款获得许可。
  * 如果本软件未随附 LICENSE 文件，则按“原样 (AS-IS)”提供。
  *
  ******************************************************************************
  */

/* 防止递归包含的宏定义 ------------------------------------------------------*/
#ifndef STM32F4xx_HAL_SPI_H
#define STM32F4xx_HAL_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含的头文件 --------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup SPI
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/
/** @defgroup SPI_Exported_Types SPI 导出类型
  * @{
  */

/**
  * @brief  SPI 配置结构体定义
  */
typedef struct
{
  uint32_t Mode;                /*!< 指定 SPI 工作模式（主机或从机）。
                                     该参数可以是 @ref SPI_Mode 的取值之一 */

  uint32_t Direction;           /*!< 指定 SPI 双向/单向传输方向模式。
                                     该参数可以是 @ref SPI_Direction 的取值之一 */

  uint32_t DataSize;            /*!< 指定 SPI 单帧数据位宽（8 位或 16 位）。
                                     该参数可以是 @ref SPI_Data_Size 的取值之一 */

  uint32_t CLKPolarity;         /*!< 指定串行时钟（SCK）空闲状态电平（CPOL）。
                                     该参数可以是 @ref SPI_Clock_Polarity 的取值之一 */

  uint32_t CLKPhase;            /*!< 指定数据位采样的时钟有效边沿（CPHA）。
                                     该参数可以是 @ref SPI_Clock_Phase 的取值之一 */

  uint32_t NSS;                 /*!< 指定 NSS 片选信号由硬件（NSS 引脚）管理，还是由软件通过 SSI 位管理。
                                     该参数可以是 @ref SPI_Slave_Select_management 的取值之一
                                     @note 主机模式下通常建议使用 SPI_NSS_SOFT 并配合普通 GPIO 手动控片选。 */

  uint32_t BaudRatePrescaler;   /*!< 指定用于配置收发 SCK 时钟的波特率预分频系数。
                                     该参数可以是 @ref SPI_BaudRate_Prescaler 的取值之一
                                     @note 通信时钟由主机产生，从机无需配置预分频。
                                           F407 下 SPI1 挂载 APB2（84MHz，最高 42MHz SCK）；
                                           SPI2/SPI3 挂载 APB1（42MHz，最高 21MHz SCK）。 */

  uint32_t FirstBit;            /*!< 指定数据传输从 MSB（高位）还是 LSB（低位）开始。
                                     该参数可以是 @ref SPI_MSB_LSB_transmission 的取值之一 */

  uint32_t TIMode;              /*!< 指定是否使能 TI 同步串行模式。
                                     该参数可以是 @ref SPI_TI_mode 的取值之一 */

  uint32_t CRCCalculation;      /*!< 指定是否使能硬件 CRC 校验计算。
                                     该参数可以是 @ref SPI_CRC_Calculation 的取值之一 */

  uint32_t CRCPolynomial;       /*!< 指定用于 CRC 计算的多项式。
                                     该参数必须为奇数，取值范围 Min_Data = 1 至 Max_Data = 65535 */
} SPI_InitTypeDef;

/**
  * @brief  HAL SPI 状态结构体定义
  */
typedef enum
{
  HAL_SPI_STATE_RESET      = 0x00U,    /*!< 外设尚未初始化                         */
  HAL_SPI_STATE_READY      = 0x01U,    /*!< 外设已初始化并就绪可用                 */
  HAL_SPI_STATE_BUSY       = 0x02U,    /*!< 内部处理正在进行中                     */
  HAL_SPI_STATE_BUSY_TX    = 0x03U,    /*!< 数据发送处理正在进行中                 */
  HAL_SPI_STATE_BUSY_RX    = 0x04U,    /*!< 数据接收处理正在进行中                 */
  HAL_SPI_STATE_BUSY_TX_RX = 0x05U,    /*!< 数据发送和接收处理均在进行中           */
  HAL_SPI_STATE_ERROR      = 0x06U,    /*!< SPI 错误状态                           */
  HAL_SPI_STATE_ABORT      = 0x07U     /*!< SPI 中止操作正在进行中                 */
} HAL_SPI_StateTypeDef;

/**
  * @brief  SPI 句柄结构体定义
  */
typedef struct __SPI_HandleTypeDef
{
  SPI_TypeDef                *Instance;      /*!< SPI 寄存器基地址                       */

  SPI_InitTypeDef            Init;           /*!< SPI 通信参数                           */

  const uint8_t              *pTxBuffPtr;    /*!< 指向 SPI 发送数据缓冲区的指针
                                                  @warning 使用 DMA 时缓冲区不可位于 CCMRAM */

  uint16_t                   TxXferSize;     /*!< SPI 发送传输大小                       */

  __IO uint16_t              TxXferCount;    /*!< SPI 发送传输计数器                     */

  uint8_t                    *pRxBuffPtr;    /*!< 指向 SPI 接收数据缓冲区的指针
                                                  @warning 使用 DMA 时缓冲区不可位于 CCMRAM */

  uint16_t                   RxXferSize;     /*!< SPI 接收传输大小                       */

  __IO uint16_t              RxXferCount;    /*!< SPI 接收传输计数器                     */

  void (*RxISR)(struct __SPI_HandleTypeDef *hspi);   /*!< 接收中断服务函数指针           */

  void (*TxISR)(struct __SPI_HandleTypeDef *hspi);   /*!< 发送中断服务函数指针           */

  DMA_HandleTypeDef          *hdmatx;        /*!< SPI 发送 DMA 句柄参数                  */

  DMA_HandleTypeDef          *hdmarx;        /*!< SPI 接收 DMA 句柄参数                  */

  HAL_LockTypeDef            Lock;           /*!< 锁对象                                 */

  __IO HAL_SPI_StateTypeDef  State;          /*!< SPI 通信状态                           */

  __IO uint32_t              ErrorCode;      /*!< SPI 错误代码                           */

#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
  void (* TxCpltCallback)(struct __SPI_HandleTypeDef *hspi);             /*!< SPI 发送完成回调函数               */
  void (* RxCpltCallback)(struct __SPI_HandleTypeDef *hspi);             /*!< SPI 接收完成回调函数               */
  void (* TxRxCpltCallback)(struct __SPI_HandleTypeDef *hspi);           /*!< SPI 收发完成回调函数               */
  void (* TxHalfCpltCallback)(struct __SPI_HandleTypeDef *hspi);         /*!< SPI 发送过半完成回调函数           */
  void (* RxHalfCpltCallback)(struct __SPI_HandleTypeDef *hspi);         /*!< SPI 接收过半完成回调函数           */
  void (* TxRxHalfCpltCallback)(struct __SPI_HandleTypeDef *hspi);       /*!< SPI 收发过半完成回调函数           */
  void (* ErrorCallback)(struct __SPI_HandleTypeDef *hspi);              /*!< SPI 错误回调函数                   */
  void (* AbortCpltCallback)(struct __SPI_HandleTypeDef *hspi);          /*!< SPI 中止完成回调函数               */
  void (* MspInitCallback)(struct __SPI_HandleTypeDef *hspi);            /*!< SPI Msp 初始化回调函数             */
  void (* MspDeInitCallback)(struct __SPI_HandleTypeDef *hspi);          /*!< SPI Msp 反初始化回调函数           */

#endif  /* USE_HAL_SPI_REGISTER_CALLBACKS */
} SPI_HandleTypeDef;

#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
/**
  * @brief  HAL SPI 回调函数 ID 枚举定义
  */
typedef enum
{
  HAL_SPI_TX_COMPLETE_CB_ID             = 0x00U,    /*!< SPI 发送完成回调函数 ID              */
  HAL_SPI_RX_COMPLETE_CB_ID             = 0x01U,    /*!< SPI 接收完成回调函数 ID              */
  HAL_SPI_TX_RX_COMPLETE_CB_ID          = 0x02U,    /*!< SPI 收发完成回调函数 ID              */
  HAL_SPI_TX_HALF_COMPLETE_CB_ID        = 0x03U,    /*!< SPI 发送过半完成回调函数 ID          */
  HAL_SPI_RX_HALF_COMPLETE_CB_ID        = 0x04U,    /*!< SPI 接收过半完成回调函数 ID          */
  HAL_SPI_TX_RX_HALF_COMPLETE_CB_ID     = 0x05U,    /*!< SPI 收发过半完成回调函数 ID          */
  HAL_SPI_ERROR_CB_ID                   = 0x06U,    /*!< SPI 错误回调函数 ID                  */
  HAL_SPI_ABORT_CB_ID                   = 0x07U,    /*!< SPI 中止回调函数 ID                  */
  HAL_SPI_MSPINIT_CB_ID                 = 0x08U,    /*!< SPI Msp 初始化回调函数 ID            */
  HAL_SPI_MSPDEINIT_CB_ID               = 0x09U     /*!< SPI Msp 反初始化回调函数 ID          */

} HAL_SPI_CallbackIDTypeDef;

/**
  * @brief  HAL SPI 回调函数指针定义
  */
typedef  void (*pSPI_CallbackTypeDef)(SPI_HandleTypeDef *hspi); /*!< 指向 SPI 回调函数的指针 */

#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/
/** @defgroup SPI_Exported_Constants SPI 导出常量
  * @{
  */

/** @defgroup SPI_Error_Code SPI 错误代码
  * @{
  */
/** @brief 无错误 */
#define HAL_SPI_ERROR_NONE              (0x00000000U)
/** @brief 模式错误（MODF，通常由硬件 NSS 被意外拉低引起） */
#define HAL_SPI_ERROR_MODF              (0x00000001U)
/** @brief CRC 校验错误 */
#define HAL_SPI_ERROR_CRC               (0x00000002U)
/** @brief 过载错误（OVR，接收数据未被及时读取） */
#define HAL_SPI_ERROR_OVR               (0x00000004U)
/** @brief TI 模式帧格式错误（FRE） */
#define HAL_SPI_ERROR_FRE               (0x00000008U)
/** @brief DMA 传输错误 */
#define HAL_SPI_ERROR_DMA               (0x00000010U)
/** @brief 等待 RXNE/TXE/BSY 标志超时或状态异常 */
#define HAL_SPI_ERROR_FLAG              (0x00000020U)
/** @brief SPI 中止流程中发生错误 */
#define HAL_SPI_ERROR_ABORT             (0x00000040U)
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
/** @brief 无效回调错误 */
#define HAL_SPI_ERROR_INVALID_CALLBACK  (0x00000080U)
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @defgroup SPI_Mode SPI 工作模式
  * @{
  */
/** @brief 从机模式 */
#define SPI_MODE_SLAVE                  (0x00000000U)
/** @brief 主机模式（内部置位 MSTR 与 SSI 位以防止 MODF 误触发） */
#define SPI_MODE_MASTER                 (SPI_CR1_MSTR | SPI_CR1_SSI)
/**
  * @}
  */

/** @defgroup SPI_Direction SPI 方向模式
  * @{
  */
/** @brief 双线全双工模式（MOSI + MISO 同时收发，最常用） */
#define SPI_DIRECTION_2LINES            (0x00000000U)
/** @brief 双线只接收模式 */
#define SPI_DIRECTION_2LINES_RXONLY     SPI_CR1_RXONLY
/** @brief 单线双向半双工模式 */
#define SPI_DIRECTION_1LINE             SPI_CR1_BIDIMODE
/**
  * @}
  */

/** @defgroup SPI_Data_Size SPI 数据位宽
  * @{
  */
/** @brief 8 位数据帧 */
#define SPI_DATASIZE_8BIT               (0x00000000U)
/** @brief 16 位数据帧 */
#define SPI_DATASIZE_16BIT              SPI_CR1_DFF
/**
  * @}
  */

/** @defgroup SPI_Clock_Polarity SPI 时钟极性（CPOL）
  * @{
  */
/** @brief SCK 空闲状态保持低电平（CPOL = 0） */
#define SPI_POLARITY_LOW                (0x00000000U)
/** @brief SCK 空闲状态保持高电平（CPOL = 1） */
#define SPI_POLARITY_HIGH               SPI_CR1_CPOL
/**
  * @}
  */

/** @defgroup SPI_Clock_Phase SPI 时钟相位（CPHA）
  * @{
  */
/** @brief 第 1 个时钟边沿采样数据（CPHA = 0） */
#define SPI_PHASE_1EDGE                 (0x00000000U)
/** @brief 第 2 个时钟边沿采样数据（CPHA = 1） */
#define SPI_PHASE_2EDGE                 SPI_CR1_CPHA
/**
  * @}
  */

/** @defgroup SPI_Slave_Select_management SPI 从机片选（NSS）管理
  * @{
  */
/**
  * @brief 软件片选管理（推荐：主机模式下用普通 GPIO 手动拉低/拉高 CS 引脚）
  * @note  可避免硬件 NSS 误触发 MODF 或多字节传输途中自动释放片选。
  */
#define SPI_NSS_SOFT                    SPI_CR1_SSM
/** @brief 硬件片选输入（多主机仲裁或从机硬件片选场景） */
#define SPI_NSS_HARD_INPUT              (0x00000000U)
/** @brief 硬件片选输出（单主机且仅一个从机时可选，使能 SSOE） */
#define SPI_NSS_HARD_OUTPUT             (SPI_CR2_SSOE << 16U)
/**
  * @}
  */

/** @defgroup SPI_BaudRate_Prescaler SPI 波特率预分频器
  * @note  F407 时钟参考：SPI1(APB2)=84MHz，SPI2/SPI3(APB1)=42MHz。
  * @{
  */
/** @brief 2 分频（SPI1 最高 42MHz，SPI2/SPI3 最高 21MHz） */
#define SPI_BAUDRATEPRESCALER_2         (0x00000000U)
/** @brief 4 分频（SPI1 21MHz，SPI2/SPI3 10.5MHz） */
#define SPI_BAUDRATEPRESCALER_4         (SPI_CR1_BR_0)
/** @brief 8 分频（SPI1 10.5MHz，SPI2/SPI3 5.25MHz） */
#define SPI_BAUDRATEPRESCALER_8         (SPI_CR1_BR_1)
/** @brief 16 分频（SPI1 5.25MHz，SPI2/SPI3 2.625MHz） */
#define SPI_BAUDRATEPRESCALER_16        (SPI_CR1_BR_1 | SPI_CR1_BR_0)
/** @brief 32 分频（SPI1 2.625MHz，SPI2/SPI3 1.3125MHz） */
#define SPI_BAUDRATEPRESCALER_32        (SPI_CR1_BR_2)
/** @brief 64 分频（SPI1 1.3125MHz，SPI2/SPI3 656.25kHz） */
#define SPI_BAUDRATEPRESCALER_64        (SPI_CR1_BR_2 | SPI_CR1_BR_0)
/** @brief 128 分频（SPI1 656.25kHz，SPI2/SPI3 328.125kHz） */
#define SPI_BAUDRATEPRESCALER_128       (SPI_CR1_BR_2 | SPI_CR1_BR_1)
/** @brief 256 分频（SPI1 328.125kHz，SPI2/SPI3 164.0625kHz） */
#define SPI_BAUDRATEPRESCALER_256       (SPI_CR1_BR_2 | SPI_CR1_BR_1 | SPI_CR1_BR_0)
/**
  * @}
  */

/** @defgroup SPI_MSB_LSB_transmission SPI 字节序（MSB/LSB 优先）
  * @{
  */
/** @brief 高位（MSB）先行发送 */
#define SPI_FIRSTBIT_MSB                (0x00000000U)
/** @brief 低位（LSB）先行发送 */
#define SPI_FIRSTBIT_LSB                SPI_CR1_LSBFIRST
/**
  * @}
  */

/** @defgroup SPI_TI_mode SPI TI 帧模式
  * @{
  */
/** @brief 禁用 TI 模式（标准 Motorola SPI 格式） */
#define SPI_TIMODE_DISABLE              (0x00000000U)
/** @brief 使能 TI 同步串行帧模式 */
#define SPI_TIMODE_ENABLE               SPI_CR2_FRF
/**
  * @}
  */

/** @defgroup SPI_CRC_Calculation SPI CRC 校验计算
  * @{
  */
/** @brief 禁用硬件 CRC 计算 */
#define SPI_CRCCALCULATION_DISABLE      (0x00000000U)
/** @brief 使能硬件 CRC 计算 */
#define SPI_CRCCALCULATION_ENABLE       SPI_CR1_CRCEN
/**
  * @}
  */

/** @defgroup SPI_Interrupt_definition SPI 中断定义
  * @{
  */
/** @brief 发送缓冲区空中断使能 */
#define SPI_IT_TXE                      SPI_CR2_TXEIE
/** @brief 接收缓冲区非空中断使能 */
#define SPI_IT_RXNE                     SPI_CR2_RXNEIE
/** @brief 错误中断使能 */
#define SPI_IT_ERR                      SPI_CR2_ERRIE
/**
  * @}
  */

/** @defgroup SPI_Flags_definition SPI 标志位定义
  * @{
  */
/** @brief SPI 状态标志：接收缓冲区非空 */
#define SPI_FLAG_RXNE                   SPI_SR_RXNE
/** @brief SPI 状态标志：发送缓冲区空 */
#define SPI_FLAG_TXE                    SPI_SR_TXE
/** @brief SPI 状态标志：忙标志 */
#define SPI_FLAG_BSY                    SPI_SR_BSY
/** @brief SPI 错误标志：CRC 校验错误 */
#define SPI_FLAG_CRCERR                 SPI_SR_CRCERR
/** @brief SPI 错误标志：模式错误（MODF） */
#define SPI_FLAG_MODF                   SPI_SR_MODF
/** @brief SPI 错误标志：过载错误（OVR） */
#define SPI_FLAG_OVR                    SPI_SR_OVR
/** @brief SPI 错误标志：TI 模式帧格式错误（FRE） */
#define SPI_FLAG_FRE                    SPI_SR_FRE
/** @brief SPI 所有状态与错误标志位组合掩码 */
#define SPI_FLAG_MASK                   (SPI_SR_RXNE | SPI_SR_TXE | SPI_SR_BSY | SPI_SR_CRCERR\
                                         | SPI_SR_MODF | SPI_SR_OVR | SPI_SR_FRE)
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/** @defgroup SPI_Exported_Macros SPI 导出宏
  * @{
  */

/** @brief  复位 SPI 句柄状态。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
#define __HAL_SPI_RESET_HANDLE_STATE(__HANDLE__)      \
  do{                                                 \
    (__HANDLE__)->State = HAL_SPI_STATE_RESET;        \
    (__HANDLE__)->MspInitCallback = NULL;             \
    (__HANDLE__)->MspDeInitCallback = NULL;           \
  } while(0)
#else
#define __HAL_SPI_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_SPI_STATE_RESET)
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */

/** @brief  使能指定的 SPI 中断。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @param  __INTERRUPT__ 指定要使能的中断源。
  *         该参数可以是以下取值之一：
  *            @arg SPI_IT_TXE:  发送缓冲区空中断使能
  *            @arg SPI_IT_RXNE: 接收缓冲区非空中断使能
  *            @arg SPI_IT_ERR:  错误中断使能
  * @retval 无
  */
#define __HAL_SPI_ENABLE_IT(__HANDLE__, __INTERRUPT__)   SET_BIT((__HANDLE__)->Instance->CR2, (__INTERRUPT__))

/** @brief  禁用指定的 SPI 中断。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @param  __INTERRUPT__ 指定要禁用的中断源。
  *         该参数可以是以下取值之一：
  *            @arg SPI_IT_TXE:  发送缓冲区空中断使能
  *            @arg SPI_IT_RXNE: 接收缓冲区非空中断使能
  *            @arg SPI_IT_ERR:  错误中断使能
  * @retval 无
  */
#define __HAL_SPI_DISABLE_IT(__HANDLE__, __INTERRUPT__)  CLEAR_BIT((__HANDLE__)->Instance->CR2, (__INTERRUPT__))

/** @brief  检查指定的 SPI 中断源是否已使能。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @param  __INTERRUPT__ 指定要检查的 SPI 中断源。
  *          该参数可以是以下取值之一：
  *            @arg SPI_IT_TXE:  发送缓冲区空中断使能
  *            @arg SPI_IT_RXNE: 接收缓冲区非空中断使能
  *            @arg SPI_IT_ERR:  错误中断使能
  * @retval __INTERRUPT__ 的状态（SET 或 RESET）。
  */
#define __HAL_SPI_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) ((((__HANDLE__)->Instance->CR2\
                                                              & (__INTERRUPT__)) == (__INTERRUPT__)) ? SET : RESET)

/** @brief  检查指定的 SPI 标志位是否置位。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @param  __FLAG__ 指定要检查的标志位。
  *         该参数可以是以下取值之一：
  *            @arg SPI_FLAG_RXNE:   接收缓冲区非空标志位
  *            @arg SPI_FLAG_TXE:    发送缓冲区空标志位
  *            @arg SPI_FLAG_CRCERR: CRC 错误标志位
  *            @arg SPI_FLAG_MODF:   模式错误标志位
  *            @arg SPI_FLAG_OVR:    过载错误标志位
  *            @arg SPI_FLAG_BSY:    忙标志位
  *            @arg SPI_FLAG_FRE:    帧格式错误标志位
  * @retval __FLAG__ 的新状态（TRUE 或 FALSE）。
  */
#define __HAL_SPI_GET_FLAG(__HANDLE__, __FLAG__) ((((__HANDLE__)->Instance->SR) & (__FLAG__)) == (__FLAG__))

/** @brief  清除 SPI CRCERR 挂起标志位。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define __HAL_SPI_CLEAR_CRCERRFLAG(__HANDLE__) ((__HANDLE__)->Instance->SR = (uint16_t)(~SPI_FLAG_CRCERR))

/** @brief  清除 SPI MODF 挂起标志位。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define __HAL_SPI_CLEAR_MODFFLAG(__HANDLE__)             \
  do{                                                    \
    __IO uint32_t tmpreg_modf = 0x00U;                   \
    tmpreg_modf = (__HANDLE__)->Instance->SR;            \
    CLEAR_BIT((__HANDLE__)->Instance->CR1, SPI_CR1_SPE); \
    UNUSED(tmpreg_modf);                                 \
  } while(0U)

/** @brief  清除 SPI OVR 挂起标志位。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define __HAL_SPI_CLEAR_OVRFLAG(__HANDLE__)        \
  do{                                              \
    __IO uint32_t tmpreg_ovr = 0x00U;              \
    tmpreg_ovr = (__HANDLE__)->Instance->DR;       \
    tmpreg_ovr = (__HANDLE__)->Instance->SR;       \
    UNUSED(tmpreg_ovr);                            \
  } while(0U)

/** @brief  清除 SPI FRE 挂起标志位。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define __HAL_SPI_CLEAR_FREFLAG(__HANDLE__)        \
  do{                                              \
    __IO uint32_t tmpreg_fre = 0x00U;              \
    tmpreg_fre = (__HANDLE__)->Instance->SR;       \
    UNUSED(tmpreg_fre);                            \
  } while(0U)

/** @brief  使能 SPI 外设。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define __HAL_SPI_ENABLE(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CR1, SPI_CR1_SPE)

/** @brief  禁用 SPI 外设。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define __HAL_SPI_DISABLE(__HANDLE__) CLEAR_BIT((__HANDLE__)->Instance->CR1, SPI_CR1_SPE)

/**
  * @}
  */

/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup SPI_Private_Macros SPI 私有宏
  * @{
  */

/** @brief  设置 SPI 单线模式为仅发送。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define SPI_1LINE_TX(__HANDLE__)  SET_BIT((__HANDLE__)->Instance->CR1, SPI_CR1_BIDIOE)

/** @brief  设置 SPI 单线模式为仅接收。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define SPI_1LINE_RX(__HANDLE__)  CLEAR_BIT((__HANDLE__)->Instance->CR1, SPI_CR1_BIDIOE)

/** @brief  复位 SPI 的 CRC 计算。
  * @param  __HANDLE__ 指定 SPI 句柄。
  *         该参数可为 SPIx（x 为 1、2 或 3），用于选择 SPI 外设。
  * @retval 无
  */
#define SPI_RESET_CRC(__HANDLE__)                           \
  do{                                                       \
    CLEAR_BIT((__HANDLE__)->Instance->CR1, SPI_CR1_CRCEN);  \
    SET_BIT((__HANDLE__)->Instance->CR1, SPI_CR1_CRCEN);    \
  } while(0U)

/** @brief  根据 SR 寄存器副本检查指定 SPI 标志位是否置位。
  * @param  __SR__  SPI SR 寄存器的值副本。
  * @param  __FLAG__ 指定要检查的标志位。
  *         该参数可以是以下取值之一：
  *            @arg SPI_FLAG_RXNE:   接收缓冲区非空标志位
  *            @arg SPI_FLAG_TXE:    发送缓冲区空标志位
  *            @arg SPI_FLAG_CRCERR: CRC 错误标志位
  *            @arg SPI_FLAG_MODF:   模式错误标志位
  *            @arg SPI_FLAG_OVR:    过载错误标志位
  *            @arg SPI_FLAG_BSY:    忙标志位
  *            @arg SPI_FLAG_FRE:    帧格式错误标志位
  * @retval SET 或 RESET。
  */
#define SPI_CHECK_FLAG(__SR__, __FLAG__) ((((__SR__) & ((__FLAG__) & SPI_FLAG_MASK)) == \
                                           ((__FLAG__) & SPI_FLAG_MASK)) ? SET : RESET)

/** @brief  根据 CR2 寄存器副本检查指定 SPI 中断源是否使能。
  * @param  __CR2__  SPI CR2 寄存器的值副本。
  * @param  __INTERRUPT__ 指定要检查的 SPI 中断源。
  *         该参数可以是以下取值之一：
  *            @arg SPI_IT_TXE:  发送缓冲区空中断使能
  *            @arg SPI_IT_RXNE: 接收缓冲区非空中断使能
  *            @arg SPI_IT_ERR:  错误中断使能
  * @retval SET 或 RESET。
  */
#define SPI_CHECK_IT_SOURCE(__CR2__, __INTERRUPT__) ((((__CR2__) & (__INTERRUPT__)) == \
                                                      (__INTERRUPT__)) ? SET : RESET)

/** @brief  检查 SPI 模式参数是否在允许范围内。
  * @param  __MODE__ 指定 SPI 工作模式。
  *         该参数可以是 @ref SPI_Mode 的取值之一
  * @retval 无
  */
#define IS_SPI_MODE(__MODE__)      (((__MODE__) == SPI_MODE_SLAVE)   || \
                                    ((__MODE__) == SPI_MODE_MASTER))

/** @brief  检查 SPI 方向模式参数是否在允许范围内。
  * @param  __MODE__ 指定 SPI 方向模式。
  *         该参数可以是 @ref SPI_Direction 的取值之一
  * @retval 无
  */
#define IS_SPI_DIRECTION(__MODE__) (((__MODE__) == SPI_DIRECTION_2LINES)        || \
                                    ((__MODE__) == SPI_DIRECTION_2LINES_RXONLY) || \
                                    ((__MODE__) == SPI_DIRECTION_1LINE))

/** @brief  检查 SPI 方向模式参数是否为双线模式。
  * @param  __MODE__ 指定 SPI 方向模式。
  * @retval 无
  */
#define IS_SPI_DIRECTION_2LINES(__MODE__) ((__MODE__) == SPI_DIRECTION_2LINES)

/** @brief  检查 SPI 方向模式参数是否为单线或双线全双工模式。
  * @param  __MODE__ 指定 SPI 方向模式。
  * @retval 无
  */
#define IS_SPI_DIRECTION_2LINES_OR_1LINE(__MODE__) (((__MODE__) == SPI_DIRECTION_2LINES) || \
                                                    ((__MODE__) == SPI_DIRECTION_1LINE))

/** @brief  检查 SPI 数据位宽参数是否在允许范围内。
  * @param  __DATASIZE__ 指定 SPI 数据位宽。
  *         该参数可以是 @ref SPI_Data_Size 的取值之一
  * @retval 无
  */
#define IS_SPI_DATASIZE(__DATASIZE__) (((__DATASIZE__) == SPI_DATASIZE_16BIT) || \
                                       ((__DATASIZE__) == SPI_DATASIZE_8BIT))

/** @brief  检查 SPI 串行时钟空闲电平极性参数是否在允许范围内。
  * @param  __CPOL__ 指定 SPI 串行时钟极性。
  *         该参数可以是 @ref SPI_Clock_Polarity 的取值之一
  * @retval 无
  */
#define IS_SPI_CPOL(__CPOL__)      (((__CPOL__) == SPI_POLARITY_LOW) || \
                                    ((__CPOL__) == SPI_POLARITY_HIGH))

/** @brief  检查 SPI 时钟相位参数是否在允许范围内。
  * @param  __CPHA__ 指定 SPI 时钟相位。
  *         该参数可以是 @ref SPI_Clock_Phase 的取值之一
  * @retval 无
  */
#define IS_SPI_CPHA(__CPHA__)      (((__CPHA__) == SPI_PHASE_1EDGE) || \
                                    ((__CPHA__) == SPI_PHASE_2EDGE))

/** @brief  检查 SPI 片选（NSS）管理参数是否在允许范围内。
  * @param  __NSS__ 指定 SPI 片选管理参数。
  *         该参数可以是 @ref SPI_Slave_Select_management 的取值之一
  * @retval 无
  */
#define IS_SPI_NSS(__NSS__)        (((__NSS__) == SPI_NSS_SOFT)       || \
                                    ((__NSS__) == SPI_NSS_HARD_INPUT) || \
                                    ((__NSS__) == SPI_NSS_HARD_OUTPUT))

/** @brief  检查 SPI 波特率预分频参数是否在允许范围内。
  * @param  __PRESCALER__ 指定 SPI 波特率预分频系数。
  *         该参数可以是 @ref SPI_BaudRate_Prescaler 的取值之一
  * @retval 无
  */
#define IS_SPI_BAUDRATE_PRESCALER(__PRESCALER__) (((__PRESCALER__) == SPI_BAUDRATEPRESCALER_2)   || \
                                                  ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_4)   || \
                                                  ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_8)   || \
                                                  ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_16)  || \
                                                  ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_32)  || \
                                                  ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_64)  || \
                                                  ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_128) || \
                                                  ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_256))

/** @brief  检查 SPI MSB/LSB 传输顺序参数是否在允许范围内。
  * @param  __BIT__ 指定数据传输从 MSB 还是 LSB 位开始。
  *         该参数可以是 @ref SPI_MSB_LSB_transmission 的取值之一
  * @retval 无
  */
#define IS_SPI_FIRST_BIT(__BIT__)  (((__BIT__) == SPI_FIRSTBIT_MSB) || \
                                    ((__BIT__) == SPI_FIRSTBIT_LSB))

/** @brief  检查 SPI TI 模式参数是否在允许范围内。
  * @param  __MODE__ 指定 SPI TI 模式。
  *         该参数可以是 @ref SPI_TI_mode 的取值之一
  * @retval 无
  */
#define IS_SPI_TIMODE(__MODE__)    (((__MODE__) == SPI_TIMODE_DISABLE) || \
                                    ((__MODE__) == SPI_TIMODE_ENABLE))

/** @brief  检查 SPI CRC 计算使能状态参数是否在允许范围内。
  * @param  __CALCULATION__ 指定 SPI CRC 计算使能状态。
  *         该参数可以是 @ref SPI_CRC_Calculation 的取值之一
  * @retval 无
  */
#define IS_SPI_CRC_CALCULATION(__CALCULATION__) (((__CALCULATION__) == SPI_CRCCALCULATION_DISABLE) || \
                                                 ((__CALCULATION__) == SPI_CRCCALCULATION_ENABLE))

/** @brief  检查用于 CRC 计算的 SPI 多项式参数是否在允许范围内。
  * @param  __POLYNOMIAL__ 指定 CRC 计算多项式。
  *         该参数必须为奇数，且范围在 Min_Data = 1 至 Max_Data = 65535 之间
  * @retval 无
  */
#define IS_SPI_CRC_POLYNOMIAL(__POLYNOMIAL__) (((__POLYNOMIAL__) >= 0x1U)    && \
                                               ((__POLYNOMIAL__) <= 0xFFFFU) && \
                                               (((__POLYNOMIAL__)&0x1U) != 0U))

/** @brief  检查 DMA 句柄是否有效（非空）。
  * @param  __HANDLE__ 指定 DMA 句柄。
  * @retval 无
  */
#define IS_SPI_DMA_HANDLE(__HANDLE__) ((__HANDLE__) != NULL)

/**
  * @}
  */

/* 导出函数 ------------------------------------------------------------------*/
/** @addtogroup SPI_Exported_Functions
  * @{
  */

/** @addtogroup SPI_Exported_Functions_Group1
  * @{
  */
/* 初始化/反初始化函数 ********************************************************/
HAL_StatusTypeDef HAL_SPI_Init(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef HAL_SPI_DeInit(SPI_HandleTypeDef *hspi);
void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi);
void HAL_SPI_MspDeInit(SPI_HandleTypeDef *hspi);

/* 回调函数注册/注销函数 ******************************************************/
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
HAL_StatusTypeDef HAL_SPI_RegisterCallback(SPI_HandleTypeDef *hspi, HAL_SPI_CallbackIDTypeDef CallbackID,
                                           pSPI_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_SPI_UnRegisterCallback(SPI_HandleTypeDef *hspi, HAL_SPI_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @addtogroup SPI_Exported_Functions_Group2
  * @{
  */
/* IO 操作函数 ****************************************************************/
/**
  * @note 【SPI 主机收发避坑】
  *       - 全双工主机通信的 SCK 时钟完全由发送动作驱动：即使仅调用 HAL_SPI_Receive()，
  *         HAL 内部在全双工主机模式下也会同时发送哑数据以产生时钟；若需同时发送有效命令并读取
  *         返回值，请使用 HAL_SPI_TransmitReceive()。
  *       - 多字节读写时建议使用 SPI_NSS_SOFT，并在调用前手动拉低 CS、在传输完成（含 BSY 标志
  *         清零）后再拉高 CS。
  */
HAL_StatusTypeDef HAL_SPI_Transmit(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_SPI_Receive(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                          uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_SPI_Transmit_IT(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_SPI_Receive_IT(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_SPI_TransmitReceive_IT(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                             uint16_t Size);
HAL_StatusTypeDef HAL_SPI_Transmit_DMA(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_SPI_Receive_DMA(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_SPI_TransmitReceive_DMA(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                              uint16_t Size);
HAL_StatusTypeDef HAL_SPI_DMAPause(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef HAL_SPI_DMAResume(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef HAL_SPI_DMAStop(SPI_HandleTypeDef *hspi);
/* 传输中止函数 */
HAL_StatusTypeDef HAL_SPI_Abort(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef HAL_SPI_Abort_IT(SPI_HandleTypeDef *hspi);

void HAL_SPI_IRQHandler(SPI_HandleTypeDef *hspi);
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_TxHalfCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_RxHalfCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_TxRxHalfCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_AbortCpltCallback(SPI_HandleTypeDef *hspi);
/**
  * @}
  */

/** @addtogroup SPI_Exported_Functions_Group3
  * @{
  */
/* 外设状态与错误函数 *********************************************************/
HAL_SPI_StateTypeDef HAL_SPI_GetState(const SPI_HandleTypeDef *hspi);
uint32_t             HAL_SPI_GetError(const SPI_HandleTypeDef *hspi);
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

#endif /* STM32F4xx_HAL_SPI_H */
