/**
  ******************************************************************************
  * @file    stm32f4xx_spi.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 SPI / I2S 固件库的所有函数原型。
  * @note    STM32F407VET6 总线归属：
  *          - SPI1 挂载在 APB2（最高 84MHz，SCK 最高 42MHz）；
  *          - SPI2、SPI3 挂载在 APB1（最高 42MHz，SCK 最高 21MHz），并复用 I2S（支持 I2S2ext/I2S3ext 全双工）。
  *          SPI4/SPI5/SPI6 仅在部分 F4 系列型号上存在。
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
#ifndef __STM32F4xx_SPI_H
#define __STM32F4xx_SPI_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ------------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup SPI   SPI/I2S 驱动模块
  * @{
  */

/* 导出类型 --------------------------------------------------------------------*/

/**
  * @brief  SPI 初始化结构体定义
  */

typedef struct
{
  uint16_t SPI_Direction;           /*!< 指定 SPI 单向或双向数据通信模式。
                                         取值参考 @ref SPI_data_direction */

  uint16_t SPI_Mode;                /*!< 指定 SPI 工作模式（主机 Master / 从机 Slave）。
                                         取值参考 @ref SPI_mode */

  uint16_t SPI_DataSize;            /*!< 指定 SPI 数据帧宽度（8 位或 16 位）。
                                         取值参考 @ref SPI_data_size */

  uint16_t SPI_CPOL;                /*!< 指定串行时钟空闲极性（低电平或高电平）。
                                         取值参考 @ref SPI_Clock_Polarity */

  uint16_t SPI_CPHA;                /*!< 指定数据采样的时钟有效边沿（第 1 沿或第 2 沿）。
                                         取值参考 @ref SPI_Clock_Phase */

  uint16_t SPI_NSS;                 /*!< 指定片选信号（NSS）由硬件 NSS 引脚还是软件 SSI 位管理。
                                         取值参考 @ref SPI_Slave_Select_management */

  uint16_t SPI_BaudRatePrescaler;   /*!< 指定波特率预分频值，用于配置收发 SCK 时钟频率。
                                         取值参考 @ref SPI_BaudRate_Prescaler
                                         @note 通信时钟由主机总线时钟（SPI1=APB2, SPI2/3=APB1）分频产生，
                                               从机无需设置此项。 */

  uint16_t SPI_FirstBit;            /*!< 指定数据传输从高位（MSB）还是低位（LSB）开始。
                                         取值参考 @ref SPI_MSB_LSB_transmission */

  uint16_t SPI_CRCPolynomial;       /*!< 指定硬件 CRC 校验计算使用的多项式（>= 1）。 */
}SPI_InitTypeDef;

/**
  * @brief  I2S 初始化结构体定义
  */

typedef struct
{

  uint16_t I2S_Mode;         /*!< 指定 I2S 工作模式（主发/主收/从发/从收）。
                                  取值参考 @ref I2S_Mode */

  uint16_t I2S_Standard;     /*!< 指定 I2S 音频通信协议标准（飞利浦/左对齐/右对齐/PCM）。
                                  取值参考 @ref I2S_Standard */

  uint16_t I2S_DataFormat;   /*!< 指定 I2S 音频数据帧格式（16b/16b 扩展/24b/32b）。
                                  取值参考 @ref I2S_Data_Format */

  uint16_t I2S_MCLKOutput;   /*!< 指定是否使能 I2S 主时钟（MCLK）输出。
                                  取值参考 @ref I2S_MCLK_Output */

  uint32_t I2S_AudioFreq;    /*!< 指定 I2S 音频采样频率。
                                  取值参考 @ref I2S_Audio_Frequency */

  uint16_t I2S_CPOL;         /*!< 指定 I2S 时钟空闲极性。
                                  取值参考 @ref I2S_Clock_Polarity */
}I2S_InitTypeDef;

/* 导出常量 --------------------------------------------------------------------*/

/** @defgroup SPI_Exported_Constants   SPI 导出常量
  * @{
  */

#define IS_SPI_ALL_PERIPH(PERIPH) (((PERIPH) == SPI1) || \
                                   ((PERIPH) == SPI2) || \
                                   ((PERIPH) == SPI3) || \
                                   ((PERIPH) == SPI4) || \
                                   ((PERIPH) == SPI5) || \
                                   ((PERIPH) == SPI6))

#define IS_SPI_ALL_PERIPH_EXT(PERIPH) (((PERIPH) == SPI1)    || \
                                       ((PERIPH) == SPI2)    || \
                                       ((PERIPH) == SPI3)    || \
                                       ((PERIPH) == SPI4)    || \
                                       ((PERIPH) == SPI5)    || \
                                       ((PERIPH) == SPI6)    || \
                                       ((PERIPH) == I2S2ext) || \
                                       ((PERIPH) == I2S3ext))

#define IS_SPI_23_PERIPH(PERIPH)  (((PERIPH) == SPI2) || \
                                   ((PERIPH) == SPI3))

#define IS_SPI_23_PERIPH_EXT(PERIPH)  (((PERIPH) == SPI2)    || \
                                       ((PERIPH) == SPI3)    || \
                                       ((PERIPH) == I2S2ext) || \
                                       ((PERIPH) == I2S3ext))

#define IS_I2S_EXT_PERIPH(PERIPH)  (((PERIPH) == I2S2ext) || \
                                    ((PERIPH) == I2S3ext))


/** @defgroup SPI_data_direction   SPI 数据方向模式
  * @{
  */

/** @brief 双线全双工模式 */
#define SPI_Direction_2Lines_FullDuplex ((uint16_t)0x0000)
/** @brief 双线只接收模式 */
#define SPI_Direction_2Lines_RxOnly     ((uint16_t)0x0400)
/** @brief 单线双向接收模式 */
#define SPI_Direction_1Line_Rx          ((uint16_t)0x8000)
/** @brief 单线双向发送模式 */
#define SPI_Direction_1Line_Tx          ((uint16_t)0xC000)
#define IS_SPI_DIRECTION_MODE(MODE) (((MODE) == SPI_Direction_2Lines_FullDuplex) || \
                                     ((MODE) == SPI_Direction_2Lines_RxOnly) || \
                                     ((MODE) == SPI_Direction_1Line_Rx) || \
                                     ((MODE) == SPI_Direction_1Line_Tx))
/**
  * @}
  */

/** @defgroup SPI_mode   SPI 主从模式
  * @{
  */

/** @brief 主机模式（Master） */
#define SPI_Mode_Master                 ((uint16_t)0x0104)
/** @brief 从机模式（Slave） */
#define SPI_Mode_Slave                  ((uint16_t)0x0000)
#define IS_SPI_MODE(MODE) (((MODE) == SPI_Mode_Master) || \
                           ((MODE) == SPI_Mode_Slave))
/**
  * @}
  */

/** @defgroup SPI_data_size   SPI 数据宽度
  * @{
  */

/** @brief 16 位数据帧 */
#define SPI_DataSize_16b                ((uint16_t)0x0800)
/** @brief 8 位数据帧 */
#define SPI_DataSize_8b                 ((uint16_t)0x0000)
#define IS_SPI_DATASIZE(DATASIZE) (((DATASIZE) == SPI_DataSize_16b) || \
                                   ((DATASIZE) == SPI_DataSize_8b))
/**
  * @}
  */

/** @defgroup SPI_Clock_Polarity   SPI 时钟极性（CPOL）
  * @{
  */

/** @brief SCK 空闲时为低电平 */
#define SPI_CPOL_Low                    ((uint16_t)0x0000)
/** @brief SCK 空闲时为高电平 */
#define SPI_CPOL_High                   ((uint16_t)0x0002)
#define IS_SPI_CPOL(CPOL) (((CPOL) == SPI_CPOL_Low) || \
                           ((CPOL) == SPI_CPOL_High))
/**
  * @}
  */

/** @defgroup SPI_Clock_Phase   SPI 时钟相位（CPHA）
  * @{
  */

/** @brief 第 1 个时钟边沿采样数据 */
#define SPI_CPHA_1Edge                  ((uint16_t)0x0000)
/** @brief 第 2 个时钟边沿采样数据 */
#define SPI_CPHA_2Edge                  ((uint16_t)0x0001)
#define IS_SPI_CPHA(CPHA) (((CPHA) == SPI_CPHA_1Edge) || \
                           ((CPHA) == SPI_CPHA_2Edge))
/**
  * @}
  */

/** @defgroup SPI_Slave_Select_management   SPI 片选信号（NSS）管理方式
  * @{
  */

/** @brief 软件片选（由 SSI 位控制，最常用） */
#define SPI_NSS_Soft                    ((uint16_t)0x0200)
/** @brief 硬件片选（由外部 NSS 引脚控制） */
#define SPI_NSS_Hard                    ((uint16_t)0x0000)
#define IS_SPI_NSS(NSS) (((NSS) == SPI_NSS_Soft) || \
                         ((NSS) == SPI_NSS_Hard))
/**
  * @}
  */

/** @defgroup SPI_BaudRate_Prescaler   SPI 波特率预分频系数
  * @{
  */

/** @brief PCLK / 2 分频 */
#define SPI_BaudRatePrescaler_2         ((uint16_t)0x0000)
/** @brief PCLK / 4 分频 */
#define SPI_BaudRatePrescaler_4         ((uint16_t)0x0008)
/** @brief PCLK / 8 分频 */
#define SPI_BaudRatePrescaler_8         ((uint16_t)0x0010)
/** @brief PCLK / 16 分频 */
#define SPI_BaudRatePrescaler_16        ((uint16_t)0x0018)
/** @brief PCLK / 32 分频 */
#define SPI_BaudRatePrescaler_32        ((uint16_t)0x0020)
/** @brief PCLK / 64 分频 */
#define SPI_BaudRatePrescaler_64        ((uint16_t)0x0028)
/** @brief PCLK / 128 分频 */
#define SPI_BaudRatePrescaler_128       ((uint16_t)0x0030)
/** @brief PCLK / 256 分频 */
#define SPI_BaudRatePrescaler_256       ((uint16_t)0x0038)
#define IS_SPI_BAUDRATE_PRESCALER(PRESCALER) (((PRESCALER) == SPI_BaudRatePrescaler_2) || \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_4) || \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_8) || \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_16) || \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_32) || \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_64) || \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_128) || \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_256))
/**
  * @}
  */

/** @defgroup SPI_MSB_LSB_transmission   SPI 数据位传输顺序
  * @{
  */

/** @brief 高位（MSB）优先发送 */
#define SPI_FirstBit_MSB                ((uint16_t)0x0000)
/** @brief 低位（LSB）优先发送 */
#define SPI_FirstBit_LSB                ((uint16_t)0x0080)
#define IS_SPI_FIRST_BIT(BIT) (((BIT) == SPI_FirstBit_MSB) || \
                               ((BIT) == SPI_FirstBit_LSB))
/**
  * @}
  */

/** @defgroup SPI_I2S_Mode   I2S 工作模式
  * @{
  */

/** @brief 从机发送模式 */
#define I2S_Mode_SlaveTx                ((uint16_t)0x0000)
/** @brief 从机接收模式 */
#define I2S_Mode_SlaveRx                ((uint16_t)0x0100)
/** @brief 主机发送模式 */
#define I2S_Mode_MasterTx               ((uint16_t)0x0200)
/** @brief 主机接收模式 */
#define I2S_Mode_MasterRx               ((uint16_t)0x0300)
#define IS_I2S_MODE(MODE) (((MODE) == I2S_Mode_SlaveTx) || \
                           ((MODE) == I2S_Mode_SlaveRx) || \
                           ((MODE) == I2S_Mode_MasterTx)|| \
                           ((MODE) == I2S_Mode_MasterRx))
/**
  * @}
  */


/** @defgroup SPI_I2S_Standard   I2S 通信协议标准
  * @{
  */

/** @brief I2S 飞利浦（Philips）标准 */
#define I2S_Standard_Phillips           ((uint16_t)0x0000)
/** @brief MSB 对齐（左对齐）标准 */
#define I2S_Standard_MSB                ((uint16_t)0x0010)
/** @brief LSB 对齐（右对齐）标准 */
#define I2S_Standard_LSB                ((uint16_t)0x0020)
/** @brief PCM 短帧同步标准 */
#define I2S_Standard_PCMShort           ((uint16_t)0x0030)
/** @brief PCM 长帧同步标准 */
#define I2S_Standard_PCMLong            ((uint16_t)0x00B0)
#define IS_I2S_STANDARD(STANDARD) (((STANDARD) == I2S_Standard_Phillips) || \
                                   ((STANDARD) == I2S_Standard_MSB) || \
                                   ((STANDARD) == I2S_Standard_LSB) || \
                                   ((STANDARD) == I2S_Standard_PCMShort) || \
                                   ((STANDARD) == I2S_Standard_PCMLong))
/**
  * @}
  */

/** @defgroup SPI_I2S_Data_Format   I2S 数据帧格式
  * @{
  */

/** @brief 16 位数据格式 */
#define I2S_DataFormat_16b              ((uint16_t)0x0000)
/** @brief 16 位数据、32 位帧扩展格式 */
#define I2S_DataFormat_16bextended      ((uint16_t)0x0001)
/** @brief 24 位数据格式 */
#define I2S_DataFormat_24b              ((uint16_t)0x0003)
/** @brief 32 位数据格式 */
#define I2S_DataFormat_32b              ((uint16_t)0x0005)
#define IS_I2S_DATA_FORMAT(FORMAT) (((FORMAT) == I2S_DataFormat_16b) || \
                                    ((FORMAT) == I2S_DataFormat_16bextended) || \
                                    ((FORMAT) == I2S_DataFormat_24b) || \
                                    ((FORMAT) == I2S_DataFormat_32b))
/**
  * @}
  */

/** @defgroup SPI_I2S_MCLK_Output   I2S 主时钟（MCLK）输出控制
  * @{
  */

/** @brief 使能 MCLK 输出 */
#define I2S_MCLKOutput_Enable           ((uint16_t)0x0200)
/** @brief 禁用 MCLK 输出 */
#define I2S_MCLKOutput_Disable          ((uint16_t)0x0000)
#define IS_I2S_MCLK_OUTPUT(OUTPUT) (((OUTPUT) == I2S_MCLKOutput_Enable) || \
                                    ((OUTPUT) == I2S_MCLKOutput_Disable))
/**
  * @}
  */

/** @defgroup SPI_I2S_Audio_Frequency   I2S 音频采样频率
  * @{
  */

/** @brief 192 kHz 采样率 */
#define I2S_AudioFreq_192k               ((uint32_t)192000)
/** @brief 96 kHz 采样率 */
#define I2S_AudioFreq_96k                ((uint32_t)96000)
/** @brief 48 kHz 采样率 */
#define I2S_AudioFreq_48k                ((uint32_t)48000)
/** @brief 44.1 kHz 采样率 */
#define I2S_AudioFreq_44k                ((uint32_t)44100)
/** @brief 32 kHz 采样率 */
#define I2S_AudioFreq_32k                ((uint32_t)32000)
/** @brief 22.05 kHz 采样率 */
#define I2S_AudioFreq_22k                ((uint32_t)22050)
/** @brief 16 kHz 采样率 */
#define I2S_AudioFreq_16k                ((uint32_t)16000)
/** @brief 11.025 kHz 采样率 */
#define I2S_AudioFreq_11k                ((uint32_t)11025)
/** @brief 8 kHz 采样率 */
#define I2S_AudioFreq_8k                 ((uint32_t)8000)
/** @brief 默认采样率（由分频器保持默认配置） */
#define I2S_AudioFreq_Default            ((uint32_t)2)

#define IS_I2S_AUDIO_FREQ(FREQ) ((((FREQ) >= I2S_AudioFreq_8k) && \
                                 ((FREQ) <= I2S_AudioFreq_192k)) || \
                                 ((FREQ) == I2S_AudioFreq_Default))
/**
  * @}
  */

/** @defgroup SPI_I2S_Clock_Polarity   I2S 时钟极性
  * @{
  */

/** @brief I2S 时钟空闲低电平 */
#define I2S_CPOL_Low                    ((uint16_t)0x0000)
/** @brief I2S 时钟空闲高电平 */
#define I2S_CPOL_High                   ((uint16_t)0x0008)
#define IS_I2S_CPOL(CPOL) (((CPOL) == I2S_CPOL_Low) || \
                           ((CPOL) == I2S_CPOL_High))
/**
  * @}
  */

/** @defgroup SPI_I2S_DMA_transfer_requests   SPI/I2S DMA 传输请求
  * @{
  */

/** @brief 发送缓冲区 DMA 请求 */
#define SPI_I2S_DMAReq_Tx               ((uint16_t)0x0002)
/** @brief 接收缓冲区 DMA 请求 */
#define SPI_I2S_DMAReq_Rx               ((uint16_t)0x0001)
#define IS_SPI_I2S_DMAREQ(DMAREQ) ((((DMAREQ) & (uint16_t)0xFFFC) == 0x00) && ((DMAREQ) != 0x00))
/**
  * @}
  */

/** @defgroup SPI_NSS_internal_software_management   SPI 软件 NSS 内部电平控制
  * @{
  */

/** @brief 将内部 SSI 位置 1（拉高内部 NSS） */
#define SPI_NSSInternalSoft_Set         ((uint16_t)0x0100)
/** @brief 将内部 SSI 位清 0（拉低内部 NSS） */
#define SPI_NSSInternalSoft_Reset       ((uint16_t)0xFEFF)
#define IS_SPI_NSS_INTERNAL(INTERNAL) (((INTERNAL) == SPI_NSSInternalSoft_Set) || \
                                       ((INTERNAL) == SPI_NSSInternalSoft_Reset))
/**
  * @}
  */

/** @defgroup SPI_CRC_Transmit_Receive   SPI CRC 寄存器选择
  * @{
  */

/** @brief 发送 CRC 寄存器 */
#define SPI_CRC_Tx                      ((uint8_t)0x00)
/** @brief 接收 CRC 寄存器 */
#define SPI_CRC_Rx                      ((uint8_t)0x01)
#define IS_SPI_CRC(CRC) (((CRC) == SPI_CRC_Tx) || ((CRC) == SPI_CRC_Rx))
/**
  * @}
  */

/** @defgroup SPI_direction_transmit_receive   SPI 单线双向传输方向
  * @{
  */

/** @brief 单线只接收 */
#define SPI_Direction_Rx                ((uint16_t)0xBFFF)
/** @brief 单线只发送 */
#define SPI_Direction_Tx                ((uint16_t)0x4000)
#define IS_SPI_DIRECTION(DIRECTION) (((DIRECTION) == SPI_Direction_Rx) || \
                                     ((DIRECTION) == SPI_Direction_Tx))
/**
  * @}
  */

/** @defgroup SPI_I2S_interrupts_definition   SPI/I2S 中断源定义
  * @{
  */

/** @brief 发送缓冲区空中断 */
#define SPI_I2S_IT_TXE                  ((uint8_t)0x71)
/** @brief 接收缓冲区非空中断 */
#define SPI_I2S_IT_RXNE                 ((uint8_t)0x60)
/** @brief 错误中断总使能 */
#define SPI_I2S_IT_ERR                  ((uint8_t)0x50)
/** @brief I2S 下溢错误中断 */
#define I2S_IT_UDR                      ((uint8_t)0x53)
/** @brief TI 模式帧格式错误中断 */
#define SPI_I2S_IT_TIFRFE               ((uint8_t)0x58)

#define IS_SPI_I2S_CONFIG_IT(IT) (((IT) == SPI_I2S_IT_TXE) || \
                                  ((IT) == SPI_I2S_IT_RXNE) || \
                                  ((IT) == SPI_I2S_IT_ERR))

/** @brief 过载错误中断 */
#define SPI_I2S_IT_OVR                  ((uint8_t)0x56)
/** @brief 模式故障错误中断 */
#define SPI_IT_MODF                     ((uint8_t)0x55)
/** @brief CRC 校验错误中断 */
#define SPI_IT_CRCERR                   ((uint8_t)0x54)

#define IS_SPI_I2S_CLEAR_IT(IT) (((IT) == SPI_IT_CRCERR))

#define IS_SPI_I2S_GET_IT(IT) (((IT) == SPI_I2S_IT_RXNE)|| ((IT) == SPI_I2S_IT_TXE) || \
                               ((IT) == SPI_IT_CRCERR)  || ((IT) == SPI_IT_MODF) || \
                               ((IT) == SPI_I2S_IT_OVR) || ((IT) == I2S_IT_UDR) ||\
                               ((IT) == SPI_I2S_IT_TIFRFE))
/**
  * @}
  */

/** @defgroup SPI_I2S_flags_definition   SPI/I2S 状态标志位定义
  * @{
  */

/** @brief 接收缓冲区非空标志 */
#define SPI_I2S_FLAG_RXNE               ((uint16_t)0x0001)
/** @brief 发送缓冲区空标志 */
#define SPI_I2S_FLAG_TXE                ((uint16_t)0x0002)
/** @brief I2S 声道标志（0=左声道，1=右声道） */
#define I2S_FLAG_CHSIDE                 ((uint16_t)0x0004)
/** @brief I2S 下溢标志 */
#define I2S_FLAG_UDR                    ((uint16_t)0x0008)
/** @brief CRC 校验错误标志 */
#define SPI_FLAG_CRCERR                 ((uint16_t)0x0010)
/** @brief 模式故障标志 */
#define SPI_FLAG_MODF                   ((uint16_t)0x0020)
/** @brief 过载错误标志 */
#define SPI_I2S_FLAG_OVR                ((uint16_t)0x0040)
/** @brief 总线忙标志 */
#define SPI_I2S_FLAG_BSY                ((uint16_t)0x0080)
/** @brief TI 模式帧格式错误标志 */
#define SPI_I2S_FLAG_TIFRFE             ((uint16_t)0x0100)

#define IS_SPI_I2S_CLEAR_FLAG(FLAG) (((FLAG) == SPI_FLAG_CRCERR))
#define IS_SPI_I2S_GET_FLAG(FLAG) (((FLAG) == SPI_I2S_FLAG_BSY) || ((FLAG) == SPI_I2S_FLAG_OVR) || \
                                   ((FLAG) == SPI_FLAG_MODF) || ((FLAG) == SPI_FLAG_CRCERR) || \
                                   ((FLAG) == I2S_FLAG_UDR) || ((FLAG) == I2S_FLAG_CHSIDE) || \
                                   ((FLAG) == SPI_I2S_FLAG_TXE) || ((FLAG) == SPI_I2S_FLAG_RXNE)|| \
                                   ((FLAG) == SPI_I2S_FLAG_TIFRFE))
/**
  * @}
  */

/** @defgroup SPI_CRC_polynomial   SPI CRC 多项式校验
  * @{
  */

#define IS_SPI_CRC_POLYNOMIAL(POLYNOMIAL) ((POLYNOMIAL) >= 0x1)
/**
  * @}
  */

/** @defgroup SPI_I2S_Legacy   SPI/I2S 兼容旧宏
  * @{
  */

#define SPI_DMAReq_Tx                SPI_I2S_DMAReq_Tx
#define SPI_DMAReq_Rx                SPI_I2S_DMAReq_Rx
#define SPI_IT_TXE                   SPI_I2S_IT_TXE
#define SPI_IT_RXNE                  SPI_I2S_IT_RXNE
#define SPI_IT_ERR                   SPI_I2S_IT_ERR
#define SPI_IT_OVR                   SPI_I2S_IT_OVR
#define SPI_FLAG_RXNE                SPI_I2S_FLAG_RXNE
#define SPI_FLAG_TXE                 SPI_I2S_FLAG_TXE
#define SPI_FLAG_OVR                 SPI_I2S_FLAG_OVR
#define SPI_FLAG_BSY                 SPI_I2S_FLAG_BSY
#define SPI_DeInit                   SPI_I2S_DeInit
#define SPI_ITConfig                 SPI_I2S_ITConfig
#define SPI_DMACmd                   SPI_I2S_DMACmd
#define SPI_SendData                 SPI_I2S_SendData
#define SPI_ReceiveData              SPI_I2S_ReceiveData
#define SPI_GetFlagStatus            SPI_I2S_GetFlagStatus
#define SPI_ClearFlag                SPI_I2S_ClearFlag
#define SPI_GetITStatus              SPI_I2S_GetITStatus
#define SPI_ClearITPendingBit        SPI_I2S_ClearITPendingBit
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ----------------------------------------------------------------------*/
/* 导出函数 --------------------------------------------------------------------*/

/* 将 SPI/I2S 配置恢复为默认复位状态的函数 ***********************************/
void SPI_I2S_DeInit(SPI_TypeDef* SPIx);

/* 初始化与配置函数 ***********************************************************/
void SPI_Init(SPI_TypeDef* SPIx, SPI_InitTypeDef* SPI_InitStruct);
void I2S_Init(SPI_TypeDef* SPIx, I2S_InitTypeDef* I2S_InitStruct);
void SPI_StructInit(SPI_InitTypeDef* SPI_InitStruct);
void I2S_StructInit(I2S_InitTypeDef* I2S_InitStruct);
void SPI_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState);
void I2S_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState);
void SPI_DataSizeConfig(SPI_TypeDef* SPIx, uint16_t SPI_DataSize);
void SPI_BiDirectionalLineConfig(SPI_TypeDef* SPIx, uint16_t SPI_Direction);
void SPI_NSSInternalSoftwareConfig(SPI_TypeDef* SPIx, uint16_t SPI_NSSInternalSoft);
void SPI_SSOutputCmd(SPI_TypeDef* SPIx, FunctionalState NewState);
void SPI_TIModeCmd(SPI_TypeDef* SPIx, FunctionalState NewState);

void I2S_FullDuplexConfig(SPI_TypeDef* I2Sxext, I2S_InitTypeDef* I2S_InitStruct);

/* 数据收发函数 ***************************************************************/
void SPI_I2S_SendData(SPI_TypeDef* SPIx, uint16_t Data);
uint16_t SPI_I2S_ReceiveData(SPI_TypeDef* SPIx);

/* 硬件 CRC 计算函数 **********************************************************/
void SPI_CalculateCRC(SPI_TypeDef* SPIx, FunctionalState NewState);
void SPI_TransmitCRC(SPI_TypeDef* SPIx);
uint16_t SPI_GetCRC(SPI_TypeDef* SPIx, uint8_t SPI_CRC);
uint16_t SPI_GetCRCPolynomial(SPI_TypeDef* SPIx);

/* DMA 传输管理函数 ***********************************************************/
void SPI_I2S_DMACmd(SPI_TypeDef* SPIx, uint16_t SPI_I2S_DMAReq, FunctionalState NewState);

/* 中断与标志位管理函数 *******************************************************/
void SPI_I2S_ITConfig(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT, FunctionalState NewState);
FlagStatus SPI_I2S_GetFlagStatus(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);
void SPI_I2S_ClearFlag(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);
ITStatus SPI_I2S_GetITStatus(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT);
void SPI_I2S_ClearITPendingBit(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT);

#ifdef __cplusplus
}
#endif

#endif /*__STM32F4xx_SPI_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
